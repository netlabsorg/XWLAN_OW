/****************************** Module Header *******************************
*
* Module Name: tcplabel.h
*
* Wireless LAN TCP/IP label API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcplabel.h,v 1.1 2008-03-31 22:47:02 cla Exp $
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

#ifndef TCPLABEL_H
#define TCPLABEL_H

PSZ TcpCfgGetItemLabel( ULONG ulIpAddress);
ULONG TcpCfgGetItemNum( PSZ pszIpLabel);
BOOL TcpCfgIsItemLabelValid( PSZ pszIpLabel);

#endif // TCPLABEL_H

