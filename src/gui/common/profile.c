/****************************** Module Header *******************************
*
* Module Name: profile.c
*
* Wireless LAN Monitor GUI library profile module
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.c,v 1.3 2004-07-11 13:54:02 cla Exp $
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
#define INCL_WIN
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define INCL_WTK
#include <wtk.h>

// headers of drvapi lib
#include <drvapi.h>

// headers of GUI lib
#include <common.h>

#define __MODULE__ __APPNAME__ " Profile"            // macros
#include "macros.h"

// --------------------------------------------------------------------------

APIRET LoadProfile( PSZ pszProfileName, PPROFILEDATA ppd)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulVersionNumber;

do
   {
   // check parms
   if ((!pszProfileName)  ||
       (!*pszProfileName) ||
       (!ppd))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init all vars to defaults
   memset( ppd, 0, sizeof( PROFILEDATA));
   ppd->ulVersion        = VERSION_PROFILEDATA;
   ppd->ed.usEncType     = WLAN_ENC_DISABLED;
   ppd->ed.usTransmitKey = 1;
   ppd->cd.usConnType    = WLAN_STATIONMODE_BSS;

   // check version number
   if (!READINITDATA( pszProfileName, ulVersionNumber))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }
   // load data if version number matches
   if (VERSION_PROFILEDATA == ulVersionNumber);
      {
      // load 
      if (!READINITDATA( pszProfileName, ppd))
         {
         rc = ERROR_FILE_NOT_FOUND;
         break;
         }
      }

   // overwrite some values (currently not yet used by the driver)
   ppd->ed.usExcludeUnencrypted = 1; // preset the ExcludeUnencrypted flag
   ppd->ed.usAuthType = 0x0003;      // preset the Authentication type to any

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET SaveProfile( PSZ pszProfileName, PPROFILEDATA ppd)
{
         APIRET         rc = NO_ERROR;

do
   {
   // check parms
   if ((!pszProfileName)  ||
       (!*pszProfileName) ||
       (!ppd))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // save data
   if (!WRITEINITDATA( pszProfileName, ppd))
      {
      rc = LASTERROR;
      break;
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET DeleteProfile(  PSZ pszProfileName)
{
         APIRET         rc = NO_ERROR;

do
   {
   // exit if no profile active
   if ((!pszProfileName)  ||
       (!*pszProfileName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // delete all data
   DELETEINITDATA( pszProfileName, NULL);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

BOOL IsProfileAvailable( PSZ pszProfileName)
{
         BOOL           fResult = FALSE;

return (INITDATASIZE( pszProfileName) > 0);
}

// --------------------------------------------------------------------------

APIRET ExportProfile( PSZ pszProfileName, PSZ pszFilename)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA    pd;
         HINI           hini = NULLHANDLE;
         CHAR           szNameBackup[ _MAX_PATH];

do
   {
   // check parms
   if ((!pszProfileName)  ||
       (!*pszProfileName) ||
       (!pszFilename))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // open specified file
   strcpy( szNameBackup, pszFilename);
   hini = PrfOpenProfile( CURRENTHAB, pszFilename);

   if (!hini)
      {
      rc = LASTERROR;
      break;
      }

   // export all data
   if (!EXPORTINITDATA( hini, pszProfileName, pd))
      {
      rc = LASTERROR;
      break;
      }

   } while (FALSE);

// cleanup
if (hini)
   {
   PrfCloseProfile( hini);
   DosMove( szNameBackup, szNameBackup); // preserve case of filename
   }
return rc;
}

// --------------------------------------------------------------------------

APIRET ImportProfile( PSZ pszProfileName, PSZ pszFilename)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA    pd;
         HINI           hini = NULLHANDLE;
         CHAR           szNameBackup[ _MAX_PATH];
         ULONG          ulVersionNumber;

do
   {
   // check parms
   if ((!pszProfileName)  ||
       (!*pszProfileName) ||
       (!pszFilename))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // open specified file
   strcpy( szNameBackup, pszFilename);
   hini = PrfOpenProfile( CURRENTHAB, pszFilename);
   if (!hini)
      {
      rc = LASTERROR;
      break;
      }

   // check version number
   if (!READEXTINITDATA( hini, pszProfileName, ulVersionNumber))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   if (READEXTINITDATA( hini, pszProfileName, pd))
      {
      rc = LASTERROR;
      break;
      }

   if (!WRITEINITDATA( pszProfileName, pd))
      {
      rc = LASTERROR;
      break;
      }

   } while (FALSE);

// cleanup
if (hini)
   {
   PrfCloseProfile( hini);
   DosMove( szNameBackup, szNameBackup); // preserve case of filename
   }
return rc;
}

