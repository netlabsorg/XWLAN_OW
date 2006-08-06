/****************************** Module Header *******************************
*
* Module Name: drvtcp.c
*
* Wireless LAN driver API library TCP/IP module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcp.c,v 1.39 2006-08-06 16:33:39 cla Exp $
*
* ===========================================================================
*
* This file is part of the WLan Project and is free software.  You can
* redistribute it and/or modify it under the terms of the GNU Library General
* Public License as published by the Free Software Foundation, in version 2
* as it comes in the "COPYING.LIB" file of the WLan Project CVS tree.
* This library is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Library General Public
* License for more details.
*
****************************************************************************/

/*
 * DHCPMON command line options:
 *
 *   -l = request DHCP client to release IP address
 *   -t = request DHCP client to terminate
 *   -r = request DHCP client to renew the IP address
 *   -v = verbose messages
 *   -qQUEUENAME = send notifications to \QUEUES\QUEUENAME
 */

#define COMPILE_DETACHCLIENTDAEMON 0

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include <types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/route.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netinet/in.h>

#define SOCKETTYPE_UNSPECIFIED   0
#define SOCKETTYPE_STREAM        1
#define SOCKETTYPE_DATAGRAM      2

#define PROTOCOL_IP               0
#define PROTOCOL_TCP              6
#define PROTOCOL_UDP             22

// flags=3c2a<BROADCAST,LOOPBACK,NOTRAILERS,DEFMTU,MULTICAST,BRIDGE,SNAP>
#define IFFLAGS_UNUSED                 /* 0x3c2a */ \
        (IFF_BRIDGE | IFF_SNAP |       /* 0x3000 */ \
         IFF_DEFMTU | IFF_MULTICAST |  /* 0x0c00 */ \
         IFF_NOTRAILERS |              /* 0x0020 */ \
         IFF_LOOPBACK | IFF_BROADCAST) /* 0x000a */ \

// flags=bc62<BROADCAST,NOTRAILERS,RUNNING,DEFMTU,MULTICAST,BRIDGE,SNAP,LOOPBRD>
#define IFFLAGS_DELETED                        /* 0xbc62 */ \
        (IFF_BRIDGE | IFF_SNAP | IFF_LOOPBRD | /* 0xb000 */ \
         IFF_DEFMTU | IFF_MULTICAST |          /* 0x0c00 */ \
         IFF_RUNNING | IFF_NOTRAILERS |        /* 0x0060 */ \
         IFF_BROADCAST)                        /* 0x000a */ \

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#include <drvapi.h>

#define INCL_WTK
#include <wtk.h>

// time to giv up when startin/stopping the DHCP client daemon
#define WAIT_DHCPCD_STARTSTOP     50

// ----------------------------------------------------------------------

// typedefs and ordinals for imported functions of sys\socket.h / so32dll.dll
typedef int _System FNSOCKET( int, int, int );
typedef FNSOCKET *PFNSOCKET;

typedef int _System FNSOCLOSE( int );
typedef FNSOCLOSE *PFNSOCLOSE;

typedef int _System FNSOCK_INIT( void );
typedef FNSOCK_INIT *PFNSOCK_INIT;

typedef int _System FNIOCTL( int, int, char *, int);
typedef FNIOCTL *PFNIOCTL;

// typedefs for imported functions of netinet\in.h / tcp32dll
typedef unsigned long _System FNINET_ADDR( char *);
typedef FNINET_ADDR *PFNINET_ADDR;

typedef char * _System FNINET_NTOA( struct in_addr);
typedef FNINET_NTOA *PFNINET_NTOA;

typedef struct rtentries RTENTRIES;
typedef RTENTRIES *PRTENTRIES;

typedef struct rtentry RTENTRY;
typedef RTENTRY *PRTENTRY;

typedef struct ifnet IFNET;
typedef IFNET *PIFNET;

