/****************************** Module Header *******************************
*
* Module Name: xwlproperties.c
*
* Wireless LAN Monitor XCenter Widget properties dialog module
*
* Copyright (c) WLan Project 2003
*
* $Id: xwlproperties.c,v 1.1 2004-06-21 20:39:42 warped Exp $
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

#define INCL_ERRORS
#define INCL_DOS
#define INCL_WIN
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "shared\center.h"              // public XCenter interfaces

#include "macros.h"

// headers of this dir
#include "module.h"
#include "xwlclient.h"
#include "xwlproperties.h"

#include <common.h>

// --------------------------------------------------------------------------

VOID APIENTRY ShowPropertiesDlg( PWIDGETSETTINGSDLGDATA pData)
{
         ULONG          ulResult;
         APIRET         rc = NO_ERROR;
         PXCENTERWIDGET pWidget = pData->pView;
         PWLANPRIVATE   pPrivate = (pWidget) ? (PWLANPRIVATE)pWidget->pUser : NULL;

do
   {
   // check parm
   if (!pData)
      break;

   // check ptr to widget
   pWidget = pData->pView;
   if (!pWidget)
      break;

   pPrivate = (PWLANPRIVATE)pWidget->pUser;
   if (!pPrivate)
      break;

   ClientLaunchPropertiesNotebook( pPrivate->hwndWidget, &pPrivate->cd);

   } while (FALSE);

return;
}

