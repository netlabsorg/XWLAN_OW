/****************************** Module Header *******************************
*
* Module Name: profile.c
*
* Wireless LAN Monitor GUI library profile module
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.c,v 1.2 2004-07-07 17:16:51 cla Exp $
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

#define INCL_ERRORS
#define INCL_WIN
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define INCL_WTK
#include <wtk.h>

// headers of drvapi lib
#include <drvapi.h>

// headers of GUI lib
#include <common.h>

#define __MODULE__ __APPNAME__ " Profile"            // macros
#include "macros.h"

