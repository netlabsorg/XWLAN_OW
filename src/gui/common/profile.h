/****************************** Module Header *******************************
*
* Module Name: profile.h
*
* Wireless LAN Monitor GUI library profile module header
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.h,v 1.1 2004-06-21 20:39:23 warped Exp $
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


/* structure to combine all profile data */
typedef struct _PROFILEDATA {
         NAMEDATA       nd;
         CONNECTIONDATA cd;
         ENCRYPTIONDATA ed;
         CONFIGDATA     cfgd;
         TCPCFGDATA     tcd;
} PROFILEDATA, *PPROFILEDATA;

/* prototypes */
APIRET  LoadProfile( ULONG ulProfileID, PPROFILEDATA ppd);
APIRET  LoadProfileName( ULONG ulProfileID, PSZ pszBuffer, ULONG ulBuflen);
APIRET  SaveProfile( ULONG ulProfileID, PPROFILEDATA ppd);
APIRET  DeleteProfile( ULONG ulProfileID);

BOOL IsProfileAvailable( ULONG ulProfileID);
#define ANYPROFILE 0
APIRET  ExportProfile( ULONG ulProfileID, PSZ pszFilename);
APIRET  ImportProfile( ULONG ulProfileID, PSZ pszFilename);

#endif // PROFILE_H

