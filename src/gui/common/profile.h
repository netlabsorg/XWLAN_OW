/****************************** Module Header *******************************
*
* Module Name: profile.h
*
* Wireless LAN Monitor GUI library profile module header
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.h,v 1.4 2004-07-07 17:49:23 cla Exp $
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
typedef struct _PROFILEDATA {
         NAMEDATA       nd;
         CONNECTIONDATA cd;
         ENCRYPTIONDATA ed;
         CONFIGDATA     cfgd;
         TCPCFGDATA     tcd;
} PROFILEDATA, *PPROFILEDATA;

#endif // PROFILE_H

