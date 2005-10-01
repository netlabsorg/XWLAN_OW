/****************************** Module Header *******************************
*
* Module Name: profile.h
*
* Wireless LAN Monitor GUI library profile module header
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.h,v 1.11 2005-10-01 21:16:57 cla Exp $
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
#include <legacyprf.h>

/* structure to combine all profile data */
#define VERSION_PROFILEDATA   0x1000
typedef struct _PROFILEDATA {
         ULONG          ulVersion;
         NAMEDATA       nd;         /* legacyprf.h */
         CONNECTIONDATA cd;         /* drvaccess.h */
         ENCRYPTIONDATA ed;         /* drvaccess.h */
         CONFIGDATA     cfgd;       /* legacyprf.h */
         TCPCFGDATA     tcd;        /*  drvtcp.h   */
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
APIRET ConvertLegacyProfile( PPROFILEDATA ppd, PLEGACYPRFDATA plpd);

ULONG CopyProfileDialog( HWND hwndOwner, HWND hwndParent, HMODULE hmodResource,
                         PSZ pszHelpLibrary, HPOINTER hptrSysIcon,
                         PSZ pszBuffer, ULONG ulBuflen);

#endif // PROFILE_H

