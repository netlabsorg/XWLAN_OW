/****************************** Module Header *******************************
*
* Module Name: drvbindings.c
*
* Wireless LAN driver API Bindings module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvbindings.c,v 1.6 2009-04-25 20:16:11 cla Exp $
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

// NOTE: no TRC_FUNCENTER/TRC_FUNEXIT macros required/intended in this file

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define AB_LOG  0
#include "ab_log.h"
#include "abtrace.h"

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DRIVERACCESS
#include <trcapi.h>

#define INCL_WTK
#include <wtk.h>

#include <drvapi.h>
#include <drvapi.ih>

static   PSZ            pszExecutable = "MPTS.EXE";


typedef struct _INDBINDING {
  PSZ            pszMacNifName;
  PSZ            pszProtocolNifName;
} INDBINDING, *PINDBINDING;

static    INDBINDING aib[] = { {"VSWITCH_nif", "vproto_nif"},
                               {"FXWRAP_nif",  "FXWRAP_nif"}};
#define MAX_INDBINGINGS (sizeof( aib) / sizeof( INDBINDING))

#define MAX_LANINTERFACES 9

// --------------------------------------------------------------------------

static PSZ _stripQuotesAndBlanks( PSZ pszString)
{
         PSZ            p = pszString;


TraceAB("_stripQuotesAndBlanks\n");
if (p)
   {
   while (*p) { if (*p == '"') *p = ' '; p++;}

   p = pszString;
   while ((*p) && (*p == ' ')) { strcpy( p, p + 1);}

   if (strlen( p))
      {
      p = pszString + strlen( p) - 1;
      while ((p > pszString) && (*p == ' ')) {*p = 0; p--;}
      }
   }
return pszString;
}

// --------------------------------------------------------------------------

static PSZ _getProtocolNifName( PSZ pszNifName)
{
         PSZ            pszResult  = NULL;
         ULONG          i;
         PINDBINDING    pib;

do
   {
   // check parms
   if ((!pszNifName) ||
       (!*pszNifName))
      break;

   for (i = 0, pib = aib; i < MAX_INDBINGINGS; i++, pib++)
      {
      if (!stricmp( pszNifName, pib->pszMacNifName))
         {
         pszResult = pib->pszProtocolNifName;
         break;
         }
      }

   } while (FALSE);
	
xPmPrintf("%s: _getProtocolNifName: '%s'", __FILE__, pszResult);
return pszResult;
}

// --------------------------------------------------------------------------

static APIRET _resolveIndirectBinding( HINIT hinitProtman, PSZ pszNifSectionName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PINDBINDING    pib;
         PSZ            pszProtocolNifName;
         CHAR           szNewNifSectionName[ 128];
         ULONG          ulResult = 0;

TraceAB("_resolveIndirectBinding\n");
do
   {
   // check parms
   if ((!hinitProtman)       ||
       (!pszNifSectionName)  ||
       (!*pszNifSectionName) ||
       (!pszBuffer))
      break;

   // determine if this is an indirect binding
   pszProtocolNifName = _getProtocolNifName( pszNifSectionName);
   if (!pszProtocolNifName)
      // no indirection, just use given NIF name
      strcpy( szNewNifSectionName, pszNifSectionName);
   else
      {
      // get the binding from the protocol driver
      // query bindings
      ulResult = WtkQueryInitProfileString( hinitProtman, pszProtocolNifName,
                                            "Bindings", NULL, szNewNifSectionName,
                                            sizeof( szNewNifSectionName));
      if (!ulResult)
         {
         rc = ERROR_FILE_NOT_FOUND;
         break;
         }

      _stripQuotesAndBlanks( szNewNifSectionName);
      }

   // check buflen
   if (strlen( szNewNifSectionName) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szNewNifSectionName);

   } while (FALSE);

xPmPrintf("%s: _resolveIndirectBinding: '%s'", __FILE__, pszBuffer);
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetLanIpBindings( PNIFDRIVERLIST *ppandl)
{
         APIRET         rc = NO_ERROR;

         PNIFDRIVERLIST pandl = NULL;
         PNIFDRIVERDATA pndd;
         ULONG          ulDataSize = 0;


         ULONG          ulResult = 0;
         ULONG          ulTcpIpInterfaces = 0;
         ULONG          ulInterfacesCopied = 0;

         HINIT          hinitProtman = NULLHANDLE;
         HINIT          hinitNif = NULLHANDLE;

         CHAR           szMacsPath[ _MAX_PATH];
         CHAR           szProtocolFile[ _MAX_PATH];
         CHAR           szNifFile[ _MAX_PATH];

         CHAR           szBindings[ 256];
         PSZ            pszDriverSection;
         CHAR           szNifSectionName[ 32];

         CHAR           szDriverName[ 20];
         CHAR           szNifFileName[ 20];

         CHAR           szNames[ 512];
         CHAR           szDriverTitle[ 512];


TraceAB("WLanGetLanIpBindings\n");
do
   {
   // check parms
   if (!ppandl)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get memory for maximum count of entries
   ulDataSize = sizeof( NIFDRIVERLIST) +
               (sizeof( NIFDRIVERDATA) * (MAX_LANINTERFACES - 1));
   pandl = malloc( ulDataSize);
   if (!pandl)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( pandl, 0, sizeof( ulDataSize));
   pndd = pandl->andd;

   // determine protocol.ini name
   rc = WLanGetMPTSPathName( WLAN_MPTS_PROTOCOLFILE, szProtocolFile, sizeof( szProtocolFile));
   if (rc != NO_ERROR)
      break;

   // determine macs path
   rc = WLanGetMPTSPathName( WLAN_MPTS_MACSDIR, szMacsPath, sizeof( szMacsPath));
   if (rc != NO_ERROR)
      break;

   // --- first open protocol.ini
   rc = WtkOpenInitProfile( szProtocolFile, &hinitProtman,
                            WTK_INIT_OPEN_READONLY |
                            WTK_INIT_OPEN_ALLOWERRORS,
                            0, NULL);
   if (rc != NO_ERROR)
      break;

   // query bindings
   ulResult = WtkQueryInitProfileString( hinitProtman, "TCPIP_NIF",
                                         "Bindings", NULL, szBindings,
                                         sizeof( szBindings));
   if (!ulResult)
      break;

   // loop through all data
   pszDriverSection = strtok( szBindings, ",");
   ulTcpIpInterfaces = 0;
   while ((pszDriverSection) && (rc == NO_ERROR))
      {
      do
         {
         // skip if no entry here
         if (!*pszDriverSection)
            continue;

         // check for indirection by a virtual switch
         _resolveIndirectBinding( hinitProtman, pszDriverSection, szNifSectionName, sizeof( szNifSectionName));

         // get driver name
         ulResult = WtkQueryInitProfileString( hinitProtman, szNifSectionName,
                                               "DriverName", NULL,
                                               szDriverName, sizeof( szDriverName));
         if (!ulResult)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }

         // get nif name
         ulResult = WtkQueryInitProfileString( hinitProtman, "IBMLXCFG",
                                               szNifSectionName, NULL,
                                               szNifFileName, sizeof( szNifFileName));
         if (!ulResult)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }

         // get driver title from NIF file
         sprintf( szNifFile, "%s\\%s", szMacsPath, szNifFileName);
         if (hinitNif)
            WtkCloseInitProfile( hinitNif, FALSE);
         rc = WtkOpenInitProfile( szNifFile, &hinitNif,
                                  WTK_INIT_OPEN_READONLY |
                                  WTK_INIT_OPEN_ALLOWERRORS,
                                  0, NULL);
         if (rc != NO_ERROR)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }

         // get driver title
         WtkQueryInitProfileString( hinitNif, NULL, NULL, NULL, szNames, sizeof( szNames));
         ulResult = WtkQueryInitProfileString( hinitNif, szNames,
                                               "Title", NULL,
                                               szDriverTitle, sizeof( szDriverTitle));
         if (!ulResult)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }
         _stripQuotesAndBlanks( szDriverTitle);

         // make string limit checks
         if (strlen( szDriverName)  + 1 > sizeof( pndd->szDriverName))
            rc = ERROR_INVALID_DATA;
         if (strlen( szDriverTitle) + 1 > sizeof( pndd->szDriverTitle))
            rc = ERROR_INVALID_DATA;
         if (rc != NO_ERROR)
            break;

         // store entry
         pndd->ulInterface = ulTcpIpInterfaces;
         strcpy( pndd->szDriverName, szDriverName);
         strcpy( pndd->szDriverTitle, szDriverTitle);
         pndd++;
         pandl->ulInterfaces++;

         } while (FALSE);

      // always count up interface
      ulTcpIpInterfaces++;

      // next one
      pszDriverSection = strtok( NULL, ",");
      }

   if (rc != NO_ERROR)
      break;

   // resize memory while handing ofer to caller
   ulDataSize = sizeof( NIFDRIVERLIST) +
                (sizeof( NIFDRIVERDATA) * (pandl->ulInterfaces));
   *ppandl = realloc( pandl, ulDataSize);
   if (!*ppandl)
      // on error use original
      *ppandl = pandl;

   } while (FALSE);

// cleanup
if (hinitProtman) WtkCloseInitProfile( hinitProtman, FALSE);
if (hinitNif)     WtkCloseInitProfile( hinitNif, FALSE);
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetMPTSPathName( ULONG ulConfigType, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PSZ            pszConfig;

TraceAB("WLanGetMPTSPathName\n");
do
   {
   // check parms
   if (!pszBuffer)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pszBuffer, 0, ulBuflen);

   // code to examine an alternative protocol.ini file
#ifdef DEBUG
   {
         PSZ            pszProtocolFile = getenv( "WLAN_FAKE_PROTOCOL_INI");

   if ((ulConfigType == WLAN_MPTS_PROTOCOLFILE) && (pszProtocolFile))
      {
      // check buflen
      if (strlen( pszProtocolFile) + 1 > ulBuflen)
         {
         rc = ERROR_BUFFER_OVERFLOW;
         break;
         }

      // hand over result
      strcpy( pszBuffer, pszProtocolFile);
      xPmPrintf( "WLAN_DEBUG: using alternative protocol file: %s", pszProtocolFile);
      break;
      }
   }
#endif

   // check for location of MPTS and PROTOCOL.INI
   rc = DosSearchPath( SEARCH_IGNORENETERRS | SEARCH_ENVIRONMENT,
                       "PATH",
                       pszExecutable,
                       pszBuffer,
                       ulBuflen);
   if (rc != NO_ERROR)
      break;
   strcpy( strrchr( pszBuffer, '\\'), "");

   pszConfig = "";
   switch ( ulConfigType)
      {
      case WLAN_MPTS_BASEDIR:
         break;

      case WLAN_MPTS_MACSDIR:
         pszConfig = "\\macs";
         break;

      case WLAN_MPTS_PROTOCOLDIR:
         pszConfig = "\\protocol";
         break;

      case WLAN_MPTS_PROTOCOLFILE:
         pszConfig = "\\protocol.ini";
         break;

      case WLAN_MPTS_LANLOGFILE:
         pszConfig = "\\lantran.log";
         break;

      }

   // check buflen
   if (strlen( pszBuffer) + strlen( pszConfig) + 1 > ulBuflen)
      {
      memset( pszBuffer, 0, ulBuflen);
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcat( pszBuffer, pszConfig);

   } while (FALSE);

// cleanup
return rc;
}

