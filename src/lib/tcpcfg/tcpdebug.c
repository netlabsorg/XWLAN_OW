/****************************** Module Header *******************************
*
* Module Name: tcpdebug.c
*
* Wireless LAN TCP/IP debug module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdebug.c,v 1.5 2009-04-25 20:16:11 cla Exp $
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

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

#include <tcpcfg.h>
#include <tcpcfg.ih>

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_TCPIPCFG
#include <trcapi.h>

// --------------------------------------------------------------------------

VOID TcpDebugMsg( PSZ pszMessage, ...)
{
         va_list        arg_ptr;

va_start( arg_ptr, pszMessage);
TrcMsgV( TRCMSG_TCPIPCFG, NULL, 0, NULL, pszMessage, arg_ptr);
va_end( arg_ptr);
return;
}

