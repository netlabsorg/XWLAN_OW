/****************************** Module Header *******************************
*
* Module Name: wepkey.h
*
* Wireless LAN driver API library WEP key module header
*
* Copyright (c) WLan Project 2003
*
* $Id: drvwepkey.h,v 1.1 2004-06-21 20:39:49 warped Exp $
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

#ifndef WEPKEY_H
#define WEPKEY_H

#define WLAN_KEYSTRING_MAXLEN 28

#define WLAN_KEYTYPE_UNKNOWN   0
#define WLAN_KEYTYPE_HEX       1
#define WLAN_KEYTYPE_BIN       2

BOOL WLanEncodeWepKey( PBYTE pbBuffer, ULONG ulBuflen, PSZ pszKey, USHORT usEncType, PUSHORT pusKeyType);
BOOL WLanDecodeWepKey( PSZ pszTarget, ULONG ulBuflen, PUCHAR puchSource, USHORT usEncType, USHORT usKeyType);

#endif // WEPKEY_H

