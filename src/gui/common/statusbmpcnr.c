/****************************** Module Header *******************************
*
* Module Name: statusbmpcnr.c
*
* Wireless LAN Monitor GUI library status bitmap container module
*
* Copyright (c) WLan Project 2003
*
* $Id: statusbmpcnr.c,v 1.1 2005-01-16 15:56:25 cla Exp $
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
#define INCL_DOS
#define INCL_WIN
#define INCL_GPI
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include <common.h>

#define __MODULE__ __APPNAME__ " Status Bitmap Container"             // macros
#include "macros.h"

// --------------------------------------------------------------------------

APIRET LaunchStatusBitmapsDialog( HWND hwnd, PSTATUSBITMAPSET psbs, PSTATUSBITMAPSET *ppsbsNew)
{
         APIRET         rc = NO_ERROR;


do
   {
   // check parms
   if (!psbs)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   WinMessageBox( HWND_DESKTOP, HWND_DESKTOP, psbs->sbi[0].szFile, "source is:", 0, MB_MOVEABLE | MB_OK);


   } while (FALSE);

// cleanup
return rc;
}

