/****************************** Module Header *******************************
*
* Module Name: nwepgen.h
*
* Wireless LAN Monitor GUI library Neesus Datacom key generator module header
*
* Copyright (c) WLan Project 2003
*
* $Id: nwepgen.h,v 1.1 2004-06-21 20:39:22 warped Exp $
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

#ifndef NWEPGEN_H
#define NWEPGEN_H

#define WLAN_WEP_NKEYS        4
#define WLAN_WEP_MAXKEYLEN    13

/* prototypes */
void nwepgen(char *genstr, int keylen, UCHAR wep_key[WLAN_WEP_NKEYS][WLAN_WEP_MAXKEYLEN]);

#endif // NWEPGEN_H

