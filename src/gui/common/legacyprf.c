/****************************** Module Header *******************************
*
* Module Name: legacyprf.c
*
* Wireless LAN Monitor GUI library profile module
*
* Copyright (c) WLan Project 2003
*
* $Id: legacyprf.c,v 1.6 2004-07-18 18:06:57 cla Exp $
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
#define INI_APPNAME              "WifiState"

// headers of GUI lib
#include <common.h>

#define __MODULE__ __APPNAME__ " Legacy Profile"            // macros
#include "macros.h"

// keys for profile storage
#define INI_KEYNAME_PROFILENAME    "Profile"
#define INI_KEYNAME_ENCDATA        "EncData"
#define INI_KEYNAME_CONNDATA       "ConnData"
#define INI_KEYNAME_CONFIGDATA     "ConfigData"
#define INI_KEYNAME_TCPCFGDATA     "TcpCfgData"

// --------------------------------------------------------------------------

APIRET LoadLegacyProfile( ULONG ulProfileID, PLEGACYPRFDATA plpd)
{
         APIRET         rc = NO_ERROR;

do
   {
   // exit if no profile active
   if (!ulProfileID)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init all vars to defaults
   memset( plpd, 0, sizeof( LEGACYPRFDATA));
   plpd->ed.usEncType     = WLAN_ENC_DISABLED;
   plpd->ed.usTransmitKey = 1;
   plpd->cd.usConnType    = WLAN_STATIONMODE_BSS;

   // load all data
   if (!READINDEXEDINITDATA( INI_KEYNAME_PROFILENAME,  ulProfileID, plpd->nd))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   READINDEXEDINITDATA( INI_KEYNAME_ENCDATA,      ulProfileID, plpd->ed);
   READINDEXEDINITDATA( INI_KEYNAME_CONNDATA,     ulProfileID, plpd->cd);
   READINDEXEDINITDATA( INI_KEYNAME_CONFIGDATA,   ulProfileID, plpd->cfgd);

   // special for TCP/IP data: reset addresses to "nothing"
   if (!READINDEXEDINITDATA( INI_KEYNAME_TCPCFGDATA,   ulProfileID, plpd->tcd))
      {
      plpd->tcd.ulIpAddress = -1;
      plpd->tcd.ulNetmask   = -1;
      }

   // overwrite some values (currently not yet used by the driver)
   plpd->ed.usExcludeUnencrypted = 1; // preset the ExcludeUnencrypted flag
   plpd->ed.usAuthType = 0x0003;      // preset the Authentication type to any

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET LoadExtLegacyProfile( PSZ pszFilename, PLEGACYPRFDATA plpd)
{
         APIRET         rc = NO_ERROR;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];
         LEGACYPRFDATA  lpd;

do
   {
   // exit if no profile active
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

   // init all vars to defaults
   memset( plpd, 0, sizeof( LEGACYPRFDATA));
   plpd->ed.usEncType     = WLAN_ENC_DISABLED;
   plpd->ed.usTransmitKey = 1;
   plpd->cd.usConnType    = WLAN_STATIONMODE_BSS;

   // import all data
   if (!READEXTINITDATA( hini, INI_KEYNAME_PROFILENAME, lpd.nd))
      {
      rc = LASTERROR;
      break;
      }
   if (!READEXTINITDATA( hini, INI_KEYNAME_ENCDATA, lpd.ed))
      {
      rc = LASTERROR;
      break;
      }
   if (!READEXTINITDATA( hini, INI_KEYNAME_CONNDATA, lpd.cd))
      {
      rc = LASTERROR;
      break;
      }
   if (!READEXTINITDATA( hini, INI_KEYNAME_CONFIGDATA, lpd.cfgd))
      {
      rc = LASTERROR;
      break;
      }
   if (!READEXTINITDATA( hini, INI_KEYNAME_TCPCFGDATA, lpd.tcd))
      {
      rc = LASTERROR;
      break;
      }

   // hand over data
   memcpy( plpd, &lpd, sizeof( LEGACYPRFDATA));

   // overwrite some values (currently not yet used by the driver)
   plpd->ed.usExcludeUnencrypted = 1; // preset the ExcludeUnencrypted flag
   plpd->ed.usAuthType = 0x0003;      // preset the Authentication type to any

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

APIRET LoadLegacyProfileName( ULONG ulProfileID, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         NAMEDATA       nd;

do
   {
   // exit if no profile active
   if (!ulProfileID)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init all vars to defaults
   memset( &nd, 0, sizeof( NAMEDATA));

   // load name data
   if (!READINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, ulProfileID, nd))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // check if buffer fits
   if (strlen( nd.szProfileName) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, nd.szProfileName);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET SaveLegacyProfile( ULONG ulProfileID, PLEGACYPRFDATA plpd)
{
         APIRET         rc = NO_ERROR;

do
   {
   // exit if no profile active
   if (!ulProfileID)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // save all data
   WRITEINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, ulProfileID, plpd->nd);
   WRITEINDEXEDINITDATA( INI_KEYNAME_ENCDATA,     ulProfileID, plpd->ed);
   WRITEINDEXEDINITDATA( INI_KEYNAME_CONNDATA,    ulProfileID, plpd->cd);
   WRITEINDEXEDINITDATA( INI_KEYNAME_CONFIGDATA,  ulProfileID, plpd->cfgd);

   WRITEINDEXEDINITDATA( INI_KEYNAME_TCPCFGDATA,  ulProfileID, plpd->tcd);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET DeleteLegacyProfile( ULONG ulProfileID)
{
         APIRET         rc = NO_ERROR;

do
   {
   // exit if no profile active
   if (!ulProfileID)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // delete all data
   DELETEINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, ulProfileID, plpd->nd);
   DELETEINDEXEDINITDATA( INI_KEYNAME_ENCDATA,     ulProfileID, plpd->ed);
   DELETEINDEXEDINITDATA( INI_KEYNAME_CONNDATA,    ulProfileID, plpd->cd);
   DELETEINDEXEDINITDATA( INI_KEYNAME_CONFIGDATA,  ulProfileID, plpd->cfgd);
   DELETEINDEXEDINITDATA( INI_KEYNAME_TCPCFGDATA,  ulProfileID, plpd->tcd);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

BOOL IsLegacyProfileAvailable( ULONG ulProfileID)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          i;
         NAMEDATA       nd;

do
   {
   if (ulProfileID)
      fResult = READINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, ulProfileID, nd);
   else
      {
      if (READINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, 1, nd))
         {
         fResult = TRUE;
         break;
         }
      if (READINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, 2, nd))
         {
         fResult = TRUE;
         break;
         }
      if (READINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, 3, nd))
         {
         fResult = TRUE;
         break;
         }
      if (READINDEXEDINITDATA( INI_KEYNAME_PROFILENAME, 4, nd))
         {
         fResult = TRUE;
         break;
         }
      }

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

APIRET ExportLegacyProfile( ULONG ulProfileID, PSZ pszFilename)
{
         APIRET         rc = NO_ERROR;
         LEGACYPRFDATA  lpd;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];

do
   {
   // exit if no profile active
   if ((!ulProfileID) ||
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

   // export all data
   if (!EXPORTINDEXEDINITDATA( hini, INI_KEYNAME_PROFILENAME, ulProfileID, lpd.nd))
      {
      rc = LASTERROR;
      break;
      }
   if (!EXPORTINDEXEDINITDATA( hini, INI_KEYNAME_ENCDATA,     ulProfileID, lpd.ed))
      {
      rc = LASTERROR;
      break;
      }
   if (!EXPORTINDEXEDINITDATA( hini, INI_KEYNAME_CONNDATA,    ulProfileID, lpd.cd))
      {
      rc = LASTERROR;
      break;
      }
   if (!EXPORTINDEXEDINITDATA( hini, INI_KEYNAME_CONFIGDATA,  ulProfileID, lpd.cfgd))
      {
      rc = LASTERROR;
      break;
      }
   if (!EXPORTINDEXEDINITDATA( hini, INI_KEYNAME_TCPCFGDATA,  ulProfileID, lpd.tcd))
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

APIRET ImportLegacyProfile( ULONG ulProfileID, PSZ pszFilename)
{
         APIRET         rc = NO_ERROR;
         LEGACYPRFDATA  lpd;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];

do
   {
   // exit if no profile active
   if ((!ulProfileID) ||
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

   // import all data
   if (!IMPORTINDEXEDINITDATA( hini, INI_KEYNAME_PROFILENAME, ulProfileID, lpd.nd))
      {
      rc = LASTERROR;
      break;
      }
   if (!IMPORTINDEXEDINITDATA( hini, INI_KEYNAME_ENCDATA,     ulProfileID, lpd.ed))
      {
      rc = LASTERROR;
      break;
      }
   if (!IMPORTINDEXEDINITDATA( hini, INI_KEYNAME_CONNDATA,    ulProfileID, lpd.cd))
      {
      rc = LASTERROR;
      break;
      }
   if (!IMPORTINDEXEDINITDATA( hini, INI_KEYNAME_CONFIGDATA,  ulProfileID, lpd.cfgd))
      {
      rc = LASTERROR;
      break;
      }
   if (!IMPORTINDEXEDINITDATA( hini, INI_KEYNAME_TCPCFGDATA,  ulProfileID, lpd.tcd))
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

BOOL IsLegacyProfileFile( PSZ pszFilename)
{
         BOOL           fResult = FALSE;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];
         ULONG          ulSize;

do
   {
   // exit if no profile active
   if ((!pszFilename) ||
       (!*pszFilename))
      break;

   // open specified file
   strcpy( szTempName, pszFilename);
   hini = PrfOpenProfile( CURRENTHAB, szTempName);
   if (!hini)
      break;

   // anything stored with legacy application key ?
   ulSize = EXTINITDATASIZE( hini, INI_KEYNAME_PROFILENAME);
   fResult = (ulSize > 0);

   } while (FALSE);

// cleanup
if (hini)
   {
   PrfCloseProfile( hini);
   DosMove( pszFilename, pszFilename); // preserve case of filename
   }

return fResult;
}

