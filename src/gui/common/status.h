/****************************** Module Header *******************************
*
* Module Name: status.h
*
* Wireless LAN Monitor GUI library status module header
*
* Copyright (c) WLan Project 2003
*
* $Id: status.h,v 1.16 2005-05-15 19:05:57 cla Exp $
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

// define filename extensions
#define FILEEXT_BMP  ".bmp"

// names used by
// - properties.c
// - IsStatusBitmapInFolder
//
// NOTE: the name part after the underscore is used as file basename !!!
//       DON'T CHANGE WITHOUT URGENT REASON !!!

#define NAME_STATUSBITMAP_SETNAME                 "BitmapFile_Setname"

#define NAME_STATUSBITMAPID_CONNNONE              "BitmapFileId_NotConnected"
#define NAME_STATUSBITMAPID_CONN20                "BitmapFileId_Connected20"
#define NAME_STATUSBITMAPID_CONN40                "BitmapFileId_Connected40"
#define NAME_STATUSBITMAPID_CONN60                "BitmapFileId_Connected60"
#define NAME_STATUSBITMAPID_CONN80                "BitmapFileId_Connected80"
#define NAME_STATUSBITMAPID_CONN100               "BitmapFileId_Connected100"
#define NAME_STATUSBITMAPID_NOCARD                "BitmapFileId_NoCard"
#define NAME_STATUSBITMAPID_NODRIVER              "BitmapFileId_NoDriver"
#define NAME_STATUSBITMAPID_DISABLED              "BitmapFileId_Disabled"
#define NAME_STATUSBITMAPID_SEARCHING             "BitmapFileId_Searching"
#define NAME_STATUSBITMAPID_SCANNING              "BitmapFileId_Scanning"
#define NAME_STATUSBITMAPID_CONFIGURING           "BitmapFileId_Configuring"
#define NAME_STATUSBITMAPID_NODATAACCESS          "BitmapFileId_NoDataAccess"
#define NAME_STATUSBITMAPID_IPDISABLED            "BitmapFileId_IpDisabled"
#define NAME_STATUSBITMAPID_SCRIPT                "BitmapFileId_Script"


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
  CHAR           szBmpFileNotConnected[ _MAX_PATH];
  CHAR           szBmpFileConnected20[ _MAX_PATH];
  CHAR           szBmpFileConnected40[ _MAX_PATH];
  CHAR           szBmpFileConnected60[ _MAX_PATH];
  CHAR           szBmpFileConnected80[ _MAX_PATH];
  CHAR           szBmpFileConnected100[ _MAX_PATH];
  CHAR           szBmpFileNoCard[ _MAX_PATH];
  CHAR           szBmpFileNoDriver[ _MAX_PATH];
  CHAR           szBmpFileDisabled[ _MAX_PATH];
  CHAR           szBmpFileSearching[ _MAX_PATH];
  CHAR           szBmpFileScanning[ _MAX_PATH];
  CHAR           szBmpFileConfiguring[ _MAX_PATH];
  CHAR           szBmpFileNoDataAccess[ _MAX_PATH];
  CHAR           szBmpFileIpDisabled[ _MAX_PATH];
  CHAR           szBmpFileScript[ _MAX_PATH];
} STATUSBITMAPFILELIST, *PSTATUSBITMAPFILELIST;

#define ENTRYCOUNT_STATUSBITMAPFILELIST \
   (sizeof( STATUSBITMAPFILELIST) / _MAX_PATH)

BOOL LoadStatusStrings( HMODULE hmodResource, ULONG ulBaseResId);
BOOL LoadSignalBitmaps( HMODULE hmodResource, PSTATUSBITMAPFILELIST psbfl,
                        ULONG ulBitmapSize, ULONG ulRotation, BOOL fForceReload);


PSZ GetStatusString( ULONG ulStatus);
HBITMAP GetSignalBitmap( ULONG ulStatus);

VOID ReleaseStatusResources( VOID);

BOOL LoadAllSignalBitmaps(  PSZ pszBitmapName, HMODULE hmodResource, PSZ pszSourceName,
                            PHBITMAP phbmp16, PHBITMAP phbmp20, BOOL fForceSize);
BOOL IsStatusBitmapInFolder(  PSZ pszFolderName);
APIRET StatusGetBitmapFilename( PSZ pszBitmapName, PSZ pszDirectory, PSZ pszBuffer, ULONG ulBuflen);

#endif // STATUS_H

