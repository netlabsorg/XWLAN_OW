/****************************** Module Header *******************************
*
* Module Name: _wpacli.h
*
* Wireless LAN WPA_CLI API module header
*
* Copyright (c) WLan Project 2006
*
* $Id: wpacli.h,v 1.14 2009-04-25 20:16:13 cla Exp $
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

#include "wpactrl.h"

#define EXENAME_WPASUPPLICANT  "WPA_SUPPLICANT.EXE"

typedef struct _WPASUPCTL {
   ULONG          cbSize;
   ULONG          ulVersion;
   ULONG          ulOutputLevel;
   CHAR           szOutputLevelDesc[ 32];
   ULONG          ulOutputOptions;
} WPASUPCTL, *PWPASUPCTL;

#define WPASUPCTL_VERSION 1

/* values for WPASUPCTL.ulOutputLevel */
#define WPACLI_SUPPLICANTDEBUGLEVEL_MSGDUMP    0
#define WPACLI_SUPPLICANTDEBUGLEVEL_DEBUG      1
#define WPACLI_SUPPLICANTDEBUGLEVEL_INFO       2
#define WPACLI_SUPPLICANTDEBUGLEVEL_WARNING    3
#define WPACLI_SUPPLICANTDEBUGLEVEL_ERROR      4

/* bitmask for WPASUPCTL.ulOutputOptions */
#define WPACLI_SUPPLICANT_STYLE_TIMESTAMPS    0x0001
#define WPACLI_SUPPLICANT_STYLE_KEYS          0x0002

/* prototypes */
APIRET WpaCliStartSupplicant( ULONG ulIpInterface, PWPASUPCTL pwsc);
APIRET WpaCliConnect( PCONNECTIONDATA pcd, PENCRYPTIONDATA ped);
APIRET WpaCliDisconnect( VOID);
APIRET WpaCliReassociate( VOID);
APIRET WpaCliTerminate( VOID);
APIRET WpaCheckSupplicant(PSZ pszBuffer, int iBufLen, PSZ pszPath, int iPathLen);
APIRET WpaSupplicantVersion(void);
;
#endif // WPACLI_H