// global data
static   ULONG          ulUsedCount   = 0;
static   HMODULE        hmodSock      = NULLHANDLE;
static   HMODULE        hmodInet      = NULLHANDLE;
static   PFNSOCKET      pfnSOCKET     = NULL;
static   PFNSOCLOSE     pfnSOCLOSE    = NULL;
static   PFNSOCK_INIT   pfnSOCK_INIT  = NULL;
static   PFNIOCTL       pfnIOCTL      = NULL;
static   PFNINET_ADDR   pfnINET_ADDR  = NULL;
static   PFNINET_NTOA   pfnINET_NTOA  = NULL;

#define socket    pfnSOCKET
#define soclose   pfnSOCLOSE
#define sock_init pfnSOCK_INIT
#define ioctl     pfnIOCTL
#define inet_addr pfnINET_ADDR
#define inet_ntoa pfnINET_NTOA

// --------------------------------------------------------------------------

static APIRET _getResolvFile( PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;

static   PSZ            pszResolvFileMask = "%s\\resolv2";
         PSZ            pszEnvEtc = getenv( "ETC");
         CHAR           szFile[ _MAX_PATH];

do
   {
   if (!pszBuffer)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   if (!pszEnvEtc)
      {
      rc = ERROR_ENVVAR_NOT_FOUND;
      break;
      }

   // assemble filename
   sprintf( szFile, pszResolvFileMask, pszEnvEtc);

   // check buffer
   if (strlen( szFile) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szFile);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static BOOL _isApiInterfaceInitialized( VOID)
{
         BOOL           fIsInitialized = FALSE;

DosEnterCritSec();
fIsInitialized = (ulUsedCount > 0);
DosExitCritSec();
return fIsInitialized;
}

// --------------------------------------------------------------------------

#define EXECUTE_PMTYPE_VIO 0
#define EXECUTE_PMTYPE_PM  1

static APIRET _executeCommand( ULONG ulProgType, PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         CHAR           szOrgCommand[ _MAX_PATH];
         CHAR           szCommand[ _MAX_PATH];
         va_list        arg_ptr;

         BOOL           fDebugShowCommands = FALSE;

do
   {
   if ((!pszCommand) ||
       (!*pszCommand))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   va_start (arg_ptr, pszCommand);
   vsprintf( szOrgCommand, pszCommand, arg_ptr);
   va_end (arg_ptr);

   // execute command
   // enclose in bracketsso that we can use output redirection
   strcpy( szCommand, "(");
   switch (ulProgType)
      {
      case EXECUTE_PMTYPE_VIO:
         break;

      case EXECUTE_PMTYPE_PM:
         strcpy( szCommand, " start ");
         break;
      }
   strcat( szCommand, szOrgCommand);
   strcat( szCommand, " >NUL 2>&1)");

   if (system( szCommand) == EOS2ERR)
      rc = _doserrno;

   // check if we need debug output
   READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);
   if (fDebugShowCommands)
      printf( "XWLAN: %3u: %s\n", rc, szOrgCommand);

   // wait some time for PM calls
   if (ulProgType == EXECUTE_PMTYPE_PM)
      DosSleep( 200);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static ULONG _getInterfaceAddressItem( ULONG ulInterface, ULONG ulRequestCode)
{
         ULONG          ulItem = 0;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         struct ifreq   ifreq;
         struct sockaddr_in * psa_in;
         struct sockaddr_in sa_in;
         ULONG          ulAddrSize = sizeof( struct sockaddr_in);

do
   {
   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get interface address
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   rc = ioctl( usSocket, ulRequestCode, (PSZ)&ifreq, sizeof( ifreq));
   if (rc != 0)
      break;

   psa_in = (struct sockaddr_in *) &ifreq.ifr_addr;
   ulItem = psa_in->sin_addr.s_addr;

   } while (FALSE);

// cleanup
if (usSocket)
   soclose( usSocket);

return ulItem;
}

// --------------------------------------------------------------------------

static PSZ _getInterfaceAddressItemLabel( ULONG ulInterface, ULONG ulRequestCode)
{
return WLanGetAscIpLabel( _getInterfaceAddressItem( ulInterface, ulRequestCode));
}

// --------------------------------------------------------------------------

static USHORT _maintainInterfaceFlags( ULONG ulInterface, USHORT usNewFlags)
{
         USHORT         usFlags = 0;
         APIRET         rc = NO_ERROR;

         ULONG          ulRequestCode;
         USHORT         usSocket = 0;
         struct ifreq   ifreq;

do
   {
   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // check action
   ulRequestCode = (usNewFlags) ?
                      SIOCSIFFLAGS :
                      SIOCGIFFLAGS;

   // get interface
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   rc = ioctl( usSocket, ulRequestCode, (PSZ)&ifreq, sizeof( ifreq));
   if (rc != 0)
      break;

   // return the flags set
   usFlags = (usNewFlags) ?
                usNewFlags :
                ifreq.ifr_flags;

   } while (FALSE);

// cleanup
if (usSocket)
   soclose( usSocket);

return usFlags;
}

// --------------------------------------------------------------------------

static USHORT _getInterfaceFlags( ULONG ulInterface)
{
return _maintainInterfaceFlags( ulInterface, 0);
}

// --------------------------------------------------------------------------

static USHORT _setInterfaceFlags( ULONG ulInterface, USHORT usNewFlags)
{
return _maintainInterfaceFlags( ulInterface, usNewFlags);
}

// --------------------------------------------------------------------------

BOOL WLanUnconfigureStaticIpInterface( ULONG ulInterface, BOOL fDeleteDefaultRoute)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

do
   {
   if (fDeleteDefaultRoute)
      {
      // first delete default route
      WLanDeleteDefaultRoute();
      }

   // delete interface
   _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u delete", ulInterface);

   // remove arp entries
   _executeCommand( EXECUTE_PMTYPE_VIO, "arp -f");

   // interface configured
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanSuspendStaticIpInterface( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

do
   {
   // delete interface
   _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u down", ulInterface);

   // remove arp entries
   _executeCommand( EXECUTE_PMTYPE_VIO, "arp -f");

   // interface configured
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanResumeStaticIpInterface( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

do
   {
   // delete interface
   _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u up", ulInterface);

   // interface configured
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanConfigureStaticIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         CHAR           szIpAddress[ 32];
         CHAR           szNetmask[ 32];
         ULONG          ulMTUSize;
         UCHAR          uchFirstByte;

         CHAR           szResolvFile[ _MAX_PATH];
         CHAR           szResolvData[ 128];

do
   {

   // check parms
   if ((!ptcd) ||
       (ptcd->ulIpAddress == -1))
      break;

   // determine string values
   strcpy( szIpAddress, WLanGetAscIpLabel( ptcd->ulIpAddress));
   strcpy( szNetmask,  WLanGetAscIpLabel( ptcd->ulNetmask));

   if (ptcd->ulNetmask == -1)
      {
      uchFirstByte = *((PUCHAR) &ptcd->ulIpAddress);
      if (uchFirstByte <= 128)
         strcpy( szNetmask, "255.0.0.0");
      else if (uchFirstByte < 191)
         strcpy( szNetmask, "255.255.0.0");
      else
         strcpy( szNetmask, "255.255.255.0");
      }

   // determine MTU value
   switch (ptcd->ulMTUType)
      {
      case WLAN_MTUTYPE_ETHERNETMAX:
         ulMTUSize = WLAN_MTUSIZE_MAX;
         break;

      default:
      case WLAN_MTUTYPE_DSL:
         ulMTUSize = WLAN_MTUSIZE_DSL;
         break;

      case WLAN_TCPCFG_MANUALLY:
         ulMTUSize = ptcd->ulMTUSize;
         break;
      }

   // tear interface down
   // remove default route only if it is to be set afterwards
   WLanUnconfigureStaticIpInterface( ulInterface, ptcd->fCfgGateway);

   // set interface address
   _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u %s netmask %s mtu %u",
                    ulInterface, szIpAddress, szNetmask, ulMTUSize);

   // set default route
   if (ptcd->fCfgGateway)
      {
      // add route (has been deleted above)
      strcpy( szIpAddress, WLanGetAscIpLabel( ptcd->ulGatewayAddress));
      WLanSetDefaultRoute( szIpAddress);
      }

   // configure naming service
   if (ptcd->fCfgNameserver)
      {
      // get filename
      rc = _getResolvFile( szResolvFile, sizeof( szResolvFile));
      if (rc != NO_ERROR)
         break;

      // assemble data
      strcpy( szIpAddress, WLanGetAscIpLabel( ptcd->ulNameserverAddress));
      sprintf( szResolvData,
               "domain %s\r\n"
               "nameserver %s\r\n",
               ptcd->szDomainName,
               szIpAddress);

      // delete file first - ignore errors
      WtkDeleteFile( szResolvFile);

      // write file
      rc = WtkWriteFile( szResolvFile, szResolvData, strlen( szResolvData), FALSE);
      if (rc != NO_ERROR)
         break;
      }

   // interface configured
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static BOOL _releaseDhcpLease( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

do
   {
   // give up current lease
   _executeCommand( EXECUTE_PMTYPE_PM, "dhcpmon /l");

   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // terminate DHCP client
   _executeCommand( EXECUTE_PMTYPE_PM, "dhcpmon /t");

   // completely disable interface
   WLanUnconfigureStaticIpInterface( ulInterface, TRUE);

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static BOOL _requestDhcpLease( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;

do
   {
   // release lease
   _releaseDhcpLease( ulInterface);

   // take some time to make sure that DHCPCD is down
   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // a previous "dhcpmon /t" may not have worked if issued
   // during a dhcpstrt command. Then the client will hang
   // and do not work anylonger, in suhc cases we explicitely kill it
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc == NO_ERROR)
      {
      rc = WtkQueryProcess( hp, "DHCPCD.EXE", 0, &pi);
      if (rc == NO_ERROR)
         DosKillProcess( DKP_PROCESS, pi.pid);
     WtkTerminateProcessStatus( hp);

     // also here give up some time
     DosSleep( WAIT_DHCPCD_STARTSTOP);
     }

#if COMPILE_DETACHCLIENTDAEMON
   // start client daemon
   _executeCommand( EXECUTE_PMTYPE_PM, "detach dhcpcd");

   // take some time to make sure that DHCPCD is up again
   DosSleep( WAIT_DHCPCD_STARTSTOP);
#endif

   // request DHCP lease
   _executeCommand( EXECUTE_PMTYPE_VIO, "dhcpstrt -i lan%u -d 0", ulInterface);

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanIsIpInterfaceAvailable( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         struct ifreq   ifreq;

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get interface
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   rc = ioctl( usSocket, SIOCGIFFLAGS , (PSZ)&ifreq, sizeof( ifreq));
   if (rc != 0)
      break;

   // interface is available
   fResult = TRUE;

   } while (FALSE);

// cleanup
if (usSocket)
   soclose( usSocket);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanIsIpInterfaceConfigured( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         CHAR           szLabel[ 32];

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // get label
   rc = WLanGetInterfaceIpLabel( ulInterface, szLabel, sizeof( szLabel));
   if (rc != NO_ERROR)
      break;

   // interface is available
   fResult = (strcmp( szLabel, "0.0.0.0") > 0);

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanIsIpInterfaceUp( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         USHORT         usFlags;

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   // get interface flags
   usFlags = _getInterfaceFlags( ulInterface);
   if (!usFlags)
      break;

   // interface is available
   fResult = ((usFlags & IFF_UP) == IFF_UP);

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanIsDefaultRouteSet( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          i;

         USHORT         usSocket = 0;

  struct rtentries     *prtes = malloc( sizeof( struct rtentries));
  struct rtentry       *prte;
  struct ifnet         *pin;
  struct sockaddr_in   *psa_in;

         ULONG         ulRouteCount;
         ULONG         ulItem;
         PSZ           pszInterface;
         CHAR          szInterface[ 10];
do
   {
   // check parms
   if ((ulInterface > 9) &&
       (ulInterface != WLAN_IPINTERFACE_ANY))
      break;

   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get routes
   memset( prtes, 0, sizeof( struct rtentries));
   rc = ioctl( usSocket,  SIOSTATRT, (PSZ)prtes, sizeof( struct rtentries));
   if (rc != 0)
      break;

   // loop through all routes
   ulRouteCount = prtes->hostcount + prtes->netcount;
   for (i = 0, prte = prtes->rttable;
        i < ulRouteCount;
        i++, prte = (struct rtentry *) ( pszInterface + strlen( pszInterface) + 1))
      {
      pszInterface = (PBYTE) prte + sizeof( struct rtentry);

      // ignore all but default route
      psa_in = (struct sockaddr_in *) &prte->rt_dst;
      ulItem = psa_in->sin_addr.s_addr;
      if (ulItem != 0)
         continue;

      // ignore all routes but for the desired interface
      if (ulInterface != WLAN_IPINTERFACE_ANY)
         {
         sprintf( szInterface, "lan%u", ulInterface);
         if (strcmp( szInterface, pszInterface))
            continue;
         }

      // default route found
      fResult = TRUE;
      break;
      }

   } while (FALSE);

// cleanup
if (usSocket)
   soclose( usSocket);

return fResult;
}

// --------------------------------------------------------------------------

APIRET WLanConfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;


   // check if interface is available
   if (!WLanIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   // check if configuration is required
   if (ptcd->ulCfgType == WLAN_TCPCFG_NONE)
      break;

   // ----------------------------------------------------------

   // check if DHCP configuration is required
   if (ptcd->ulCfgType == WLAN_TCPCFG_DHCP)
      {
      fInterfaceConfigured = _requestDhcpLease( ulInterface);
      break;
      }

   // ----------------------------------------------------------

   // check if static configuration is required
   if (ptcd->ulCfgType == WLAN_TCPCFG_MANUALLY)
      {
      fInterfaceConfigured = WLanConfigureStaticIpInterface( ulInterface, ptcd);
      break;
      }

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanUnconfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;

   if (pfInterfaceConfigured)
      fInterfaceConfigured = *pfInterfaceConfigured;


   // check if interface is available
   if (!WLanIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   switch (ptcd->ulCfgType)
      {
      case WLAN_TCPCFG_NONE:
         if (WLanUnconfigureStaticIpInterface( ulInterface, FALSE))
            fInterfaceConfigured = TRUE;
         break;

      case WLAN_TCPCFG_MANUALLY:
         if (WLanUnconfigureStaticIpInterface( ulInterface, ptcd->fCfgGateway))
            fInterfaceConfigured = TRUE;
         break;

      case WLAN_TCPCFG_DHCP:
         if (_releaseDhcpLease( ulInterface))
            fInterfaceConfigured = TRUE;
         break;

      } // switch (ptcd->ulCfgType)

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSuspendIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;

   if (pfInterfaceConfigured)
      fInterfaceConfigured = *pfInterfaceConfigured;

   // check if interface is available
   if (!WLanIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   if (WLanSuspendStaticIpInterface( ulInterface))
      fInterfaceConfigured = TRUE;

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanResumeIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;

   if (pfInterfaceConfigured)
      fInterfaceConfigured = *pfInterfaceConfigured;

   // check if interface is available
   if (!WLanIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   if (WLanResumeStaticIpInterface( ulInterface))
      fInterfaceConfigured = TRUE;

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

return rc;
}

// --------------------------------------------------------------------------

PSZ WLanGetAscIpLabel( ULONG ulIpAddress)
{
         PSZ            pszResult = "";
 struct in_addr         in;

do
   {
   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   memcpy( &in, &ulIpAddress, sizeof( ULONG));
   pszResult = inet_ntoa( in);

   } while (FALSE);

return pszResult;
}

// --------------------------------------------------------------------------

ULONG WLanGetNumIpLabel( PSZ pszIpLabel)
{
         ULONG          ulResult = 0;

do
   {
   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   if (pszIpLabel)
      ulResult = inet_addr( pszIpLabel);

   } while (FALSE);

return ulResult;
}

// --------------------------------------------------------------------------

BOOL WLanIsIpLabelValid( PSZ pszIpLabel)
{
         BOOL           fResult = FALSE;
         ULONG          ulResult = 0;

do
   {
   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   if (pszIpLabel)
      {
      ulResult = inet_addr( pszIpLabel);
      if (ulResult != (ULONG) -1)
         fResult = TRUE;
      }

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

APIRET WLanGetInterfaceIpLabel( ULONG ulInterface, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PSZ            pszAddr;

do
   {
   // checkparms
   if (ulInterface > 9)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // determine adddress
   pszAddr = _getInterfaceAddressItemLabel( ulInterface, SIOCGIFADDR);

   // check buffer, hand over result
   if (strlen( pszAddr) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   memset( pszBuffer, 0, ulBuflen);
   strcpy( pszBuffer, pszAddr);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetInterfaceIpNetmask( ULONG ulInterface, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PSZ            pszAddr;

do
   {
   // checkparms
   if (ulInterface > 9)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // determine netmask
   pszAddr = _getInterfaceAddressItemLabel( ulInterface, SIOCGIFNETMASK);

   // check buffer, hand over result
   if (strlen( pszAddr) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   strcpy( pszBuffer, pszAddr);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanCheckRangeConflict( ULONG ulInterface, PULONG pulConflictingInterface)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         ULONG          ulNetAddress;
         ULONG          ulCheckNetAddress;
do
   {
   // check parms
   if ((ulInterface > 9) ||
       (!pulConflictingInterface))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   *pulConflictingInterface = -1;

   // determine net part of address of interface to check
   ulNetAddress = _getInterfaceAddressItem( ulInterface, SIOCGIFADDR) &
                  _getInterfaceAddressItem( ulInterface, SIOCGIFNETMASK);

   // don't check for an inactive address
   if (!ulNetAddress)
      break;

   // now compare with all other interfaces
   for (i = 0; ((i < 9) && (rc == NO_ERROR)); i++)
      {
      // don't check the specified interface
      if (ulInterface == i)
         continue;

      // interface must be available
      if (!WLanIsIpInterfaceAvailable( i))
         continue;

      // determine net address part for interface to check
      ulCheckNetAddress = _getInterfaceAddressItem( i, SIOCGIFADDR) &
                          _getInterfaceAddressItem( i, SIOCGIFNETMASK);

      // don't check unconfigured interfaces
      if (!ulCheckNetAddress)
         continue;

      // now check the range
      if (ulNetAddress == ulCheckNetAddress)
         {
         rc = ERROR_SHARING_VIOLATION;
         *pulConflictingInterface = i;
         }
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanExecuteLANSetup( VOID)
{
         APIRET         rc = NO_ERROR;

static   PSZ            pszExecutable = "DHCPCD.EXE";
         CHAR           szBasePath[ _MAX_PATH];
         CHAR           szSetupFile[ _MAX_PATH];
         CHAR           szCommand[ _MAX_PATH + 20];
         BOOL           fDebugShowCommands;

do
   {

   // check for location of MPTS and PROTOCOL.INI
   rc = DosSearchPath( SEARCH_IGNORENETERRS | SEARCH_ENVIRONMENT,
                       "PATH",
                       pszExecutable,
                       szBasePath,
                       sizeof( szBasePath));
   if (rc != NO_ERROR)
      break;
   strcpy( strrchr( szBasePath, '\\'), "");
   sprintf( szSetupFile, "%s\\SETUP.CMD", szBasePath);

   // check if it exists
   if (!WtkFileExists( szSetupFile))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // execute it in background
   sprintf( szCommand, "detach %s", szSetupFile);
   if (system( szCommand) == EOS2ERR)
      rc = _doserrno;
   DosSleep( 100);

   // check if we need debug output
   READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);
   if (fDebugShowCommands)
      printf( "XWLAN: %3u: executed LAN startup script\n", rc);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanIpApiInitialize( VOID)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         CHAR           szError[ 32];
         USHORT         usFlags;

DosEnterCritSec();

do
   {
   if (ulUsedCount)
      {
      // already in use, just increase count
      ulUsedCount++;
      break;
      }

   // query module handles of DLLs to import from
   rc = DosLoadModule( szError, sizeof( szError), "SO32DLL", &hmodSock);  if (rc != NO_ERROR) break;
   rc = DosLoadModule( szError, sizeof( szError), "TCP32DLL", &hmodInet); if (rc != NO_ERROR) break;

   // get func pointers
   rc = DosQueryProcAddr( hmodSock, 0, "SOCKET",    (PFN*)&pfnSOCKET);    if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, 0, "SOCLOSE",   (PFN*)&pfnSOCLOSE);   if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, 0, "SOCK_INIT", (PFN*)&pfnSOCK_INIT); if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, 0, "IOCTL",     (PFN*)&pfnIOCTL);     if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodInet, 0, "INET_ADDR", (PFN*)&pfnINET_ADDR); if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodInet, 0, "INET_NTOA", (PFN*)&pfnINET_NTOA); if (rc != NO_ERROR) break;

   // we're done
   ulUsedCount++;
   DosExitCritSec();

   // loop through all interfaces and find unconfigured ones,
   // which may cause DHCP client to fail:
   // due to a bug all interfaces below that one issuing the
   // DHCP request must be condifured at least once
   for (i = 0; ((i < 9) && (rc == NO_ERROR)); i++)
      {
      usFlags = _getInterfaceFlags( i);
      if (usFlags == IFFLAGS_UNUSED)
         {
         // just setting the flags doesnt work, so
         // configure the interface and delete it

         // configure interface
         _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u 192.168.255.255 netmask 255.255.255.255", i);

         // delete interface
         _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u delete", i);
         }
      }

   } while (FALSE);

// cleanup
DosExitCritSec();
return rc;

}

// --------------------------------------------------------------------------

APIRET WLanIpApiTerminate( VOID)

{
         APIRET         rc = NO_ERROR;

DosEnterCritSec();

do
   {
   if (!ulUsedCount)
      break;

   if (ulUsedCount > 1)
      {
      // in use more than once, just decrease used count
      ulUsedCount--;
      break;
      }

   // otherwise free the modules
   if (hmodSock)
      {
      DosFreeModule( hmodSock);
      hmodSock = NULLHANDLE;
      }

   if (hmodInet)
      {
      DosFreeModule( hmodInet);
      hmodInet = NULLHANDLE;
      }

   // discount
   ulUsedCount = 0;

   } while (FALSE);

// cleanup
DosExitCritSec();
return rc;
}


// --------------------------------------------------------------------------

APIRET WLanQueryDefaultGateway( PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         USHORT         usSocket = 0;
         PRTENTRIES     prtes = NULL;
         PRTENTRY       prte;
         PRTENTRY       prteNext;
         PSZ            pszInterface;

         ULONG          ulRouteCount;
         struct sockaddr_in * psa_in;
         ULONG          ulItem;
         CHAR           szGateway[ 32];

do
   {
   // check parms
   if (!pszBuffer)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pszBuffer, 0, ulBuflen);

   // get memory
   prtes = malloc( sizeof( RTENTRIES));
   if (!prtes)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get routes
   memset( prtes, 0, sizeof( RTENTRIES));
   rc = ioctl( usSocket,  SIOSTATRT, (PSZ)prtes, sizeof( RTENTRIES));
   if (rc != 0)
      break;

   // loop through all routes
   rc = ERROR_FILE_NOT_FOUND;
   ulRouteCount = prtes->hostcount + prtes->netcount;
   for (i = 0, prte = prtes->rttable; i < ulRouteCount; i++, prte = prteNext)
      {
      // address next item
      pszInterface = (PBYTE) prte + sizeof( RTENTRY);
      prteNext = (PRTENTRY) ( pszInterface + strlen( pszInterface) + 1);

      // search for default route
      psa_in = (struct sockaddr_in *) &prte->rt_dst;
      ulItem = psa_in->sin_addr.s_addr;
      if (ulItem)
         continue;

      // report the gateway address
      psa_in = (struct sockaddr_in *) &prte->rt_gateway;
      ulItem = psa_in->sin_addr.s_addr;
      strcpy( szGateway, WLanGetAscIpLabel( ulItem));
      rc = NO_ERROR;

      }
   if (rc != NO_ERROR)
      break;

   // check buffer len
   if (strlen( pszBuffer) + 1  > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szGateway);

   } while (FALSE);


if (usSocket)
   soclose( usSocket);
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSetDefaultRoute( PSZ pszGateway)
{
         APIRET         rc = NO_ERROR;

if (pszGateway)
   rc = _executeCommand( EXECUTE_PMTYPE_VIO, "route add default %s", pszGateway);
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanDeleteDefaultRoute( VOID)
{
         APIRET         rc = NO_ERROR;

rc = _executeCommand( EXECUTE_PMTYPE_VIO, "route delete default");
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                 PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         CHAR           szCheckInterface[ 20];
         ULONG          ulRemainingSize;
         ULONG          ulRequiredSize;
         ULONG          ulEntriesMatch;

         USHORT         usSocket = 0;
         PRTENTRIES     prtes = NULL;
         PRTENTRY       prte;
         PRTENTRY       prteNext;
         PSZ            pszInterface;
         PRTENTRY       prteBackup;

         ULONG          ulRouteCount;
         struct sockaddr_in * psa_in;
         ULONG          ulItem;
         CHAR           szGateway[ 32];

do
   {
   // check parms
   if ((ulIpInterface > 9) ||
       (!pulBuflen)        ||
       (!*pulBuflen))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   if (pbBuffer)
      {
      ulRemainingSize = *pulBuflen;
      memset( pbBuffer, 0xAE, ulRemainingSize);
      }

   // determine 
   sprintf( szCheckInterface, "lan%u", ulIpInterface);

   // get memory
   prtes = malloc( sizeof( RTENTRIES));
   if (!prtes)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get routes
   memset( prtes, 0, sizeof( RTENTRIES));
   rc = ioctl( usSocket,  SIOSTATRT, (PSZ)prtes, sizeof( RTENTRIES));
   if (rc != 0)
      break;

   // loop through all routes
   ulRouteCount = prtes->hostcount + prtes->netcount;
   ulRequiredSize  = 0;
   ulEntriesMatch = 0;
   for (i = 0, prte = prtes->rttable, prteBackup = (PRTENTRY)pbBuffer;
        i < ulRouteCount; i++, prte = prteNext)
      {
      // address next item
      pszInterface = (PBYTE) prte + sizeof( RTENTRY);
      prteNext = (PRTENTRY) ( pszInterface + strlen( pszInterface) + 1);

      // skip other interfaces
      if (strcmp( pszInterface, szCheckInterface))
         continue;

      // sum up size
      ulRequiredSize += sizeof( RTENTRY);
      ulEntriesMatch++;

      // store entry or report error
      if (pbBuffer)
         {
         if (ulRemainingSize > sizeof( RTENTRY))
            {
            memcpy( prteBackup, prte, sizeof( RTENTRY));
            prteBackup++;

            // if requested, delete route
            if (fDelete)
               ioctl( usSocket, SIOCDELRT, (PSZ)prte, sizeof( RTENTRY));
            }
         else
            {
            rc = ERROR_BUFFER_OVERFLOW;
            break;
            }
         }

      }
   if (rc != NO_ERROR)
      break;

   // report copied entries
   if (pulEntries)
      *pulEntries = ulEntriesMatch;

   // report size
   if (pulBuflen)
      *pulBuflen = ulRequiredSize;

   } while (FALSE);


if (usSocket)
   soclose( usSocket);
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         USHORT         usSocket = 0;
         PRTENTRY       prte;

do
   {
   // check parms
   if (!pbBuffer)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // loop through all routes
   for (i = 0, prte = (PRTENTRY)pbBuffer; i < ulEntries; i++, prte++)
      {
      ioctl( usSocket,  SIOCADDRT, (PSZ)prte, sizeof( RTENTRY));
      }
   if (rc != NO_ERROR)
      break;

   } while (FALSE);


if (usSocket)
   soclose( usSocket);
return rc;
}

