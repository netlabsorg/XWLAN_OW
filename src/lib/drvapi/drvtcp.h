/****************************** Module Header *******************************
*
* Module Name: drvtcp.h
*
* Wireless LAN driver API library TCP/IP module header
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcp.h,v 1.19 2008-01-12 23:48:54 cla Exp $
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

#ifndef DRVTCP_H
#define DRVTCP_H

#pragma pack( 1)

/* data structures */
typedef struct _TCPCFGDATA {

  /* configuration of address */
  ULONG          ulCfgType;
  ULONG          ulIpAddress;
  ULONG          ulNetmask;

  /* optional configuration */
  BOOL           fCfgGateway;
  ULONG          ulGatewayAddress;
  BOOL           fCfgNameserver;
  ULONG          ulNameserverAddress;
  CHAR           szDomainName[ 64];
  ULONG          ulMTUType;
  ULONG          ulMTUSize;
} TCPCFGDATA, *PTCPCFGDATA;

#pragma pack()

/* definitions for TCPCFGDATA.ulCfgType */
#define WLAN_TCPCFG_NONE     0
#define WLAN_TCPCFG_DHCP     1
#define WLAN_TCPCFG_MANUALLY 2

/* definitions for TCPCFGDATA.ululMTUType */
#define WLAN_MTUTYPE_ETHERNETMAX 0
#define WLAN_MTUTYPE_DSL         1
#define WLAN_MTUTYPE_MANUALLY    2

/* suggested range for TCPCFGDATA.ululMTUSize */
#define WLAN_MTUSIZE_MIN 128
#define WLAN_MTUSIZE_MAX 1500
#define WLAN_MTUSIZE_DSL 1492

/* value for WLanIsDefaultRouteSet, parameter ulInterface */
#define WLAN_IPINTERFACE_ANY ((ULONG) -1)

/* prototypes */
APIRET WLanIpApiInitialize( VOID);
APIRET WLanIpApiTerminate( VOID);

BOOL WLanConfigureStaticIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                     BOOL fSetLLAAddress);
BOOL WLanUnconfigureStaticIpInterface( ULONG ulInterface, BOOL fDeleteDefaultRoute,
                                       BOOL fSetLLAAddress);
BOOL WLanSuspendStaticIpInterface( ULONG ulInterface);
BOOL WLanResumeStaticIpInterface( ULONG ulInterface);

BOOL WLanTerminateDhcpClient( VOID);

BOOL WLanIsIpInterfaceAvailable( ULONG ulInterface);
BOOL WLanIsIpInterfaceConfigured( ULONG ulInterface);
BOOL WLanIsIpInterfaceUp( ULONG ulInterface);
BOOL WLanIsDefaultRouteSet( ULONG ulInterface);

APIRET WLanConfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                 PBOOL pfInterfaceConfigured, BOOL fSetLLAAddress);
APIRET WLanUnconfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                   PBOOL pfInterfaceConfigured, BOOL fSetLLAAddress);
APIRET WLanSuspendIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                               PBOOL pfInterfaceConfigured);
APIRET WLanResumeIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                              PBOOL pfInterfaceConfigured);

PSZ WLanGetAscIpLabel( ULONG ulIpAddress);
ULONG WLanGetNumIpLabel( PSZ pszIpLabel);
BOOL WLanIsIpLabelValid( PSZ pszIpLabel);
APIRET WLanGetInterfaceIpLabel( ULONG ulInterface, PSZ pszBuffer, ULONG ulBuflen);
APIRET WLanGetInterfaceIpNetmask( ULONG ulInterface, PSZ pszBuffer, ULONG ulBuflen);

APIRET WLanCheckRangeConflict( ULONG ulInterface, PULONG pulConflictingInterface);
APIRET WLanExecuteLANSetup( VOID);

APIRET WLanQueryDefaultGateway( PSZ pszBuffer, ULONG ulBuflen);
APIRET WLanSetDefaultRoute( PSZ pszGateway);

APIRET WLanDeleteDefaultRoute( VOID);
APIRET WLanDeleteInterfaceRoutes( ULONG ulIpInterface);
APIRET WLanQueryInterfaceRoutes( ULONG ulIpInterface, BOOL fDelete,
                                 PBYTE pbBuffer, PULONG pulBuflen, PULONG pulEntries);
APIRET WLanSetInterfaceRoutes( PBYTE pbBuffer, ULONG ulEntries);

VOID WLanTriggerWanConnection( VOID);

APIRET WLanSetGatewayName( PSZ pszName);
BOOL WLanIsLLAAddressSet( ULONG ulIpInterface);

#endif // DRVTCP_H

