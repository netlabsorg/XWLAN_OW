/****************************** Module Header *******************************
*
* Module Name: status.h
*
* Wireless LAN Monitor GUI library status module header
*
* Copyright (c) WLan Project 2003
*
* $Id: status.h,v 1.6 2005-01-16 15:02:04 cla Exp $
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

#ifndef STATUS_H
#define STATUS_H

#include <drvapi.h>

// #definitions for resource strings
#define WLAN_STATUS_STRING_MAXLEN 64

#define NAME_STATUSBITMAPID_CONNNONE              "BitmapFile_NotConnected"
#define NAME_STATUSBITMAPID_CONN20                "BitmapFile_Connected20"
#define NAME_STATUSBITMAPID_CONN40                "BitmapFile_Connected40"
#define NAME_STATUSBITMAPID_CONN60                "BitmapFile_Connected60"
#define NAME_STATUSBITMAPID_CONN80                "BitmapFile_Connected80"
#define NAME_STATUSBITMAPID_CONN100               "BitmapFile_Connected100"
#define NAME_STATUSBITMAPID_NOCARD                "BitmapFile_NoCard"
#define NAME_STATUSBITMAPID_NODRIVER              "BitmapFile_NoDriver"
#define NAME_STATUSBITMAPID_DISABLED              "BitmapFile_Disabled"
#define NAME_STATUSBITMAPID_SEARCHING             "BitmapFile_Searching"
#define NAME_STATUSBITMAPID_SCANNING              "BitmapFile_Scanning"
#define NAME_STATUSBITMAPID_CONFIGURING           "BitmapFile_Configuring"
#define NAME_STATUSBITMAPID_NODATAACCESS          "BitmapFile_NoDataAccess"
#define NAME_STATUSBITMAPID_IPDISABLED            "BitmapFile_IpDisabled"
#define NAME_STATUSBITMAPID_SCRIPT                "BitmapFile_Script"


// define name list and data strcuture
// !!! keep the order in both lists !!!
#define STATUS_BITMAP_NAMELIST { NAME_STATUSBITMAPID_CONNNONE,     \
                                 NAME_STATUSBITMAPID_CONN20,       \
                                 NAME_STATUSBITMAPID_CONN40,       \
                                 NAME_STATUSBITMAPID_CONN60,       \
                                 NAME_STATUSBITMAPID_CONN80,       \
                                 NAME_STATUSBITMAPID_CONN100,      \
                                 NAME_STATUSBITMAPID_NOCARD,       \
                                 NAME_STATUSBITMAPID_NODRIVER,     \
                                 NAME_STATUSBITMAPID_DISABLED,     \
                                 NAME_STATUSBITMAPID_SEARCHING,    \
                                 NAME_STATUSBITMAPID_SCANNING,     \
                                 NAME_STATUSBITMAPID_CONFIGURING,  \
                                 NAME_STATUSBITMAPID_NODATAACCESS, \
                                 NAME_STATUSBITMAPID_IPDISABLED,   \
                                 NAME_STATUSBITMAPID_SCRIPT}

typedef struct _STATUSBITMAPFILELIST {
  PSZ            pszBmpFileNotConnected;
  PSZ            pszBmpFileConnected20;
  PSZ            pszBmpFileConnected40;
  PSZ            pszBmpFileConnected60;
  PSZ            pszBmpFileConnected80;
  PSZ            pszBmpFileConnected100;
  PSZ            pszBmpFileNoCard;
  PSZ            pszBmpFileNoDriver;
  PSZ            pszBmpFileDisabled;
  PSZ            pszBmpFileSearching;
  PSZ            pszBmpFileScanning;
  PSZ            pszBmpFileConfiguring;
  PSZ            pszBmpFileNoDataAccess;
  PSZ            pszBmpFileIpDisabled;
  PSZ            pszBmpFileScript;
} STATUSBITMAPFILELIST, *PSTATUSBITMAPFILELIST;

BOOL LoadStatusStrings( HMODULE hmodResource, ULONG ulBaseResId);
BOOL LoadSignalBitmaps( HMODULE hmodResource, PSTATUSBITMAPFILELIST psbfl,
                        ULONG ulBitmapSize, BOOL fForceReload);

PSZ GetStatusString( ULONG ulStatus);
HBITMAP GetSignalBitmap( ULONG ulStatus);

VOID ReleaseStatusResources( VOID);

#endif // STATUS_H

