/****************************** Module Header *******************************
*
* Module Name: profile.c
*
* Wireless LAN Monitor GUI library profile module
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.c,v 1.7 2004-11-03 17:21:47 cla Exp $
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

// define INI application used by this module
#define INI_APPNAME "Wireless LAN Monitor:Profiles"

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
   if (!ppd)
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

   // if no profilename given, return "built-in" profile 
   // to detect a hospot with DHCP
   if ((!pszProfileName) ||
       (!*pszProfileName))
      {
      memset( &ppd->tcd, 0, sizeof( ppd->tcd));
      ppd->tcd.ulCfgType = WLAN_TCPCFG_DHCP;
      break;
      }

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
      if (!READINITDATAP( pszProfileName, ppd, sizeof( PROFILEDATA)))
         {
         rc = ERROR_FILE_NOT_FOUND;
         break;
         }
      }


   } while (FALSE);


if (ppd)
   {
   // overwrite some values (currently not yet used by the driver)
   ppd->ed.usExcludeUnencrypted = 1; // preset the ExcludeUnencrypted flag
   ppd->ed.usAuthType = 0x0003;      // preset the Authentication type to any
   }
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

   // patch number (for new profiles)
   ppd->ulVersion = VERSION_PROFILEDATA;

   // overwrite some values (currently not yet used by the driver)
   ppd->ed.usExcludeUnencrypted = 1; // preset the ExcludeUnencrypted flag
   ppd->ed.usAuthType = 0x0003;      // preset the Authentication type to any

   // save data
   if (!WRITEINITDATAP( pszProfileName, ppd, sizeof( PROFILEDATA)))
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

static int _Optlink _comparevalues ( const void *pvalueKey, const void *pvalueElement)
{
return stricmp( (PSZ)pvalueKey, (PSZ)pvalueElement);
}

APIRET GetProfileList( PSZ pszBuffer, PULONG pulBuflen)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         ULONG          ulSize;

         PSZ            pszItem;
         PSZ            pszSortItem;

         ULONG          ulItemCount = 0;
         ULONG          ulItemMaxSize = 0;
         ULONG          ulListSize;
         PVOID          pvList = NULL;

do
   {
   // check parms
   if (!pulBuflen)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get size of list
   ulSize = INITDATASIZE( NULL);

   // we are done if only size requested
   if (!pszBuffer)
      {
      *pulBuflen = ulSize;
      break;
      }

   // check buffer size
   if (ulSize > *pulBuflen)
      {
      rc = ERROR_MORE_DATA;
      break;
      }

   // read the data
   if (!READINITDATAP( NULL, pszBuffer, *pulBuflen))
      {
      rc = LASTERROR;
      break;
      }

   // count list items
   pszItem = pszBuffer;
   ulItemCount = 0;
   while (*pszItem)
      {
      ulItemCount++;
      ulItemMaxSize = MAX( ulItemMaxSize, strlen( pszItem) + 1);
      pszItem = NEXTSTR( pszItem);
      }

   // now create a sort list
   ulListSize = ulItemMaxSize * ulItemCount;
   pvList = malloc( ulListSize);
   if (!pvList)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // copy items to sort list
   pszSortItem = pvList;
   pszItem = pszBuffer;
   for (i = 0; i < ulItemCount; i++)
      {
      strcpy( pszSortItem, pszItem);
      pszSortItem += ulItemMaxSize;
      pszItem = NEXTSTR( pszItem);
      }

   // sort list
   qsort( (PSZ) pvList, (UINT) ulItemCount, (UINT) ulItemMaxSize, _comparevalues);

   // copy items back to buffer
   pszSortItem = pvList;
   pszItem = pszBuffer;
   for (i = 0; i < ulItemCount; i++)
      {
      strcpy( pszItem, pszSortItem);
      pszSortItem += ulItemMaxSize;
      pszItem = NEXTSTR( pszItem);
      }

   } while (FALSE);

// cleanup
if (pvList) free( pvList);
return rc;
}


// --------------------------------------------------------------------------

APIRET ExportProfile( PSZ pszProfileName, PSZ pszFilename)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA    pd;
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

APIRET ImportProfile( PSZ pszFilename, PSZ pszBuffer, ULONG ulBufLen)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA    pd;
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

   if (!READEXTINITDATA( hini, szProfileName, pd))
      {
      rc = LASTERROR;
      break;
      }

   // check for unique profile name
   GetUniqueProfileName( &pd);

   // check buffer
   if (strlen( pd.nd.szProfileName) + 1 > ulBufLen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   strcpy( pszBuffer, pd.nd.szProfileName);

   if (!WRITEINITDATA( pd.nd.szProfileName, pd))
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

APIRET GetUniqueProfileName( PPROFILEDATA ppd)
{
         APIRET         rc = NO_ERROR;
         ULONG          i = 0;
         BOOL           f;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];

do
   {
   // check parms
   if (!ppd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // if profile does not exist, everything is fine
   if (!IsProfileAvailable( ppd->nd.szProfileName))
      break;

   // generate new name
   i = 0;
   while (TRUE)
      {
      i++;
      sprintf( szProfileName, "%s:%u", ppd->nd.szProfileName, i);
      if (!IsProfileAvailable( szProfileName))
         break;
      }

   // hand over new name
   strcpy( ppd->nd.szProfileName, szProfileName);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET ConvertLegacyProfile( PPROFILEDATA ppd, PLEGACYPRFDATA plpd)
{
         APIRET         rc = NO_ERROR;

do
   {
   // check parms
   if ((!ppd) ||
       (!plpd))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init all vars to defaults
   memset( ppd, 0, sizeof( PROFILEDATA));
   ppd->ulVersion        = VERSION_PROFILEDATA;

#define DATACOPY(data) memcpy( &ppd->data, &plpd->data, sizeof( plpd->data))

   DATACOPY( nd);
   DATACOPY( ed);
   DATACOPY( cd);
   DATACOPY( cfgd);
   DATACOPY( tcd);

   } while (FALSE);

return rc;
}

