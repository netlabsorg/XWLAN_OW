/*****************Module Header *******************************
*
* Module Name: client.c
*
* Wireless LAN Monitor GUI library client module
*
* Copyright (c) WLan Project 2003
*
* $Id: client.c,v 1.12 2004-07-11 13:39:52 cla Exp $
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
#define INCL_WINDIALOGS
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define INCL_WTK
#include <wtk.h>

// headers of this dir
#include <common.h>

#if 0
#define DPRINTF_ACTIVATION(p) printf p
#define DPRINTF_STATUSCHECK(p) printf p
#define DPRINTF_IPCONFIG(p) printf p
#else
#define DPRINTF_ACTIVATION(p)
#define DPRINTF_STATUSCHECK(p)
#define DPRINTF_IPCONFIG(p)
#endif

// error sound definitions
#define WLAN_SOUND_INRANGE           1000
#define WLAN_SOUND_OUTRANGE          300

// #definitions for INI settings
#define INI_KEYNAME_PROPERTIESDATA         "PropertiesData"
#define INI_KEYNAME_PROFILEPATH            "ProfilePath"
#define INI_KEYNAME_DEBUG_FORCEDATAACCESS  "DebugForceDataAccess"
#define INI_KEYNAMEMASK_IPLABEL            "LastDhcpIpLabel_%s"

static   PSZ            pszDefaultLanguage = "eng";
static   CHAR           szHelpFile[ _MAX_PATH];

#define TIMERID_CHECKWLANSTRENGTH        1
#define TIMEOUT_CHECKWLANSTRENGTH      500

#define TIMERID_CHECKPROFILE             2

#define TIMERID_DELAYEDENABLERADIO       1
#define TIMEOUT_DELAYEDENABLERADIO     500

// global static data
static   PSZ            pszSemNameMask = "\\SEM32\\"__PROGSTEM__"\\Access\\%s";

// WEP mode
static   PSZ            apszWepMode[ ] = WLAN_ENC_TYPELIST;

// --------------------------------------------------------------------------

static VOID _patchMask( PSZ pszBuffer, PSZ pszPath, PSZ pszMask, PSZ pszForceLanguage)
{
static   CHAR           szTestLanguage[ 6];
         CHAR           szTmp[ 3 * _MAX_PATH];


// add file entry several times for safety
sprintf( pszBuffer, pszPath,
         pszMask, pszMask, pszMask, pszMask, pszMask,
         pszMask, pszMask, pszMask, pszMask, pszMask);

if ((pszForceLanguage) && (*pszForceLanguage))
   {
   sprintf( szTmp, pszBuffer,
            pszForceLanguage, pszForceLanguage, pszForceLanguage,
            pszForceLanguage, pszForceLanguage, pszForceLanguage);
  strcpy( pszBuffer, szTmp);
   }

return;
}

// --------------------------------------------------------------------------

static HEV _getExclusiveDriverAccess( PSZ pszDriverName)
{
         HEV            hev = NULLHANDLE;
         APIRET         rc = NO_ERROR;
         CHAR           szSemName[ _MAX_PATH];

do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      break;

   // assemble sem name and try to create it
   sprintf( szSemName, pszSemNameMask, pszDriverName);
   rc = DosCreateEventSem( szSemName, &hev, DC_SEM_SHARED, 0);
   if (rc != NO_ERROR)
      hev = NULLHANDLE;

// printf( "_getExclusiveDriverAccess %s, 0x%08x, rc=%u\n", pszDriverName, hev, rc);

   } while (FALSE);

return hev;
}

// --------------------------------------------------------------------------

static HEV _getExclusiveProfilesAccess( VOID)
{
         HEV            hev = NULLHANDLE;
         APIRET         rc = NO_ERROR;
         CHAR           szSemName[ _MAX_PATH];

do
   {
   // assemble sem name and try to create it
   sprintf( szSemName, pszSemNameMask, "WLAN_MONITOR_DATA");
   rc = DosCreateEventSem( szSemName, &hev, DC_SEM_SHARED, 0);
   if (rc != NO_ERROR)
      hev = NULLHANDLE;

// printf( "_getExclusiveProfilesAccess %s, 0x%08x, rc=%u\n", pszDriverName, hev, rc);

   } while (FALSE);

return hev;
}

// --------------------------------------------------------------------------

static VOID _releaseExclusiveAccess( HEV hev)
{
         APIRET         rc = NO_ERROR;

if (hev)
   rc = DosCloseEventSem( hev);

// printf( "_releaseExclusiveAccess 0x%08x, rc=%u\n", hev, rc);
}

// --------------------------------------------------------------------------

static BOOL _isIpConfigurationRequired( PCLIENTDATA pcd, PTCPCFGDATA ptcd)
{
         BOOL           fResult = TRUE;
         APIRET         rc = NO_ERROR;
         CHAR           szIniKey[ 64];

         CHAR           szLastIpLabel[ 32];
         CHAR           szCurrentIpLabel[ 32];

do
   {
   // check parms
   if ((!pcd) ||
       (!ptcd))
      break;

   // always configure if manual configuration selected
   if (ptcd->ulCfgType == WLAN_TCPCFG_MANUALLY) 
      break;

   // get last label
   sprintf( szIniKey, INI_KEYNAMEMASK_IPLABEL, pcd->szSSID);
   if (!READINITSTRING( szIniKey, szLastIpLabel))
      break;

   // get current label
   rc = WLanGetInterfaceIpLabel( pcd->pd.ulIpInterface, szCurrentIpLabel, sizeof( szCurrentIpLabel));
   if (rc != NO_ERROR)
      break;

   // if currently not configured, also break
   if (!strcmp( szCurrentIpLabel, "0.0.0.0"))
      break;

   // now compare: let configure newly if label is not equal
   fResult = strcmp( szLastIpLabel, szCurrentIpLabel);

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static APIRET _storeIpLabel( PCLIENTDATA pcd)
{
         APIRET         rc = NO_ERROR;
         CHAR           szIniKey[ 64];
         LEGACYPRFDATA  lpdTmp;
         CHAR           szCurrentIpLabel[ 32];

do
   {
   // check parms
   if (!pcd)
      break;

   // load the profile
   rc = LoadLegacyProfile( pcd->pd.usActiveProfileID, &lpdTmp);
   if (rc != NO_ERROR)
      break;

   // don't store for manual configuration
   if (lpdTmp.tcd.ulCfgType == WLAN_TCPCFG_MANUALLY) 
      break;

   // get current label
   rc = WLanGetInterfaceIpLabel( pcd->pd.ulIpInterface, szCurrentIpLabel, sizeof( szCurrentIpLabel));
   if (rc != NO_ERROR)
      break;

   // store it
   sprintf( szIniKey, INI_KEYNAMEMASK_IPLABEL, pcd->szSSID);
   WRITEINITSTRING( szIniKey, szCurrentIpLabel);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

VOID  ClientInitialize( HWND hwnd, PCLIENTDATA pcd, PSZ pszNlsResPath, PSZ pszNlsHlpPath)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         DRIVERREVDATA  drd;

         PSZ            pszDriverName;
         ULONG          ulDriverCount;
         ULONG          ulListSize;

         PDRIVERCONFIG  pdc;

         HMODULE        hmodNls = NULLHANDLE;

         CHAR           szForcedLanguage[ 4];
         CHAR           szResMask[ _MAX_PATH];
         CHAR           szHlpMask[ _MAX_PATH];
         CHAR           szInfMask[ _MAX_PATH];

do
   {
   // check parms
   if (!pcd)
      break;

   // store some basic data
   pcd->hwnd = hwnd;

   // read forced language
   memset( szForcedLanguage, 0, sizeof( szForcedLanguage));
   PrfQueryProfileString( HINI_USER, INI_APPNAME, "ForceLanguage", NULL, szForcedLanguage, sizeof( szForcedLanguage));

   // load bitmaps and strings
   LoadSignalBitmaps( pcd->hmodResource, IDBMP_CONNNONE);
   LoadStatusStrings( pcd->hmodResource, IDSTR_STATUS_NOCARDDETECTED);

   // prepare masks for NLS files
   if ((pszNlsHlpPath) && (*pszNlsHlpPath))
      {

      // check for help file
      _patchMask( szHlpMask, pszNlsHlpPath, "%s.hlp", szForcedLanguage);
      memset( pcd->szHelpLibrary, 0, sizeof( pcd->szHelpLibrary));
      rc = WtkGetModNlsPackageFilename( (PFN)ClientInitialize, pszDefaultLanguage, NULL,
                                        szHlpMask, pcd->szHelpLibrary, sizeof( pcd->szHelpLibrary));

      // check for inf file
      _patchMask( szHlpMask, pszNlsHlpPath, "%s.inf", szForcedLanguage);
      memset( pcd->szInfLibrary, 0, sizeof( pcd->szInfLibrary));
      rc = WtkGetModNlsPackageFilename( (PFN)ClientInitialize, pszDefaultLanguage, NULL,
                                        szHlpMask, pcd->szInfLibrary, sizeof( pcd->szInfLibrary));
      }

   if ((pszNlsResPath) && (*pszNlsResPath))
      {
      _patchMask( szResMask, pszNlsResPath, "%s.nls", szForcedLanguage);

      // check for other language resource dll
      rc = WtkLoadModNlsResourceModule( (PFN)ClientInitialize, &hmodNls,
                                        pszDefaultLanguage, NULL, szResMask);
      if (rc == NO_ERROR)
         {
         if (pcd->hmodResource == hmodNls)
            {
            // decrease load count, if it is the DLL we are already running
            DosFreeModule(  hmodNls);
            }
         else
            {
            // keep other DLL loaded
            pcd->hmodResource          = hmodNls;
            pcd->fSeparateResourceFile = TRUE;
            }
         }

      } // if ((pszNlsStem) && (pszNlsStem))

   // retrieve current settings
   ClientReadProperties( pcd);

   // query amount of available drivers
   ulDriverCount = 0;
   rc = WLanQueryAvailableDrivers( NULL, &ulDriverCount);
   if ((rc == NO_ERROR) && (ulDriverCount))
      {
      ulListSize = WLAN_DRIVERLIST_SIZE( ulDriverCount);
      pcd->pdl =  malloc( ulListSize);
      if (pcd->pdl)
         rc = WLanQueryAvailableDrivers( pcd->pdl, &ulDriverCount);
      }

   // get exclusive access to profiles
   // do that before exiting on "no driver" error
   // so that also here the user is aware of having 
   // multiple instances running
   pcd->hevProfilesAccess = _getExclusiveProfilesAccess();


   // don't initialize further, if no exclusive access
   if (!pcd->hevProfilesAccess)
      {
      pcd->ulStatus = WLAN_STATUS_NODATAACCESS;
      pcd->ulSignal = WLAN_SIGNAL_NODATAACCESS;
      break;
      }

   // no driver found: exit
   if (!ulDriverCount)
      {
      pcd->fDriverInstalled = FALSE;
      break;
      }

   // try to access specific driver
   if (strlen( pcd->pd.szDriverName))
      {
      pcd->hfileDriver = WLanOpenDriver( pcd->pd.szDriverName, NULL, 0);
      pcd->fDriverInstalled = (pcd->hfileDriver != WLAN_NODRIVER);
      if (pcd->fDriverInstalled)
         pcd->hevDriverAccess   = _getExclusiveDriverAccess( pcd->pd.szDriverName);
      }

   if ((!pcd->fDriverInstalled) || (!pcd->hevDriverAccess))
      {
      // close exclusive driver access
      if (pcd->hevDriverAccess)
         _releaseExclusiveAccess( pcd->hevDriverAccess);

      // close driver, if opened
      if (pcd->fDriverInstalled)
         {
         WLanCloseDriver( pcd->hfileDriver);
         pcd->hfileDriver = WLAN_NODRIVER;
         pcd->fDriverInstalled = FALSE;
         }

      // now loop through all drivers, skipping the previous one
      for (i = 0, pdc = pcd->pdl->adc;
           i < pcd->pdl->ulDriverCount;
           i++, pdc++)
         {
         // skip the driver previously tried
         if (!strcmp( pdc->szDriverName, pcd->pd.szDriverName))
            continue;

         // open other driver
         pcd->hfileDriver = WLanOpenDriver( pdc->szDriverName, NULL, 0);
         if (pcd->hfileDriver == WLAN_NODRIVER)
            continue;

         // try exclusive access
         pcd->hevDriverAccess = _getExclusiveDriverAccess( pdc->szDriverName);
         if (!pcd->hevDriverAccess)
            {
            WLanCloseDriver( pcd->hfileDriver);
            pcd->hfileDriver = WLAN_NODRIVER;
            }

         // we have gained exclusive access, store name and status
         strcpy( pcd->pd.szDriverName, pdc->szDriverName);
         pcd->fDriverInstalled = TRUE;

         } // for (...)

      } // if ((!pcd->fDriverInstalled) || (!pcd->hevDriverAccess))

   // if no driver installed, stop init
   if (!pcd->fDriverInstalled)
      {
      _releaseExclusiveAccess( pcd->hevDriverAccess);
      _releaseExclusiveAccess( pcd->hevProfilesAccess);
      break;
      }

// printf( "WLanOpenDriver %s 0x%08x, rc=%u\n", pcd->pd.szDriverName, pcd->hfileDriver, rc);

   // check capabilities
   WLanGetDriverInfo( pcd->hfileDriver, &drd );
   pcd->fRadioControlable = (drd.ulCapabilities & WLAN_CAP_RADIO_CONTROL != 0);

   // update for the first time
   WinPostMsg( hwnd, WM_TIMER, MPFROMLONG( TIMERID_CHECKWLANSTRENGTH), 0);

   // start timer to update periodically
   WinStartTimer( CURRENTHAB, hwnd, TIMERID_CHECKWLANSTRENGTH,  TIMEOUT_CHECKWLANSTRENGTH);

   // start scan for profiles, which can establish a connection
   if (pcd->pd.fScanProfilesOnStartup)
      ClientStartProfilesScan( pcd, 0);

   // if an active profile exists, then retrieve it, too, and write it to the card
   if (pcd->pd.usActiveProfileID)
      ClientActivateCurrentProfile( pcd);

   // en/disable radio
   if (pcd->fRadioControlable)
      WLanEnableRadio( pcd->hfileDriver, pcd->pd.fEnableRadio);

   } while (FALSE);

// always check signal status at least once
// to obtain correct bitmap
ClientCheckWLanStatus( pcd);
return;
}


// --------------------------------------------------------------------------

VOID ClientLaunchPropertiesNotebook( HWND hwnd, PCLIENTDATA pcd)
{
         ULONG          ulResult;
         PROPERTIESDLGDATA pdd;
         PPROPERTIESDLGDATA ppdd = &pdd;

do
   {
   // check parms
   if ((!hwnd) || (!pcd))
      break;

   // load settings notebook
   memset( &pdd, 0, sizeof( pdd));
   pdd.hmodResource      = pcd->hmodResource;
   memcpy( &pdd.pd, &pcd->pd, sizeof( PROPERTIESDATA));
   pdd.pszHelpLibrary    = pcd->szHelpLibrary;
   pdd.pszInfLibrary     = pcd->szInfLibrary;
   pdd.pdl               = pcd->pdl;

   ulResult = LaunchPropertiesNotebook( hwnd, &pdd);

   // copy back result
   memcpy( &pcd->pd, &pdd.pd, sizeof( PROPERTIESDATA));
   ClientWriteProperties( pcd);

   // if TCP/IP related config changed, we need a reconfiguration
   if (pdd.fTcpCfgChanged)
      ClientForceInterfaceConfiguration( pcd);

   // restart scanning with new values, if already running
   if (pcd->fProfileScanActive)
      ClientStartProfilesScan( pcd, CLIENT_PROFILESCAN_STARTATONCE);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

VOID ClientForceInterfaceConfiguration( PCLIENTDATA pcd)
{

do
   {
   // check parms
   if (!pcd)
      break;

   pcd->usConfiguredProfileID = 0;
   pcd->fIpConfigPending      = TRUE;

   } while (FALSE);

return;
}


// --------------------------------------------------------------------------

VOID  ClientStartProfilesScan( PCLIENTDATA pcd, ULONG ulOptions)
{

         BOOL           fStartScan = FALSE;

do
   {
   // check parms
   if (!pcd)
      break;

   // don't scan if no profile available
   if (!IsLegacyProfileAvailable( ANYLEGACYPROFILE))
         break;

   if (ulOptions & CLIENT_PROFILESCAN_ONREINSERTONLY)
      {
      // do nothing if radio is disabled
      if (!CLIENT_RADIOISACTIVE( pcd))
         break;

      // enable profile scan, if card was reinserted
      fStartScan = pcd->fScanOnCardInserted;
      pcd->fScanOnCardInserted = FALSE;
      }
   else
      fStartScan = TRUE;

   if (fStartScan)
      {
      // set retry value and index of current profile
      pcd->ulScanIntervalSeconds = pcd->pd.ulScanIntervalSeconds;
      pcd->ulScanRetriesLeft     = pcd->pd.ulScanRetries;
      pcd->usFirstProfileID      = pcd->pd.usActiveProfileID;

      // first scan at once
      if (ulOptions & CLIENT_PROFILESCAN_STARTATONCE)
         WinPostMsg( pcd->hwnd, WM_TIMER, MPFROMP( TIMERID_CHECKPROFILE), 0);

      // make sure we have no zero interval
      if (!pcd->pd.ulScanIntervalSeconds)
         pcd->pd.ulScanIntervalSeconds = 1;

      // start delayed scan
      WinStartTimer( CURRENTHAB, pcd->hwnd, TIMERID_CHECKPROFILE, pcd->pd.ulScanIntervalSeconds * 1000);

      pcd->fProfileScanActive = TRUE;
      WinInvalidateRect( pcd->hwnd, NULL, TRUE);
      }

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

VOID  ClientStopProfilesScan( PCLIENTDATA pcd)
{
do
   {
   // check parms
   if (!pcd)
      break;

   WinStopTimer( CURRENTHAB, pcd->hwnd, TIMERID_CHECKPROFILE);
   pcd->fProfileScanActive = FALSE;
   WinInvalidateRect( pcd->hwnd, NULL, TRUE);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

VOID ClientPaint(HWND hwnd, PCLIENTDATA pcd)
{
         HPS            hps = WinBeginPaint( hwnd, NULLHANDLE, NULL);
         HBITMAP hBmp = NULLHANDLE;
         ULONG          ulBgColor = CLR_PALEGRAY;

         RECTL          rclWin;
         POINTL         ptlPos = {2, 2};
         RECTL          rectlPos;
         ULONG          ulSignal;

if (hps)
   {

   DPRINTF_STATUSCHECK(( "-- status: %u, signal %u\n", pcd->ulStatus, pcd->ulSignal));

   if (!pcd)
      ulBgColor = CLR_BLUE; // visual error code for "no private data available"
   else
      {
      hBmp = GetSignalBitmap( pcd->ulSignal);
      if (!hBmp)
         ulBgColor = CLR_RED;  // visual error code for "no bitmap"
      }


   // fill background and draw bitmap
   WinQueryWindowRect( hwnd, &rclWin);
   WinFillRect( hps, &rclWin, ulBgColor);
   if (pcd->wd.ulWindowScale > 1)
      {
      rectlPos.xLeft   = 2;
      rectlPos.yBottom = 2;
      rectlPos.xRight  = rectlPos.xLeft + ((pcd->wd.ulWindowScale) * WIDGET_BITMAPSIZE);
      rectlPos.yTop    = rectlPos.yBottom + ((pcd->wd.ulWindowScale) * WIDGET_BITMAPSIZE);
      WinDrawBitmap( hps, hBmp, NULL, (PPOINTL)&rectlPos, 0,0, DBM_NORMAL | DBM_STRETCH);
      }
   else
      WinDrawBitmap( hps, hBmp, NULL, &ptlPos, 0,0, DBM_NORMAL);
   WinEndPaint(hps);
   }

}

// --------------------------------------------------------------------------

BOOL ClientReadProperties( PCLIENTDATA pcd)
{
         BOOL           fResult = FALSE;
         PROPERTIESDATA pdTmp;

do
   {
   // check parm
   if (!pcd)
      break;

   // read proprties temporarily first to check version
   memset( &pdTmp, 0, sizeof( pdTmp));
   if ((!READINITDATA( INI_KEYNAME_PROPERTIESDATA,  pdTmp)) ||
       (pdTmp.ulVersion != VERSION_PROPERTIESDATA))
      {
      // store defaults, if no data found
      memset( &pcd->pd, 0, sizeof( pcd->pd));

      pcd->pd.ulVersion                  = VERSION_PROPERTIESDATA;
      pcd->pd.fEnableRadio               = DEFAULT_ENABLERADIO;
      pcd->pd.fScanProfilesOnStartup     = DEFAULT_SCANONSTARTUP;
      pcd->pd.fScanProfilesOnReinsertion = DEFAULT_SCANONREINSERT;
      pcd->pd.ulScanIntervalSeconds      = DEFAULT_SCANINTERVAL;
      pcd->pd.ulScanRetries              = DEFAULT_SCANRETRIES;
      pcd->pd.fEnableProfileErrorBeep    = DEFAULT_BEEPPROFILEERR;
      pcd->pd.fEnableConfigErrorBeep     = DEFAULT_BEEPCONFIGERR;
      pcd->pd.ulIpInterface              = -1;
      pcd->pd.ulActionMB1DBL             = DEFAULT_MB1DBLCLICK;
      }
   else
      memcpy( &pcd->pd, &pdTmp, sizeof( PROPERTIESDATA));

   // read other settings
   memset( pcd->szProfilePath, 0, sizeof( pcd->szProfilePath));
   READINITSTRING( INI_KEYNAME_PROFILEPATH,  pcd->szProfilePath);

   // correct invalid values
   if (!pcd->pd.usActiveProfileID)     pcd->pd.usActiveProfileID     = 1;
   if (!pcd->pd.ulScanIntervalSeconds) pcd->pd.ulScanIntervalSeconds = 1;


   fResult = TRUE;
   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL ClientWriteProperties( PCLIENTDATA pcd)
{
         BOOL           fResult = FALSE;

do
   {
   // check parm
   if (!pcd)
      break;

   WRITEINITDATA( INI_KEYNAME_PROPERTIESDATA, pcd->pd);
   WRITEINITSTRING( INI_KEYNAME_PROFILEPATH, pcd->szProfilePath);

   fResult = TRUE;
   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL ClientActivateCurrentProfile( PCLIENTDATA pcd)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         LEGACYPRFDATA  lpdTmp;

do
   {
   // check parm
   if (!pcd)
      break;

   // load the profile
   rc = LoadLegacyProfile( pcd->pd.usActiveProfileID, &lpdTmp);
   DPRINTF_ACTIVATION(( "%s LoadLegacyProfile rc=%u\n", __FUNCTION__, rc));
   if (rc != NO_ERROR)
      break;

   // write data to card
   rc = WLanPutConnectionData( pcd->hfileDriver, &lpdTmp.cd);
   DPRINTF_ACTIVATION(( "%s WLanPutConnectionData rc=%u\n", __FUNCTION__, rc));
   if (rc != NO_ERROR)
      break;

   rc = WLanPutEncryptionData( pcd->hfileDriver, &lpdTmp.ed);
   DPRINTF_ACTIVATION(( "%s WLanPutEncryptionData rc=%u\n", __FUNCTION__, rc));
   if (rc != NO_ERROR)
      break;
   pcd->usEncType     = lpdTmp.ed.usEncType;
   pcd->usTransmitKey = lpdTmp.ed.usTransmitKey;

   // store data
   fResult = ClientWriteProperties( pcd);

   // configure TCP/IP interface when signal is ok
   pcd->fIpConfigPending = TRUE;

   } while (FALSE);

// audio error notification
if ((!fResult) && (pcd) && (pcd->pd.fEnableProfileErrorBeep))
   {
   DPRINTF(( "ClientActivateCurrentProfile: error loading profile, rc=%u\n", rc));
   WinAlarm( HWND_DESKTOP, WA_ERROR);
   }

return fResult;
}

// --------------------------------------------------------------------------

BOOL ClientActivateNextProfile( PCLIENTDATA pcd, BOOL fAutomaticSelection)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         BOOL           fNewIdFound = FALSE;
         USHORT         usNextProfileID;
         USHORT         usOldProfileID;

         LEGACYPRFDATA  lpdTmp;

do
   {
   // check parm
   if (!pcd)
      break;

   // check which other profile is inlcuded in scan
   usOldProfileID = pcd->pd.usActiveProfileID;
   while (!fNewIdFound)
      {
      // select next profile
      pcd->pd.usActiveProfileID++;
      if (pcd->pd.usActiveProfileID > 4)
         pcd->pd.usActiveProfileID = 1;

      // bail out, if we reached the current ID again
      if (pcd->pd.usActiveProfileID == usOldProfileID)
         break;

      // check if profile is available
      rc = LoadLegacyProfile( pcd->pd.usActiveProfileID, &lpdTmp);
      if (rc != NO_ERROR)
         continue;

      // if this is an automatic selection by startup scan
      // check if this profile is included in the scan
      if (fAutomaticSelection)
         {
         // check for retries - if all done, exit scan
         if (pcd->usFirstProfileID ==  pcd->pd.usActiveProfileID)
            {
            if (pcd->ulScanRetriesLeft)
               pcd->ulScanRetriesLeft--;
            if (!pcd->ulScanRetriesLeft)
               {
               ClientStopProfilesScan( pcd);
               break;
               }
            }

         if (!lpdTmp.cfgd.fIncludeInAutoScan)
            continue;
         }

      // we have found an ID
      fNewIdFound = TRUE;
      }

   // bail out, if no other profile is included for scan
   if (!fNewIdFound)
      break;

   // update profile
   fResult = ClientActivateCurrentProfile( pcd);

   } while (FALSE);

// on error store back old id
if ((!fResult) && (pcd))
   pcd->pd.usActiveProfileID = usOldProfileID;

// audio error notification
if ((!fResult) && (pcd) && (pcd->pd.fEnableProfileErrorBeep))
   {
   DPRINTF(( "ClientActivateNextProfile: error loading profile, rc=%u\n", rc));
   WinAlarm( HWND_DESKTOP, WA_ERROR);
   }
return fResult;
}

// --------------------------------------------------------------------------

BOOL ClientCheckWLanStatus( PCLIENTDATA pcd)
{
         BOOL           fUpdateRequired = FALSE;
         ULONG          ulOldSignal;

         SSIDDATA       sid;
         SIGNALDATA     sd;


do
   {
   // check parm
   if (!pcd)
      break;

   // bail out, if no exclusive access
   if (!pcd->hevProfilesAccess)
      {
      pcd->ulStatus = WLAN_STATUS_NODATAACCESS;
      pcd->ulSignal = WLAN_SIGNAL_NODATAACCESS;
      break;
      }

   // bail out of no driver found
   if (!pcd->fDriverInstalled)
      {
      pcd->ulStatus = WLAN_STATUS_NOTINSTALLED;
      pcd->ulSignal = WLAN_SIGNAL_NODRIVER;
      break;
      }

   // get status
   WLanGetSSIDInfo( pcd->hfileDriver, &sid );
   strcpy( pcd->szSSID, sid.szSSID);
   printf( "SSID: %s, BSSID %s\n", sid.szSSID, sid.achCurrentBSSID);

   if (pcd->ulStatus != (ULONG) sid.usStatus)
      {

      DPRINTF_STATUSCHECK(( "-- old status %u new status from card: %u\n", pcd->ulStatus, (ULONG) sid.usStatus));

      if (sid.usStatus != 0)
         {
         WinAlarm( HWND_DESKTOP, WLAN_SOUND_INRANGE);
         }
      else
         {
         WinAlarm( HWND_DESKTOP, WLAN_SOUND_OUTRANGE);
         }

      // make sure window is repainted to indicate status change
      fUpdateRequired = TRUE;
      pcd->ulStatus = (ULONG) sid.usStatus;
      }

   // if no card inserted, store this status, so
   // that profile can be scanned after card was reinserted
   if (pcd->ulStatus == WLAN_STATUS_NOCARDDETECTED)
      pcd->fScanOnCardInserted = TRUE;

   // check radio enablemend separately
   pcd->fRadioIsActive = ((pcd->ulStatus > WLAN_STATUS_DISABLED) &&
                          (pcd->ulStatus < WLAN_STATUS_INTERNALERROR));

   // check for update of IP interface
   if (!pcd->fIpInterfaceConfigured)
      {
      if (WLanIsIpInterfaceConfigured( pcd->pd.ulIpInterface))
         {
         // store for next check
         if (!pcd->fIpConfigPending) 
            _storeIpLabel( pcd);

         // make sure that widget gets an update
         fUpdateRequired = TRUE;
         pcd->fIpInterfaceConfigured = TRUE;
         }
      }

   // store old value for below check
   ulOldSignal  = pcd->ulSignal;

   // ------------------------------------------------
   // determine signal strength from hardware
   WLanGetSNRInfo( pcd->hfileDriver, &sd);
   pcd->ulTxRate = sd.usTxRate;

   // we have seven bitmaps available (0-5)
   // so calculate the maximum level
   pcd->ulSignalPercent = sd.usQuality * 100 / WLAN_QUAL_MAXLEVEL;
   if (pcd->ulSignalPercent > 100)
      pcd->ulSignalPercent = 100;
   pcd->ulSignal = sd.usQuality / 10;
   if (pcd->ulSignal>= (WLAN_QUAL_MAXLEVEL/10))
      pcd->ulSignal = WLAN_SIGNAL_CONN100;

   // now check for special signal values
   if ((pcd->fProfileScanActive) && (CLIENT_SEARCHING( pcd)))
      pcd->ulSignal = WLAN_SIGNAL_SCANNING;
   else if (!CLIENT_CARDDETECTED( pcd))     // <= WLAN_STATUS_NOCARDDETECTED
      pcd->ulSignal = WLAN_SIGNAL_NOCARD;        // <= 0
   else if (!CLIENT_RADIOISACTIVE( pcd))    // <= WLAN_STATUS_DISABLED || >= WLAN_STATUS_INTERNALERROR
      pcd->ulSignal = WLAN_SIGNAL_DISABLED;      // <= 1                    || >= 7
   else if (CLIENT_SEARCHING( pcd))         // == WLAN_STATUS_SEARCHING
      pcd->ulSignal = WLAN_SIGNAL_SEARCHING;     // == 2
   else if ((!pcd->fIpInterfaceConfigured) && (CLIENT_RADIOISACTIVE( pcd)))
      {
      pcd->ulSignal = WLAN_SIGNAL_CONFIGURING;
      pcd->ulStatus = WLAN_STATUS_CONFIGURING;
      }

   // make sure window is repainted to indicate status change
   fUpdateRequired = (pcd->ulSignal != ulOldSignal);

   }  while (FALSE);

return fUpdateRequired;
}

// --------------------------------------------------------------------------

BOOL ClientMaintainContextMenu( PCLIENTDATA pcd, HWND hwndMenu)
{
         BOOL           fResult;
         INT            i;
         ULONG          ulMenuItem;
         BOOL           fEnableItem;
         BOOL           fSetItemCheckmark;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         MENUITEM       mi;


#ifdef DEBUG
         // in debug mode give access to monitor data if
         // - exclusive address to monitor data is granted
         BOOL           fAccessMonitorData = pcd->hevProfilesAccess;
#else
         // in release mode give access to monitor data if
         // - exclusive address to monitor data is granted
         // - driver is installed and can be accessed exclusively
         BOOL           fAccessMonitorData = ((pcd->fDriverInstalled) &&
                                              (pcd->hevDriverAccess) &&
                                              (pcd->hevProfilesAccess));
#endif

         BOOL           fProfileAvailable = FALSE;
         BOOL           fSearching        = CLIENT_SEARCHING(pcd);
         BOOL           fRadioSwitchable  = ((pcd->fDriverInstalled) &&
                                             (pcd->fRadioControlable) &&
                                             CLIENT_CARDDETECTED( pcd));


// in debug mode, read force flag for enablement of menus from os2.ini
#ifdef DEBUG
if (!fAccessMonitorData)
   READINITDATA( INI_KEYNAME_DEBUG_FORCEDATAACCESS,  fAccessMonitorData);
#endif

// set the profile names (if available)
for (i = 1; i < 5; i++)
   {
   ulMenuItem        = IDMEN_PROFILE1 + i - 1;

   if ( LoadLegacyProfileName( i, szProfileName, sizeof( szProfileName)) == NO_ERROR)
      {
      // entry available
      fEnableItem = TRUE;
      fSetItemCheckmark = (pcd->pd.usActiveProfileID == i);
      fProfileAvailable = TRUE;
      }
   else
      {
      // entry empty
      szProfileName[ 0] = 0;
      fEnableItem = FALSE;
      fSetItemCheckmark = FALSE;
      }

//    DON'T REMOVE ITEM as the menu is not rebuild on each launch fo xCenter Widgets !!!
//    WinSendMsg( hwndMenu, MM_REMOVEITEM, MPFROM2SHORT( ulMenuItem, TRUE), 0);

   // enable menu item attributes and text
   WinSetMenuItemText( hwndMenu, ulMenuItem, szProfileName);
   ENABLEMENUITEM( hwndMenu, ulMenuItem, fEnableItem);
   SETMENUCHECKVALUE( hwndMenu, ulMenuItem, ((fAccessMonitorData) && (fSetItemCheckmark)));
   }

ENABLEMENUITEM( hwndMenu, IDMEN_SCANCONNECTION, ((fAccessMonitorData) && (fSearching) && (fProfileAvailable)));
SETMENUCHECKVALUE( hwndMenu, IDMEN_SCANCONNECTION, ((fAccessMonitorData) && (pcd->fProfileScanActive) && (fSearching)));

// setup radio enable menu item
ENABLEMENUITEM( hwndMenu, IDMEN_ENABLERADIO, fRadioSwitchable);
SETMENUCHECKVALUE( hwndMenu, IDMEN_ENABLERADIO, (CLIENT_RADIOISACTIVE( pcd)));

// allow access to properties
ENABLEMENUITEM( hwndMenu, ID_CRMI_PROPERTIES, pcd->hevProfilesAccess);
ENABLEMENUITEM( hwndMenu, IDMEN_PROPERTIES, pcd->hevProfilesAccess);

// allow/deny access to monitor data
ENABLEMENUITEM( hwndMenu, IDMEN_SELECTPROFILE, ((fAccessMonitorData) && (fProfileAvailable)));
ENABLEMENUITEM( hwndMenu, IDMEN_EDITPROFILE, fAccessMonitorData);

return TRUE;
}

// --------------------------------------------------------------------------

BOOL ClientExecuteCommands( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId)
{

switch (ulCommandId)
   {
   case IDMEN_ENABLERADIO:
      // enable/disable radio
      pcd->pd.fEnableRadio = (!CLIENT_RADIOISACTIVE( pcd));
      WLanEnableRadio( pcd->hfileDriver, pcd->pd.fEnableRadio);
      ClientWriteProperties( pcd);

      if (pcd->pd.fEnableRadio)
         {
         // if radio reenabled and IP interface configuration
         // per DHCP is not completed, reinitiate request
         if (!WLanIsIpInterfaceConfigured( pcd->pd.ulIpInterface))
            {
                     APIRET         rc = NO_ERROR;
                     LEGACYPRFDATA  lpdTmp;
                     BOOL           fIpInterfaceModified;
   
            // load the profile
            rc = LoadLegacyProfile( pcd->pd.usActiveProfileID, &lpdTmp);
            if ((rc == NO_ERROR) && (lpdTmp.tcd.ulCfgType == WLAN_TCPCFG_DHCP))
               {
               rc = WLanConfigureIpInterface( pcd->pd.ulIpInterface, &lpdTmp.tcd, &fIpInterfaceModified);
               if ((rc != NO_ERROR) && (pcd->pd.fEnableConfigErrorBeep))
                  {
                  DPRINTF(( "ClientExecuteCommands: error configuring IP interface, rc=%u\n", rc));
                  WinAlarm( HWND_DESKTOP, WA_ERROR);
                  }
               }
            }
         }
      break;

   case IDMEN_EDITPROFILE:
      {

               SELECTDLGDATA  sdd;

      memset( &sdd, 0, sizeof( sdd));
      sdd.usActiveProfileID = pcd->pd.usActiveProfileID;
      sdd.hmodResource      = pcd->hmodResource;
      sdd.pszHelpLibrary    = pcd->szHelpLibrary;
      sdd.hptrSysIcon       = WinLoadPointer( HWND_DESKTOP, pcd->hmodResource, IDICO_XWLAN);
      strcpy( sdd.szProfilePath, pcd->szProfilePath);

      WinDlgBox( HWND_DESKTOP, hwnd, SelectDlgProc, sdd.hmodResource, IDDLG_SELECTPRF, &sdd);

      strcpy( pcd->szProfilePath, sdd.szProfilePath);

      // if current profile has changed, update
      if (sdd.fCurrentProfileChanged)
         {

         // make sure that TCP/IP config gets repeated
         if (sdd.fTcpCfgChanged)
            ClientForceInterfaceConfiguration( pcd);

         // now reload current profile
         pcd->pd.usActiveProfileID = sdd.usActiveProfileID;
         ClientActivateCurrentProfile( pcd);
         }

      // cleanup
      WinDestroyPointer( sdd.hptrSysIcon);
      }
      break;

   case IDMEN_PROFILE1:
   case IDMEN_PROFILE2:
   case IDMEN_PROFILE3:
   case IDMEN_PROFILE4:
      {

               USHORT         usOldProfileId;

      // backup profile id and determine requested one
      usOldProfileId = pcd->pd.usActiveProfileID;
      pcd->pd.usActiveProfileID = (USHORT)ulCommandId - IDMEN_PROFILE1 + 1;

      // load the selected profile and write it to the card
      if (!ClientActivateCurrentProfile( pcd))
         // reset id
         pcd->pd.usActiveProfileID = usOldProfileId;

      }
      break;

   }

return TRUE;
}

// --------------------------------------------------------------------------

BOOL ClientExecuteTimer( HWND hwnd, PCLIENTDATA pcd, ULONG ulTimerId)
{

switch (ulTimerId)
   {

   case TIMERID_CHECKWLANSTRENGTH:
      {
               APIRET       rc = NO_ERROR;
               BOOL         fUpdateRequired = FALSE;

      fUpdateRequired |= ClientCheckWLanStatus( pcd);

      // disable scan if signal there
      if (!CLIENT_SEARCHING( pcd) && (pcd->fProfileScanActive))
         pcd->fProfileScanActive = FALSE;

      // start profile scan, if card was reinsterted
      if (pcd->pd.fScanProfilesOnReinsertion)
         ClientStartProfilesScan( pcd, CLIENT_PROFILESCAN_ONREINSERTONLY);
      else
         pcd->fScanOnCardInserted = FALSE;

      // configure IP interface if required
      if ((!CLIENT_SEARCHING( pcd)) &&
          (CLIENT_CARDDETECTED( pcd)) &&
          (pcd->fIpConfigPending))
         {
                  LEGACYPRFDATA  lpdTmp;
                  BOOL           fIpInterfaceModified = FALSE;
                  BOOL           fRadioEnabled;

      // printf( "-- last configured: %u, now %u, searching %u\n",
      //         pcd->usConfiguredProfileID, pcd->pd.usActiveProfileID, CLIENT_SEARCHING( pcd));

          // only configure it thi profile was not the last one configured
          if (pcd->pd.usActiveProfileID != pcd->usConfiguredProfileID)
            {
            // load the profile
            rc = LoadLegacyProfile( pcd->pd.usActiveProfileID, &lpdTmp);
            if (rc == NO_ERROR)
               {
               // configure only if the IP interface is not setup already
               if (_isIpConfigurationRequired( pcd, &lpdTmp.tcd))
                  {
                  // disable radio temporarily
                  fRadioEnabled = CLIENT_RADIOISACTIVE( pcd);
                  if (fRadioEnabled)
                     {
                     DPRINTF_IPCONFIG(( "-- disable radio temporarily\n"));
                     WLanEnableRadio( pcd->hfileDriver, FALSE);
                     }
   
                  // configure TCP/IP interface
                  rc = WLanConfigureIpInterface( pcd->pd.ulIpInterface, &lpdTmp.tcd, &fIpInterfaceModified);
                  if ((rc != NO_ERROR) && (pcd->pd.fEnableConfigErrorBeep))
                     {
                     DPRINTF(( "ClientExecuteTimer: error configuring IP interface, rc=%u\n", rc));
                     WinAlarm( HWND_DESKTOP, WA_ERROR);
                     }
   
                  if (fRadioEnabled)
                     {
                     DPRINTF_IPCONFIG(( "-- reenable radio\n"));
                     WLanEnableRadio( pcd->hfileDriver, TRUE);
                     }
   
                  // don't configure same profile again
                  pcd->usConfiguredProfileID = pcd->pd.usActiveProfileID;
   
                  // use different bitmap until interface is configured
                  pcd->fIpInterfaceConfigured = !fIpInterfaceModified;
                  fUpdateRequired = TRUE;
   
                  } // if _isIpConfigurationRequired( pcd)

               } // if (rc == NO_ERROR)
   
            } // if (pcd->pd.usActiveProfileID != pcd->usConfiguredProfileID)

         // don't configure again
         pcd->fIpConfigPending = FALSE;
         }

      if (fUpdateRequired)
         {
         // update main widget
         WinInvalidateRect( hwnd, NULL, TRUE);
         }

      }
      break; // case TIMERID_CHECKWLANSTRENGTH:

   case TIMERID_CHECKPROFILE:

      if (!CLIENT_SEARCHING( pcd))
         {
         ClientStopProfilesScan( pcd);
         break;
         }

      // select next profile
      if (!ClientActivateNextProfile( pcd, TRUE))
         WinStopTimer( CURRENTHAB, hwnd, TIMERID_CHECKPROFILE);


      break; // case TIMERID_CHECKPROFILE:

   } // switch (LONGFROMMP( mp1))

return TRUE;
}

// --------------------------------------------------------------------------

BOOL ClientDestroyResources( HWND hwnd, PCLIENTDATA pcd)
{
         APIRET       rc = NO_ERROR;

if (pcd)
   {
   // write settings
   ClientWriteProperties( pcd);

   // stop timer
   WinStopTimer( CURRENTHAB, hwnd, TIMERID_CHECKPROFILE);
   WinStopTimer( CURRENTHAB, hwnd, TIMERID_CHECKWLANSTRENGTH);

   // release resoure DLL
   if (pcd->fSeparateResourceFile)
      DosFreeModule( pcd->hmodResource);

   // destroy bitmap resources
   ReleaseStatusResources();

   // close driver
   rc = WLanCloseDriver( pcd->hfileDriver);
// printf( "WLanCloseDriver 0x%08x, rc=%u\n", pcd->hfileDriver, rc);

   // release exclusive access
   _releaseExclusiveAccess( pcd->hevDriverAccess);
   _releaseExclusiveAccess( pcd->hevProfilesAccess);

   }

return TRUE;
}

// --------------------------------------------------------------------------

APIRET ClientDetermineTooltipText( PCLIENTDATA pcd, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         CHAR           szText[ 256];
         PSZ            pszStatus;
         CHAR           szProfileName[ 128];
         CHAR           szIpLabel[ 24];
         CHAR           szWep[ 24];
         CHAR           szSSIDInfo[ 2 * WLAN_SSID_MAXLEN];

do
   {
   // check parms
   if (!pcd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init vars
   memset( szText, 0, sizeof( szText));

   // load profile name
   szProfileName[ 0] = 0;
   LoadLegacyProfileName( pcd->pd.usActiveProfileID, szProfileName, sizeof( szProfileName));

   // determine SSID info
   szSSIDInfo[ 0] = 0;
   if ( pcd->szSSID[ 0])
      sprintf( szSSIDInfo, "%s - %u MBit\r", pcd->szSSID, pcd->ulTxRate);

   // determine WEP encryption level
   szWep[ 0] = 0;
   if (pcd->usEncType != WLAN_ENC_DISABLED)
      {
      sprintf( szWep,
               "%s - %u\r",
               apszWepMode[ pcd->usEncType],
               pcd->usTransmitKey);
      }

   // assemble string
   pszStatus = GetStatusString( pcd->ulStatus);
   switch (pcd->ulStatus)
      {
      case WLAN_STATUS_INTERNALERROR:
      case WLAN_STATUS_NOTINSTALLED:
      case WLAN_STATUS_NODATAACCESS:
         strcpy( szText, pszStatus);
         break;

      case WLAN_STATUS_NOCARDDETECTED:
      case WLAN_STATUS_DISABLED:
         sprintf( szText,
                  "%s\r"
                  "%s",
                  szProfileName,
                  pszStatus);
         break;

      case WLAN_STATUS_CONFIGURING:
         sprintf( szText,
                  "%s - %u%%\r"
                  "%s (lan%u)\r"
                  "%s"
                  "%s",
                  szProfileName, pcd->ulSignalPercent,
                  pszStatus, pcd->pd.ulIpInterface,
                  szSSIDInfo,
                  szWep);
         break;

      case WLAN_STATUS_SEARCHING:
         if (pcd->fProfileScanActive)
            sprintf( szText,
                     "%s\r"
                     "%s"
                     "%s"
                     "%s (%u/%u)",
                     szProfileName,
                     szSSIDInfo,
                     szWep,
                     pszStatus,
                     pcd->ulScanRetriesLeft,
                     pcd->ulScanIntervalSeconds);
         else
            sprintf( szText,
                     "%s\r"
                     "%s\r"
                     "%s"
                     "%s",
                     szProfileName,
                     pszStatus,
                     szSSIDInfo,
                     szWep);
         break;

      default:
         // out of range: dont display signal percentage
         if (!pcd->ulSignalPercent)
            sprintf( szText,
                     "%s\r"
                     "%s"
                     "%s"
                     "%s",
                     szProfileName,
                     szSSIDInfo,
                     szWep,
                     pszStatus);

         else
            {
            // display everything including the IP label
            memset( szIpLabel, 0, sizeof( szIpLabel));
            WLanGetInterfaceIpLabel( pcd->pd.ulIpInterface, szIpLabel, sizeof( szIpLabel));

            sprintf( szText,
                     "%s - %u%%\r"
                     "%s\r"
                     "%s"
                     "%s"
                     "lan%u: %s",
                     szProfileName, pcd->ulSignalPercent,
                     pszStatus,
                     szSSIDInfo,
                     szWep,
                     pcd->pd.ulIpInterface, szIpLabel);
            }
         break;
      }


   // check buffer
   if (strlen( szText) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szText);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET ClientLoadInfFile( PSZ pszInfFile)
{
         APIRET         rc = NO_ERROR;
         STARTDATA      stdata;
         CHAR           szParms[2 *  _MAX_PATH];
         ULONG          ulSession;
         PID            pid;

static   PSZ            pszTopic = WLAN_INFTOPIC;

do
   {
   // check parms
   if ((!pszInfFile) ||
       (!*pszInfFile))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // launch INF viewer - ignore error
   strcpy( szParms, pszInfFile);
   sprintf( &szParms[ strlen( szParms)], " \"%s\"", pszTopic);
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length    = sizeof( stdata);
   stdata.PgmName   = "VIEW.EXE";
   stdata.PgmInputs = szParms;

   rc = DosStartSession( &stdata, &ulSession, &pid);

   } while (FALSE);

return rc;
}

