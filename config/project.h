/****************************** Module Header *******************************
*
* Module Name: project.h
*
* Wireless LAN Status project configuration header
*
* Copyright (c) WLan Project 2003
*
* $Id: project.h,v 1.25 2007-12-23 23:25:48 cla Exp $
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

#ifndef PROJECT_H
#define PROJECT_H

#define __PROGNAME__                        "Wireless LAN Monitor"
#define __PROGSTEM__                        "XWLan"
#define __VERSION__                         "V3.10rc1"
#define __AUTHORS__                         "Christian Langanke"
#define __PROJECT__                         "Netlabs WLan Project"
#define __YEARS__                           "2003-2007"

/* details on the runtime DLL required by WPA supplicant */
/* URL is included in src\ipf\*.inc, panel IDPNL_PREREQUISITES */
/* DLL basename without extension */
#define __WPA_REQUIRED_LIBC_DLLNAME__       "libc05"
/* library version */
#define __WPA_REQUIRED_LIBC_VERSION__       "V0.5.1"
/* minimum eComStation coming with this DL installed */
#define __WPA_REQUIRED_LIBC_ECSINST__       "V1.2"
/* gcc compiler version mathing this runtime */
#define __WPA_REQUIRED_LIBC_GCCVER__        "3.2.2 Beta 4"

/* state minimum genmac version for WPA support */
#define __WPA_GENMAC_MINVERSION__           0x00020000
#define __WPA_GENMAC_MINVERSION_LIT__       "V2.00"



#endif // PROJECT_H

