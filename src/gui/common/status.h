/****************************** Module Header *******************************
*
* Module Name: status.h
*
* Wireless LAN Monitor GUI library status module header
*
* Copyright (c) WLan Project 2003
*
* $Id: status.h,v 1.2 2004-12-30 19:40:46 cla Exp $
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


BOOL LoadStatusStrings( HMODULE hmodResource, ULONG ulBaseResId);
BOOL LoadSignalBitmaps( HMODULE hmodResource, ULONG ulBaseResId, ULONG ulBitmapSize);
#define SIGNALBMP_SIZESMALL   16
#define SIGNALBMP_SIZELARGE   20

PSZ GetStatusString( ULONG ulStatus);
HBITMAP GetSignalBitmap( ULONG ulStatus);

VOID ReleaseStatusResources( VOID);

#endif // STATUS_H

