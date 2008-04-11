/****************************** Module Header *******************************
*
* Module Name: tcpdns.h
*
* Wireless LAN TCP/IP DNS config API module header
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdns.h,v 1.1 2008-04-11 19:00:33 cla Exp $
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

#ifndef TCPDNS_H
#define TCPDNS_H

APIRET TcpCfgSetDNS( PSZ pszDomain, ULONG ulDNS1, ULONG ulDNS2, ULONG ulDNS3);

#endif // TCPDNS_H

