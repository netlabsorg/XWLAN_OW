/****************************** Module Header *******************************
*
* Module Name: legacyprf.h
*
* Wireless LAN Monitor GUI library profile module header
*
* Copyright (c) WLan Project 2003
*
* $Id: legacyprf.h,v 1.5 2004-07-18 18:06:57 cla Exp $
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

#ifndef LEGACYPRF_H
#define LEGACYPRF_H

#include <drvapi.h>

/* profile data structure */
#define PROFILE_NAME_MAXLEN 31
typedef struct _NAMEDATA {
         USHORT         usProfileNo;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
} NAMEDATA, *PNAMEDATA;

/* additional GUI control data - not written with WifiStat ! */
typedef struct _CONFIGDATA {
         BOOL           fIncludeInAutoScan;
         ULONG          ulKeyGenerator;
} CONFIGDATA, *PCONFIGDATA;

typedef struct _LEGACYPRFDATA {
         NAMEDATA       nd;
         CONNECTIONDATA cd;
         ENCRYPTIONDATA ed;
         CONFIGDATA     cfgd;
         TCPCFGDATA     tcd;
} LEGACYPRFDATA, *PLEGACYPRFDATA;

/* prototypes */
APIRET  LoadLegacyProfile( ULONG ulProfileID, PLEGACYPRFDATA plpd);
APIRET LoadExtLegacyProfile(  PSZ pszFilename, PLEGACYPRFDATA plpd);
APIRET  LoadLegacyProfileName( ULONG ulProfileID, PSZ pszBuffer, ULONG ulBuflen);
APIRET  SaveLegacyProfile( ULONG ulProfileID, PLEGACYPRFDATA plpd);
APIRET  DeleteLegacyProfile( ULONG ulProfileID);

BOOL IsLegacyProfileAvailable( ULONG ulProfileID);
#define ANYLEGACYPROFILE 0
APIRET  ExportLegacyProfile( ULONG ulProfileID, PSZ pszFilename);
APIRET  ImportLegacyProfile( ULONG ulProfileID, PSZ pszFilename);

BOOL IsLegacyProfileFile( PSZ pszFilename);

#endif // LEGACYPRF_H

