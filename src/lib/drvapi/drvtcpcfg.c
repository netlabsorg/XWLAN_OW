/****************************** Module Header *******************************
*
* Module Name: drvtcpcfg.c
*
* Wireless LAN driver API library TCP/IP configuration module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcpcfg.c,v 1.8 2008-03-31 00:32:10 cla Exp $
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

#define TCPV40HDRS
#include <types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/route.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netinet/in.h>

#include <netdb.h>

// --- define combinations of flags

// Flags for interfaces after system startp
// flags=3c2a<BROADCAST,LOOPBACK,NOTRAILERS,DEFMTU,MULTICAST,BRIDGE,SNAP>
#define TCPCFG_IFFLAGS_UNUSED          /* 0x3c2a */ \
        (IFF_BRIDGE | IFF_SNAP |       /* 0x3000 */ \
         IFF_DEFMTU | IFF_MULTICAST |  /* 0x0c00 */ \
         IFF_NOTRAILERS |              /* 0x0020 */ \
         IFF_LOOPBACK | IFF_BROADCAST) /* 0x000a */ \

// Flags for interfaces being deleted with ifconfig
// flags=bc62<BROADCAST,NOTRAILERS,RUNNING,DEFMTU,MULTICAST,BRIDGE,SNAP,LOOPBRD>
#define TCPCFG_IFFLAGS_DELETED                 /* 0xbc62 */ \
        (IFF_BRIDGE | IFF_SNAP | IFF_LOOPBRD | /* 0xb000 */ \
         IFF_DEFMTU | IFF_MULTICAST |          /* 0x0c00 */ \
         IFF_RUNNING | IFF_NOTRAILERS |        /* 0x0060 */ \
         IFF_BROADCAST)                        /* 0x0002 */ \

// Flags for interfaces being configured with ifconfig
// flags==8843<UP,BROADCAST,RUNNING,MULTICAST,LOOPBRD>
#define TCPCFG_IFFLAGS_UPRUNNING               /* 0x8843 */ \
        (IFF_LOOPBRD |                         /* 0x8000 */ \
         IFF_MULTICAST |                       /* 0x0800 */ \
         IFF_RUNNING |                         /* 0x0040 */ \
         IFF_BROADCAST | IFF_UP)               /* 0x0003 */ \

// structure redefinitions

typedef struct rtentries RTENTRIES;
typedef RTENTRIES *PRTENTRIES;

typedef struct rtentry RTENTRY;
typedef RTENTRY *PRTENTRY;

typedef struct hostent HOSTENT;
typedef HOSTENT *PHOSTENT;

typedef struct ifnet IFNET;
typedef IFNET *PIFNET;

// dummy interface definition for TcpCfgQueryInterfaceRoutes
// to enable to delete the default route for all interfaces
#define TCPCFG_ROUTE_ANYINTERFACE ((ULONG) -1)

// --- DRVAPI related

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <drvapi.h>

#define INCL_WTK
#include <wtk.h>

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
   strcpy( szDest, TcpCfgGetItemLabel( ulItem));
   if (!ulItem)
      strcpy( szDest, "default");

   psa_in = (struct sockaddr_in *) &prte->rt_gateway;
   ulItem = psa_in->sin_addr.s_addr;
   strcpy( szGateway, TcpCfgGetItemLabel( ulItem));

   printf( "XWLAN: %2u: %10s %-20s %-20s %s\n",
           NO_ERROR,
           (pszAction) ? pszAction : "",
           szDest, szGateway, pszInterface);

   } while (FALSE);

return;
}



// ##########################################################################

// see:
//   - TcpCfgDeleteDefaultRoute
//   - TcpCfgDeleteInterfaceRoutes
//   - TcpCfgQueryInterfaceRoutes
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
       (ulIpInterface != TCPCFG_ROUTE_ANYINTERFACE))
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
   if (ulIpInterface != TCPCFG_ROUTE_ANYINTERFACE)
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

      if (ulIpInterface == TCPCFG_ROUTE_ANYINTERFACE)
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

APIRET TcpCfgDeleteDefaultRoute( VOID)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( TCPCFG_ROUTE_ANYINTERFACE, TRUE, NULL, NULL, NULL);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgDeleteInterfaceRoutes( ULONG ulIpInterface)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( ulIpInterface, TRUE, NULL, NULL, NULL);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgQueryInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                   PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( ulIpInterface, fDelete, pbBuffer, pulBuflen, pulEntries);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries)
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

BOOL TcpCfgIsDefaultRouteSet( ULONG ulInterface)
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

APIRET TcpCfgQueryDefaultGateway( PSZ pszBuffer, ULONG ulBuflen)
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
      strcpy( szGateway, TcpCfgGetItemLabel( ulItem));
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

