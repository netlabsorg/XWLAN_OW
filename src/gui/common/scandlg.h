/****************************** Module Header *******************************
*
* Module Name: scandlg.h
*
* Wireless LAN Monitor GUI library scan dialog module header
*
* Copyright (c) WLan Project 2003
*
* $Id: scandlg.h,v 1.5 2006-04-26 21:23:37 cla Exp $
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

#ifndef SCANDLG_H
#define SCANDLG_H

#include <profile.h>
#include <properties.h>

/* structure to pass available profiles to scan dialog */
typedef struct _SCANPRFITEM {
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         BOOL           fProtected;
} SCANPRFITEM, *PSCANPRFITEM;

/* structure to control the scan dialog */
typedef struct _SCANDLGDATA {
         HPOINTER       hptrSysIcon;
         HMODULE        hmodResource;
         PSZ            pszHelpLibrary;
         HFILE          hfileDriver;
         PPROPERTIESDATA ppd;

         ULONG          ulAction;
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         BOOL           fProtected;

         ULONG          ulProfileItemCount;
         PSCANPRFITEM   paspi;
} SCANDLGDATA, *PSCANDLGDATA;


/* values for SCANDLGDATA.ulAction */
#define SCAN_ACTION_CONNECT_NONE    0x0000
#define SCAN_ACTION_CONNECT_PROFILE 0x0001
#define SCAN_ACTION_CONNECT_HOTSPOT 0x0002


MRESULT EXPENTRY ScanDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2);
APIRET ScanStoreNetworkInformation( HFILE hfileDriver);

#endif // SCANDLG_H

