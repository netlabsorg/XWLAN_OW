/****************************** Module Header *******************************
*
* Module Name: scandlg.h
*
* Wireless LAN Monitor GUI library scan dialog module header
*
* Copyright (c) WLan Project 2003
*
* $Id: scandlg.h,v 1.2 2005-09-29 20:42:16 cla Exp $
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

typedef struct _SCANDLGDATA {
         HPOINTER       hptrSysIcon;
         HMODULE        hmodResource;
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         BOOL           fConnect;
         PSZ            pszHelpLibrary;
         HFILE          hfileDriver;
} SCANDLGDATA, *PSCANDLGDATA;

MRESULT EXPENTRY ScanDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2);
APIRET ScanStoreNetworkInformation( HFILE hfileDriver);

#endif // SCANDLG_H

