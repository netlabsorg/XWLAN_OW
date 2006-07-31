/*****************Module Header *******************************
*
* Module Name: browser.c
*
* Wireless LAN Monitor GUI web browser module
*
* Copyright (c) WLan Project 2003
*
* $Id: browser.c,v 1.2 2006-07-31 20:00:14 cla Exp $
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

#define INCL_ERRORS
#define INCL_DOS
#define INCL_WIN
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define INCL_WTK
#include <wtk.h>

// define INI application used by this module
#define INI_APPNAME "WPURLDEFAULTSETTINGS"

// headers of this dir
#include <common.h>

#define __MODULE__ __APPNAME__ " Web Browser"    // macros
#include "macros.h"

#define KEY_EXENAME     "DefaultBrowserExe"
#define KEY_DEFPARMS    "DefaultParameters"
#define KEY_WORKINGDIR  "DefaultWorkingDir"

typedef struct _DEFBROWSER {
  CHAR           szExeName[ _MAX_PATH];
  CHAR           szParms[ _MAX_PATH];
  CHAR           szWorkingDir[ _MAX_PATH];
  ULONG          ulWorkingDrive;
} DEFBROWSER, *PDEFBROWSER;

// --------------------------------------------------------------------------

static BOOL _readDefaultBrowserSettings( PDEFBROWSER pdb)
{
         BOOL           fResult = FALSE;
         CHAR           chWorkingDrive;

do
   {
   // check parms
   if (!pdb)
      break;

   // init
   memset( pdb, 0, sizeof( DEFBROWSER));

   // read default settings
   if (!READINITSTRING( KEY_EXENAME,    pdb->szExeName))
      break;
   if (!READINITSTRING( KEY_DEFPARMS,   pdb->szParms))
      break;
   if (!READINITSTRING( KEY_WORKINGDIR, pdb->szWorkingDir))
      break;

   // determine working drive  - 0 = unknown; 1 = A:, 2 = B: etc
   if (pdb->szWorkingDir[ 1] != ':')
      break;
   chWorkingDrive = toupper( pdb->szWorkingDir[ 0]);
   if ((chWorkingDrive < 'A') || (chWorkingDrive > 'Z'))
      break;
   pdb->ulWorkingDrive = chWorkingDrive - 'A' + 1;

   fResult = TRUE;

   } while (FALSE);

return fResult;
}
// --------------------------------------------------------------------------

BOOL IsDefaultBrowserConfigured( VOID)
{
         DEFBROWSER     db;

return _readDefaultBrowserSettings( &db);
}

// --------------------------------------------------------------------------

BOOL LaunchDefaultBrowser( PSZ pszUrl)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         DEFBROWSER     db;

         ULONG          ulDirLen;
         ULONG          ulCurrentDrive;
         ULONG          ulDriveMap;
         CHAR           szCurrentDir[ _MAX_PATH];
         BOOL           fWorkingDirSet = FALSE;

         STARTDATA      stdata;
         ULONG          ulSession;
         PID            pid;

do
   {
   // read settings
   if (!_readDefaultBrowserSettings( &db))
      break;

   if ((pszUrl) && (*pszUrl))
      {
      // check buffer len
      if ((strlen( db.szParms) + strlen( pszUrl) + 2) > sizeof( db.szParms))
         break;

      // add url
      strcat( db.szParms, " ");
      strcat( db.szParms, pszUrl);
      }

   // determine target drive - 1 is A:, 2 is B: etc

   // save 
   // - current drive
   // - current directory of target drive
   rc = DosQueryCurrentDisk( &ulCurrentDrive, &ulDriveMap);
   if (rc != NO_ERROR)
      break;

   sprintf( szCurrentDir, "%c:\\", db.ulWorkingDrive + 'A' - 1);
   ulDirLen = sizeof( szCurrentDir) - 3;
   rc = DosQueryCurrentDir( db.ulWorkingDrive, &szCurrentDir[ 3], &ulDirLen);
   if (rc != NO_ERROR)
      break;

   // set working drive and director
   DosSetDefaultDisk( db.ulWorkingDrive);
   DosSetCurrentDir( db.szWorkingDir);
   fWorkingDirSet = TRUE;

   // launch browser - ignore error
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length     = sizeof( stdata);
   stdata.PgmName    = db.szExeName;
   stdata.PgmInputs  = db.szParms;
   stdata.InheritOpt = SSF_INHERTOPT_PARENT;
   DosStartSession( &stdata, &ulSession, &pid);
   if ((rc != NO_ERROR) && (rc != ERROR_SMG_START_IN_BACKGROUND))
      break;

   fResult = TRUE;

   } while (FALSE);

// cleanup
if (fWorkingDirSet)
   {
   DosSetCurrentDir( szCurrentDir);
   DosSetDefaultDisk( ulCurrentDrive);
   }
return fResult;
}

