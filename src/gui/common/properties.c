/*****************Module Header *******************************
*
* Module Name: properties.c
*
* Wireless LAN Monitor GUI library properties module
*
* Copyright (c) WLan Project 2003
*
* $Id: properties.c,v 1.2 2004-10-31 20:39:31 cla Exp $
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

// headers of this dir
#include <common.h>

#include <client.h>
#include <properties.h>

// #definitions for INI settings
#define INI_KEYNAME_PROPERTIESDATA         "PropertiesData"
#define INI_KEYNAME_PROFILEPATH            "ProfilePath"

// --------------------------------------------------------------------------

typedef struct _PROPERTIESDATA_1002 {
         ULONG          ulVersion;
         BOOL           fEnableProfileErrorBeep;
         BOOL           fEnableConfigErrorBeep;
         BOOL           fEnableRadio;
         BOOL           fScanProfilesOnStartup;
         BOOL           fScanProfilesOnReinsertion;
         ULONG          ulScanIntervalSeconds;
         ULONG          ulScanRetries;
         ULONG          ulEnableRadioOnStartup;
         ULONG          ulActionMB1DBL;
         ULONG          ulIpInterface;
         CHAR           szDriverName[ 16];
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
} PROPERTIESDATA_1002, *PPROPERTIESDATA_1002;

// --------------------------------------------------------------------------

BOOL ReadProperties( PPROPERTIESACCESSDATA ppad)
{
         BOOL           fResult = FALSE;
         PPROPERTIESDATA ppd;
         PROPERTIESDATA pdTmp;
         ULONG          ulVersion;
         ULONG          ulSize;

do
   {
   // check parm
   if (!ppad)
      break;
   ppd = &ppad->pd;

   // initialize target data
   memset( ppd, 0, sizeof( PROPERTIESDATA));

   // read properties version and size
   if (!READINITDATA( INI_KEYNAME_PROPERTIESDATA,  ulVersion))
      ulVersion = VERSION_PROPERTIESDATA;
   ulSize = INITDATASIZE( INI_KEYNAME_PROPERTIESDATA);

   // read version dependant part
   if ((ulVersion == VERSION_PROPERTIESDATA) && (ulSize == sizeof( PROPERTIESDATA)))
      fResult = READINITDATAP( INI_KEYNAME_PROPERTIESDATA, ppd, sizeof( PROPERTIESDATA));
   else
   if ((ulVersion == 0x1002) && (ulSize == sizeof( PROPERTIESDATA_1002)))
      {
      // adapt to
      fResult = READINITDATAP( INI_KEYNAME_PROPERTIESDATA, ppd, sizeof( PROPERTIESDATA_1002));
      READINITSTRING( INI_KEYNAME_PROFILEPATH,  ppd->szProfilePath);
      }
   else
      {
      // store defaults, if no data found
      ppd->fEnableRadio               = DEFAULT_ENABLERADIO;
      ppd->fScanProfilesOnStartup     = DEFAULT_SCANONSTARTUP;
      ppd->fScanProfilesOnReinsertion = DEFAULT_SCANONREINSERT;
      ppd->ulScanIntervalSeconds      = DEFAULT_SCANINTERVAL;
      ppd->ulScanRetries              = DEFAULT_SCANRETRIES;
      ppd->fEnableProfileErrorBeep    = DEFAULT_BEEPPROFILEERR;
      ppd->fEnableConfigErrorBeep     = DEFAULT_BEEPCONFIGERR;
      ppd->ulIpInterface              = -1;
      ppd->ulActionMB1DBL             = DEFAULT_MB1DBLCLICK;

      // read separate setting if available
      READINITSTRING( INI_KEYNAME_PROFILEPATH,  ppad->szProfilePath);
      }

   // set version info
   ppd->ulVersion = VERSION_PROPERTIESDATA;

   // correct invalid values
   if (!ppd->ulScanIntervalSeconds) ppd->ulScanIntervalSeconds = 1;

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WriteProperties( PPROPERTIESACCESSDATA ppad)
{
         BOOL           fResult = FALSE;
         PPROPERTIESDATA ppd;

do
   {
   // check parm
   if (!ppad)
      break;
   ppd = &ppad->pd;

   WRITEINITDATAP( INI_KEYNAME_PROPERTIESDATA, ppd, sizeof( PROPERTIESDATA));
   WRITEINITSTRING( INI_KEYNAME_PROFILEPATH,  ppad->szProfilePath);

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

