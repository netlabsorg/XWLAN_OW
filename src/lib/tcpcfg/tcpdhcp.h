/****************************** Module Header *******************************
*
* Module Name: tcpdhcp.h
*
* Wireless LAN TCP/IP DHCP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdhcp.h,v 1.2 2008-08-17 21:35:41 cla Exp $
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

typedef struct _DHCPCFG {
         BOOL           fEnableConfigure;              /* global */
         BOOL           fResetClientDb;                /* global */
         BOOL           fEnableLog;                    /* global */
         BOOL           fDhclientBeepEnable;           /* global */
         BOOL           fDhIfOverride;           			 /* global */
         ULONG          ulDhIfOverrideNr;           	 /* global */
         CHAR           szLogfile[ CCHMAXPATH];        /* global */
         ULONG          ulNumLogfiles;                 /* global */
         ULONG          ulLogfileSizeKb;               /* global */
         BOOL           fResetLog;                     /* global */
         ULONG          fOptionDNS;
         ULONG          fOptionStaticRoutes;
         ULONG          fOptionHostname;
         ULONG          fOptionClassOptions;           /* currently not supported */
         ULONG          fExecDnsaUpdate;               /* currently not supported */
         CHAR           szDnsaUpdateCmd[ CCHMAXPATH];  /* currently not supported */
         ULONG          fRejectOtherOptions;
} DHCPCFG, *PDHCPCFG;


#define DEFAULT_DHCPCFG_ENABLECONFIGURE     FALSE
#define DEFAULT_DHCPCFG_RESETCLIENTDB       FALSE
#define DEFAULT_DHCPCFG_ENABLELOG           FALSE
#define DEFAULT_DHCPCFG_DHCLIENTBEEP        FALSE
#define DEFAULT_DHCPCFG_DHIFOVERRIDE        FALSE
#define DEFAULT_DHCPCFG_DHIFOVERRIDENR      4
#define DEFAULT_DHCPCFG_LOGFILEMASK         "%s\\dhcpcd.log"
#define DEFAULT_DHCPCFG_NUMLOGFILES         4
#define DEFAULT_DHCPCFG_RESETLOG            FALSE
#define DEFAULT_DHCPCFG_LOGFILESIZEKB       100
#define DEFAULT_DHCPCFG_OPTION_DNS          TRUE
#define DEFAULT_DHCPCFG_STATICROUTES        FALSE
#define DEFAULT_DHCPCFG_OPTIONS_HOSTNAME    FALSE
#define DEFAULT_DHCPCFG_CLASSOPTIONS        FALSE
#define DEFAULT_DHCPCFG_EXECDNSAUPDATE      FALSE
#define DEFAULT_DHCPCFG_DNSAUPDATECMD       "nsupdate -h%s -d%s -s\"d;a;*;a;a;%s;s;%s;3110400;q\" -q"
#define DEFAULT_DHCPCFG_REJECTOTHEROPTIONS  FALSE


BOOL TcpCfgTerminateDHCPClient( VOID);
BOOL TcpCfgRequestDhcpLease( ULONG ulInterface, PDHCPCFG pdhcpcfg,
                             BOOL fSetLLAAddress);
BOOL TcpCfgReleaseDhcpLease( ULONG ulInterface, BOOL fDeleteRoutes,
                             BOOL fDeleteInterface, BOOL fSetLLAAddress);
APIRET TcpCheckDhClient(PSZ pszBuffer, int iBufLen);

#endif // TCPDHCP_H

