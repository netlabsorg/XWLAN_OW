/****************************** Module Header *******************************
*
* Module Name: status.h
*
* Wireless LAN Monitor GUI library status module header
*
* Copyright (c) WLan Project 2003
*
* $Id: status.h,v 1.13 2005-01-24 22:47:45 cla Exp $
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
// - LoadSignalBitmapSet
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


// --- definitions and structures for LoadSignalBitmapSet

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

// --- structures for LoadSignalBitmapSet

typedef struct _STATUSBITMAPINFO {
  HBITMAP        hbmp16;
  HBITMAP        hbmp20;
  CHAR           szFile[ _MAX_PATH];
} STATUSBITMAPINFO, *PSTATUSBITMAPINFO;

typedef struct _STATUSBITMAPSET {
  CHAR           szSetName[ 256];
  ULONG          ulBaseId;
  ULONG          ulBitmapCount;
  STATUSBITMAPINFO sbi[ 1];
} STATUSBITMAPSET, *PSTATUSBITMAPSET;

#define STATUSBITMAPINFO_SIZE(c) (sizeof( STATUSBITMAPSET) + ((c -1) * sizeof( STATUSBITMAPINFO)))


BOOL LoadStatusStrings( HMODULE hmodResource, ULONG ulBaseResId);
BOOL LoadSignalBitmaps( HMODULE hmodResource, PSTATUSBITMAPFILELIST psbfl,
                        ULONG ulBitmapSize, BOOL fForceReload);


PSZ GetStatusString( ULONG ulStatus);
HBITMAP GetSignalBitmap( ULONG ulStatus);

VOID ReleaseStatusResources( VOID);

APIRET LoadSignalBitmapSet( PSZ pszSource, PSTATUSBITMAPSET *ppsbs);
BOOL LoadAllSignalBitmaps(  PSZ pszBitmapName, HMODULE hmodResource, PSZ pszSourceName,PHBITMAP phbmp16, PHBITMAP phbmp20);
BOOL IsStatusBitmapInFolder(  PSZ pszFolderName);
APIRET StatusGetBitmapFilename( PSZ pszBitmapName, PSZ pszDirectory, PSZ pszBuffer, ULONG ulBuflen);

#endif // STATUS_H