// ##########################################################################

ULONG TcpCfgGetInterfaceConfigItem( ULONG ulInterface, ULONG ulRequestCode)
{
         ULONG          ulItem = 0;
         ULONG          ulFunc;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         struct ifreq   ifreq;
         struct sockaddr_in * psa_in;
         struct sockaddr_in sa_in;
         ULONG          ulAddrSize = sizeof( struct sockaddr_in);

do
   {
   // check parameters
   // determine ioctl function code
   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:    ulFunc = SIOCGIFADDR;    break;
      case TCPCFG_IF_ITEM_NETMASK:    ulFunc = SIOCGIFNETMASK; break;
      case TCPCFG_IF_ITEM_FLAGS:      ulFunc = SIOCGIFFLAGS;   break;
      case TCPCFG_IF_ITEM_METRIC:     ulFunc = SIOCGIFMETRIC;  break;
      case TCPCFG_IF_ITEM_BCADDRESS:  ulFunc = SIOCGIFBRDADDR; break;
      case TCPCFG_IF_ITEM_DSTADDRESS: ulFunc = SIOCGIFDSTADDR; break;
      default:                        ulItem = -1;             break;
      }
   if (ulItem == -1)
      break;

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get interface item
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   rc = ioctl( usSocket, ulFunc, (PSZ)&ifreq, sizeof( ifreq));
   if (rc != 0)
      break;

   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:
      case TCPCFG_IF_ITEM_NETMASK:
      case TCPCFG_IF_ITEM_BCADDRESS:
      case TCPCFG_IF_ITEM_DSTADDRESS:
         psa_in = (struct sockaddr_in *) &ifreq.ifr_addr;
         ulItem = psa_in->sin_addr.s_addr;
         break;

      case TCPCFG_IF_ITEM_FLAGS:
         ulItem = (ULONG) ifreq.ifr_flags;
         break;

      case TCPCFG_IF_ITEM_METRIC:
         ulItem = (ULONG) ifreq.ifr_metric;
         break;

      } // switch (ulRequestCode)

   } while (FALSE);

// cleanup
if (usSocket)
   soclose( usSocket);

return ulItem;
}

// --------------------------------------------------------------------------

PSZ TcpCfgGetInterfaceConfigItemLabel( ULONG ulInterface, ULONG ulRequestCode)
{
// only valid for address items
switch (ulRequestCode)
   {
   case TCPCFG_IF_ITEM_ADDRESS:
   case TCPCFG_IF_ITEM_NETMASK:
   case TCPCFG_IF_ITEM_BCADDRESS:
   case TCPCFG_IF_ITEM_DSTADDRESS: 
      break;
   default: 
      return "";
   }
return TcpCfgGetItemLabel( TcpCfgGetInterfaceConfigItem( ulInterface, ulRequestCode));
}

// --------------------------------------------------------------------------

APIRET TcpCfgSetInterfaceConfigItem( ULONG ulInterface, ULONG ulRequestCode, ULONG ulValue)
{
         ULONG          ulItem = 0;
         ULONG          ulFunc;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         struct ifreq   ifreq;
         struct sockaddr_in * psa_in;
         struct sockaddr_in sa_in;
         ULONG          ulAddrSize = sizeof( struct sockaddr_in);

do
   {
   // check parameters
   // determine ioctl function code
   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:    ulFunc = SIOCSIFADDR;    break;
      case TCPCFG_IF_ITEM_NETMASK:    ulFunc = SIOCSIFNETMASK; break;
      case TCPCFG_IF_ITEM_FLAGS:      ulFunc = SIOCSIFFLAGS;   break;
      case TCPCFG_IF_ITEM_METRIC:     ulFunc = SIOCSIFMETRIC;  break;
      case TCPCFG_IF_ITEM_BCADDRESS:  ulFunc = SIOCSIFBRDADDR; break;
      case TCPCFG_IF_ITEM_DSTADDRESS: ulFunc = SIOCSIFDSTADDR; break;
      case TCPCFG_IF_ITEM_MTU:        ulFunc = SIOCSIFMTU;     break;
      case TCPCFG_IF_DELETE:          ulFunc = SIOCDIFADDR;    break;

      default:
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc != NO_ERROR)
      break;

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // prepare interface structure
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:
      case TCPCFG_IF_ITEM_NETMASK:
      case TCPCFG_IF_ITEM_BCADDRESS:
      case TCPCFG_IF_ITEM_DSTADDRESS:
         psa_in = (struct sockaddr_in *) &ifreq.ifr_addr;
         psa_in->sin_addr.s_addr = ulValue;
         break;

      case TCPCFG_IF_ITEM_FLAGS:
         ifreq.ifr_flags = (USHORT) ulValue;
         break;

      case TCPCFG_IF_ITEM_METRIC:
         ifreq.ifr_metric = (USHORT) ulValue;
         break;

      case TCPCFG_IF_ITEM_MTU:
         ifreq.ifr_flags = (USHORT) ulValue;
         break;

      } // switch (ulRequestCode)

   // set item
   rc = ioctl( usSocket, ulFunc, (PSZ)&ifreq, sizeof( ifreq));
   if (rc != 0)
      break;

   } while (FALSE);

