/*****************Module Header *******************************
*
* Module Name: properties.c
*
* Wireless LAN Monitor GUI library properties module
*
* Copyright (c) WLan Project 2003
*
* $Id: properties.c,v 1.11 2004-12-31 16:08:27 cla Exp $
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

#define INCL_WTK
#include <wtk.h>

// headers of this dir
#include <common.h>

#include <client.h>
#include <properties.h>

// --------------------------------------------------------------------------

APIRET APIENTRY DosQueryModFromEIP( HMODULE *phMod, ULONG *pObjNum, ULONG BuffLen,
                                    PCHAR pBuff, ULONG *pOffset, PVOID Address);


// --------------------------------------------------------------------------

// key for old data
#define INI_KEYNAME_PROPERTIESDATA         "PropertiesData"


// keys for new data
#define INI_KEYNAME_ENABLEPROFILEERRORBEEP    "EnableProfileErrorBeep"
#define INI_KEYNAME_ENABLECONFIGERRORBEEP     "EnableConfigErrorBeep"
#define INI_KEYNAME_ENABLERANGEBEEP           "EnableRangeBeep"
#define INI_KEYNAME_ENABLERADIO               "EnableRadio"
#define INI_KEYNAME_SCANPROFILESONSTARTUP     "ScanProfilesOnStartup"
#define INI_KEYNAME_SCANPROFILESONREINSERTION "ScanProfilesOnReinsertion"
#define INI_KEYNAME_SCANINTERVALSECONDS       "ScanIntervalSeconds"
#define INI_KEYNAME_SCANRETRIES               "ScanRetries"
#define INI_KEYNAME_ENABLERADIOONSTARTUP      "EnableRadioOnStartup"
#define INI_KEYNAME_ACTIONMB1DBL              "ActionMB1DBL"
#define INI_KEYNAME_IPINTERFACE               "IpInterface"
#define INI_KEYNAME_DRIVERNAME                "DriverName"
#define INI_KEYNAME_PROFILENAME               "ProfileName"
#define INI_KEYNAME_PROFILEPATH               "ProfilePath"
#define INI_KEYNAME_SCRIPTPATH                "ScriptPath"
#define INI_KEYNAME_ENABLESCRIPTS             "EnableScripts"
#define INI_KEYNAME_WAITFORSCRIPTS            "WaitForScripts"
#define INI_KEYNAME_BITMAPSTYLE               "BitmapStyle"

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

static APIRET _getDefaultPath( PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         HMODULE        hmod;
         ULONG          ulObjNum;
         ULONG          ulOffs;
         CHAR           szDir[ _MAX_PATH];

do
   {
   // check parm
   if (!pszBuffer)
      break;

   // get name of executable -may be standalone executable or XCenter Widget
   DosQueryModFromEIP( &hmod, &ulObjNum, sizeof( szDir), szDir, &ulOffs, (PVOID)_getDefaultPath);
   DosQueryModuleName( hmod, sizeof( szDir), szDir);

   // cut of executable name
   *(strrchr( szDir, '\\')) = 0;

   // check buffer
   if (strlen( szDir) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szDir);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

BOOL ReadProperties( PPROPERTIESDATA ppd)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          ulSize;
         ULONG          ulVersion;

do
   {
   // check parm
   if (!ppd)
      break;

   // initialize target data
   memset( ppd, 0, sizeof( PROPERTIESDATA));

   // ------------------------------------------------------------------------------

   // try to read first key - if not found, we may find  old data structure
   if (INITDATASIZE( INI_KEYNAME_ENABLEPROFILEERRORBEEP) == 0)
      {
      // check size
      ulSize = INITDATASIZE( INI_KEYNAME_PROPERTIESDATA);
      READINITDATA( INI_KEYNAME_PROPERTIESDATA,  ulVersion);

      if ((ulVersion == 0x1002) && (ulSize == sizeof( PROPERTIESDATA_1002)))
         {
         // read old version data
         fResult = READINITDATAP( INI_KEYNAME_PROPERTIESDATA, ppd, sizeof( PROPERTIESDATA_1002));
         }
      }

   // ------------------------------------------------------------------------------

   if (!fResult)
      {
      if (!READINITVALUE( INI_KEYNAME_ENABLEPROFILEERRORBEEP, ppd->fEnableProfileErrorBeep))
         ppd->fEnableProfileErrorBeep = DEFAULT_BEEPPROFILEERR;

      if (!READINITVALUE( INI_KEYNAME_ENABLECONFIGERRORBEEP, ppd->fEnableConfigErrorBeep))
         ppd->fEnableConfigErrorBeep = DEFAULT_BEEPCONFIGERR;

      if (!READINITVALUE( INI_KEYNAME_ENABLERADIO, ppd->fEnableRadio))
         ppd->fEnableRadio = DEFAULT_ENABLERADIO;

      if (!READINITVALUE( INI_KEYNAME_SCANPROFILESONSTARTUP, ppd->fScanProfilesOnStartup))
         ppd->fScanProfilesOnStartup = DEFAULT_SCANONSTARTUP;

      if (!READINITVALUE( INI_KEYNAME_SCANPROFILESONREINSERTION, ppd->fScanProfilesOnReinsertion))
         ppd->fScanProfilesOnReinsertion = DEFAULT_SCANONREINSERT;

      if (!READINITVALUE( INI_KEYNAME_SCANINTERVALSECONDS, ppd->ulScanIntervalSeconds))
         ppd->ulScanIntervalSeconds = DEFAULT_SCANINTERVALSECONDS;

      if (!READINITVALUE( INI_KEYNAME_SCANRETRIES, ppd->ulScanRetries))
         ppd->ulScanRetries = DEFAULT_SCANRETRIES;

      if (!READINITVALUE( INI_KEYNAME_ENABLERADIOONSTARTUP, ppd->ulEnableRadioOnStartup))
         ppd->ulEnableRadioOnStartup = DEFAULT_ENABLERADIOONSTARTUP;

      if (!READINITVALUE( INI_KEYNAME_ACTIONMB1DBL, ppd->ulActionMB1DBL))
         ppd->ulActionMB1DBL = DEFAULT_MB1DBLCLICK;

      if (!READINITVALUE( INI_KEYNAME_IPINTERFACE, ppd->ulIpInterface))
         ppd->ulIpInterface = DEFAULT_IPINTERFACE;

      READINITSTRING( INI_KEYNAME_DRIVERNAME, ppd->szDriverName);
      READINITSTRING( INI_KEYNAME_PROFILENAME, ppd->szProfileName);

      }

   // ------------------------------------------------------------------------------

   // always read newer vars separately
   READINITSTRING( INI_KEYNAME_PROFILEPATH, ppd->szProfilePath);

#ifdef DEBUG
   strcpy( ppd->szScriptPath, getenv( "TMP"));
#else
   if ((!READINITSTRING( INI_KEYNAME_SCRIPTPATH, ppd->szScriptPath)) ||
       (ppd->szScriptPath[ 0] == 0))
      rc = PropertiesGetScriptPath( ppd->szScriptPath, sizeof(  ppd->szScriptPath));
#endif

   if (!READINITVALUE( INI_KEYNAME_ENABLERANGEBEEP, ppd->fEnableRangeBeep))
      ppd->fEnableRangeBeep = DEFAULT_ENABLEBEEPRANGE;

   if (!READINITVALUE( INI_KEYNAME_ENABLESCRIPTS, ppd->fEnableScripts))
      ppd->fEnableScripts = DEFAULT_ENABLESCRIPTS;

   if (!READINITVALUE( INI_KEYNAME_WAITFORSCRIPTS,  ppd->fWaitForScripts))
      ppd->fWaitForScripts = DEFAULT_WAITFORSCRIPTS;

   if (!READINITVALUE( INI_KEYNAME_BITMAPSTYLE,  ppd->ulBitmapStyle))
      ppd->ulBitmapStyle = DEFAULT_BITMAPSTYLE;

   // ------------------------------------------------------------------------------

   // correct invalid values
   if (!ppd->ulScanIntervalSeconds) ppd->ulScanIntervalSeconds = 1;

   fResult = TRUE;

   } while (FALSE);


return fResult;
}

// --------------------------------------------------------------------------

BOOL WriteProperties( PPROPERTIESDATA ppd)
{
         BOOL           fResult = FALSE;

do
   {
   // check parm
   if (!ppd)
      break;

   WRITEINITVALUE( INI_KEYNAME_ENABLEPROFILEERRORBEEP,    ppd->fEnableProfileErrorBeep);
   WRITEINITVALUE( INI_KEYNAME_ENABLECONFIGERRORBEEP,     ppd->fEnableConfigErrorBeep);
   WRITEINITVALUE( INI_KEYNAME_ENABLERADIO,               ppd->fEnableRadio);
   WRITEINITVALUE( INI_KEYNAME_SCANPROFILESONSTARTUP,     ppd->fScanProfilesOnStartup);
   WRITEINITVALUE( INI_KEYNAME_SCANPROFILESONREINSERTION, ppd->fScanProfilesOnReinsertion);
   WRITEINITVALUE( INI_KEYNAME_SCANINTERVALSECONDS,       ppd->ulScanIntervalSeconds);
   WRITEINITVALUE( INI_KEYNAME_SCANRETRIES,               ppd->ulScanRetries);
   WRITEINITVALUE( INI_KEYNAME_ENABLERADIOONSTARTUP,      ppd->ulEnableRadioOnStartup);
   WRITEINITVALUE( INI_KEYNAME_ACTIONMB1DBL,              ppd->ulActionMB1DBL);
   WRITEINITVALUE( INI_KEYNAME_IPINTERFACE,               ppd->ulIpInterface);

   WRITEINITSTRING( INI_KEYNAME_DRIVERNAME,     ppd->szDriverName);
   WRITEINITSTRING( INI_KEYNAME_PROFILENAME,    ppd->szProfileName);
   WRITEINITSTRING( INI_KEYNAME_PROFILEPATH,    ppd->szProfilePath);

#ifndef DEBUG
   WRITEINITSTRING( INI_KEYNAME_SCRIPTPATH,     ppd->szScriptPath);
#endif

   WRITEINITVALUE( INI_KEYNAME_ENABLESCRIPTS,   ppd->fEnableScripts);
   WRITEINITVALUE( INI_KEYNAME_WAITFORSCRIPTS,  ppd->fWaitForScripts);
   WRITEINITVALUE( INI_KEYNAME_BITMAPSTYLE,     ppd->ulBitmapStyle);

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

APIRET PropertiesGetScriptPath( PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
static   PSZ            pszSubdir = "\\xwlan\\script";

do
   {
   // check parm
   if (!pszBuffer)
      break;

   // first get base path
   rc = _getDefaultPath( pszBuffer, ulBuflen);
   if (rc != NO_ERROR)
      break;

   // check buffer
   if (strlen( pszBuffer) + strlen( pszSubdir) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcat( pszBuffer, pszSubdir);

   } while (FALSE);

return rc;
}
 
