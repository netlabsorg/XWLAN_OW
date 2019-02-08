/*****************Module Header *******************************
*
* Module Name: properties.c
*
* Wireless LAN Monitor GUI library properties module
*
* Copyright (c) WLan Project 2003
*
* $Id: properties.c,v 1.34 2008-08-17 21:35:38 cla Exp $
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
                                    PCHAR pBuff, ULONG *pOffset, ULONG Address);

// --------------------------------------------------------------------------

// key for old data
#define INI_KEYNAME_PROPERTIESDATA         "PropertiesData"


// keys for new data
#define INI_KEYNAME_ENABLEPROFILEERRORBEEP       "EnableProfileErrorBeep"
#define INI_KEYNAME_ENABLECONFIGERRORBEEP        "EnableConfigErrorBeep"
#define INI_KEYNAME_ENABLERANGEBEEP              "EnableRangeBeep"
#define INI_KEYNAME_ENABLERADIO                  "EnableRadio"
#define INI_KEYNAME_SCANPROFILESONSTARTUP        "ScanProfilesOnStartup"
#define INI_KEYNAME_SCANPROFILESONREINSERTION    "ScanProfilesOnReinsertion"
#define INI_KEYNAME_SCANINTERVALSECONDS          "ScanIntervalSeconds"
#define INI_KEYNAME_SCANRETRIES                  "ScanRetries"
#define INI_KEYNAME_SCANDLGPOS                   "ScanDlgPos"
#define INI_KEYNAME_ENABLERADIOONSTARTUP         "EnableRadioOnStartup"
#define INI_KEYNAME_DISABLERADIOONSHUTDOWN       "DisableRadioOnShutdown"
#define INI_KEYNAME_DISABLERADIOONDISCONNECT     "DisableRadioOnDisconnect"
#define INI_KEYNAME_DISABLERADIOONDISCONNECTWAIT "DisableRadioOnDisconnectWait"
#define INI_KEYNAME_ACTIONMB1DBL                 "ActionMB1DBL"
#define INI_KEYNAME_ACTIONMB1SDBL                "ActionSMB1DBL"
#define INI_KEYNAME_ACTIONMB1CDBL                "ActionCMB1DBL"
#define INI_KEYNAME_ACTIONMB1ADBL                "ActionAMB1DBL"
#define INI_KEYNAME_IPINTERFACE                  "IpInterface"
#define INI_KEYNAME_DRIVERNAME                   "DriverName"
#define INI_KEYNAME_PROFILENAME                  "ProfileName"
#define INI_KEYNAME_PROFILEPATH                  "ProfilePath"
#define INI_KEYNAME_SCRIPTPATH                   "ScriptPath"
#define INI_KEYNAME_ENABLESCRIPTS                "EnableScripts"
#define INI_KEYNAME_WAITFORSCRIPTS               "WaitForScripts"
#define INI_KEYNAME_BITMAPSTYLE                  "BitmapStyle"
#define INI_KEYNAME_BITMAPROTATION               "BitmapRotation"
#define INI_KEYNAME_LASTBITMAPDIR                "LastBitmapDir"
#define INI_KEYNAME_TCPIPEXECUTESETUP            "TCPIPExecuteSetup"
#define INI_KEYNAME_TCPIPCONFLICTRESOLVE         "TCPIPConflictResolve"
#define INI_KEYNAME_TRIGGERWAN                   "TCPIPTriggerWan"
#define INI_KEYNAME_SETGATEWAYNAME               "TCPIPSetGatewayName"
#define INI_KEYNAME_GATEWAYNAME                  "TCPIPGatewayName"
#define INI_KEYNAME_SETLLAADDRESS                "TCPIPSetLLAAddress"
#define INI_KEYNAME_WPASUPPLICANTVISIBLE         "WPASupplicantVisible"
#define INI_KEYNAME_WPASUPPLICANTDEBUGLEVEL      "WPASupplicantDebugLevel"
#define INI_KEYNAME_DHCPCFG_ENABLECONFIGURE      "DHCPEnableConfigure"
#define INI_KEYNAME_DHCPCFG_RESETCLIENTDB        "DHCPResetClientDb"
#define INI_KEYNAME_DHCPCFG_ENABLELOG            "DHCPEnableLog"
#define INI_KEYNAME_DHCPCFG_DHCLIENTBEEP         "DHCPClientBeep"
#define INI_KEYNAME_DHCPCFG_IFOVERRIDE         	 "DHCPIfOverride"
#define INI_KEYNAME_DHCPCFG_IFOVERRIDENR         "DHCPIfOverrideNr"
#define INI_KEYNAME_DHCPCFG_LOGFILE              "DHCPLogfile"
#define INI_KEYNAME_DHCPCFG_NUMLOGFILES          "DHCPNumLogfiles"
#define INI_KEYNAME_DHCPCFG_LOGFILESIZEKB        "DHCPLogfileSizeKb"
#define INI_KEYNAME_DHCPCFG_RESETLOG             "DHCPResetLog"
#define INI_KEYNAME_WPAWINCOLUMNS                "WpaWinColumns"
#define INI_KEYNAME_WPAWINROWS                   "WpaWinRows"
#define INI_KEYNAME_WPA_CONFIGFILE               "WpaConfFile"
#define INI_KEYNAME_WPA_CONFIGFILENAME           "WpaConfFIleName"

#define INI_KEYNAME_BMP_CONNNONE              NAME_STATUSBITMAPID_CONNNONE
#define INI_KEYNAME_BMP_CONN20                NAME_STATUSBITMAPID_CONN20
#define INI_KEYNAME_BMP_CONN40                NAME_STATUSBITMAPID_CONN40
#define INI_KEYNAME_BMP_CONN60                NAME_STATUSBITMAPID_CONN60
#define INI_KEYNAME_BMP_CONN80                NAME_STATUSBITMAPID_CONN80
#define INI_KEYNAME_BMP_CONN100               NAME_STATUSBITMAPID_CONN100
#define INI_KEYNAME_BMP_NOCARD                NAME_STATUSBITMAPID_NOCARD
#define INI_KEYNAME_BMP_NODRIVER              NAME_STATUSBITMAPID_NODRIVER
#define INI_KEYNAME_BMP_DISABLED              NAME_STATUSBITMAPID_DISABLED
#define INI_KEYNAME_BMP_SEARCHING             NAME_STATUSBITMAPID_SEARCHING
#define INI_KEYNAME_BMP_SCANNING              NAME_STATUSBITMAPID_SCANNING
#define INI_KEYNAME_BMP_CONFIGURING           NAME_STATUSBITMAPID_CONFIGURING
#define INI_KEYNAME_BMP_NODATAACCESS          NAME_STATUSBITMAPID_NODATAACCESS
#define INI_KEYNAME_BMP_IPDISABLED            NAME_STATUSBITMAPID_IPDISABLED
#define INI_KEYNAME_BMP_SCRIPT                NAME_STATUSBITMAPID_SCRIPT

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
 				 ULONG					ulWpaWinColumns;
				 ULONG					ulWpaWinRows;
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
   DosQueryModFromEIP( &hmod, &ulObjNum, sizeof( szDir), szDir, &ulOffs, (ULONG)_getDefaultPath);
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
         CHAR           szFile[ _MAX_PATH];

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

      if (!READINITVALUE( INI_KEYNAME_DISABLERADIOONSHUTDOWN, ppd->fDisableRadioOnShutdown))
         ppd->fDisableRadioOnShutdown = DEFAULT_DISABLERADIOONSHUTDOWN;

      if (!READINITVALUE( INI_KEYNAME_DISABLERADIOONDISCONNECT, ppd->fDisableRadioOnDisconnect))
         ppd->fDisableRadioOnDisconnect = DEFAULT_DISABLERADIOONDISCONNECT;

      if (!READINITVALUE( INI_KEYNAME_DISABLERADIOONDISCONNECTWAIT, ppd->ulDisableRadioOnDisconnectWait))
         ppd->ulDisableRadioOnDisconnectWait = DEFAULT_DISABLERADIOONDISCONNECTWAIT;

      if (!READINITVALUE( INI_KEYNAME_ACTIONMB1DBL, ppd->ulActionMB1DBL))
         ppd->ulActionMB1DBL = DEFAULT_MB1DBLCLICK;

      if (!READINITVALUE( INI_KEYNAME_ACTIONMB1SDBL, ppd->ulActionSMB1DBL))
         ppd->ulActionSMB1DBL = DEFAULT_SMB1DBLCLICK;

      if (!READINITVALUE( INI_KEYNAME_ACTIONMB1CDBL, ppd->ulActionCMB1DBL))
         ppd->ulActionCMB1DBL = DEFAULT_CMB1DBLCLICK;

      if (!READINITVALUE( INI_KEYNAME_ACTIONMB1ADBL, ppd->ulActionAMB1DBL))
         ppd->ulActionAMB1DBL = DEFAULT_AMB1DBLCLICK;

      if (!READINITVALUE( INI_KEYNAME_IPINTERFACE, ppd->ulIpInterface))
         ppd->ulIpInterface = DEFAULT_IPINTERFACE;

      READINITSTRING( INI_KEYNAME_DRIVERNAME, ppd->szDriverName);
      READINITSTRING( INI_KEYNAME_PROFILENAME, ppd->szProfileName);

      }

   // ------------------------------------------------------------------------------

   // always read newer vars separately
   memset( &ppd->swpScanDlg, 0, sizeof( SWP));
   READINITDATA( INI_KEYNAME_SCANDLGPOS, ppd->swpScanDlg);

   READINITSTRING( INI_KEYNAME_PROFILEPATH, ppd->szProfilePath);

   if ((!READINITSTRING( INI_KEYNAME_SCRIPTPATH, ppd->szScriptPath)) ||
       (ppd->szScriptPath[ 0] == 0) ||
       (!WtkDirExists( ppd->szScriptPath)))
      rc = PropertiesGetScriptPath( ppd->szScriptPath, sizeof(  ppd->szScriptPath));

   if (!READINITVALUE( INI_KEYNAME_ENABLERANGEBEEP, ppd->fEnableRangeBeep))
      ppd->fEnableRangeBeep = DEFAULT_ENABLEBEEPRANGE;

   if (!READINITVALUE( INI_KEYNAME_ENABLESCRIPTS, ppd->fEnableScripts))
      ppd->fEnableScripts = DEFAULT_ENABLESCRIPTS;

   if (!READINITVALUE( INI_KEYNAME_WAITFORSCRIPTS,  ppd->fWaitForScripts))
      ppd->fWaitForScripts = DEFAULT_WAITFORSCRIPTS;

   if (!READINITVALUE( INI_KEYNAME_BITMAPSTYLE, ppd->ulBitmapStyle))
      ppd->ulBitmapStyle = DEFAULT_BITMAPSTYLE;

   if (!READINITVALUE( INI_KEYNAME_BITMAPROTATION, ppd->ulBitmapRotation))
      ppd->ulBitmapRotation = DEFAULT_BITMAPROTATION;

   // different handling for bitmap source files
   // memory to be allocated !

   READINITSTRING( INI_KEYNAME_BMP_CONNNONE,     ppd->sbfl.szBmpFileNotConnected);
   READINITSTRING( INI_KEYNAME_BMP_CONN20,       ppd->sbfl.szBmpFileConnected20);
   READINITSTRING( INI_KEYNAME_BMP_CONN40,       ppd->sbfl.szBmpFileConnected40);
   READINITSTRING( INI_KEYNAME_BMP_CONN60,       ppd->sbfl.szBmpFileConnected60);
   READINITSTRING( INI_KEYNAME_BMP_CONN80,       ppd->sbfl.szBmpFileConnected80);
   READINITSTRING( INI_KEYNAME_BMP_CONN100,      ppd->sbfl.szBmpFileConnected100);
   READINITSTRING( INI_KEYNAME_BMP_NOCARD,       ppd->sbfl.szBmpFileNoCard);
   READINITSTRING( INI_KEYNAME_BMP_NODRIVER,     ppd->sbfl.szBmpFileNoDriver);
   READINITSTRING( INI_KEYNAME_BMP_DISABLED,     ppd->sbfl.szBmpFileDisabled);
   READINITSTRING( INI_KEYNAME_BMP_SEARCHING,    ppd->sbfl.szBmpFileSearching);
   READINITSTRING( INI_KEYNAME_BMP_SCANNING,     ppd->sbfl.szBmpFileScanning);
   READINITSTRING( INI_KEYNAME_BMP_CONFIGURING,  ppd->sbfl.szBmpFileConfiguring);
   READINITSTRING( INI_KEYNAME_BMP_NODATAACCESS, ppd->sbfl.szBmpFileNoDataAccess);
   READINITSTRING( INI_KEYNAME_BMP_IPDISABLED,   ppd->sbfl.szBmpFileIpDisabled);
   READINITSTRING( INI_KEYNAME_BMP_SCRIPT,       ppd->sbfl.szBmpFileScript);

   if ((!READINITSTRING( INI_KEYNAME_LASTBITMAPDIR, ppd->szLastBitmapDir)) ||
       (ppd->szLastBitmapDir[ 0] == 0) ||
       (!WtkDirExists( ppd->szLastBitmapDir)))
      rc = PropertiesGetBitmapPath( ppd->szLastBitmapDir, sizeof(  ppd->szLastBitmapDir));

   if (!READINITVALUE( INI_KEYNAME_TCPIPEXECUTESETUP, ppd->fTCPIPExecuteSetup))
      ppd->fTCPIPExecuteSetup = DEFAULT_TCPIPEXECUTESETUP;

   if (!READINITVALUE( INI_KEYNAME_TCPIPCONFLICTRESOLVE, ppd->ulTCPIPConflictResolve))
      ppd->ulTCPIPConflictResolve = DEFAULT_TCPIPCONFLICTRESOLVE;

   if (!READINITVALUE( INI_KEYNAME_TRIGGERWAN, ppd->ulTCPIPTriggerWan))
      ppd->ulTCPIPTriggerWan = DEFAULT_TCPIPTRIGGERWAN;

   if (!READINITVALUE( INI_KEYNAME_SETGATEWAYNAME, ppd->fTCPIPSetGatewayName))
      ppd->fTCPIPSetGatewayName = DEFAULT_TCPIPSETGATEWAYNAME;

   READINITSTRING( INI_KEYNAME_GATEWAYNAME, ppd->szTCPIPGatewayName);

   if (!READINITVALUE( INI_KEYNAME_SETLLAADDRESS, ppd->fTCPIPSetLLAAddress))
      ppd->fTCPIPSetLLAAddress = DEFAULT_TCPIPSETLLAADDRESS;

   if (!READINITVALUE( INI_KEYNAME_WPASUPPLICANTVISIBLE, ppd->fWpaSupplicantVisible))
      ppd->fWpaSupplicantVisible = DEFAULT_WPASUPPLICANTVISIBLE;

   if (READINITVALUE( INI_KEYNAME_WPASUPPLICANTDEBUGLEVEL, ppd->ulWpaSupplicantDebuglevel))
      {
      if (ppd->ulWpaSupplicantDebuglevel > MAX_SUPPLICANTDEBUGLEVEL)
         ppd->ulWpaSupplicantDebuglevel = DEFAULT_WPASUPPLICANTDEBUGLEVEL;
      }
   else
      ppd->ulWpaSupplicantDebuglevel = DEFAULT_WPASUPPLICANTDEBUGLEVEL;

		if (!READINITVALUE( INI_KEYNAME_WPAWINCOLUMNS, ppd->ulWpaWinColumns))		
			 ppd->ulWpaWinColumns = DEFAULT_WPAWINCOLUMNS;
		
		if (!READINITVALUE( INI_KEYNAME_WPAWINROWS, ppd->ulWpaWinRows))		
			 ppd->ulWpaWinRows = DEFAULT_WPAWINROWS;
																																									
		if (!READINITVALUE( INI_KEYNAME_WPA_CONFIGFILE, ppd->fWpaConfigFile))		
			 ppd->fWpaConfigFile = DEFAULT_WPAWPACONF;
		
   if (!READINITSTRING( INI_KEYNAME_WPA_CONFIGFILENAME, ppd->szWpaConfigFile))
      _strncpy_s( ppd->szWpaConfigFile, DEFAULT_WPAWPACONFFILE, sizeof(ppd->szWpaConfigFile) - 1 );

   // ------ DHCP properties
   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_ENABLECONFIGURE, ppd->fEnableConfigure))
      ppd->fEnableConfigure = DEFAULT_DHCPCFG_ENABLECONFIGURE;

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_RESETCLIENTDB, ppd->fResetClientDb))
      ppd->fResetClientDb = DEFAULT_DHCPCFG_RESETCLIENTDB;

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_ENABLELOG, ppd->fEnableLog))
      ppd->fEnableLog = DEFAULT_DHCPCFG_ENABLELOG;

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_DHCLIENTBEEP, ppd->fDhclientBeepEnable))
      ppd->fDhclientBeepEnable = DEFAULT_DHCPCFG_DHCLIENTBEEP;

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_IFOVERRIDE, ppd->fDhIfOverride))
      ppd->fDhIfOverride = DEFAULT_DHCPCFG_DHIFOVERRIDE;

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_IFOVERRIDENR, ppd->ulDhIfOverrideNr))
      ppd->ulDhIfOverrideNr = DEFAULT_DHCPCFG_DHIFOVERRIDENR;

   if (!READINITSTRING( INI_KEYNAME_DHCPCFG_LOGFILE, ppd->szLogfile))
      GetDefaultDHCPLogFile( ppd->szLogfile, sizeof( ppd->szLogfile));

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_NUMLOGFILES, ppd->ulNumLogfiles))
      ppd->ulNumLogfiles = DEFAULT_DHCPCFG_NUMLOGFILES;

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_LOGFILESIZEKB, ppd->ulLogfileSizeKb))
      ppd->ulLogfileSizeKb = DEFAULT_DHCPCFG_LOGFILESIZEKB;

   if (!READINITVALUE( INI_KEYNAME_DHCPCFG_RESETLOG, ppd->fResetLog))
      ppd->fResetLog = DEFAULT_DHCPCFG_RESETLOG;

   // ------------------------------------------------------------------------------

   // correct invalid values
   if (!ppd->ulScanIntervalSeconds) ppd->ulScanIntervalSeconds = 1;
   if (ppd->ulWpaWinColumns < MIN_WPAWINCOLUMNS || ppd->ulWpaWinColumns > MAX_WPAWINCOLUMNS) ppd->ulWpaWinColumns = DEFAULT_WPAWINCOLUMNS;
   if (ppd->ulWpaWinRows < MIN_WPAWINROWS || ppd->ulWpaWinRows > MAX_WPAWINROWS) ppd->ulWpaWinRows = DEFAULT_WPAWINROWS;

   // done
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

   WRITEINITVALUE( INI_KEYNAME_ENABLEPROFILEERRORBEEP,          ppd->fEnableProfileErrorBeep);
   WRITEINITVALUE( INI_KEYNAME_ENABLECONFIGERRORBEEP,           ppd->fEnableConfigErrorBeep);
   WRITEINITVALUE( INI_KEYNAME_ENABLERANGEBEEP,                 ppd->fEnableRangeBeep);

   WRITEINITVALUE( INI_KEYNAME_ENABLERADIO,                     ppd->fEnableRadio);
   WRITEINITVALUE( INI_KEYNAME_SCANPROFILESONSTARTUP,           ppd->fScanProfilesOnStartup);
   WRITEINITVALUE( INI_KEYNAME_SCANPROFILESONREINSERTION,       ppd->fScanProfilesOnReinsertion);
   WRITEINITVALUE( INI_KEYNAME_SCANINTERVALSECONDS,             ppd->ulScanIntervalSeconds);
   WRITEINITVALUE( INI_KEYNAME_SCANRETRIES,                     ppd->ulScanRetries);
   WRITEINITDATA(  INI_KEYNAME_SCANDLGPOS,                      ppd->swpScanDlg);

   WRITEINITVALUE( INI_KEYNAME_ENABLERADIOONSTARTUP,            ppd->ulEnableRadioOnStartup);
   WRITEINITVALUE( INI_KEYNAME_DISABLERADIOONSHUTDOWN,          ppd->fDisableRadioOnShutdown);
   WRITEINITVALUE( INI_KEYNAME_DISABLERADIOONDISCONNECT,        ppd->fDisableRadioOnDisconnect);
   WRITEINITVALUE( INI_KEYNAME_DISABLERADIOONDISCONNECTWAIT,    ppd->ulDisableRadioOnDisconnectWait);

   WRITEINITVALUE( INI_KEYNAME_ACTIONMB1DBL,                    ppd->ulActionMB1DBL);
   WRITEINITVALUE( INI_KEYNAME_ACTIONMB1SDBL,                   ppd->ulActionSMB1DBL);
   WRITEINITVALUE( INI_KEYNAME_ACTIONMB1CDBL,                   ppd->ulActionCMB1DBL);
   WRITEINITVALUE( INI_KEYNAME_ACTIONMB1ADBL,                   ppd->ulActionAMB1DBL);

   WRITEINITVALUE( INI_KEYNAME_IPINTERFACE,                     ppd->ulIpInterface);

   WRITEINITSTRING( INI_KEYNAME_DRIVERNAME,                     ppd->szDriverName);
   WRITEINITSTRING( INI_KEYNAME_PROFILENAME,                    ppd->szProfileName);
   WRITEINITSTRING( INI_KEYNAME_PROFILEPATH,                    ppd->szProfilePath);

	 WRITEINITVALUE( INI_KEYNAME_WPAWINCOLUMNS,                   ppd->ulWpaWinColumns);
   WRITEINITVALUE( INI_KEYNAME_WPAWINROWS,                     	ppd->ulWpaWinRows);

#ifndef DEBUG
   WRITEINITSTRING( INI_KEYNAME_SCRIPTPATH,                     ppd->szScriptPath);
#endif

   WRITEINITVALUE( INI_KEYNAME_ENABLESCRIPTS,                   ppd->fEnableScripts);
   WRITEINITVALUE( INI_KEYNAME_WAITFORSCRIPTS,                  ppd->fWaitForScripts);
   WRITEINITVALUE( INI_KEYNAME_BITMAPSTYLE,                     ppd->ulBitmapStyle);
   WRITEINITVALUE( INI_KEYNAME_BITMAPROTATION,                  ppd->ulBitmapRotation);

#define WRITEINITSTRINGNOTEMPTY(k,v) if (strlen( v)) WRITEINITSTRING(k,v); else DELETEINITDATA(k,v)

   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_CONNNONE,       ppd->sbfl.szBmpFileNotConnected);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_CONN20,         ppd->sbfl.szBmpFileConnected20);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_CONN40,         ppd->sbfl.szBmpFileConnected40);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_CONN60,         ppd->sbfl.szBmpFileConnected60);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_CONN80,         ppd->sbfl.szBmpFileConnected80);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_CONN100,        ppd->sbfl.szBmpFileConnected100);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_NOCARD,         ppd->sbfl.szBmpFileNoCard);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_NODRIVER,       ppd->sbfl.szBmpFileNoDriver);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_DISABLED,       ppd->sbfl.szBmpFileDisabled);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_SEARCHING,      ppd->sbfl.szBmpFileSearching);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_SCANNING,       ppd->sbfl.szBmpFileScanning);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_CONFIGURING,    ppd->sbfl.szBmpFileConfiguring);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_NODATAACCESS,   ppd->sbfl.szBmpFileNoDataAccess);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_IPDISABLED,     ppd->sbfl.szBmpFileIpDisabled);
   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_BMP_SCRIPT,         ppd->sbfl.szBmpFileScript);

   WRITEINITSTRINGNOTEMPTY( INI_KEYNAME_LASTBITMAPDIR,      ppd->szLastBitmapDir);

   WRITEINITVALUE( INI_KEYNAME_TCPIPEXECUTESETUP,           ppd->fTCPIPExecuteSetup);
   WRITEINITVALUE( INI_KEYNAME_TCPIPCONFLICTRESOLVE,        ppd->ulTCPIPConflictResolve);
   WRITEINITVALUE( INI_KEYNAME_TRIGGERWAN,                  ppd->ulTCPIPTriggerWan);

   WRITEINITVALUE( INI_KEYNAME_SETGATEWAYNAME,              ppd->fTCPIPSetGatewayName);
   WRITEINITSTRING( INI_KEYNAME_GATEWAYNAME,                ppd->szTCPIPGatewayName);
   WRITEINITVALUE( INI_KEYNAME_SETLLAADDRESS,               ppd->fTCPIPSetLLAAddress);


   WRITEINITVALUE( INI_KEYNAME_WPASUPPLICANTVISIBLE,        ppd->fWpaSupplicantVisible);
   WRITEINITVALUE( INI_KEYNAME_WPASUPPLICANTDEBUGLEVEL,     ppd->ulWpaSupplicantDebuglevel);
   WRITEINITVALUE( INI_KEYNAME_WPA_CONFIGFILE,        			ppd->fWpaConfigFile);
   WRITEINITSTRING(INI_KEYNAME_WPA_CONFIGFILENAME,          ppd->szWpaConfigFile);

   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_ENABLECONFIGURE,     ppd->fEnableConfigure);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_RESETCLIENTDB,       ppd->fResetClientDb);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_ENABLELOG,           ppd->fEnableLog);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_DHCLIENTBEEP,        ppd->fDhclientBeepEnable);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_IFOVERRIDE,        	ppd->fDhIfOverride);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_IFOVERRIDENR,       	ppd->ulDhIfOverrideNr);
   WRITEINITSTRING( INI_KEYNAME_DHCPCFG_LOGFILE,            ppd->szLogfile);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_NUMLOGFILES,         ppd->ulNumLogfiles);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_LOGFILESIZEKB,       ppd->ulLogfileSizeKb);
   WRITEINITVALUE( INI_KEYNAME_DHCPCFG_RESETLOG,            ppd->fResetLog);

   // done
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

APIRET _getSubPath( PSZ pszBuffer, ULONG ulBuflen, PSZ pszSubdir)
{
         APIRET         rc = NO_ERROR;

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

   // if directory does not exist, create it
   if (!WtkDirExists( pszBuffer))
      WtkCreatePath( pszBuffer);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET PropertiesGetScriptPath( PSZ pszBuffer, ULONG ulBuflen)
{
return _getSubPath( pszBuffer, ulBuflen, "\\xwlan\\script");
}

APIRET PropertiesGetBitmapPath( PSZ pszBuffer, ULONG ulBuflen)
{
return _getSubPath( pszBuffer, ulBuflen, "\\xwlan\\bitmap");
}

APIRET PropertiesGetWpaConfigFile(BOOL *fWpaConfigFile, PSZ pszBuffer, ULONG ulBuflen)
	{
	APIRET rc;
	
	rc = READINITVALUEP(INI_KEYNAME_WPA_CONFIGFILE, fWpaConfigFile, sizeof(fWpaConfigFile) );
  rc &= READINITSTRING( INI_KEYNAME_DRIVERNAME, pszBuffer);
	
	return rc;
	}
