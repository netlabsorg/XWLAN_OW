/****************************** Module Header *******************************
*
* Module Name: tracedefs.h
*
* Wireless LAN Monitor Trace Definitions
*
* Copyright (c) WLan Project 2003
*
* $Id: tracedefs.h,v 1.1 2009-04-25 20:16:08 cla Exp $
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

#ifndef TRACEDEFS_H
#define TRACEDEFS_H

/* define trace stem */
#define TRC_STEM "XWLAN"

/* message types  - implement equivalent in */
/*   src\lib\cprfile\cprofile.c             */
/*     CPrfCallbackQueryTraceActive()       */
/*  src\bin\deb.cmd                         */
/*     OptionList/UnusedOptions             */

#define TRCMSG_TCPIPCFG             1
#define TRCMSG_DRIVERACCESS         2
#define TRCMSG_DHCPREJECTOPTIONS    3
#define TRCMSG_NETWORKSELECTION     4
#define TRCMSG_DIALOG               5

#endif // TRACEDEFS_H

