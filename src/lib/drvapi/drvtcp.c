/****************************** Module Header *******************************
*
* Module Name: drvtcp.c
*
* Wireless LAN driver API library TCP/IP module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcp.c,v 1.15 2004-10-30 22:26:34 cla Exp $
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

#define COMPILE_PRINTCOMMANDS     0
#define COMPILE_USEDYNAMICLINKAGE 0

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

#include <drvapi.h>

#define INCL_WTK
#include <wtk.h>

// ----------------------------------------------------------------------

#if COMPILE_PRINTCOMMANDS
#define DPRINTF_IPCONFIG(p) printf p
#else
#define DPRINTF_IPCONFIG(p)
#endif

#if 0
#define DPRINTF_APIINIT(p) printf p
#define DPRINTF_APITRY(p) printf p
#else
#define DPRINTF_APIINIT(p)
#define DPRINTF_APITRY(p)
#endif

#ifndef DEBUG
#define ENTERCRITSEC DosEnterCritSec()
#define EXITCRITSEC  DosExitCritSec()
#else
#define ENTERCRITSEC
#define EXITCRITSEC
#endif

// ----------------------------------------------------------------------

// Hint: retrieve ordinals form lib with; ilib <libname>,<listname>;

   #define _MyApi  _System
// #define _MyApi  _Far16 _Pascal

// typedefs and ordinals for imported functions of sys\socket.h / so32dll.dll
typedef int _MyApi FNSOCKET( int, int, int );
typedef FNSOCKET *PFNSOCKET;
#define ORDINAL_FNSOCKET 30

typedef int _MyApi FNSOCLOSE( int );
typedef FNSOCLOSE *PFNSOCLOSE;
#define ORDINAL_FNSOCLOSE  32

typedef int _MyApi FNSOCK_INIT( void );
typedef FNSOCK_INIT *PFNSOCK_INIT;
#define ORDINAL_FNSOCK_INIT 51

typedef int _MyApi FNIOCTL( int, int, char *, int);
typedef FNIOCTL *PFNIOCTL;
#define ORDINAL_FNIOCTL 14

// typedefs for imported functions of netinet\in.h / tcp32dll
typedef unsigned long _MyApi FNINET_ADDR( char *);
typedef FNINET_ADDR *PFNINET_ADDR;
#define ORDINAL_FNINET_ADDR 8

typedef char * _MyApi FNINET_NTOA( struct in_addr);
typedef FNINET_NTOA *PFNINET_NTOA;
#define ORDINAL_FNINET_NTOA 18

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

#if COMPILE_USEDYNAMICLINKAGE
#define socket    pfnSOCKET
#define soclose   pfnSOCLOSE
#define sock_init pfnSOCK_INIT
#define ioctl     pfnIOCTL
#define inet_addr pfnINET_ADDR
#define inet_ntoa pfnINET_NTOA
#endif


// --------------------------------------------------------------------------

static BOOL _isApiInterfaceInitialized( VOID)
{
#if COMPILE_USEDYNAMICLINKAGE

         BOOL           fIsInitialized = FALSE;

ENTERCRITSEC;
fIsInitialized = (ulUsedCount > 0);
EXITCRITSEC;
return fIsInitialized;

#else

return TRUE;

#endif

}

// --------------------------------------------------------------------------

static APIRET _executeCommand( PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         CHAR           szCommand[ _MAX_PATH];
         va_list        arg_ptr;

do
   {
   if ((!pszCommand) ||
       (!*pszCommand))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // execute command
   // enclose in bracketsso that we can use output redirection
   strcpy( szCommand, "(");
   va_start (arg_ptr, pszCommand);
   vsprintf( &szCommand[ strlen( szCommand)], pszCommand, arg_ptr);
   va_end (arg_ptr);
   strcat( szCommand, " >NUL 2>&1)");

   if (system( szCommand) == EOS2ERR)
      rc = _doserrno;

   DPRINTF_IPCONFIG(( "-- executed command: %s (rc=%u)\n", szCommand));


   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

BOOL WLanUnconfigureStaticIpInterface( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

do
   {
   // delete interface
   _executeCommand( "ifconfig lan%u delete", ulInterface);

   // remove arp entries
   _executeCommand( "arp -f");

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
         UCHAR          uchFirstByte;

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

   // tear interface down
   WLanUnconfigureStaticIpInterface( ulInterface);

   // set interface address
   _executeCommand( "ifconfig lan%u %s netmask %s",
                    ulInterface, szIpAddress, szNetmask);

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
   _executeCommand( "dhcpmon /l");

   // terminate DHCP client
   _executeCommand( "dhcpmon /t");

   // completely disable interface
   WLanUnconfigureStaticIpInterface( ulInterface);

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
   DosSleep( 100);

   // a previous "dhcpmon /t" may not have worked if issued
   // during a dhcpstrt command. Then the client will hang 
   // and do not work anylonger, in suhc cases we explicitely kill it
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc == NO_ERROR)
      {
      rc = WtkQueryProcess( hp, "DHCPCD.EXE", 0, &pi);
      if (rc == NO_ERROR)
         {
         printf(" killing DHCPCD.EXE\n");
         DosKillProcess( DKP_PROCESS, pi.pid);
         }
     WtkTerminateProcessStatus( hp);

     // also here give up some time
     DosSleep( 100);
     }

   // start client daemon
   _executeCommand( "detach dhcpcd");

   // request DHCP lease
   _executeCommand( "dhcpstrt -i lan%u -d 0", ulInterface);

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static ULONG _getInterfaceItem( ULONG ulInterface, ULONG ulRequestCode)
{
         ULONG          ulItem;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         struct ifreq   ifreq;
         struct sockaddr_in * psa_in;
         struct sockaddr_in sa_in;
         ULONG          ulAddrSize = sizeof( struct sockaddr_in);

do
   {
   // checkparms
   if (ulInterface > 9)
      break;

   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // get socket
   DPRINTF_APITRY(( "-- try sock_init\n"));
   sock_init();
   DPRINTF_APITRY(( "-- done sock_init\n"));

   DPRINTF_APITRY(( "-- try socket\n"));
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   DPRINTF_APITRY(( "-- done socket\n"));
   if (usSocket == -1)
      break;

   // get interface address
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);

   DPRINTF_APITRY(( "-- try ioctl\n"));
   rc = ioctl( usSocket, ulRequestCode, (PSZ)&ifreq, sizeof( ifreq));
   DPRINTF_APITRY(( "-- done ioctl\n"));

   if (rc != 0)
      break;

   psa_in = (struct sockaddr_in *) &ifreq.ifr_addr;
   ulItem = psa_in->sin_addr.s_addr;

   } while (FALSE);

// cleanup
if (usSocket)
   {
   DPRINTF_APITRY(( "-- try soclose\n"));
   soclose( usSocket);
   DPRINTF_APITRY(( "-- done soclose\n"));
   }
return ulItem;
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
   DPRINTF_APITRY(( "-- try sock_init\n"));
   sock_init();
   DPRINTF_APITRY(( "-- done sock_init\n"));

   DPRINTF_APITRY(( "-- try socket\n"));
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   DPRINTF_APITRY(( "-- done socket\n"));

   if (usSocket == -1)
      break;

   // get interface
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);

   DPRINTF_APITRY(( "-- try ioctl\n"));
   rc = ioctl( usSocket, SIOCGIFFLAGS , (PSZ)&ifreq, sizeof( ifreq));
   DPRINTF_APITRY(( "-- done ioctl\n"));

   if (rc != 0)
      break;

   // interface is available
   fResult = TRUE;

   } while (FALSE);

// cleanup
if (usSocket)
   {
   DPRINTF_APITRY(( "-- try soclose\n"));
   soclose( usSocket);
   DPRINTF_APITRY(( "-- done soclose\n"));
   }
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
   DPRINTF_APITRY(( "-- try sock_init\n"));
   sock_init();
   DPRINTF_APITRY(( "-- done sock_init\n"));

   DPRINTF_APITRY(( "-- try socket\n"));
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   DPRINTF_APITRY(( "-- done socket\n"));

   if (usSocket == -1)
      break;

   // get interface
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);

   DPRINTF_APITRY(( "-- try ioctl\n"));
   rc = ioctl( usSocket, SIOCGIFFLAGS , (PSZ)&ifreq, sizeof( ifreq));
   DPRINTF_APITRY(( "-- done ioctl\n"));

   if (rc != 0)
      break;

   // interface is available
   fResult = ((ifreq.ifr_flags & IFF_UP) == IFF_UP);

   } while (FALSE);

// cleanup
if (usSocket)
   {
   DPRINTF_APITRY(( "-- try soclose\n"));
   soclose( usSocket);
   DPRINTF_APITRY(( "-- done soclose\n"));
   }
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
      case WLAN_TCPCFG_MANUALLY:
         if (WLanUnconfigureStaticIpInterface( ulInterface))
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
   DPRINTF_APITRY(( "-- try inet_ntoa\n"));
   pszResult = inet_ntoa( in);
   DPRINTF_APITRY(( "-- done inet_ntoa\n"));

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
      {
      DPRINTF_APITRY(( "-- try inet_addr\n"));
      ulResult = inet_addr( pszIpLabel);
      DPRINTF_APITRY(( "-- done inet_addr\n"));
      }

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
      DPRINTF_APITRY(( "-- try inet_addr\n"));
      ulResult = inet_addr( pszIpLabel);
      DPRINTF_APITRY(( "-- done inet_addr\n"));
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
         USHORT         usSocket = 0;
         struct ifreq   ifreq;
         struct sockaddr_in * psa_in;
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

   // get socket
   DPRINTF_APITRY(( "-- try sock_init\n"));
   sock_init();
   DPRINTF_APITRY(( "-- done sock_init\n"));

   DPRINTF_APITRY(( "-- try socket\n"));
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   DPRINTF_APITRY(( "-- done socket\n"));
   if (usSocket == -1)
      break;

   // get interface
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);

   DPRINTF_APITRY(( "-- try ioctl\n"));
   rc = ioctl( usSocket, SIOCGIFADDR , (PSZ)&ifreq, sizeof( ifreq));
   DPRINTF_APITRY(( "-- done ioctl\n"));

   if (rc != 0)
      break;

   psa_in = (struct sockaddr_in *) &ifreq.ifr_addr;
   pszAddr = WLanGetAscIpLabel( psa_in->sin_addr.s_addr);

   // check buffer, hand over result
   if (strlen( pszAddr) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   strcpy( pszBuffer, pszAddr);

   } while (FALSE);

// cleanup
if (usSocket)
   {
   DPRINTF_APITRY(( "-- try soclose\n"));
   soclose( usSocket);
   DPRINTF_APITRY(( "-- done soclose\n"));
   }
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetInterfaceIpNetmask( ULONG ulInterface, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         struct ifreq   ifreq;
         struct sockaddr_in * psa_in;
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

   // get socket
   DPRINTF_APITRY(( "-- try sock_init\n"));
   sock_init();
   DPRINTF_APITRY(( "-- done sock_init\n"));

   DPRINTF_APITRY(( "-- try socket\n"));
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   DPRINTF_APITRY(( "-- done socket\n"));
   if (usSocket == -1)
      break;

   // get interface
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);

   DPRINTF_APITRY(( "-- try ioctl\n"));
   rc = ioctl( usSocket, SIOCGIFNETMASK, (PSZ)&ifreq, sizeof( ifreq));
   DPRINTF_APITRY(( "-- done ioctl\n"));

   if (rc != 0)
      break;

   psa_in = (struct sockaddr_in *) &ifreq.ifr_addr;
   pszAddr = WLanGetAscIpLabel( psa_in->sin_addr.s_addr);

   // check buffer, hand over result
   if (strlen( pszAddr) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   strcpy( pszBuffer, pszAddr);

   } while (FALSE);

// cleanup
if (usSocket)
   {
   DPRINTF_APITRY(( "-- try soclose\n"));
   soclose( usSocket);
   DPRINTF_APITRY(( "-- done soclose\n"));
   }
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
   ulNetAddress = _getInterfaceItem( ulInterface, SIOCGIFADDR) &
                  _getInterfaceItem( ulInterface, SIOCGIFNETMASK);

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
      ulCheckNetAddress = _getInterfaceItem( i, SIOCGIFADDR) &
                          _getInterfaceItem( i, SIOCGIFNETMASK);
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

APIRET WLanIpApiInitialize( VOID)

{
         APIRET         rc = NO_ERROR;
         CHAR           szError[ 32];

ENTERCRITSEC;

do
   {


   if (ulUsedCount)
      {
      // already in use, just increase count
      DPRINTF_APIINIT(( "-- increase IP API usecount to %u\n", ulUsedCount));
      ulUsedCount++;
      break;
      }

   // query module handles of DLLs to import from
   rc = DosLoadModule( szError, sizeof( szError), "SO32DLL", &hmodSock);  if (rc != NO_ERROR) break;
   rc = DosLoadModule( szError, sizeof( szError), "TCP32DLL", &hmodInet); if (rc != NO_ERROR) break;

   // get func pointers
   rc = DosQueryProcAddr( hmodSock, ORDINAL_FNSOCKET,    NULL, (PFN*)&pfnSOCKET);    if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, ORDINAL_FNSOCLOSE,   NULL, (PFN*)&pfnSOCLOSE);   if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, ORDINAL_FNSOCK_INIT, NULL, (PFN*)&pfnSOCK_INIT); if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, ORDINAL_FNIOCTL,     NULL, (PFN*)&pfnIOCTL);     if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, ORDINAL_FNINET_ADDR, NULL, (PFN*)&pfnINET_ADDR); if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( hmodSock, ORDINAL_FNINET_NTOA, NULL, (PFN*)&pfnINET_NTOA); if (rc != NO_ERROR) break;

   // we're done
   DPRINTF_APIINIT(( "-- IP API initialized\n"));
   ulUsedCount++;

   } while (FALSE);

// cleanup
EXITCRITSEC;
return rc;

}

// --------------------------------------------------------------------------

APIRET WLanIpApiTerminate( VOID)

{
         APIRET         rc = NO_ERROR;

ENTERCRITSEC;

do
   {
   if (!ulUsedCount)
      break;

   if (ulUsedCount > 1)
      {
      // in use more than once, just decrease used count
      DPRINTF_APIINIT(( "-- decrease IP API usecount to %u\n", ulUsedCount));
      ulUsedCount--;
      break;
      }

   // otherwise free the modules
   if (hmodSock)
      {
      rc = DosFreeModule( hmodSock);
      if (rc != NO_ERROR)
         break;
      }

   if (hmodInet)
      {
      rc = DosFreeModule( hmodInet);
      if (rc != NO_ERROR)
         break;
      }

   ulUsedCount = 0;
   DPRINTF_APIINIT(( "-- IP API terminated\n"));

   } while (FALSE);

// cleanup
EXITCRITSEC;
return rc;
}
  
