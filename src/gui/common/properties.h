/****************************** Module Header *******************************
*
* Module Name: properties.h
*
* Wireless LAN Monitor GUI library properties module header
*
* Copyright (c) WLan Project 2003
*
* $Id: properties.h,v 1.29 2008-08-17 21:35:38 cla Exp $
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

#ifndef PROPERTIES_H
#define PROPERTIES_H

#include <status.h>

typedef struct _PROPERTIESDATA {
         BOOL           fEnableProfileErrorBeep;
         BOOL           fEnableConfigErrorBeep;
         BOOL           fEnableRangeBeep;
         BOOL           fEnableRadio;
         BOOL           fScanProfilesOnStartup;
         BOOL           fScanProfilesOnReinsertion;
         ULONG          ulScanIntervalSeconds;
         SWP            swpScanDlg;
         ULONG          ulScanRetries;
         ULONG          ulEnableRadioOnStartup;
         BOOL           fDisableRadioOnShutdown;
         BOOL           fDisableRadioOnDisconnect;
         ULONG          ulDisableRadioOnDisconnectWait;
         ULONG          ulActionMB1DBL;
         ULONG          ulActionSMB1DBL;
         ULONG          ulActionCMB1DBL;
         ULONG          ulActionAMB1DBL;
         ULONG          ulIpInterface;
         CHAR           szDriverName[ 16];
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         CHAR           szProfilePath[ _MAX_PATH];
         CHAR           szLastBitmapDir[ _MAX_PATH];
         CHAR           szScriptPath[ _MAX_PATH];
         BOOL           fEnableScripts;
         BOOL           fWaitForScripts;
         ULONG          ulBitmapStyle;
         ULONG          ulBitmapRotation;
         BOOL           fTCPIPExecuteSetup;
         ULONG          ulTCPIPConflictResolve;
         ULONG          ulTCPIPTriggerWan;
         BOOL           fTCPIPSetGatewayName;
         CHAR           szTCPIPGatewayName[ 32];
         BOOL           fTCPIPSetLLAAddress;
         BOOL           fWpaSupplicantVisible;
         ULONG          ulWpaSupplicantDebuglevel;
         /* global DHCP configuration options from struct DHCPCFG */
         BOOL           fEnableConfigure;
         BOOL           fResetClientDb;
         BOOL           fEnableLog;
         BOOL           fDhclientBeepEnable;
         BOOL           fDhIfOverride;
				 ULONG					ulDhIfOverrideNr;
         CHAR           szLogfile[ CCHMAXPATH];
         ULONG          ulNumLogfiles;
         ULONG          ulLogfileSizeKb;
         BOOL           fResetLog;
				 /* wpa_supplicant window size and .conf file */
				 ULONG					ulWpaWinColumns;
				 ULONG					ulWpaWinRows;
         BOOL           fWpaConfigFile;
         CHAR           szWpaConfigFile[ _MAX_PATH];
         STATUSBITMAPFILELIST sbfl;

} PROPERTIESDATA, *PPROPERTIESDATA;

// values for PROPERTIESDATA.ulActionMB1DBL
#define MOUSE_MB1DBL_NEXTPRFSCAN      0
#define MOUSE_MB1DBL_NEXTPRF          1
#define MOUSE_MB1DBL_ENABLERADIO      2
#define MOUSE_MB1DBL_DISABLETCPIP     3
#define MOUSE_MB1DBL_DLGPROPERTIES    4
#define MOUSE_MB1DBL_DLGHOTSPOTSCAN   5
#define MOUSE_MB1DBL_DLGEDITPROFILE   6
#define MOUSE__MAX_MB1DBL MOUSE_MB1DBL_DLGEDITPROFILE + 1

// values for PROPERTIESDATA.ulEnableRadioOnStartup
#define RADIO_USESAVEDVALUE    0
#define RADIO_ENABLEONSTARTUP  1
#define RADIO_DISABLEONSTARTUP 2

// values for PROPERTIESDATA.ulBitmapStyle
#define BITMAPSTYLE_WIDTH_SYSTEM      0
#define BITMAPSTYLE_WIDTH_16          1
#define BITMAPSTYLE_WIDTH_20          2

// values for PROPERTIESDATA.ulBitmapRotation
#define BITMAPSTYLE_ROTATION_0      0
#define BITMAPSTYLE_ROTATION_90     1
#define BITMAPSTYLE_ROTATION_180    2
#define BITMAPSTYLE_ROTATION_270    3

// values for PROPERTIESDATA.ulTCPIPConflictResolve
#define TCPIP_CONFLICTRESOLVE_PROMPT    0
#define TCPIP_CONFLICTRESOLVE_KEEPWLAN  1
#define TCPIP_CONFLICTRESOLVE_KEEPOTHER 2
#define TCPIP_CONFLICTRESOLVE_AUTO      3

// values for PROPERTIESDATA.ulDhIfOverrideNr
#define DHCP_IFOVERRIDEDEFAULTNR    		4

// range for PROPERTIESDATA.ulScanIntervalSeconds
#define MIN_SCANINTERVAL  2
#define MAX_SCANINTERVAL  60

