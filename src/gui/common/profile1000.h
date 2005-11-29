/****************************** Module Header *******************************
*
* Module Name: profile1000.h
*
* Wireless LAN Monitor GUI library profile module header
*
* Copyright (c) WLan Project 2003
*
* $Id: profile1000.h,v 1.1 2005-11-29 20:56:54 cla Exp $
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

#ifndef PROFILE1000_H
#define PROFILE1000_H

#define INI_APPNAME_1000 "Wireless LAN Monitor:Profiles"


/* ======================================================== */
/* data structures for binary block profiles                */
/* ======================================================== */

typedef struct _NAMEDATA_1000 {
         USHORT         usProfileNo;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
} NAMEDATA_1000, *PNAMEDATA_1000;

typedef struct _CONNECTIONDATA_1000 {
  USHORT         usConnType;
  USHORT         usCreateNetwork;
  UCHAR          auchNetworkName[ WLAN_NETNAME_MAXLEN];
  USHORT         usNameLength;
} CONNECTIONDATA_1000, *PCONNECTIONDATA_1000;


typedef struct _ENCRYPTIONDATA_1000 {
  USHORT         usEncType;
  USHORT         usExcludeUnencrypted;
  USHORT         usAuthType;
  USHORT         usTransmitKey;
  UCHAR          auchKey[ WLAN_KEY_COUNT][ WLAN_KEY_MAXLEN];
  USHORT         auchKeyType[ WLAN_KEY_COUNT];
} ENCRYPTIONDATA_1000, *PENCRYPTIONDATA_1000;

/* additional GUI control data */
typedef struct _CONFIGDATA_1000 {
         BOOL           fIncludeInAutoScan;
         ULONG          ulKeyGenerator;
} CONFIGDATA_1000, *PCONFIGDATA_1000;

typedef struct _TCPCFGDATA_1000 {

  /* configuration of address */
  ULONG          ulCfgType;
  ULONG          ulIpAddress;
  ULONG          ulNetmask;

  /* optional configuration */
  BOOL           fCfgGateway;
  ULONG          ulGatewayAddress;
  BOOL           fCfgNameserver;
  ULONG          ulNameserverAddress;
  CHAR           szDomainName[ 64];
} TCPCFGDATA_1000, *PTCPCFGDATA_1000;

/* structure to combine all data of binary blockprofile */
#define VERSION_PROFILEDATA_1000 0x1000
typedef struct _PROFILEDATA_1000 {
         ULONG               ulVersion;
         NAMEDATA_1000       nd1000;     /* this header */
         CONNECTIONDATA_1000 cd1000;     /* drvaccess.h */
         ENCRYPTIONDATA_1000 ed1000;     /* drvaccess.h */
         CONFIGDATA_1000     cfgd1000;   /* this header */
         TCPCFGDATA_1000     tcd1000;    /*  drvtcp.h   */
} PROFILEDATA_1000, *PPROFILEDATA_1000;


// prototypes
APIRET LoadProfile1000( PSZ pszProfileName, PPROFILEDATA_1000 ppd);
APIRET SaveProfile1000( PSZ pszProfileName, PPROFILEDATA_1000 ppd);
APIRET DeleteProfile1000(  PSZ pszProfileName);

BOOL IsProfileAvailable1000( PSZ pszProfileName);
#define ANYPROFILE NULL

APIRET ExportProfile1000( PSZ pszProfileName, PSZ pszFilename);
APIRET ImportProfile1000( PSZ pszFilename, PSZ pszBuffer, ULONG ulBufLen);

#endif // PROFILE1000_H

