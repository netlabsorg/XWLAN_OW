/****************************** Module Header *******************************
*
* Module Name: drvtcpcfg.h
*
* Wireless LAN driver API library TCP/IP  configuration m module header
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcpcfg.h,v 1.8 2008-03-31 00:13:41 cla Exp $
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


// ------------------------------ route handling

APIRET TcpCfgDeleteDefaultRoute( VOID);
APIRET TcpCfgDeleteInterfaceRoutes( ULONG ulIpInterface);
APIRET TcpCfgQueryInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                   PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries);
APIRET TcpCfgSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries);
BOOL TcpCfgIsDefaultRouteSet( ULONG ulInterface);
APIRET TcpCfgQueryDefaultGateway( PSZ pszBuffer, ULONG ulBuflen);

// ------------------------------ interface configuration

// request codes
#define TCPCFG_IF_ITEM_ADDRESS    0x0000
#define TCPCFG_IF_ITEM_NETMASK    0x0001
#define TCPCFG_IF_ITEM_FLAGS      0x0002
#define TCPCFG_IF_ITEM_METRIC     0x0004
#define TCPCFG_IF_ITEM_BCADDRESS  0x0010
#define TCPCFG_IF_ITEM_DSTADDRESS 0x0020
#define TCPCFG_IF_ITEM_MTU        0x0040
#define TCPCFG_IF_DELETE          0x1000
// NOTE: TCPCFG_IF_ITEM_MTU can only be set

// default MTU
#define TCPCFG_DEFMTU 0

ULONG TcpCfgGetInterfaceConfigItem( ULONG ulInterface, ULONG ulRequestCode);
PSZ TcpCfgGetInterfaceConfigItemLabel( ULONG ulInterface, ULONG ulRequestCode);
APIRET TcpCfgSetInterfaceConfigItem( ULONG ulInterface, ULONG ulRequestCode, ULONG ulValue);
APIRET TcpCfgSetInterface( ULONG ulInterface, ULONG ulAddress,
                           ULONG ulNetmask, ULONG ulMetric, ULONG ulMtu);
APIRET TcpCfgDeleteInterface( ULONG ulInterface);
APIRET TcpCfgEnableInterface( ULONG ulInterface, BOOL fEnable);

// macros
#define TcpCfgGetInterfaceFlags(i) TcpCfgGetInterfaceConfigItem( i, TCPCFG_IF_ITEM_FLAGS)
#define TcpCfgSetInterfaceFlags(i) TcpCfgSetInterfaceConfigItem( i, TCPCFG_IF_ITEM_FLAGS)

BOOL TcpCfgIsLLAAddressSet( ULONG ulInterface);
BOOL TcpCfgSetLLAAddress( ULONG ulInterface);

PSZ TcpCfgGetItemLabel( ULONG ulIpAddress);
ULONG TcpCfgGetItemNum( PSZ pszIpLabel);
BOOL TcpCfgIsItemLabelValid( PSZ pszIpLabel);


BOOL TcpCfgIsIpInterfaceAvailable( ULONG ulInterface);
BOOL TcpCfgIsIpInterfaceConfigured( ULONG ulInterface);
BOOL TcpCfgIsIpInterfaceUp( ULONG ulInterface);

VOID TcpCfgTriggerWanConnection( VOID);

#endif // DRVTCPCFG_H