// cleanup
if (usSocket)
   soclose( usSocket);

return ulItem;
}

// --------------------------------------------------------------------------

APIRET TcpCfgSetInterface( ULONG ulInterface, ULONG ulAddress,
                           ULONG ulNetmask, ULONG ulMetric, ULONG ulMtu)
{
         APIRET         rc = NO_ERROR;
do
   {
   // perform configuration
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_ADDRESS , ulAddress);
   if (rc = NO_ERROR)
      break;
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_NETMASK, ulNetmask);
   if (rc = NO_ERROR)
      break;
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_METRIC, ulMetric);
   if (rc = NO_ERROR)
      break;

   // set flags accordingly
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS, TCPCFG_IFFLAGS_UPRUNNING);
   if (rc = NO_ERROR)
      break;

   // set MTU
   if ((!ulMtu) || (ulMtu > 1500))
      ulMtu = 1500;
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_MTU, ulMtu);
   if (rc = NO_ERROR)
      break;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgDeleteInterface( ULONG ulInterface)
{

         APIRET         rc = NO_ERROR;
do
   {
   // delete interface
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_DELETE, 0);
   if (rc = NO_ERROR)
      break;

   // set flags accordingly
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS, TCPCFG_IFFLAGS_DELETED);
   if (rc = NO_ERROR)
      break;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static APIRET _modifyInterfaceFlags( ULONG ulInterface, ULONG ulFlag, BOOL fEnable)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulFlags;
do
   {
   // get current flags
   ulFlags = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS);
   if (ulFlags == -1)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // modify flag
   if (fEnable)
      ulFlags |= ulFlag;
   else
      ulFlags &= ~ulFlag;

   // set new flags
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS, ulFlags);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgEnableInterface( ULONG ulInterface, BOOL fEnable)
{
return _modifyInterfaceFlags( ulInterface, IFF_UP, fEnable);
}
 
// ##########################################################################

BOOL TcpCfgIsLLAAddressSet( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         ULONG          ulAddress;

// get address
ulAddress = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_ADDRESS);

if ((CHAR1FROMMP( ulAddress) == 169) &&
    (CHAR2FROMMP( ulAddress) == 254))
   fResult = TRUE;

return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgSetLLAAddress( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         CHAR           szIpAddress[ 32];
         BOOL           fDebugShowCommands = FALSE;
do
   {

   // don't touch configured interfaces
   if (TcpCfgIsIpInterfaceConfigured( ulInterface))
      break;

   // don't set if LLA address is set
   if (TcpCfgIsLLAAddressSet( ulInterface))
      {
      fResult = TRUE;
      break;
      }

   // retrieve possible LLA address
   // assemble adress
   sprintf( szIpAddress, "169.254.%u.%u", 
           _getRandomAddressByte(), _getRandomAddressByte());

// TODO
// // configure interface
// _executeCommand( EXECUTE_PMTYPE_VIO,
//                  "ifconfig lan%u %s netmask 255.255.255.255", 
//                   ulInterface, szIpAddress); 
//
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// ##########################################################################

PSZ TcpCfgGetItemLabel( ULONG ulIpAddress)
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

ULONG TcpCfgGetItemNum( PSZ pszIpLabel)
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

BOOL TcpCfgIsItemLabelValid( PSZ pszIpLabel)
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

// ##########################################################################

BOOL TcpCfgIsIpInterfaceAvailable( ULONG ulInterface)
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

BOOL TcpCfgIsIpInterfaceConfigured( ULONG ulInterface)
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
   if (TcpCfgIsLLAAddressSet( ulInterface))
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

BOOL TcpCfgIsIpInterfaceUp( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         USHORT         usFlags;

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // get interface flags
   usFlags = TcpCfgGetInterfaceFlags( ulInterface);
   if (!usFlags)
      break;

   // interface is available
   fResult = ((usFlags & IFF_UP) == IFF_UP);

   } while (FALSE);

return fResult;
}


// --------------------------------------------------------------------------

VOID TcpCfgTriggerWanConnection( VOID)
{
         PHOSTENT       phostend = gethostbyname( "wlan.netlabs.org");
return;
}
    
