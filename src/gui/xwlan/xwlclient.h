/****************************** Module Header *******************************
*
* Module Name: xwlclient.h
*
* Wireless LAN Monitor XCenter Widget client module header
*
* Copyright (c) WLan Project 2003
*
* $Id: xwlclient.h,v 1.1 2004-06-21 20:39:41 warped Exp $
*
* ===========================================================================
*
* This file is part of the WLan Project and is free software.  You can
* redistribute it and/or modify it under the terms of the GNU General
* Public License as published by the Free Software Foundation, in version 2
* as it comes in the "COPYING" file of the WLan Project CVS tree.
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
* for more details.
*
****************************************************************************/

#ifndef WLCLIENT_H
#define WLCLIENT_H

#include <drvapi.h>
#include <common.h>

// internal structures

typedef struct _WLANPRIVATE
{
         PXCENTERWIDGET pWidget;
          // reverse ptr to general widget data ptr; we need
          // that all the time and don't want to pass it on
          // the stack with each function call

         CLIENTDATA     cd;
         BOOL           fTooltipShowing;
         HWND           hwndWidget;
         BOOL           fContextMenuExtended;

} WLANPRIVATE, *PWLANPRIVATE;

#endif // WLCLIENT_H

