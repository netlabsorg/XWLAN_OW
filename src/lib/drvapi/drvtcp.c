/****************************** Module Header *******************************
*
* Module Name: drvtcp.c
*
* Wireless LAN driver API library TCP/IP module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcp.c,v 1.61 2008-03-30 15:06:50 cla Exp $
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
#define COMPILE_DISABLEDEBUGOUTPUT 1

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

#include <types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/route.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netinet/in.h>

#include <netdb.h>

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

typedef struct rtentries RTENTRIES;
typedef RTENTRIES *PRTENTRIES;

typedef struct rtentry RTENTRY;
typedef RTENTRY *PRTENTRY;

typedef struct hostent HOSTENT;
typedef HOSTENT *PHOSTENT;

typedef struct ifnet IFNET;
typedef IFNET *PIFNET;


#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <drvapi.h>

#define INCL_WTK
#include <wtk.h>

// time to giv up when startin/stopping the DHCP client daemon
#define WAIT_DHCPCD_STARTSTOP     50

// dummy interface definition for WLanQueryInterfaceRoutes
// to enable to delete the default route for all interfaces
#define ROUTE_ANYINTERFACE ((ULONG) -1)

// --------------------------------------------------------------------------

static VOID _dumpRouteEntry( PRTENTRY prte, PSZ pszAction, BOOL fShowInterface)
{
         BOOL           fDebugShowCommands = FALSE;
         PSZ            pszInterface;
         ULONG          ulItem;
         struct sockaddr_in * psa_in;
         CHAR           szDest[ 32];
         CHAR           szGateway[ 32];
do
   {
   // check if we need debug output
   READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);
   if (!fDebugShowCommands)
      break;

   // check parm
   if (!prte)
      break;

   pszInterface = (fShowInterface) ? (PBYTE) prte + sizeof( RTENTRY) : "";

   psa_in = (struct sockaddr_in *) &prte->rt_dst;
   ulItem = psa_in->sin_addr.s_addr;
   strcpy( szDest, WLanGetAscIpLabel( ulItem));
   if (!ulItem)
      strcpy( szDest, "default");

   psa_in = (struct sockaddr_in *) &prte->rt_gateway;
   ulItem = psa_in->sin_addr.s_addr;
   strcpy( szGateway, WLanGetAscIpLabel( ulItem));

   printf( "XWLAN: %2u: %10s %-20s %-20s %s\n",
           NO_ERROR,
           (pszAction) ? pszAction : "",
           szDest, szGateway, pszInterface);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

// see:
//   - WLanDeleteDefaultRoute
//   - WLanDeleteInterfaceRoutes
//   - WLanQueryInterfaceRoutes
// for special combinations of parameters

static APIRET _maintainInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                        PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         ULONG          ulBuflen;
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

FUNCENTER;

do
   {
   // check parms
   if ((ulIpInterface > 9) &&
       (ulIpInterface != ROUTE_ANYINTERFACE))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   if ((pbBuffer) && (pulBuflen))
      {
      ulRemainingSize = *pulBuflen;
      memset( pbBuffer, 0xAE, ulRemainingSize);
      }

   // determine 
   if (ulIpInterface != ROUTE_ANYINTERFACE)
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

      if (ulIpInterface == ROUTE_ANYINTERFACE)
         {
         // is it the default route ? (IP interface not specified!)
         // then delete or copy below
         psa_in = (struct sockaddr_in *) &prte->rt_dst;
         ulItem = psa_in->sin_addr.s_addr;
         if (ulItem)
            continue;
         }
      else
         {
         // skip other interfaces than the specified
         if (strcmp( pszInterface, szCheckInterface))
            continue;
         }

      // sum up size
      ulRequiredSize += sizeof( RTENTRY);
      ulEntriesMatch++;

      // if requested, delete route
      if (fDelete)
         {
         ioctl( usSocket, SIOCDELRT, (PSZ)prte, sizeof( RTENTRY));
         _dumpRouteEntry( prte, "- delete", TRUE);
         }

      // if requested, store entry to buffer
      if (pbBuffer)
         {
         if (ulRemainingSize > sizeof( RTENTRY))
            {
            memcpy( prteBackup, prte, sizeof( RTENTRY));
            prteBackup++;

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

// cleanup
if (usSocket)
   soclose( usSocket);

FUNCEXITRC;
return rc;
}
// --------------------------------------------------------------------------

static APIRET _killProcess( PSZ pszExeName, ULONG ulLoopWait)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulIndex = 0;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         BOOL           fDebugShowCommands = FALSE;

do
   {
   // check parms
   if ((!pszExeName)  ||
       (!*pszExeName))
      break;

   READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);

   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc == NO_ERROR)
      {

      while (WtkQueryProcess( hp, pszExeName, ulIndex, &pi) == NO_ERROR)
         {
         rc = DosKillProcess( DKP_PROCESS, pi.pid);
         if (fDebugShowCommands)
            printf( "XWLAN: %3u: kill %s - %u/0x%04x\n", rc, pszExeName, pi.pid, pi.pid);
         ulIndex++;
         }
      rc = NO_ERROR;

     WtkTerminateProcessStatus( hp);

     // give up some time
     DosSleep( ulLoopWait);
     }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static APIRET _getTcpIpConfigFile( PSZ pszFileName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;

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
   sprintf( szFile, "%s\\%s", pszEnvEtc, pszFileName);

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

static APIRET _getResolvFile( PSZ pszBuffer, ULONG ulBuflen)
{
return _getTcpIpConfigFile( "resolv2", pszBuffer, ulBuflen);
}

static APIRET _getHostsFile( PSZ pszBuffer, ULONG ulBuflen)
{
return _getTcpIpConfigFile( "hosts", pszBuffer, ulBuflen);
}

// --------------------------------------------------------------------------

#define EXECUTE_SESSION_SAME     0
#define EXECUTE_SESSION_SEPARATE 1

#define EXECUTE_PMTYPE_VIO 0
#define EXECUTE_PMTYPE_PM  1

static APIRET _execute( ULONG ulSessionType, ULONG ulProgType,
                        PSZ pszCommand, va_list arg_ptr)
{
         APIRET         rc = NO_ERROR;
         CHAR           szOrgCommand[ _MAX_PATH];
         CHAR           szCommand[ _MAX_PATH];

         BOOL           fDebugShowCommands = FALSE;

do
   {
   // check parms
   if ((!pszCommand) ||
       (!*pszCommand))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // assemble command
   vsprintf( szOrgCommand, pszCommand, arg_ptr);


   // determine the way to call the command
   switch (ulSessionType)
      {

      case EXECUTE_SESSION_SAME:
         // execute command
         // enclose in brackets so that we can use output redirection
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

         break; // case EXECUTE_SESSION_SAME:

      // - - - - - - - - - - - - - - - - - -

      case EXECUTE_SESSION_SEPARATE:
         {
                  STARTDATA      stdata;
                  ULONG          ulSession;
                  PID            pid;
         
            sprintf( szCommand, "/C %s", szOrgCommand);
         
            memset( &stdata, 0, sizeof( stdata));
            stdata.Length      = sizeof( stdata);
            stdata.Related     = SSF_RELATED_CHILD;
            stdata.FgBg        = SSF_FGBG_BACK;
            stdata.PgmInputs   = szCommand;
            stdata.PgmControl  = SSF_CONTROL_INVISIBLE;
            switch (ulProgType)
               {
               default:
                  stdata.SessionType = SSF_TYPE_DEFAULT;
                  break;
         
               case EXECUTE_PMTYPE_VIO:
                  stdata.SessionType = SSF_TYPE_WINDOWABLEVIO;
                  break;
         
               case EXECUTE_PMTYPE_PM:
                  stdata.SessionType = SSF_TYPE_PM;
                  break;
               }
            rc = DosStartSession( &stdata, &ulSession, &pid);
            if (rc == ERROR_SMG_START_IN_BACKGROUND)
               rc = NO_ERROR;
         }

         break; // case EXECUTE_SESSION_SEPARATE:

      } // switch (ulSessionType)


   // check if we need debug output
   READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);
   if (fDebugShowCommands)
      printf( "XWLAN: %3u%c %s\n", rc,
              (ulSessionType == EXECUTE_SESSION_SEPARATE) ? '.' : ':', 
              szOrgCommand);

   // wait some time for PM calls
   if (ulProgType == EXECUTE_PMTYPE_PM)
      DosSleep( 200);

   } while (FALSE);

return rc;
}

// - - - - - - - -

static APIRET _executeCommand( ULONG ulProgType, PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start (arg_ptr, pszCommand);
rc = _execute( EXECUTE_SESSION_SAME, ulProgType, pszCommand, arg_ptr);
va_end (arg_ptr);
return rc;
}

// - - - - - - - -

static APIRET _executeCommandSession( ULONG ulProgType, PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start (arg_ptr, pszCommand);
rc = _execute( EXECUTE_SESSION_SEPARATE, ulProgType, pszCommand, arg_ptr);
va_end (arg_ptr);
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

   // get interface address item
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

BYTE _getRandomAddressByte( VOID)
{
         BYTE           bResult = 0;
         DATETIME       dt = {0};
         time_t         now;

while( bResult < 1 || bResult > 252)
   {
   DosGetDateTime( &dt);
   time( &now);
  	bResult = (now * dt.hundredths) % 254;
   DosSleep( 50);
   }

return bResult;
}

// --------------------------------------------------------------------------

BOOL _isLLAAddressSet( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         ULONG          ulAddress;

// get address
ulAddress = _getInterfaceAddressItem( ulInterface, SIOCGIFADDR);

if ((CHAR1FROMMP( ulAddress) == 169) &&
    (CHAR2FROMMP( ulAddress) == 254))
   fResult = TRUE;

return fResult;
}

// --------------------------------------------------------------------------

BOOL _setLLAAddress( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         CHAR           szIpAddress[ 32];
         BOOL           fDebugShowCommands = FALSE;
do
   {

   // don't touch configured interfaces
   if (WLanIsIpInterfaceConfigured( ulInterface))
      break;

   // don't set if LLA address is set
   if (_isLLAAddressSet( ulInterface))
      {
      fResult = TRUE;
      break;
      }

   // retrieve possible LLA address
   // assemble adress
   sprintf( szIpAddress, "169.254.%u.%u", 
           _getRandomAddressByte(), _getRandomAddressByte());

   // configure interface
   _executeCommand( EXECUTE_PMTYPE_VIO,
                    "ifconfig lan%u %s netmask 255.255.255.255", 
                     ulInterface, szIpAddress); 

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// ==========================================================================

BOOL WLanConfigureStaticIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                     BOOL fSetLLAAddress)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         CHAR           szIpAddress[ 32];
         CHAR           szNetmask[ 32];
         ULONG          ulMTUSize;
         UCHAR          uchFirstByte;

         CHAR           szResolvFile[ _MAX_PATH];
         CHAR           szResolvData[ 128];

FUNCENTER;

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
   WLanUnconfigureStaticIpInterface( ulInterface, ptcd->fCfgGateway, fSetLLAAddress);

   // set interface address
   _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u %s netmask %s mtu %u",
                    ulInterface, szIpAddress, szNetmask, ulMTUSize);

   // set default route
   if (ptcd->fCfgGateway)
      // add route (has been deleted above)
      WLanSetDefaultRoute( WLanGetAscIpLabel( ptcd->ulGatewayAddress));

   // configure naming service
   if (ptcd->fCfgNameserver)
      {
      // get filename
      rc = _getResolvFile( szResolvFile, sizeof( szResolvFile));
      if (rc != NO_ERROR)
         break;

      // assemble data
      sprintf( szResolvData,
               "domain %s\r\n"
               "nameserver %s\r\n",
               ptcd->szDomainName,
               WLanGetAscIpLabel( ptcd->ulNameserverAddress));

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

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanUnconfigureStaticIpInterface( ULONG ulInterface, BOOL fDeleteDefaultRoute,
                                       BOOL fSetLLAAddress)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // delete allroutes and the default route for that interface
   if (fDeleteDefaultRoute)
      {
      WLanDeleteDefaultRoute();
      WLanDeleteInterfaceRoutes( ulInterface);
      }

   // delete interface

   if ((!fSetLLAAddress) || (!_isLLAAddressSet( ulInterface)))
      _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u delete", ulInterface);

   // remove arp entries
   _executeCommand( EXECUTE_PMTYPE_VIO, "arp -f");

   // set LLA address
   if (fSetLLAAddress)
      _setLLAAddress( ulInterface);

   // interface configured
   fResult = TRUE;

   } while (FALSE);

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanSuspendStaticIpInterface( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;
do
   {
   // delete interface, if no LLA address is set
   if (!_isLLAAddressSet( ulInterface))
      _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u down", ulInterface);

   // remove arp entries
   _executeCommand( EXECUTE_PMTYPE_VIO, "arp -f");

   // interface configured
   fResult = TRUE;

   } while (FALSE);

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanResumeStaticIpInterface( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // delete interface
   _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u up", ulInterface);

   // interface configured
   fResult = TRUE;

   } while (FALSE);


FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanTerminateDhcpClient( VOID)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // commented out for V3.01
   // - giving up the lease does not make sense for WLANs
   // - end of live of te lease is to be controled by the lease TTL
   // - speeds up reconnection significantly
   // give up current lease
   // _executeCommand( EXECUTE_PMTYPE_PM, "dhcpmon /l");

   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // terminate DHCP client
   _executeCommand( EXECUTE_PMTYPE_PM, "dhcpmon /t");

   // take some time to make sure that DHCPCD is down
   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // a previous "dhcpmon /t" may not have worked if issued
   // during a dhcpstrt command. Then the client will hang
   // and do not work anylonger, in such cases we explicitely kill it
   _killProcess( "DHCPCD.EXE", WAIT_DHCPCD_STARTSTOP);

   // kill dhcpstrt.exe as well
   _killProcess( "DHCPSTRT.EXE", WAIT_DHCPCD_STARTSTOP);

   } while (FALSE);

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

static BOOL _releaseDhcpLease( ULONG ulInterface, BOOL fDeleteInterface,
                               BOOL fSetLLAAddress)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // terminate client
   WLanTerminateDhcpClient();

   // completely disable interface
   if (fDeleteInterface)
      WLanUnconfigureStaticIpInterface( ulInterface, TRUE, fSetLLAAddress);

   fResult = TRUE;

   } while (FALSE);

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

static BOOL _requestDhcpLease( ULONG ulInterface, BOOL fSetLLAAddress)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // release lease
   _releaseDhcpLease( ulInterface, FALSE, fSetLLAAddress);

#if COMPILE_DETACHCLIENTDAEMON
   // start client daemon
   _executeCommand( EXECUTE_PMTYPE_PM, "detach dhcpcd");

   // take some time to make sure that DHCPCD is up again
   DosSleep( WAIT_DHCPCD_STARTSTOP);
#endif

   // delete interface just in case a LLA address is set
   _executeCommand( EXECUTE_PMTYPE_VIO, "ifconfig lan%u delete", ulInterface);

   // request DHCP lease - mus be executed in separate session
   _executeCommandSession( EXECUTE_PMTYPE_VIO, "dhcpstrt -i lan%u -d 0", ulInterface);

   fResult = TRUE;

   } while (FALSE);

FUNCEXITBL;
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

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get interface
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   rc = ioctl( usSocket, SIOCGIFVALID, (PSZ)&ifreq, sizeof( ifreq));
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

   // if LLA address is set, take interface as not being configured
   if (_isLLAAddressSet( ulInterface))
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

FUNCENTER;

do
   {
   // check parms
   if ((ulInterface > 9) &&
       (ulInterface != WLAN_IPINTERFACE_ANY))
      break;

   // prepare for seach
   sprintf( szInterface, "lan%u", ulInterface);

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

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

APIRET WLanConfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                 PBOOL pfInterfaceConfigured, BOOL fSetLLAAddress)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

FUNCENTER;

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
      fInterfaceConfigured = _requestDhcpLease( ulInterface, fSetLLAAddress);
      break;
      }

   // ----------------------------------------------------------

   // check if static configuration is required
   if (ptcd->ulCfgType == WLAN_TCPCFG_MANUALLY)
      {
      fInterfaceConfigured = 
         WLanConfigureStaticIpInterface( ulInterface, ptcd, fSetLLAAddress);
      break;
      }

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanUnconfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                   PBOOL pfInterfaceConfigured, BOOL fSetLLAAddress)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

FUNCENTER;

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
         if (WLanUnconfigureStaticIpInterface( ulInterface,
                                               FALSE,
                                               fSetLLAAddress))
            fInterfaceConfigured = TRUE;
         break;

      case WLAN_TCPCFG_MANUALLY:
         if (WLanUnconfigureStaticIpInterface( ulInterface,
                                               ptcd->fCfgGateway,
                                               fSetLLAAddress))
            fInterfaceConfigured = TRUE;
         break;

      case WLAN_TCPCFG_DHCP:
         if (_releaseDhcpLease( ulInterface, TRUE, fSetLLAAddress))
            fInterfaceConfigured = TRUE;
         break;

      } // switch (ptcd->ulCfgType)

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSuspendIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

FUNCENTER;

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

FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanResumeIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

FUNCENTER;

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

FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

PSZ WLanGetAscIpLabel( ULONG ulIpAddress)
{
         PSZ            pszResult = "";
 struct in_addr         in;

do
   {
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
         ULONG          ulNetMask;
         ULONG          ulHostPart;

         ULONG          ulCheckNetAddress;
         ULONG          ulCheckNetMask;

         ULONG          ulComonNetMask;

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
   ulNetAddress = _getInterfaceAddressItem( ulInterface, SIOCGIFADDR);
   ulNetMask    = _getInterfaceAddressItem( ulInterface, SIOCGIFNETMASK);

   // don't check for an inactive address
   if (!ulNetAddress)
      break;

   // now compare with all other interfaces
   for (i = 0; ((i < 10) && (rc == NO_ERROR)); i++)
      {
      // don't check the specified interface
      if (ulInterface == i)
         continue;

      // interface must be available
      if (!WLanIsIpInterfaceAvailable( i))
         continue;

      // determine net address part for interface to check
      ulCheckNetAddress = _getInterfaceAddressItem( i, SIOCGIFADDR);
      ulCheckNetMask    = _getInterfaceAddressItem( i, SIOCGIFNETMASK);

      // don't check unconfigured interfaces
      if (!ulCheckNetAddress)
         continue;

      // first, see which netmask to take
      ulComonNetMask  = MIN( ulNetMask, ulCheckNetMask);

      // mask the labels
      ulNetAddress      &= ulComonNetMask;
      ulCheckNetAddress &= ulComonNetMask;

      // now check the range
      if (ulNetAddress == ulCheckNetAddress)
         {
         rc = ERROR_SHARING_VIOLATION;
         *pulConflictingInterface = i;
         }
      }

   } while (FALSE);

if (rc != NO_ERROR)
   {
   FUNCEXITRC;
   }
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
         USHORT         usFlags;

do
   {
   // loop through all interfaces and complete configurations
   for (i = 0; ((i < 10) && (rc == NO_ERROR)); i++)
      {
      if (WLanIsIpInterfaceAvailable( i))
         {
         // set LLA address for available interfaces
         // if not configured
         // --- disabled for WXLAN 3.10 GA as it would make the
         //     LLA addresses being set on LOAD of the widget DLL already
         // _setLLAAddress( i);
         }
      else
         {
         // configure unavailable interfaces as
         // they may cause DHCP client to hag/fail:

         // just setting the flags doesn't work, so
         // configure the interface and delete it

         // configure interface
         _executeCommand( EXECUTE_PMTYPE_VIO,
                          "ifconfig lan%u 192.168.255.255 netmask 255.255.255.255",
                          i);

         // delete interface
         _executeCommand( EXECUTE_PMTYPE_VIO,
                          "ifconfig lan%u delete",
                          i);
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

FUNCENTER;
if (pszGateway)
   rc = _executeCommand( EXECUTE_PMTYPE_VIO, "route add default %s", pszGateway);

FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanDeleteDefaultRoute( VOID)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( ROUTE_ANYINTERFACE, TRUE, NULL, NULL, NULL);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanDeleteInterfaceRoutes( ULONG ulIpInterface)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( ulIpInterface, TRUE, NULL, NULL, NULL);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                 PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( ulIpInterface, fDelete, pbBuffer, pulBuflen, pulEntries);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         USHORT         usSocket = 0;
         PRTENTRY       prte;

FUNCENTER;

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
      _dumpRouteEntry( prte, "- add", FALSE);
      }
   if (rc != NO_ERROR)
      break;

   } while (FALSE);


if (usSocket)
   soclose( usSocket);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

VOID WLanTriggerWanConnection( VOID)
{
         PHOSTENT       phostend = gethostbyname( "wlan.netlabs.org");
return;
}

// --------------------------------------------------------------------------

APIRET WLanSetGatewayName( PSZ pszName)
{
         APIRET         rc = NO_ERROR;
         CHAR           szDefaultGateway[ 64];
         CHAR           szHostsFile[ _MAX_PATH];

         PSZ            pszHostList = NULL;
         ULONG          ulHostListLen;
         PSZ            pszNewHostList = NULL;
         ULONG          ulNewHostListLen;

         PSZ            pszLine;
         PSZ            pszEol;
         PSZ            pszTarget;
         PSZ            pszLabel;
         PSZ            pszHostname;
         CHAR           chBefore;
         CHAR           chAfter;

do
   {
   // check parms
   if ((!pszName) ||
       (!*pszName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // query default interface
   rc = WLanQueryDefaultGateway( szDefaultGateway, sizeof( szDefaultGateway));
   if (rc != NO_ERROR)
      break;

   // get hosts file
   rc = _getHostsFile( szHostsFile, sizeof( szHostsFile));
   if (rc != NO_ERROR)
      break;

   // read file contents
   rc = WtkReadFile( szHostsFile, &pszHostList, &ulHostListLen);
   if (rc != NO_ERROR)
      break;

   // take out all CRs
   pszLine = strchr( pszHostList, '\r');
   while (pszLine)
      {
      strcpy( pszLine, pszLine + 1);
      pszLine = strchr( pszHostList, '\r');
      }

   // get memory for new list
   ulNewHostListLen = ulHostListLen + 64;
   pszNewHostList = malloc( ulNewHostListLen);
   if (!ulNewHostListLen)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( pszNewHostList, 0, ulNewHostListLen);

   // loop all entries
   pszLine   = pszHostList;
   pszEol    = strchr( pszLine, '\n');
   *pszEol   = 0;
   pszTarget = pszNewHostList;
   while (pszLine)
      {
      do
         {
         // find label
         pszLabel = strstr( pszLine, szDefaultGateway);
         if (pszLabel)
            {
            // check trailing char
            // - must not be zero and must be whitespace
            chAfter = *(pszLabel + strlen( szDefaultGateway));
            if ((chAfter) && (isspace( chAfter)))
               {
               // ignore original line
               pszLine = NULL;
               break;
               }
            }

         // find name
         pszHostname = strstr( pszLine, pszName);
         if (pszHostname)
            {
            // check leading and trailing char
            // - leading char must be whitespace
            // - trailing char must either be zero or whitespace
            chBefore = *(pszHostname - 1);
            chAfter = *(pszHostname + strlen( pszName));
            if ((isspace( chBefore)) &&
                ((!chAfter) || (isspace( chAfter))))
               {
               // ignore original line
               pszLine = NULL;
               break;
               }
            }


         } while (FALSE);

      // copy over line if not ignored
      if (pszLine)
         sprintf( pszTarget, "%s\r\n", pszLine);

      // adjust ptr
      pszTarget += strlen( pszTarget);

      // next line
      pszLine = pszEol + 1;
      if (*pszLine)
         {
         pszEol  = strchr( pszLine, '\n');
         *pszEol = 0;
         }
      else
         break;
      }

   // add the line for our host
   sprintf( pszTarget, "%s %s\r\n", szDefaultGateway, pszName);

   // overwrite the host file
   rc = WtkWriteFile( szHostsFile, pszNewHostList, strlen( pszNewHostList), FALSE);

   } while (FALSE);

// cleanup
if (pszHostList) free( pszHostList);
if (pszNewHostList) free( pszNewHostList);
return rc;
}
  
// --------------------------------------------------------------------------

BOOL WLanIsLLAAddressSet( ULONG ulIpInterface)
{
         BOOL           fResult = FALSE;
FUNCENTER;
fResult = _isLLAAddressSet( ulIpInterface);
FUNCEXITBL;
return fResult;
}
