/****************************** Module Header *******************************
*
* Module Name: tcproute.c
*
* Wireless LAN TCP/IP route API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcproute.c,v 1.4 2008-04-01 20:42:31 cla Exp $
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

#define INCL_WTK
#include <wtk.h>

#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <tcpcfg.h>
#include <tcpcfg.ih>

// dummy interface definition for TcpCfgQueryInterfaceRoutes
// to enable to delete the default route for all interfaces
#define TCPCFG_ROUTE_ANYINTERFACE ((ULONG) -1)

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

// --------------------------------------------------------------------------

static APIRET _getRouteEntries( ULONG ulInterface, BOOL fDeleteMatchingRoutes,
                                PRTENTRIES* pprtes, PULONG pulEntries,
                                PULONG pulBufsize, PBOOL pfIsDefaultRouteSet)
{                 
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         ULONG          i;

         ULONG          ulSize;
         PRTENTRIES     prtesSystem = NULL;
         PRTENTRIES     prtesCopy = NULL;
         PRTENTRY       prte;
         PRTENTRY       prteNext;
         PRTENTRY       prteCopy;

         ULONG          ulRequiredSize;
         ULONG          ulRemainingSize;
         ULONG          ulEntriesMatch;
         BOOL           fIsDefaultRouteSet = FALSE;

         CHAR           szCheckInterface[ 20];
         PSZ            pszInterface;
         ULONG          ulRouteCount;
         struct sockaddr_in * psa_in;
         ULONG          ulItem;

do
   {
   // check parms
   if ((ulInterface > 9) &&
       (ulInterface != TCPCFG_IPINTERFACE_ANY))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // determine interface to check for
   if (ulInterface != TCPCFG_ROUTE_ANYINTERFACE)
      sprintf( szCheckInterface, "lan%u", ulInterface);

   // determine size of buffer
   ulSize = sizeof( RTENTRIES);

   // get memory
   prtesSystem = malloc( ulSize);
   if (!prtesSystem)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( prtesSystem, 0, ulSize);
   prtesCopy = malloc( ulSize);
   if (!prtesCopy)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( prtesCopy, 0, ulSize);

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == -1)
      break;

   // get routes
   rc = ioctl( usSocket,  SIOSTATRT, (PSZ)prtesSystem, sizeof( RTENTRIES));
   if (rc != 0)
      break;

   // loop through all routes
   ulRouteCount = prtesSystem->hostcount + prtesSystem->netcount;
   ulRequiredSize  = 0;
   ulEntriesMatch = 0;
   for (i = 0, prte = prtesSystem->rttable, prteCopy = (PRTENTRY)prtesCopy;
        i < ulRouteCount; i++, prte = prteNext)
      {
      // address next item
      pszInterface = (PBYTE) prte + sizeof( RTENTRY);
      prteNext = (PRTENTRY) ( pszInterface + strlen( pszInterface) + 1);

      // determine destionation address
      psa_in = (struct sockaddr_in *) &prte->rt_dst;
      ulItem = psa_in->sin_addr.s_addr;

      // check if default route is set
      if (!ulItem)
         fIsDefaultRouteSet = TRUE;

      if (ulInterface == TCPCFG_ROUTE_ANYINTERFACE)
         {
         // no interface specified =
         // then only delete or copy default route
         // (dest address = 0.0.0.0)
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
      if (fDeleteMatchingRoutes)
         {
         ioctl( usSocket, SIOCDELRT, (PSZ)prte, sizeof( RTENTRY));
         _dumpRouteEntry( prte, "- delete", TRUE);
         }

      // if requested, store entry to buffer
      memcpy( prteCopy, prte, sizeof( RTENTRY));
      prteCopy++;

      }
   if (rc != NO_ERROR)
      break;

   // hand over results
   if (pprtes)              *pprtes              = prtesCopy;
   if (pulEntries)          *pulEntries          = ulEntriesMatch;
   if (pulBufsize)          *pulBufsize          = ulRequiredSize;
   if (pfIsDefaultRouteSet) *pfIsDefaultRouteSet = fIsDefaultRouteSet;

   } while (FALSE);

// cleanup
if (usSocket)
   soclose( usSocket);

if (prtesSystem)
   free( prtesSystem);

if (rc != NO_ERROR)
   if (prtesCopy)
      free( prtesCopy);
return rc;
}

// ##########################################################################

// see:
//   - TcpCfgDeleteDefaultRoute
//   - TcpCfgDeleteInterfaceRoutes
//   - TcpCfgQueryInterfaceRoutes
// for special combinations of parameters

static APIRET _maintainInterfaceRoutes( ULONG ulInterface, BOOL fDelete,
                                        PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries)
{                 
         APIRET         rc = NO_ERROR;
         ULONG          i;
         ULONG          ulBuflen;

         PRTENTRIES     prtes = NULL;
         ULONG          ulEntries;
         ULONG          ulRequiredSize;

FUNCENTER;

do
   {
   // check parms
   if ((ulInterface > 9) &&
       (ulInterface != TCPCFG_ROUTE_ANYINTERFACE))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   if ((pbBuffer) && (pulBuflen))
      memset( pbBuffer, 0xAE, *pulBuflen);

   // get route entries
   rc = _getRouteEntries( ulInterface, fDelete,
                          &prtes, &ulEntries,
                          &ulRequiredSize, FALSE);
   if (rc != NO_ERROR)
      break;

   // ------ copy over requested values

   // report copied entries
   if (pulEntries)
      *pulEntries = ulEntries;

   // report size
   if (pulBuflen)
      *pulBuflen = ulRequiredSize;

   // copy over buffer
   if (pbBuffer)
      memcpy( pbBuffer, prtes, ulRequiredSize);

   } while (FALSE);


FUNCEXITRC;
if (prtes) free( prtes);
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

APIRET TcpCfgDeleteInterfaceRoutes( ULONG ulInterface)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( ulInterface, TRUE, NULL, NULL, NULL);
FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgQueryInterfaceRoutes( ULONG ulInterface, BOOL fDelete,
                                   PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries)
{
         APIRET         rc = NO_ERROR;

FUNCENTER;
rc = _maintainInterfaceRoutes( ulInterface, fDelete, pbBuffer, pulBuflen, pulEntries);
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

FUNCENTER;

do
   {
   // check parms
   if ((ulInterface > 9) &&
       (ulInterface != TCPCFG_ROUTE_ANYINTERFACE))
      break;

   // get route entries
   _getRouteEntries( ulInterface, FALSE,
                     NULL, NULL, NULL, &fResult);

   } while (FALSE);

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

