/****************************** Module Header *******************************
*
* Module Name: profile.c
*
* Wireless LAN Monitor GUI library profile module
*
* Copyright (c) WLan Project 2003
*
* $Id: profile1000.c,v 1.1 2005-11-29 20:56:54 cla Exp $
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

// define INI application used by this module
#define INI_APPNAME "Wireless LAN Monitor:Profiles"

// headers of GUI lib
#include <common.h>
#include <profile1000.h>

#define __MODULE__ __APPNAME__ " Profile1000"            // macros
#include "macros.h"

// --------------------------------------------------------------------------

APIRET LoadProfile1000( PSZ pszProfileName, PPROFILEDATA_1000 ppd1000)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulVersionNumber;

do
   {
   // check parms
   if (!ppd1000)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // if no profilename given, report error
   if ((!pszProfileName) ||
       (!*pszProfileName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init all vars to defaults
   memset( ppd1000, 0, sizeof( PROFILEDATA_1000));
   ppd1000->ulVersion        = VERSION_PROFILEDATA_1000;
   ppd1000->ed1000.usEncType     = WLAN_ENC_DISABLED;
   ppd1000->ed1000.usTransmitKey = 1;
   ppd1000->cd1000.usConnType    = WLAN_STATIONMODE_BSS;

   // check version number
   if (!READINITDATA( pszProfileName, ulVersionNumber))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }
   // load data if version number matches
   if (VERSION_PROFILEDATA_1000 == ulVersionNumber);
      {
      // load
      if (!READINITDATAPV( pszProfileName, ppd1000, sizeof( PROFILEDATA_1000)))
         {
         rc = ERROR_FILE_NOT_FOUND;
         break;
         }
      }

   } while (FALSE);

if (ppd1000)
   {
   // overwrite some values (currently not yet used by genprism)
   ppd1000->ed1000.usExcludeUnencrypted = WLAN_FILTER_EXCLUDEUNENC;
   ppd1000->ed1000.usAuthType           = WLAN_AUTHMODE_ANY;
   }
return rc;
}

// --------------------------------------------------------------------------

APIRET SaveProfile1000( PSZ pszProfileName, PPROFILEDATA_1000 ppd1000)
{
         APIRET         rc = NO_ERROR;

do
   {
   // check parms
   if ((!pszProfileName)  ||
       (!*pszProfileName) ||
       (!ppd1000))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // patch number (for new profiles)
   ppd1000->ulVersion = VERSION_PROFILEDATA_1000;

   // overwrite some values (currently not yet used by genprism)
   ppd1000->ed1000.usExcludeUnencrypted = WLAN_FILTER_EXCLUDEUNENC;
   ppd1000->ed1000.usAuthType           = WLAN_AUTHMODE_ANY;

   // save data
   if (!WRITEINITDATAP( pszProfileName, ppd1000, sizeof( PROFILEDATA_1000)))
      {
      rc = LASTERROR;
      break;
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET DeleteProfile1000( PSZ pszProfileName)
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

BOOL IsProfileAvailable1000( PSZ pszProfileName)
{
         BOOL           fResult = FALSE;

return (INITDATASIZE( pszProfileName) > 0);
}

// --------------------------------------------------------------------------

APIRET ExportProfile1000( PSZ pszProfileName, PSZ pszFilename)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA_1000 pd;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];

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
   strcpy( szTempName, pszFilename);
   hini = PrfOpenProfile( CURRENTHAB, szTempName);
   if (!hini)
      {
      rc = LASTERROR;
      break;
      }

   // make sure to delete all previously exported profiles within this file
   WRITEEXTINITDATA( hini, NULL, pd);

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
   DosMove( pszFilename, pszFilename); // preserve case of filename
   }
return rc;
}

// --------------------------------------------------------------------------

APIRET ImportProfile1000( PSZ pszFilename, PSZ pszBuffer, ULONG ulBufLen)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA_1000 pd1000;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 2];
         ULONG          ulVersionNumber;

do
   {
   // check parms
   if ((!pszFilename) ||
       (!*pszFilename))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // open specified file
   strcpy( szTempName, pszFilename);
   hini = PrfOpenProfile( CURRENTHAB, szTempName);
   if (!hini)
      {
      rc = LASTERROR;
      break;
      }

   // read profile name
   if (!READEXTINITDATAP( hini, NULL, szProfileName, sizeof( szProfileName)))
      {
      rc = ERROR_INVALID_DATA;
      break;
      }

   // check version number
   if (!READEXTINITDATA( hini, szProfileName, ulVersionNumber))
      {
      rc = ERROR_INVALID_DATA;
      break;
      }

   if (!READEXTINITDATA( hini, szProfileName, pd1000))
      {
      rc = LASTERROR;
      break;
      }

   // check for unique profile name
   // GetUniqueProfileName1000( &pd1000);

   // check buffer
   if (strlen( pd1000.nd1000.szProfileName) + 1 > ulBufLen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   strcpy( pszBuffer, pd1000.nd1000.szProfileName);

   if (!WRITEINITDATA( pd1000.nd1000.szProfileName, pd1000))
      {
      rc = LASTERROR;
      break;
      }

   } while (FALSE);

// cleanup
if (hini)
   {
   PrfCloseProfile( hini);
   DosMove( pszFilename, pszFilename); // preserve case of filename
   }
return rc;
}

