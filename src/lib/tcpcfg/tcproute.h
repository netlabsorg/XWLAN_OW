/****************************** Module Header *******************************
*
* Module Name: tcproute.h
*
* Wireless LAN TCP/IP route API module header
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcproute.h,v 1.3 2009-04-27 21:58:56 cla Exp $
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

#ifndef TCPROUTE_H
#define TCPROUTE_H

/* value for TcpCfgIsDefaultRouteSet, parameter ulInterface */
#define TCPCFG_IPINTERFACE_ANY ((ULONG) -1)

APIRET TcpCfgDeleteInterfaceRoutes( ULONG ulIpInterface);
APIRET TcpCfgQueryInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                   PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries);
APIRET TcpCfgSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries);

APIRET TcpCfgDeleteDefaultRoute( VOID);
APIRET TcpCfgSetRoute( ULONG ulGateway, ULONG ulDestination);
APIRET TcpCfgSetDefaultRoute( ULONG ulGateway);
BOOL TcpCfgIsDefaultRouteSet( ULONG ulInterface);
APIRET TcpCfgQueryDefaultGateway( PSZ pszBuffer, ULONG ulBuflen);

#endif // TCPROUTE_H

