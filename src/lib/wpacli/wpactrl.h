/****************************** Module Header *******************************
*
* Module Name: _wpactrl.h
*
* Wireless LAN WPA Supplicant Control API module header
*
* Copyright (c) WLan Project 2006
*
* $Id: wpactrl.h,v 1.4 2007-04-01 14:31:39 cla Exp $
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

#ifndef WPACTRL_H
#define WPACTRL_H

/* prototypes */
APIRET WpaCliShowSupplicantWindow( ULONG ulAction);
#define WPACLI_SUPPCTRL_SHOWWINDOW        0
#define WPACLI_SUPPCTRL_HIDEWINDOW        1
#define WPACLI_SUPPCTRL_TOGGLESHOWWINDOW  2
APIRET WpaIsSupplicantVisible( PBOOL pfIsVisible);
APIRET WpaCliKillSupplicant( PULONG pulInstanceCount);

#endif // WPACTRL_H

