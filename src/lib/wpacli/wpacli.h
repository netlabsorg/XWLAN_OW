/****************************** Module Header *******************************
*
* Module Name: _wpacli.h
*
* Wireless LAN WPA_CLI API module header
*
* Copyright (c) WLan Project 2006
*
* $Id: wpacli.h,v 1.10 2007-03-24 00:38:04 cla Exp $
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

#ifndef WPACLI_H
#define WPACLI_H

#include <drvapi.h>

#define EXENAME_WPASUPPLICANT  "WPA_SUPPLICANT.EXE"

/* prototypes */
APIRET WpaCliStartSupplicant( ULONG ulIpInterface, ULONG ulDebugLevel, PSZ pszDebugLevel);
#define WPACLI_SUPPLICANTDEBUGLEVEL_ERROR      0
#define WPACLI_SUPPLICANTDEBUGLEVEL_WARNING    1
#define WPACLI_SUPPLICANTDEBUGLEVEL_INFO       2
#define WPACLI_SUPPLICANTDEBUGLEVEL_DEBUG      3
#define WPACLI_SUPPLICANTDEBUGLEVEL_MSGDUMP    4

APIRET WpaCliKillSupplicant( PULONG pulInstanceCount);

APIRET WpaCliConnect( PCONNECTIONDATA pcd, PENCRYPTIONDATA ped);
APIRET WpaCliDisconnect( VOID);
APIRET WpaCliTerminate( VOID);

#endif // WPACLI_H

