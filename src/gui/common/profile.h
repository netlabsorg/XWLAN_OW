/****************************** Module Header *******************************
*
* Module Name: profile.h
*
* Wireless LAN Monitor GUI library profile module header
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.h,v 1.17 2009-08-13 21:14:56 cla Exp $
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

#ifndef PROFILE_H
#define PROFILE_H

#include <drvapi.h>
#include <tcpcfg.h>

/* default values for connection profile properties */
#define DEFAULT_TCPCFG   WLAN_TCPCFG_DHCP
#define DEFAULT_MTUTYPE  WLAN_MTUTYPE_DSL
#define DEFAULT_MTUSIZE  WLAN_MTUSIZE_DSL

/* profile data structure */
#define PROFILE_NAME_MAXLEN 31
typedef struct _NAMEDATA {
         USHORT         usProfileNo;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
} NAMEDATA, *PNAMEDATA;


typedef struct _CONNECTIONDATA2 {
  ULONG          ulNetworkType;
} CONNECTIONDATA2, *PCONNECTIONDATA2;

/* additional GUI control data */
typedef struct _CONFIGDATA {
         BOOL           fIncludeInAutoScan;
         ULONG          ulKeyGenerator;
         BOOL           fLaunchWebBrowser;
} CONFIGDATA, *PCONFIGDATA;

/* structure to combine all profile data */
typedef struct _PROFILEDATA {
         NAMEDATA       nd;         /* this header */
         CONNECTIONDATA cd;         /* drvaccess.h */
         CONNECTIONDATA2 cd2;       /* this header */
         ENCRYPTIONDATA ed;         /* drvaccess.h */
         CONFIGDATA     cfgd;       /* this header */
         TCPCFGDATA     tcd;        /*  drvtcp.h   */
         DHCPCFG        dhcpcfg;    /* tcpdhcp.h   */
} PROFILEDATA, *PPROFILEDATA;

// prototypes
APIRET LoadProfile( PSZ pszProfileName, PPROFILEDATA ppd);
APIRET SaveProfile( PSZ pszProfileName, PPROFILEDATA ppd);
APIRET DeleteProfile(  PSZ pszProfileName);

BOOL IsProfileAvailable( PSZ pszProfileName);
#define ANYPROFILE NULL

APIRET GetProfileList( PSZ pszBuffer, PULONG pulBuflen);

APIRET ExportProfile( PSZ pszProfileName, PSZ pszFilename);
APIRET ImportProfile( PSZ pszFilename, PSZ pszBuffer, ULONG ulBufLen);

APIRET GetUniqueProfileName( PPROFILEDATA ppd);

ULONG CopyProfileDialog( HWND hwndOwner, HWND hwndParent, HMODULE hmodResource,
                         PSZ pszHelpLibrary, HPOINTER hptrSysIcon,
                         PSZ pszBuffer, ULONG ulBuflen);

#endif // PROFILE_H

