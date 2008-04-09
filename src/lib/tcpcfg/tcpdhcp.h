/****************************** Module Header *******************************
*
* Module Name: tcpdhcp.h
*
* Wireless LAN TCP/IP DHCP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdhcp.h,v 1.1 2008-04-09 20:44:33 cla Exp $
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

#ifndef TCPDHCP_H
#define TCPDHCP_H

BOOL TcpCfgTerminateDHCPClient( VOID);
BOOL TcpCfgRequestDhcpLease( ULONG ulInterface, BOOL fSetLLAAddress);
BOOL TcpCfgReleaseDhcpLease( ULONG ulInterface, BOOL fDeleteRoutes,
                             BOOL fDeleteInterface, BOOL fSetLLAAddress);

#endif // TCPDHCP_H

