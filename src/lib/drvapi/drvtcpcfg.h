/****************************** Module Header *******************************
*
* Module Name: drvtcpcfg.h
*
* Wireless LAN driver API library TCP/IP  configuration m module header
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcpcfg.h,v 1.1 2008-03-30 15:58:37 cla Exp $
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

#ifndef DRVTCPCFG_H
#define DRVTCPCFG_H

// dummy interface definition for WLanQueryInterfaceRoutes
// to enable to delete the default route for all interfaces
#define TCPCFG_ROUTE_ANYINTERFACE ((ULONG) -1)


APIRET TcpCfgMaintainInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                      PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries);
APIRET TcpCfgSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries);


ULONG TcpCfgGetInterfaceAddressItem( ULONG ulInterface, ULONG ulRequestCode);
PSZ TcpCfgGetInterfaceAddressItemLabel( ULONG ulInterface, ULONG ulRequestCode);
// request codes
#define TCPCFG_ITEM_ADDRESS 0x0000
#define TCPCFG_ITEM_NETMASK 0x0001


USHORT TcpCfgSetInterfaceFlags( ULONG ulInterface, USHORT usNewFlags);
USHORT TcpCfgGetInterfaceFlags( ULONG ulInterface);

// TODO: rename IpLabel to Label
PSZ TcpCfgGetAscIpLabel( ULONG ulIpAddress);
ULONG TcpCfgGetNumIpLabel( PSZ pszIpLabel);
BOOL TcpCfgIsIpLabelValid( PSZ pszIpLabel);

BOOL TcpCfgIsLLAAddressSet( ULONG ulInterface);
BOOL TcpCfgSetLLAAddress( ULONG ulInterface);

BOOL TcpCfgIsIpInterfaceAvailable( ULONG ulInterface);
BOOL TcpCfgIsIpInterfaceConfigured( ULONG ulInterface);
BOOL TcpCfgIsIpInterfaceUp( ULONG ulInterface);

BOOL TcpCfgIsDefaultRouteSet( ULONG ulInterface);
APIRET TcpCfgQueryDefaultGateway( PSZ pszBuffer, ULONG ulBuflen);

VOID TcpCfgTriggerWanConnection( VOID);

#endif // DRVTCPCFG_H

