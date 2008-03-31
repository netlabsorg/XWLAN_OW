/****************************** Module Header *******************************
*
* Module Name: tcproute.c
*
* Wireless LAN TCP/IP route API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcproute.c,v 1.1 2008-03-31 22:47:02 cla Exp $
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

// --- TCPCFG related

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <tcpcfg.h>

#define INCL_WTK
#include <wtk.h>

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
       (ulInterface != TCPCFG_IPINTERFACE_ANY))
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
      if (ulInterface != TCPCFG_IPINTERFACE_ANY)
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

