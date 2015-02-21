/****************************** Module Header *******************************
*
* Module Name: client.h
*
* Wireless LAN Monitor GUI library client module header
*
* Copyright (c) WLan Project 2003
*
* $Id: client.h,v 1.49 2008-08-17 21:35:37 cla Exp $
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
#include <properties.h>

/* macros for status retrieval */
#define CLIENT_CARDDETECTED(ptr)    (ptr->ulStatus > WLAN_STATUS_NOCARDDETECTED)
#define CLIENT_RADIOISACTIVE(ptr)   (ptr->fRadioIsActive)
#define CLIENT_SEARCHING(ptr)       (ptr->ulStatus == WLAN_STATUS_SEARCHING)
#define CLIENT_SCANNING(ptr)        ((ptr->ulStatus == WLAN_STATUS_SEARCHING) && \
                                     (ptr->fProfileScanActive))
#define CLIENT_CARDINSERTED(ptr)    (ptr->ulStatus == WLAN_STATUS_SEARCHING)

#define CLIENT_CONFIGURING(ptr)     (ptr->ulStatus == WLAN_STATUS_CONFIGURING)
#define CLIENT_EXECUTINGSCRIPT(ptr) (ptr->ulStatus == WLAN_STATUS_SCRIPT)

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

typedef struct _CLIENTDATA {

         // GUI part
         BOOL           fWindowInitialized;
         HMODULE        hmodResource;
         HPOINTER       hptrSysIcon;

         BOOL           fSeparateResourceFile;
         HWND           hwnd;
         HWND           hwndMenu;
         TID            tidProfileScan;
         WINDATA        wd;
         PDRIVERLIST    pdl;
         CHAR           szHelpLibrary[ _MAX_PATH];
         CHAR           szInfLibrary[ _MAX_PATH];

         BOOL           fStartScriptPending;
         BOOL           fScriptOnRadioEnablePending;
         BOOL           fCallStopScriptOnDisconnect;

         CHAR           szFirstProfileName[ PROFILE_NAME_MAXLEN + 1];
         CHAR           szConfiguredProfileName[ PROFILE_NAME_MAXLEN + 1];
				 int						iCount;		// 20150220 AB x 0.5s until wpa_supplicant reassings

         PROPERTIESDATA pd;

         // control part
         BOOL           fDriverInstalled;
         BOOL           fRadioControlable;
         BOOL           fWepSupported;
         BOOL           fWpaSupported;
         BOOL           fScanSupported;
         BOOL           fMultipleNetworks;
         HFILE          hfileDriver;
         HEV            hevDriverAccess;
         HEV            hevProfilesAccess;
         ULONG          ulStatus;
         ULONG          ulSignal;
         ULONG          ulSignalPercent;
         ULONG          ulTxRate;
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         ULONG          ulGlobalCapabilities;
         BOOL           fRadioIsActive;
         BOOL           fScanOnCardInserted;
         ULONG          ulDriverId;
         TID            tidScript;
         BOOL           fDisableTimerActive;

         BOOL           fProfileScanActive;
         ULONG          ulScanIntervalSeconds;
         ULONG          ulScanRetriesLeft;
         USHORT         usFirstProfileID;

         BOOL           fIpConfigPending;
         BOOL           fIpInterfaceConfigured;
         ULONG          ulConflictingInterface;
         BOOL           fProfileSelectedByUser;

         USHORT         usEncType;
         USHORT         usTransmitKey;

         // executable only control part
         HWND           hwndBubbleHelp;

} CLIENTDATA, *PCLIENTDATA;


typedef struct _WIDGETDIMENSIONS {
         ULONG          ulFrameSize;
         ULONG          ulWidgetSize;
         ULONG          ulBitmapSize;
         ULONG          ulBorderWidth;
         ULONG          ulBitmapMargin;
}  WIDGETDIMENSIONS, *PWIDGETDIMENSIONS;


// window message to receive notification about a successful drop
// posted by ClientProcessManipulationRequest, called on DM_DRAGOVER and DM_DROP
// on message call ClientPerformManipulationAction with pcd and mp1 as parameter
//
// Message: WM_USER_PERFORMDOPACTION
//     mp1: PSZ Drag Source
//     mp2: NULL
#define WM_USER_PERFORMDOPACTION  (WM_USER + 0x1111)

// prototypes

VOID ClientInitialize( HWND hwnd, PCLIENTDATA pcd, ULONG ulProgType);
#define XWLAN_CLIENTTYPE_WGT 0
#define XWLAN_CLIENTTYPE_EXE 1

HEV ClientGetExclusiveProfilesAccess( VOID);
HEV ClientGetExclusiveDriverAccess( PSZ pszDriverName);
VOID ClientReleaseExclusiveAccess( HEV hev);

APIRET ClientDetermineWidgetDimensions( PCLIENTDATA pcd, PWIDGETDIMENSIONS pwd);
VOID ClientSizeStandaloneWidget( HWND hwnd, PCLIENTDATA pcd);
VOID ClientLaunchPropertiesNotebook( HWND hwnd, PCLIENTDATA pcd);

PSZ ClientGetProfileList( VOID);
VOID  ClientStartProfilesScan( PCLIENTDATA pcd, ULONG ulOptions);
#define CLIENT_PROFILESCAN_STARTATONCE       0x0001
#define CLIENT_PROFILESCAN_ONREINSERTONLY    0x0002
VOID  ClientStopProfilesScan( PCLIENTDATA pcd);

VOID ClientPaint(HWND hwnd, PCLIENTDATA pcd);
BOOL ClientMaintainContextMenu( PCLIENTDATA pcd, HWND hwndMenu);
BOOL ClientExecuteCommands( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId);
BOOL ClientExecuteTimer( HWND hwnd, PCLIENTDATA pcd, ULONG ulTimerId);
BOOL ClientExecuteMouseAction( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId, USHORT usKbdFlags);

BOOL ClientDestroyResources( HWND hwnd, PCLIENTDATA pcd);
APIRET ClientDetermineTooltipText( PCLIENTDATA pcd, PSZ pszBuffer, ULONG ulBuflen);
APIRET ClientLoadInfFile( PSZ pszInfFile, PSZ pszTopic);
ULONG ClientGetIpInferfaceForDriver( PSZ pszDriverName, HFILE hfileDriver,
                                     PBOOL pfFromDriver);

MRESULT ClientProcessManipulationRequest( PCLIENTDATA pcd, MPARAM mp, BOOL fDrop);
BOOL ClientDetermineNewBitmapSet( PCLIENTDATA pcd, PSZ pszSource,
                                  PSTATUSBITMAPFILELIST psbflCurrent,
                                  PSTATUSBITMAPFILELIST psbflNew);
BOOL ClientPerformManipulationAction( PCLIENTDATA pcd, PSZ pszSource);
VOID ClientMergeDhcpProperties( PPROFILEDATA pprf, PPROPERTIESDATA pprop);

#endif // CLIENT_H