// range for PROPERTIESDATA.ulScanRetries
#define MIN_SCANRETRIES   1
#define MAX_SCANRETRIES   3600

// range for PROPERTIESDATA.ulWpaWinColumns
#define MIN_WPAWINCOLUMNS 20
#define MAX_WPAWINCOLUMNS 180

// range for PROPERTIESDATA.ulWpaWinRows
#define MIN_WPAWINROWS   	5
#define MAX_WPAWINROWS   	150

// range for PROPERTIESDATA.ulDisableRadioOnDisconnectWait
#define MIN_DISABLERADIOONDISCONNECTWAIT   1
#define MAX_DISABLERADIOONDISCONNECTWAIT  60

// range for PROPERTIESDATA.ulWpaSupplicantDebuglevel
#define SUPPLICANTDEBUGLEVEL_MSGDUMP    WLAN_SUPPLICANTDEBUGLEVEL_MSGDUMP
#define SUPPLICANTDEBUGLEVEL_DEBUG      WLAN_SUPPLICANTDEBUGLEVEL_DEBUG
#define SUPPLICANTDEBUGLEVEL_INFO       WLAN_SUPPLICANTDEBUGLEVEL_INFO
#define SUPPLICANTDEBUGLEVEL_WARNING    WLAN_SUPPLICANTDEBUGLEVEL_WARNING
#define SUPPLICANTDEBUGLEVEL_ERROR      WLAN_SUPPLICANTDEBUGLEVEL_ERROR

#define MIN_SUPPLICANTDEBUGLEVEL        SUPPLICANTDEBUGLEVEL_MSGDUMP
#define MAX_SUPPLICANTDEBUGLEVEL        SUPPLICANTDEBUGLEVEL_ERROR

// defaults for properties
#define DEFAULT_BEEPPROFILEERR                   TRUE
#define DEFAULT_BEEPCONFIGERR                    TRUE
#define DEFAULT_ENABLEBEEPRANGE                  TRUE
#define DEFAULT_ENABLERADIO                      TRUE
#define DEFAULT_SCANONSTARTUP                    FALSE
#define DEFAULT_SCANONREINSERT                   FALSE
#define DEFAULT_SCANINTERVALSECONDS              MIN_SCANINTERVAL
#define DEFAULT_SCANRETRIES                      MAX_SCANRETRIES
#define DEFAULT_ENABLERADIOONSTARTUP             RADIO_USESAVEDVALUE
#define DEFAULT_DISABLERADIOONSHUTDOWN           FALSE
#define DEFAULT_DISABLERADIOONDISCONNECT         FALSE
#define DEFAULT_DISABLERADIOONDISCONNECTWAIT     MIN_DISABLERADIOONDISCONNECTWAIT
#define DEFAULT_MB1DBLCLICK                      MOUSE_MB1DBL_ENABLERADIO
#define DEFAULT_SMB1DBLCLICK                     MOUSE_MB1DBL_DLGPROPERTIES
#define DEFAULT_CMB1DBLCLICK                     MOUSE_MB1DBL_DLGHOTSPOTSCAN
#define DEFAULT_AMB1DBLCLICK                     MOUSE_MB1DBL_DLGEDITPROFILE
#define DEFAULT_IPINTERFACE                      -1
#define DEFAULT_ENABLESCRIPTS                    TRUE
#define DEFAULT_WAITFORSCRIPTS                   TRUE
#define DEFAULT_BITMAPSTYLE                      BITMAPSTYLE_WIDTH_SYSTEM
#define DEFAULT_BITMAPROTATION                   BITMAPSTYLE_ROTATION_0
#define DEFAULT_TCPIPEXECUTESETUP                FALSE
#define DEFAULT_TCPIPCONFLICTRESOLVE             TCPIP_CONFLICTRESOLVE_PROMPT
#define DEFAULT_DHIFOVERRIDENR             			 DHCP_IFOVERRIDEDEFAULTNR
#define DEFAULT_TCPIPTRIGGERWAN                  FALSE
#define DEFAULT_TCPIPSETGATEWAYNAME              FALSE
#define DEFAULT_TCPIPSETLLAADDRESS               TRUE
#define DEFAULT_WPASUPPLICANTVISIBLE             FALSE
#define DEFAULT_WPASUPPLICANTDEBUGLEVEL          SUPPLICANTDEBUGLEVEL_INFO
#define DEFAULT_WPAWINCOLUMNS          					 80
#define DEFAULT_WPAWINROWS          						 25	
#define DEFAULT_WPAWPACONF											 FALSE
#define DEFAULT_WPAWPACONFFILE									 "wpa_supplicant.conf"
// defaults or DHCP Config values see tcpdhcp.h

// prototypes
BOOL ReadProperties( PPROPERTIESDATA ppd);
BOOL WriteProperties( PPROPERTIESDATA ppd);

APIRET PropertiesGetScriptPath( PSZ pszBuffer, ULONG ulBuflen);
APIRET PropertiesGetBitmapPath( PSZ pszBuffer, ULONG ulBuflen);
APIRET PropertiesGetWpaConfigFile(BOOL *fWpaConfigFile, PSZ pszBuffer, ULONG ulBuflen);
;
#endif // PROPERTIES_H

