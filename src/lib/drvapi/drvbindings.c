/****************************** Module Header *******************************
*
* Module Name: drvbindings.c
*
* Wireless LAN driver API Bindings module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvbindings.c,v 1.1 2004-10-20 12:33:12 cla Exp $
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


#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INCL_WTK
#include <wtk.h>

#include "drvbindings.h"

static   PSZ            pszExecutable = "MPTS.EXE";

#define MAX_LANINTERFACES 9

// --------------------------------------------------------------------------

static PSZ _stripQuotesAndBlanks( PSZ pszString)
{
         PSZ            p;


if (p)
   {
   p = pszString;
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

         CHAR           szBasePath[ _MAX_PATH];
         CHAR           szProtocolFile[ _MAX_PATH];
         CHAR           szNifFile[ _MAX_PATH];

         CHAR           szBindings[ 256];
         PSZ            pszDriverSection;

         CHAR           szDriverName[ 20];
         CHAR           szNifName[ 20];

         CHAR           szNames[ 512];
         CHAR           szDriverTitle[ 512];


do
   {
   // check parms
   if (!ppandl)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get memory for maximum count of entries
   ulDataSize = sizeof( NIFDRIVERLIST) + (sizeof( NIFDRIVERDATA) * (MAX_LANINTERFACES - 1));
   pandl = malloc( ulDataSize);
   if (!pandl)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( pandl, 0, sizeof( ulDataSize));
   pndd = pandl->andd;

   // check for location of MPTS and PROTOCOL.INI
   rc = DosSearchPath( SEARCH_IGNORENETERRS | SEARCH_ENVIRONMENT,
                       "PATH",
                       pszExecutable,
                       szBasePath,
                       sizeof( szBasePath));
   if (rc != NO_ERROR)
      break;
   strcpy( strrchr( szBasePath, '\\'), "");
   sprintf( szProtocolFile, "%s\\PROTOCOL.INI", szBasePath);


   // --- first open protocol.ini
   rc = WtkOpenInitProfile( szProtocolFile, &hinitProtman,
                            WTK_INIT_OPEN_READWRITE | WTK_INIT_OPEN_ALLOWERRORS, 0, NULL);
   if (rc != NO_ERROR)
      break;

   // query bindings
   ulResult = WtkQueryInitProfileString( hinitProtman, "TCPIP_NIF", "Bindings", NULL, szBindings, sizeof( szBindings));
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
            break;

         // get driver name
         ulResult = WtkQueryInitProfileString( hinitProtman, pszDriverSection, "DriverName", NULL, szDriverName, sizeof( szDriverName));
         if (!ulResult)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }

         // get nif name
         ulResult = WtkQueryInitProfileString( hinitProtman, "IBMLXCFG", pszDriverSection, NULL, szNifName, sizeof( szNifName));
         if (!ulResult)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }

         // get driver title from NIF file
         sprintf( szNifFile, "%s\\macs\\%s", szBasePath, szNifName);
         if (hinitNif)
            WtkCloseInitProfile( hinitNif, FALSE);
         rc = WtkOpenInitProfile( szNifFile, &hinitNif,
                                  WTK_INIT_OPEN_READWRITE | WTK_INIT_OPEN_ALLOWERRORS, 0, NULL);
         if (rc != NO_ERROR)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }

         // get driver title
         WtkQueryInitProfileString( hinitNif, NULL, NULL, NULL, szNames, sizeof( szNames));
         ulResult = WtkQueryInitProfileString( hinitNif, szNames, "Title", NULL, szDriverTitle, sizeof( szDriverTitle));
         if (!ulResult)
            {
            rc = ERROR_INVALID_DATA;
            break;
            }
         _stripQuotesAndBlanks( szDriverTitle);

         // make string limit checks
         if (strlen( szDriverName)  + 1 > sizeof( pndd->szDriverName))  rc = ERROR_INVALID_DATA;
         if (strlen( szDriverTitle) + 1 > sizeof( pndd->szDriverTitle)) rc = ERROR_INVALID_DATA;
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
   ulDataSize = sizeof( NIFDRIVERLIST) + (sizeof( NIFDRIVERDATA) * (pandl->ulInterfaces));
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

     
