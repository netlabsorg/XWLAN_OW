/****************************** Module Header *******************************
*
* Module Name: client.h
*
* Wireless LAN Monitor GUI library client module header
*
* Copyright (c) WLan Project 2003
*
* $Id: client.h,v 1.9 2004-10-19 21:43:57 cla Exp $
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

#ifndef CLIENT_H
#define CLIENT_H

#include <drvapi.h>
#include <profile.h>

/* macros for status retrieval */
#define CLIENT_CARDDETECTED(ptr)    (ptr->ulStatus > WLAN_STATUS_NOCARDDETECTED)
#define CLIENT_RADIOISACTIVE(ptr)   (ptr->fRadioIsActive)
#define CLIENT_SEARCHING(ptr)       (ptr->ulStatus == WLAN_STATUS_SEARCHING)
#define CLIENT_SCANNING(ptr)        ((ptr->ulStatus == WLAN_STATUS_SEARCHING) && \
                                     (ptr->fProfileScanActive))
#define CLIENT_CARDINSERTED(ptr)    (ptr->ulStatus == WLAN_STATUS_SEARCHING)

#define CLIENT_CONFIGURING(ptr)     (ptr->ulStatus == WLAN_STATUS_CONFIGURING)

// actions for mouse clicks
#define CLIENT_MB1DBL_NEXTPRFSCAN      0
#define CLIENT_MB1DBL_NEXTPRF          1
#define CLIENT_MB1DBL_ENABLERADIO      2
#define CLIENT__MAX_MB1DBL CLIENT_MB1DBL_ENABLERADIO + 1

/* defaults for properties */
#define DEFAULT_ENABLERADIO     TRUE
#define DEFAULT_SCANONSTARTUP   FALSE
#define DEFAULT_SCANONREINSERT  FALSE
#define DEFAULT_SCANINTERVAL    2
#define DEFAULT_SCANRETRIES     3600
#define DEFAULT_MB1DBLCLICK     CLIENT_MB1DBL_NEXTPRFSCAN
#define DEFAULT_BEEPPROFILEERR  TRUE
#define DEFAULT_BEEPCONFIGERR   TRUE

/* ranges for spinbuttons */
#define RANGE_MIN_SCANINTERVAL  2
#define RANGE_MAX_SCANINTERVAL  60
#define RANGE_MIN_SCANRETRIES   1
#define RANGE_MAX_SCANRETRIES   3600


// values for PROPERTIESDATA.ulEnableRadioOnStartup
#define RADIO_USESAVEDVALUE    0
#define RADIO_ENABLEONSTARTUP  1
#define RADIO_DISABLEONSTARTUP 2

// window data - only used by the executable version,
// as all this is handled by XCenter for the widget
typedef struct _WINDATA {
         ULONG          cb;
         SWP            swp;
         CHAR           szFont[ 32];
         ULONG          ulFgColor;
         ULONG          ulBgColor;

         BOOL           fHideTasklistEntry;
         BOOL           fStayOnTop;
         ULONG          ulWindowScale;

         // legacy executable GUI part
         BOOL           fShowSSID;

} WINDATA, *PWINDATA;

// make sure to increase version number if
// structure for properties data gets modified
#define VERSION_PROPERTIESDATA       0x1002
typedef struct _PROPERTIESDATA {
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
} PROPERTIESDATA, *PPROPERTIESDATA;

typedef struct _CLIENTDATA {

         // GUI part
         BOOL           fWindowInitialized;
         HMODULE        hmodResource;
         BOOL           fSeparateResourceFile;
         HWND           hwnd;
         HWND           hwndMenu;
         TID            tidProfileScan;
         WINDATA        wd;
         PDRIVERLIST    pdl;
         CHAR           szHelpLibrary[ _MAX_PATH];
         CHAR           szInfLibrary[ _MAX_PATH];

         PROPERTIESDATA pd;
         CHAR           szFirstProfileName[ PROFILE_NAME_MAXLEN + 1];
         CHAR           szConfiguredProfileName[ PROFILE_NAME_MAXLEN + 1];
         CHAR           szProfilePath[ _MAX_PATH];


         // control part
         BOOL           fDriverInstalled;
         BOOL           fRadioControlable;
         HFILE          hfileDriver;
         HEV            hevDriverAccess;
         HEV            hevProfilesAccess;
         ULONG          ulStatus;
         ULONG          ulSignal;
         ULONG          ulSignalPercent;
         ULONG          ulTxRate;
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         BOOL           fRadioIsActive;
         BOOL           fScanOnCardInserted;

         BOOL           fProfileScanActive;
         ULONG          ulScanIntervalSeconds;
         ULONG          ulScanRetriesLeft;
         USHORT         usFirstProfileID;

         BOOL           fIpConfigPending;
         USHORT         usConfiguredProfileID;
         BOOL           fIpInterfaceConfigured;
         BOOL           fIpInterfaceDisabled;
         ULONG          ulConflictingInterface;

         USHORT         usEncType;
         USHORT         usTransmitKey;

         // executable only control part
         HWND           hwndBubbleHelp;

} CLIENTDATA, *PCLIENTDATA;

// prototypes
VOID  ClientInitialize( HWND hwnd, PCLIENTDATA pcd, PSZ pszNlsResStem, PSZ pszNlsHlpStem);
VOID ClientLaunchPropertiesNotebook( HWND hwnd, PCLIENTDATA pcd);

VOID ClientForceInterfaceConfiguration( PCLIENTDATA pcd);
VOID  ClientStartProfilesScan( PCLIENTDATA pcd, ULONG ulOptions);
#define CLIENT_PROFILESCAN_STARTATONCE       0x0001
#define CLIENT_PROFILESCAN_ONREINSERTONLY    0x0002
VOID  ClientStopProfilesScan( PCLIENTDATA pcd);

VOID ClientPaint(HWND hwnd, PCLIENTDATA pcd);

BOOL ClientReadProperties( PCLIENTDATA pcd);
BOOL ClientWriteProperties( PCLIENTDATA pcd);

BOOL ClientActivateCurrentProfile( PCLIENTDATA pcd);
BOOL ClientActivateNextProfile( PCLIENTDATA pcd, BOOL fAutomaticSelection);

BOOL ClientCheckWLanStatus( PCLIENTDATA pcd);
BOOL ClientCheckWLanStrength( PCLIENTDATA pcd);

BOOL ClientMaintainContextMenu( PCLIENTDATA pcd, HWND hwndMenu);
BOOL ClientExecuteCommands( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId);
BOOL ClientExecuteTimer( HWND hwnd, PCLIENTDATA pcd, ULONG ulTimerId);

BOOL ClientExecuteMouseAction( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId);

BOOL ClientDestroyResources( HWND hwnd, PCLIENTDATA pcd);
APIRET ClientDetermineTooltipText( PCLIENTDATA pcd, PSZ pszBuffer, ULONG ulBuflen);

APIRET ClientLoadInfFile( PSZ pszInfFile);

#endif // CLIENT_H

