/****************************** Module Header *******************************
*
* Module Name: _wpacli.c
*
* Wireless LAN WPA_CLI API module header
*
* Copyright (c) WLan Project 2006
*
* $Id: wpacli.h,v 1.2 2006-09-24 17:43:34 cla Exp $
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

// check minimum version for WPA
#define GENMAC_MINVERSION_WPA  0x00010008

/* prototypes */
APIRET WpaCliStartSupplicant( ULONG ulIpInterface);
APIRET WpaCliKillSupplicant( PULONG pulInstanceCount);

APIRET WpaCliConnect( PCONNECTIONDATA pcd, PENCRYPTIONDATA ped);
APIRET WpaCliDisconnect( VOID);

#endif // WPACLI_H

