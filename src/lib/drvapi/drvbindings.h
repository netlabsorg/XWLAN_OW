/****************************** Module Header *******************************
*
* Module Name: drvbindings.h
*
* Wireless LAN driver API Bindings module header
*
* Copyright (c) WLan Project 2003
*
* $Id: drvbindings.h,v 1.2 2006-02-05 17:05:20 cla Exp $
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

#ifndef DRVBINDINGS_H
#define DRVBINDINGS_H

typedef struct _NIFDRIVERDATA {
   ULONG          ulInterface;
   CHAR           szDriverName[ 9];
   CHAR           szDriverTitle[ 128];
} NIFDRIVERDATA, *PNIFDRIVERDATA;

typedef struct _NIFDRIVERLIST {
   ULONG          ulInterfaces;
   NIFDRIVERDATA  andd[ 1];
} NIFDRIVERLIST, *PNIFDRIVERLIST;

APIRET WLanGetLanIpBindings( PNIFDRIVERLIST *ppandl);

APIRET WLanGetMPTSPathName( ULONG ulConfigType, PSZ pszBuffer, ULONG ulBuflen);
#define WLAN_MPTS_BASEDIR              0x0000
#define WLAN_MPTS_MACSDIR              0x0001
#define WLAN_MPTS_PROTOCOLDIR          0x0002
#define WLAN_MPTS_PROTOCOLFILE         0x0003
#define WLAN_MPTS_LANLOGFILE           0x0004

#endif // DRVBINDINGS_H

