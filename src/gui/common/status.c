/****************************** Module Header *******************************
*
* Module Name: status.c
*
* Wireless LAN Monitor GUI library status module
*
* Copyright (c) WLan Project 2003
*
* $Id: status.c,v 1.5 2005-01-16 14:58:40 cla Exp $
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

#define COMPILE_LOGRESOURCELOAD 0

#define INCL_ERRORS
#define INCL_DOS
#define INCL_WIN
#define INCL_GPI
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include <common.h>

// headers of drvapi lib
#include <drvapi.h>

#define __MODULE__ __APPNAME__ " Status"             // macros
#include "macros.h"

static   ULONG          ulStringsUseCount = 0;
static   ULONG          ulStringsLoaded = 0;
static   CHAR           aszStatusTable[ WLAN__MAX_STATUS][ WLAN_STATUS_STRING_MAXLEN];

static   ULONG          ulBitmapsUseCount = 0;
static   HBITMAP        ahbmpSignalTable[ WLAN__MAX_SIGNAL];
static   PSZ            apszBitmapName[] = STATUS_BITMAP_NAMELIST;

#define STATUS_BITMAPCOUNT (sizeof( ahbmpSignalTable) / sizeof( HBITMAP))
#define STATUS_NAMECOUNT   (sizeof( apszBitmapName) / sizeof( PSZ))

#define RESID_ERROR  -1

// --------------------------------------------------------------------------

static ULONG _getResId( HMODULE hmodResource, ULONG ulResId, PSZ pszKey)
{
         ULONG          ulResultId = RESID_ERROR;
         BOOL           fEntryFound = FALSE;
         APIRET         rc = NO_ERROR;

         CHAR           szValue[ 64];
         PSZ            pszTag;
         PSZ            pszValue;
         PSZ            pszDelimiter;

         ULONG          ulValue;
         PSZ            pszEndPtr;

do
   {
   // check key
   if (!pszKey)
      break;
   
   while (!fEntryFound)
      {
      // load the string
      if (!LOADSTRING( hmodResource, ulResId, szValue))
         {
         // no string found: bail out
         break;
         }

   
      // determine the resource identifier
      pszTag = szValue;
      pszDelimiter = strchr( pszTag, '=');
      if (!pszDelimiter)
         // invalid data: break;
         break;
      *pszDelimiter = 0;
      pszValue = pszDelimiter + 1;
   
      // check if entry is the desired one
      if (!stricmp( pszKey, pszTag))
         {
         fEntryFound = TRUE;
         break;
         }
       else
         {
         // entry not valid
         if (ulResId == IDSTR_STATUS_BASEID)
            // don't search further for the base entry
            break;
         else
            ulResId++;
         }
      }

   // bail out if not found
   if (!fEntryFound)
      break;

   // convert to numeric value
   ulValue = strtol( pszValue, &pszEndPtr, 0);
   if ((!pszEndPtr) || (*pszEndPtr))
      break;

   // hand over result
   ulResultId = ulValue;

   } while (FALSE);

return ulResultId;
}

// --------------------------------------------------------------------------

BOOL LoadStatusStrings( HMODULE hmodResource, ULONG ulBaseResId)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         ULONG          i;
         ULONG          ulResId;

do
   {
   // resources already loaded ?
   DosEnterCritSec();
   if (ulStringsUseCount)
       {
       // just increase count and quit with no error
       ulStringsUseCount++;
       fResult = TRUE;
       }
   DosExitCritSec();
   if (fResult)
      break;

   // initialize memory
   memset( aszStatusTable, 0, sizeof( aszStatusTable));

   // load resources
   for (i = 0, ulResId = ulBaseResId; i < WLAN__MAX_STATUS; i++, ulResId++)
      {
      if (LOADSTRING( hmodResource, ulResId, aszStatusTable[ i]))
         {
#if COMPILE_LOGRESOURCELOAD
         DPRINTF(( "%s: loading loading string 0x%04x -> %s\n", __FUNCTION__, ulResId, aszStatusTable[ i]));
#endif
         ulStringsLoaded++;
         }
      else
         {
         DPRINTF(( "%s: ERROR: loading string 0x%04x -> %s\n", __FUNCTION__, ulResId, aszStatusTable[ i]));
         break;
         }
      }

   // increase use count
   DosEnterCritSec();
   ulBitmapsUseCount++;
   DosExitCritSec();

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

BOOL LoadSignalBitmaps( HMODULE hmodResource, PSTATUSBITMAPFILELIST psbfl, ULONG ulBitmapSize, BOOL fForceReload)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         HPS            hps = WinGetPS( HWND_DESKTOP);
         ULONG          i;
         ULONG          ulResId;

         CHAR           szError[ 20];
         HMODULE        hmod;

         HMODULE        hmodBitmapResource = NULLHANDLE;
         PSZ            pszBitmapResourceFile;
         ULONG          ulBaseId;

do
   {

   // resources already loaded ?
   DosEnterCritSec();
   if ((ulBitmapsUseCount) && (!fForceReload))
       {
       // just increase count and quit with no error
       ulBitmapsUseCount++;
       fResult = TRUE;
       }
   DosExitCritSec();
   if (fResult)
      break;

   // unload loaded icons
   if (fForceReload)
      for (i = 0; i < STATUS_BITMAPCOUNT; i++)
         {
         if (ahbmpSignalTable[ i])
            GpiDeleteBitmap( ahbmpSignalTable[ i]);
         } 

   // initialize memory
   memset( ahbmpSignalTable, 0, sizeof( ahbmpSignalTable));

   // if no force bitmap size given, use the system icon size
   if (!ulBitmapSize)
      ulBitmapSize = WinQuerySysValue( HWND_DESKTOP, SV_CXICON) / 2;

   // load resources
   for (i = 0; ((i < STATUS_BITMAPCOUNT) && (i <= STATUS_NAMECOUNT)); i++)
      {
      // determine name of external file
      hmodBitmapResource    = NULLHANDLE;
      hmod                  = hmodResource; // use default module as default
      pszBitmapResourceFile = (psbfl) ? (PSZ)psbfl + i : NULL;

      // check if resource file
      if ((pszBitmapResourceFile) && (*pszBitmapResourceFile))
         {
         // load this module
         rc = DosLoadModule( szError, sizeof( szError), pszBitmapResourceFile, &hmodBitmapResource);
         if (rc != NO_ERROR) 
            break;
   
         // use it for loading the bitmap
         hmod = hmodBitmapResource;
         }

      // get base identifier for this module
      ulBaseId = _getResId( hmod, IDSTR_STATUS_BASEID, IDK_IDSTR_STATUS_BASEID);
      if (ulBaseId == RESID_ERROR)
         break;

      // search entry for this bitmap
      ulResId = _getResId( hmod, ulBaseId, apszBitmapName[ i]);
      if (ulResId == RESID_ERROR)
         break;

      // load the bitmap
      ahbmpSignalTable[ i] = GpiLoadBitmap( hps, hmod, ulResId, ulBitmapSize, ulBitmapSize);

      if (ahbmpSignalTable[ i])
         {
#if COMPILE_LOGRESOURCELOAD
         DPRINTF(( "%s: loading bmp 0x%04x -> 0x%08x\n", __FUNCTION__, ulResId, ahbmpSignalTable[ i]));
#endif
         }
      else
         {
         DPRINTF(( "%s: ERROR: loading bmp 0x%04x -> 0x%08x\n", __FUNCTION__, ulResId, ahbmpSignalTable[ i]));
         break;
         }

      // free specific module again
      if (hmodBitmapResource)
         DosFreeModule( hmodBitmapResource);
      }

   // increase use count
   DosEnterCritSec();
   if ((!ulBitmapsUseCount) || (!fForceReload))
     ulBitmapsUseCount++;
   DosExitCritSec();

   } while (FALSE);

// cleanup
WinReleasePS( hps);

return rc;
}
// --------------------------------------------------------------------------

PSZ GetStatusString( ULONG ulStatus)
{
         PSZ            pszResult = "***e rror: string not found ***";
if (ulStatus < ulStringsLoaded)
    pszResult = aszStatusTable[ ulStatus];

// DPRINTF(( "%s: %u/%u requested, returning %s\n", __FUNCTION__, ulStatus, ulStringsLoaded, pszResult));

return pszResult;
}

// --------------------------------------------------------------------------

HBITMAP GetSignalBitmap( ULONG ulStatus)
{
         HBITMAP        hbmpResult = NULLHANDLE;

if (ulStatus < STATUS_BITMAPCOUNT)
    hbmpResult = ahbmpSignalTable[ ulStatus];

return hbmpResult;

}

// --------------------------------------------------------------------------

VOID ReleaseStatusResources( VOID)
{

         ULONG          i;

DosEnterCritSec();

if (ulBitmapsUseCount)
   {
   // decrease use count
   ulBitmapsUseCount--;

   if (!ulBitmapsUseCount)
      {
      // if not longer used, destroy bitmaps
      for (i = 0; i < STATUS_BITMAPCOUNT; i++)
         {
         if (ahbmpSignalTable[ i])
            GpiDeleteBitmap( ahbmpSignalTable[ i]);
         }
      }
   }

DosExitCritSec();

return;
}
     
