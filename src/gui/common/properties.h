/****************************** Module Header *******************************
*
* Module Name: properties.h
*
* Wireless LAN Monitor GUI library properties module header
*
* Copyright (c) WLan Project 2003
*
* $Id: properties.h,v 1.2 2004-10-31 20:39:31 cla Exp $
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

#ifndef PROPERTIES_H
#define PROPERTIES_H

// make sure to increase version number if
// structure for properties data gets modified
#define VERSION_PROPERTIESDATA       0x1003
typedef struct _PROPERTIESDATA {
         ULONG          ulVersion;
         BOOL           fEnableProfileErrorBeep;
         BOOL           fEnableConfigErrorBeep;
         BOOL           fEnableRadio;
         BOOL           fScanProfilesOnStartup;
         BOOL           fScanProfilesOnReinsertion;
         ULONG          ulScanIntervalSeconds;
         ULONG          ulScanRetries;
         ULONG          ulEnableRadioOnStartup;
         ULONG          ulActionMB1DBL;
         ULONG          ulIpInterface;
         CHAR           szDriverName[ 16];
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         CHAR           szProfilePath[ _MAX_PATH];
} PROPERTIESDATA, *PPROPERTIESDATA;

typedef struct _PROPERTIESACCESSDATA {
         PROPERTIESDATA pd;
         CHAR           szProfilePath[ _MAX_PATH];
} PROPERTIESACCESSDATA, *PPROPERTIESACCESSDATA;


// prototypes
BOOL ReadProperties( PPROPERTIESACCESSDATA ppad);
BOOL WriteProperties( PPROPERTIESACCESSDATA ppad);

#endif // PROPERTIES_H

