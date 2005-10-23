/****************************** Module Header *******************************
*
* Module Name: bindings.h
*
* Wireless LAN Monitor GUI bindings module header
*
* Copyright (c) WLan Project 2003
*
* $Id: bindings.h,v 1.3 2005-10-23 22:00:40 cla Exp $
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

#ifndef BINDINGS_H
#define BINDINGS_H

ULONG QueryBinding( PSZ pszDriverName, HFILE hfileDriver);
APIRET DetermineBindings( VOID);
APIRET InstallBindingsModule( VOID);

#endif // BINDINGS_H

