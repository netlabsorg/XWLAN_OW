/****************************** Module Header *******************************
*
* Module Name: tcplabel.c
*
* Wireless LAN TCP/IP label API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcplabel.c,v 1.1 2008-03-31 22:47:02 cla Exp $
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

#define COMPILE_DISABLEDEBUGOUTPUT 1

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

#define TCPV40HDRS
#include <types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/route.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netinet/in.h>

#include <netdb.h>


// dummy interface definition for TcpCfgQueryInterfaceRoutes
// to enable to delete the default route for all interfaces
#define TCPCFG_ROUTE_ANYINTERFACE ((ULONG) -1)

// --- DRVAPI related

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <tcpcfg.h>

#define INCL_WTK
#include <wtk.h>

// --------------------------------------------------------------------------

PSZ TcpCfgGetItemLabel( ULONG ulIpAddress)
{
         PSZ            pszResult = "";
 struct in_addr         in;

do
   {
   memcpy( &in, &ulIpAddress, sizeof( ULONG));
   pszResult = inet_ntoa( in);

   } while (FALSE);

return pszResult;
}

// --------------------------------------------------------------------------

ULONG TcpCfgGetItemNum( PSZ pszIpLabel)
{
         ULONG          ulResult = 0;

do
   {
   if (pszIpLabel)
      ulResult = inet_addr( pszIpLabel);

   } while (FALSE);

return ulResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsItemLabelValid( PSZ pszIpLabel)
{
         BOOL           fResult = FALSE;
         ULONG          ulResult = 0;

do
   {
   if (pszIpLabel)
      {
      ulResult = inet_addr( pszIpLabel);
      if (ulResult != (ULONG) -1)
         fResult = TRUE;
      }

   } while (FALSE);

return fResult;
}

