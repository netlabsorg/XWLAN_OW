/****************************** Module Header *******************************
*
* Module Name: tcproute.c
*
* Wireless LAN TCP/IP route API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcproute.c,v 1.20 2009-03-18 21:33:43 cla Exp $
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

#define COMPILE_DEBUG_DISPLAYNETSTAT 0
#define COMILE_DELETEROUTEWITHEXE    1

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

#include <tcpcfg.h>
#include <tcpcfg.ih>

// dummy interface definition for TcpCfgQueryInterfaceRoutes
// to enable to delete the default route for all interfaces
#define TCPCFG_ROUTE_ANYINTERFACE ((ULONG) -1)

// enable additional debug output
#if COMPILE_DEBUG_DISPLAYNETSTAT
#define DUMPNETSTAT _dumpNetstat()
#else
#define DUMPNETSTAT
#endif

// --------------------------------------------------------------------------

static VOID _dumpNetstat( VOID)
{
         APIRET         rc = NO_ERROR;
         BOOL           fTmpFileCreated = FALSE;

         CHAR           szOutputFile[ CCHMAXPATH];
         CHAR           szCommand[ 2 * CCHMAXPATH];
         PSZ            pszData = NULL;
         ULONG          ulDataLen = 0;
         PSZ            pszLine;

do
   {
   // create temp file
   rc = WtkCreateTmpFile( "xwlan.???", szOutputFile, sizeof( szOutputFile));
   if (rc != NO_ERROR)
      break;
   fTmpFileCreated = TRUE;

   // call netstat
   sprintf( szCommand, "cmd.exe /c netstat -r > %s", szOutputFile);
   system( szCommand);

   // read contents
   rc = WtkReadFile( szOutputFile, &pszData, &ulDataLen);
   if (rc != NO_ERROR)
      break;

   // increase debug output identation level
   CPrfModifyIndent( 2);

   pszLine = strtok( pszData, "\r\n");
   while (pszLine)
      {
      // display line
      TcpDebugMsg( "%s", pszLine);

      // next line
      pszLine = strtok( NULL, "\r\n");
      }

   // decrease debug output identation level
   CPrfModifyIndent( -2);

   } while (FALSE);

// cleanup
if (pszData) free( pszData);
if (fTmpFileCreated) WtkDeleteFile( szOutputFile);
return;
}

// --------------------------------------------------------------------------

static VOID _dumpRouteEntry( PRTENTRY prte, PSZ pszAction, BOOL fShowInterface)
{
         PSZ            pszInterface;
         ULONG          ulItem;
         PSOCKADDR_IN   psa_in;
         CHAR           szDest[ 32];
         CHAR           szGateway[ 32];
do
   {
   // check parm
   if (!prte)
      break;


   psa_in = (PSOCKADDR_IN) &prte->rt_dst;
   ulItem = psa_in->sin_addr.s_addr;
   strcpy( szDest, TcpCfgGetItemLabel( ulItem));
   if (!ulItem)
      strcpy( szDest, "default");

   psa_in = (PSOCKADDR_IN) &prte->rt_gateway;
   ulItem = psa_in->sin_addr.s_addr;
   strcpy( szGateway, TcpCfgGetItemLabel( ulItem));

   pszInterface = (fShowInterface) ? (PBYTE) prte + sizeof( RTENTRY) : "";
   TcpDebugMsg( "%3u: %10s route %-16s %-16s %s",
                NO_ERROR,
                (pszAction) ? pszAction : "",
                szDest, szGateway, pszInterface);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

#if COMILE_DELETEROUTEWITHEXE

static VOID _deleteRouteEntry( PRTENTRY prte)
{
         PSZ            pszInterface;
         ULONG          ulItem;
         PSOCKADDR_IN   psa_in;
         CHAR           szDest[ 32];
         CHAR           szGateway[ 32];
         CHAR           szCommand[ 2 * CCHMAXPATH];
do
   {
   // check parm
   if (!prte)
      break;


   psa_in = (PSOCKADDR_IN) &prte->rt_dst;
   ulItem = psa_in->sin_addr.s_addr;
   strcpy( szDest, TcpCfgGetItemLabel( ulItem));
   if (!ulItem)
      strcpy( szDest, "default");

   psa_in = (PSOCKADDR_IN) &prte->rt_gateway;
   ulItem = psa_in->sin_addr.s_addr;
   strcpy( szGateway, TcpCfgGetItemLabel( ulItem));

   sprintf( szCommand, "route delete %s %s", szDest, szGateway);

   system( szCommand);

   } while (FALSE);

return;
}

#endif

// --------------------------------------------------------------------------

static APIRET _getRouteEntries( ULONG ulInterface, BOOL fDeleteMatchingRoutes,
                                PRTENTRIES* pprtes, PULONG pulEntries,
                                PULONG pulBufsize, PULONG pulDefaultGateway)
{
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         ULONG          i;
         ULONG          ulInterfaceAddr = 0;

         ULONG          ulSize;
         PRTENTRIES     prtesSystem = NULL;
         PRTENTRIES     prtesCopy = NULL;
         PRTENTRY       prte;
         PRTENTRY       prteNext;
         PRTENTRY       prteCopy;

         ULONG          ulRequiredSize;
         ULONG          ulRemainingSize;
         ULONG          ulEntriesMatch;
         ULONG          ulDefaultGateway = 0;
         BOOL           fCopyEntry;

         CHAR           szCheckInterface[ 20];
         PSZ            pszInterface;
         ULONG          ulRouteCount;
         PSOCKADDR_IN   psa_in;
         ULONG          ulGatewayAddr;
         ULONG          ulDestAddr;

CPRF_FUNCENTER;

do
   {
   // check parms
   if ((ulInterface > 9) &&
       (ulInterface != TCPCFG_IPINTERFACE_ANY))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // display current routes
   DUMPNETSTAT;

   // determine interface to check for
   if (ulInterface != TCPCFG_ROUTE_ANYINTERFACE)
      {
      sprintf( szCheckInterface, "lan%u", ulInterface);
      ulInterfaceAddr = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_ADDRESS);
      }

   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

   // get route count
   ulRouteCount = 0;
   rc = ioctl( usSocket, SIOSTATCNTRT, (PSZ)&ulRouteCount, sizeof( ulRouteCount));
   if (rc != 0)
      {
      rc = SOCKETERROR();
      break;
      }

   // disabled code - lets ioctl return 1 - 2 entries less
   // reason unknown :-(

      // determine remaining size of RTENTRIES,
      // if only ulRouteCount entries are used
      // ulSize = sizeof( RTENTRIES) - ((RTENTRY_COUNT - ulRouteCount) * sizeof( RTENTRY));

   // offer buffer for maximum of 512 possible entries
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

   // get routes
   rc = ioctl( usSocket,  SIOSTATRT, (PSZ)prtesSystem, ulSize);
   if (rc == -1)
      {
      rc = SOCKETERROR();
      break;
      }

   // increase debug output identation level
   CPrfModifyIndent( 1);

   // loop through all routes
   ulRouteCount = prtesSystem->hostcount + prtesSystem->netcount;
   ulRequiredSize  = 0;
   ulEntriesMatch = 0;
   TcpDebugMsg( "%3u: %u route entries found - host routes %u - net routes %u",
                0, ulRouteCount, prtesSystem->hostcount, prtesSystem->netcount);

   for (i = 0, prte = prtesSystem->rttable, prteCopy = (PRTENTRY)prtesCopy;
        i < ulRouteCount; i++, prte = prteNext)
      {
      // copy matchign entries by default
      fCopyEntry = TRUE;

      // address next item
      pszInterface = (PBYTE) prte + sizeof( RTENTRY);
      prteNext = (PRTENTRY) ( pszInterface + strlen( pszInterface) + 1);

      // determine destination address
      psa_in = (PSOCKADDR_IN) &prte->rt_dst;
      ulDestAddr = psa_in->sin_addr.s_addr;

      // determine gateway address
      psa_in = (PSOCKADDR_IN) &prte->rt_gateway;
      ulGatewayAddr= psa_in->sin_addr.s_addr;

      _dumpRouteEntry( prte, "read", TRUE);

      // check if default route is set
      if (!ulDestAddr)
         {
         // store gateway address
         ulDefaultGateway = ulGatewayAddr;
         }

      if (ulInterface == TCPCFG_ROUTE_ANYINTERFACE)
         {
         // no interface specified =
         // then only delete or copy default route
         // (dest address = 0.0.0.0)
         if (ulDestAddr)
            continue;
         }
      else
         {
         // skip other interfaces than the specified
         if (strcmp( pszInterface, szCheckInterface))
            {
            continue;
            }

         // delete, but don't save route entry pointing
         // to the interface itself
         if (ulInterfaceAddr == ulGatewayAddr)
            {
            fCopyEntry = FALSE;
            }
         }

      // if requested, delete route
      if (fDeleteMatchingRoutes)
         {
#if COMILE_DELETEROUTEWITHEXE
         _deleteRouteEntry( prte);
         _dumpRouteEntry( prte, "delete (EXE)", TRUE);
#else
         rc = ioctl( usSocket, SIOCDELRT, (PSZ)prte, sizeof( RTENTRY));
         _dumpRouteEntry( prte, "delete", TRUE);
#endif
         }

      // copy entry
      if (fCopyEntry)
         {
         // sum up size
         ulRequiredSize += sizeof( RTENTRY);
         ulEntriesMatch++;

         // if requested, store entry to buffer
         memcpy( prteCopy, prte, sizeof( RTENTRY));
         prteCopy++;
         }
      }

   // decrease debug output identation level
   CPrfModifyIndent( -1);

   if (rc != NO_ERROR)
      break;

   // hand over results
   if (pprtes)              *pprtes            = prtesCopy;
   if (pulEntries)          *pulEntries        = ulEntriesMatch;
   if (pulBufsize)          *pulBufsize        = ulRequiredSize;
   if (pulDefaultGateway)   *pulDefaultGateway = ulDefaultGateway;

   } while (FALSE);

// cleanup
CLOSESOCKET(usSocket);

if (prtesSystem)
   free( prtesSystem);

if ((!pprtes) || (rc != NO_ERROR))
   if (prtesCopy)
      free( prtesCopy);

CPRF_FUNCEXITRC;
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

CPRF_FUNCENTER;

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


CPRF_FUNCEXITRC;
if (prtes) free( prtes);
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgDeleteInterfaceRoutes( ULONG ulInterface)
{
         APIRET         rc = NO_ERROR;

CPRF_FUNCENTER;
TcpDebugMsg( "interface: %u", ulInterface);
rc = _maintainInterfaceRoutes( ulInterface, TRUE, NULL, NULL, NULL);
// display current routes
DUMPNETSTAT;
CPRF_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgQueryInterfaceRoutes( ULONG ulInterface, BOOL fDelete,
                                   PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries)
{
         APIRET         rc = NO_ERROR;

CPRF_FUNCENTER;
TcpDebugMsg( "interface: %u, delete: %u", ulInterface, fDelete);
rc = _maintainInterfaceRoutes( ulInterface, fDelete, pbBuffer, pulBuflen, pulEntries);
if (fDelete)
   {
   // display current routes
   DUMPNETSTAT;
   }

CPRF_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         USHORT         usSocket = 0;
         PRTENTRY       prte;
         ULONG          ulItem;
         PSOCKADDR_IN   psa_in;

CPRF_FUNCENTER;

do
   {
   // check parms
   if (!pbBuffer)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

   // loop through all routes
   for (i = 0, prte = (PRTENTRY)pbBuffer; i < ulEntries; i++, prte++)
      {
      // check if is default route
      psa_in = (PSOCKADDR_IN) &prte->rt_dst;
      ulItem = psa_in->sin_addr.s_addr;
      if (!ulItem)
         {
         prte->rt_flags = RTF_UP | RTF_GATEWAY | RTF_STATIC;
         }

      ioctl( usSocket,  SIOCADDRT, (PSZ)prte, sizeof( RTENTRY));
      if (rc == -1)
         {
         rc = SOCKETERROR();
         break;
         }

      _dumpRouteEntry( prte, "- add", FALSE);
      }

   TcpDebugMsg( "%3u: interface routes set", rc);

   if (rc != NO_ERROR)
      break;

   } while (FALSE);


// ceanup
CLOSESOCKET( usSocket);
// display current routes
DUMPNETSTAT;
CPRF_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgDeleteDefaultRoute( VOID)
{
         APIRET         rc = NO_ERROR;

CPRF_FUNCENTER;
rc = _maintainInterfaceRoutes( TCPCFG_ROUTE_ANYINTERFACE, TRUE, NULL, NULL, NULL);
// display current routes
DUMPNETSTAT;
CPRF_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgSetDefaultRoute( ULONG ulAddress)
{
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         RTENTRY        rte;
         PSOCKADDR_IN   psa_in;

CPRF_FUNCENTER;

do
   {
   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

   // set route entry
   memset( &rte, 0, sizeof( rte));
   rte.rt_flags = RTF_UP | RTF_GATEWAY | RTF_STATIC;
   psa_in = (PSOCKADDR_IN) &rte.rt_gateway;
   psa_in->sin_addr.s_addr = ulAddress;

   rc = ioctl( usSocket, SIOCADDRT, (PSZ)&rte, sizeof( rte));
   if (rc != 0)
      {
      rc = SOCKETERROR();
      break;
      }

   if (rc != NO_ERROR)
      break;

   } while (FALSE);

// ceanup
CLOSESOCKET( usSocket);

// display current routes
DUMPNETSTAT;
CPRF_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsDefaultRouteSet( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          ulDefaultGateway = 0;

CPRF_FUNCENTER;

do
   {
   // check parms
   if ((ulInterface > 9) &&
       (ulInterface != TCPCFG_ROUTE_ANYINTERFACE))
      break;

   // get default gateway from route table
   rc = _getRouteEntries( ulInterface, FALSE,
                           NULL, NULL, NULL, &ulDefaultGateway);
   if (rc != NO_ERROR)
      break;

   // determine result
   fResult = (ulDefaultGateway != 0);

   } while (FALSE);

CPRF_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

APIRET TcpCfgQueryDefaultGateway( PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulDefaultGateway = 0;
         CHAR           szGateway[ 32];

CPRF_FUNCENTER;

do
   {
   // get default gateway from route table
   rc = _getRouteEntries( TCPCFG_ROUTE_ANYINTERFACE, FALSE,
                          NULL, NULL, NULL, &ulDefaultGateway);
   TcpDebugMsg( "%3u: determined default route", rc);
   if (rc != NO_ERROR)
      break;
   if (!ulDefaultGateway)
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }
   strcpy( szGateway, TcpCfgGetItemLabel( ulDefaultGateway));

   // check buffer len
   if (strlen( szGateway) + 1  > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szGateway);

   } while (FALSE);


// display current routes
DUMPNETSTAT;
CPRF_FUNCEXITRC;
return rc;
}

