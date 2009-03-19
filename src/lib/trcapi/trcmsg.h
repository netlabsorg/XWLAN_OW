/****************************** Module Header *******************************
*
* Module Name: init.h
*
* Wireless LAN Monitor trace library debug message module header
*
* Copyright (c) WLan Project 2003
*
* $Id: trcmsg.h,v 1.3 2009-03-19 22:51:07 cla Exp $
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

#ifndef TRCMSG_H
#define TRCMSG_H

#ifndef __stdarg_h
#include <stdarg.h>
#endif

#define TRCMSG_FUNCTIONS            0
#define TRCMSG_TCPIPCMDS            1
#define TRCMSG_CONNECTIONDATA       2
#define TRCMSG_NETWORKSELECTION     3
#define TRCMSG_WPASUPPLICANT        4
#define TRCMSG_DHCPREJECTOPTIONS    5
#define TRCMSG__MAX                 TRCMSG_DHCPREJECTOPTIONS

VOID TrcMsg( ULONG ulMsgType, PSZ pszMessage, ...);
VOID TrcMsgV( ULONG ulMsgType, PSZ pszMessage, va_list arg_ptr);
BOOL TrcIsMsgTraceActive( ULONG ulMsgType);

#endif // TRCMSG_H

