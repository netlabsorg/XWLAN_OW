/****************************** Module Header *******************************
*
* Module Name: status.c
*
* Wireless LAN Monitor GUI library status module
*
* Copyright (c) WLan Project 2003
*
* $Id: status.c,v 1.13 2005-05-15 19:05:56 cla Exp $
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

#define INCL_WTK
#include <wtk.h>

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

static APIRET _getResValue( HMODULE hmodResource, ULONG ulResId, PSZ pszKey, 
                            PSZ pszBuffer, ULONG ulBuffer)
{
         APIRET         rc = NO_ERROR;
         BOOL           fEntryFound = FALSE;

         CHAR           szValue[ 64];
         PSZ            pszTag;
         PSZ            pszValue;
         PSZ            pszDelimiter;

do
   {
   // check key
   if ((!pszKey) ||
       (!pszBuffer))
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

   // check buffer len
   if (strlen( pszValue) + 1 > ulBuffer)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, pszValue);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static ULONG _getResId( HMODULE hmodResource, ULONG ulResId, PSZ pszKey)
{
         ULONG          ulResultId = RESID_ERROR;
         APIRET         rc = NO_ERROR;

         CHAR           szValue[ 16];
         ULONG          ulValue;
         PSZ            pszEndPtr;

do
   {
   // get value
   rc = _getResValue( hmodResource, ulResId, pszKey, szValue, sizeof( szValue));
   if (rc != NO_ERROR)
      break;
   
   // convert to numeric value
   ulValue = strtol( szValue, &pszEndPtr, 0);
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

BOOL LoadSignalBitmaps( HMODULE hmodResource, PSTATUSBITMAPFILELIST psbfl,
                        ULONG ulBitmapSize, ULONG ulRotation, BOOL fForceReload)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         ULONG          i;
         PSZ            pszBitmapResourceFile;
         HBITMAP        hbmp16 = NULLHANDLE;
         HBITMAP        hbmp20 = NULLHANDLE;

         PHBITMAP       phbmPreferred;
         PHBITMAP       phbmOther;

         PBYTE          pbMaxData;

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
   pbMaxData = (PBYTE)psbfl + sizeof( STATUSBITMAPFILELIST);
   for (i = 0, pszBitmapResourceFile = (PSZ)psbfl;
        ((i < STATUS_BITMAPCOUNT) && (i <= STATUS_NAMECOUNT));
        i++, pszBitmapResourceFile += _MAX_PATH)
      {

      if (pszBitmapResourceFile > pbMaxData)
         break;

      // load the bitmaps, either stored ones ... 
      if (!LoadAllSignalBitmaps( apszBitmapName[ i], hmodResource,
                                 pszBitmapResourceFile, &hbmp16, &hbmp20, FALSE))
         {
         // or default ones
         LoadAllSignalBitmaps( apszBitmapName[ i], hmodResource,
                               NULL, &hbmp16, &hbmp20, FALSE);
                               
         // delete filename of profile
         *pszBitmapResourceFile = 0;
         }

      // select preferred size
      phbmPreferred = (ulBitmapSize == 16) ? &hbmp16 : &hbmp20;
      phbmOther     = (ulBitmapSize == 16) ? &hbmp20 : &hbmp16;

      // use the preferred bitmap
      ahbmpSignalTable[ i] = *phbmPreferred;

      // rotate it
      PmhRotateBitmap( ahbmpSignalTable[ i], ulRotation);

      // discard unused bitmap
      if (*phbmOther)
         GpiDeleteBitmap( *phbmOther);
      }

   // increase use count
   DosEnterCritSec();
   if ((!ulBitmapsUseCount) || (!fForceReload))
     ulBitmapsUseCount++;
   DosExitCritSec();

   } while (FALSE);

return fResult;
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
     
// --------------------------------------------------------------------------

BOOL LoadAllSignalBitmaps(  PSZ pszBitmapName, HMODULE hmodResource, PSZ pszSourceName,
                            PHBITMAP phbmp16, PHBITMAP phbmp20, BOOL fForceSize)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         CHAR           szError[ 20];
         ULONG          ulBaseId;
         ULONG          ulResId;

         HPS            hps = WinGetPS( HWND_DESKTOP);
         HMODULE        hmodTmpResource = NULLHANDLE;

         USHORT         usSignature;
         BOOL           fReadResourceDLL = FALSE;

do
   {
   // check parms
   if (!pszBitmapName)
      break;

   // is file specified, check for type
   if ((pszSourceName) && (*pszSourceName))
      {
      rc = WtkReadFilePart( pszSourceName, 0, &usSignature, sizeof( &usSignature));
      if (rc != NO_ERROR)
         break;

      // swap bytes
      swab( (PSZ) &usSignature, (PSZ) &usSignature, sizeof( usSignature));

      switch (usSignature)
         {
         case (USHORT) 'MZ':
            // open resource DLL
            rc = DosLoadModule( szError, sizeof( szError), pszSourceName, &hmodTmpResource);
            fReadResourceDLL = TRUE;
            break;

         case (USHORT) 'BM':
         case (USHORT) 'BA':
            // read bitmap files
            break;

         default:
            // no valid file
            rc = ERROR_INVALID_DATA;
            break;
         }
      }
   else
      fReadResourceDLL = TRUE;

   // exit on error
   if (rc != NO_ERROR)
      break;

   if (fReadResourceDLL)
      {
      // get base identifier for this module
      ulBaseId = _getResId( hmodResource, IDSTR_STATUS_BASEID, IDK_IDSTR_STATUS_BASEID);
      if (ulBaseId == RESID_ERROR)
         {
         rc = ERROR_INVALID_DATA;
         break;
         }

      // get resource identifier for bitmap resource
      ulResId = _getResId( hmodResource, ulBaseId, pszBitmapName);
      if (ulResId == RESID_ERROR)
         {
         rc = ERROR_INVALID_DATA;
         break;
         }

      // load bitmaps
      if (phbmp16) *phbmp16 = GpiLoadBitmap( hps, hmodResource, ulResId, 16, 16);
      if (phbmp20) *phbmp20 = GpiLoadBitmap( hps, hmodResource, ulResId, 20, 20);
      }
   else
      {
      // load bitmaps from external resource file
      if (phbmp16) WtkLoadBitmapFromFile( hps, pszSourceName, phbmp16, 16, 16, fForceSize);
      if (phbmp20) WtkLoadBitmapFromFile( hps, pszSourceName, phbmp20, 20, 20, fForceSize);
      }

   // done
   fResult = TRUE;

   } while (FALSE);

// cleanup
WinReleasePS( hps);
return fResult;
}

// --------------------------------------------------------------------------

BOOL IsStatusBitmapInFolder( PSZ pszFolderName)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         PSZ           *ppszBitmapName;
         ULONG          i;
         CHAR           szTestName[ _MAX_PATH];


do
   {
   // check parms
   if ((!pszFolderName) ||
       (!*pszFolderName))
      break;

   for (i = 0, ppszBitmapName = apszBitmapName;
        ((i < STATUS_NAMECOUNT) && (!fResult));
        i++, ppszBitmapName++)
      {

      // append 
      rc = StatusGetBitmapFilename( *ppszBitmapName, pszFolderName,
                                    szTestName, sizeof( szTestName));
      if (rc != NO_ERROR)
         break;

      // now check if file exists
      fResult = WtkFileExists( szTestName);
      }


   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

APIRET StatusGetBitmapFilename( PSZ pszBitmapName, PSZ pszDirectory, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PSZ            pszNamePart;
         CHAR           szName[ _MAX_PATH];

do
   {
   // check parms
   if ((!pszBitmapName)  ||
       (!*pszBitmapName) ||
       (!pszBuffer)      ||
       (!ulBuflen))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init
   memset( szName, 0, sizeof( szName));

   // start with pathname
   if (pszDirectory)
      {
      if (!*pszDirectory)
         {
         rc = ERROR_INVALID_PARAMETER;
         break;
         }

      strcpy( szName, pszDirectory);
      if (*(pszDirectory + strlen( pszDirectory) - 1) != '\\')
      strcat( szName, "\\");
      }

   // check if name part given
   pszNamePart = strchr( pszBitmapName, '_');
   if (!pszNamePart)
      break;

   // now append filename from symbolic ID name
   strcat( szName, pszNamePart + 1);
   strcat( szName, FILEEXT_BMP);

   // check buffer
   if (strlen( szName) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szName);
   } while (FALSE);

return rc;
}

