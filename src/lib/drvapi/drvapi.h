/****************************** Module Header *******************************
*
* Module Name: drvapi.h
*
* Wireless LAN driver API library top level include file
*
* Copyright (c) WLan Project 2003
*
* $Id: drvapi.h,v 1.4 2008-03-30 15:58:36 cla Exp $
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

#ifndef DRVAPI_H
#define DRVAPI_H

#include <drvaccess.h>
#include <drvwepkey.h>
#include <drvtcp.h>
#include <drvtcpcfg.h>
#include <drvbindings.h>

#include <macros.h>

/* prototypes */
APIRET WLanDriverInitialize( VOID);
APIRET WLanDriverTerminate( VOID);

#endif // DRVAPI_H

