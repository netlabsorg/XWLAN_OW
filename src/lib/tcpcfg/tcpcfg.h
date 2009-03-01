/****************************** Module Header *******************************
*
* Module Name: tcpcfg.h
*
* Wireless LAN TCP/IP configuration API library top level include file
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpcfg.h,v 1.8 2009-03-01 19:58:22 cla Exp $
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

#ifndef TCPCFG_H
#define TCPCFG_H

#include <tcparp.h>
#include <tcpdebug.h>
#include <tcpdhcp.h>
#include <tcpdns.h>
#include <tcphosts.h>
#include <tcpif.h>
#include <tcplabel.h>
#include <tcproute.h>
#include <tcpsetup.h>

#include <macros.h>

#ifndef COMPILE_DISABLEDEBUGOUTPUT
#define DEBUG_CODEPROFILE 1
#define CPRF_STEM "XWLAN"
#endif
#include <cprofile.h>

#endif // TCPCFG_H

