/****************************** Module Header *******************************
*
* Module Name: wlclient.h
*
* Wireless LAN Monitor utility client module header
*
* Copyright (c) WLan Project 2003
*
* $Id: wlclient.h,v 1.3 2005-01-29 15:43:50 cla Exp $
*
* ===========================================================================
*
* This file is part of the WLan Project and is free software.  You can
* redistribute it and/or modify it under the terms of the GNU General
* Public License as published by the Free Software Foundation, in version 2
* as it comes in the "COPYING" file of the WLan Project CVS tree.
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
* for more details.
*
****************************************************************************/

#ifndef WLCLIENT_H
#define WLCLIENT_H

#include <drvapi.h>
#include <profile.h>
#include <client.h>

// #definitions for standalone executable specific INI settings
#define INI_KEYNAME_INITDATA       "InitData"
#define INI_KEYNAME_INITVERSION    "InitVersion"

MRESULT EXPENTRY ClientDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2);

#endif // WLCLIENT_H

