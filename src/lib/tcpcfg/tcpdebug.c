/****************************** Module Header *******************************
*
* Module Name: tcpdebug.c
*
* Wireless LAN TCP/IP debug module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdebug.c,v 1.2 2008-04-10 23:32:13 cla Exp $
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

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

#include <tcpcfg.ih>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

/* define INI section */
#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

// --------------------------------------------------------------------------

VOID TcpDebugMsg( PSZ pszMessage, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;
         DATETIME       dt;

static   BOOL           fDebugShowCommands = FALSE;
static   UCHAR          uchLastValue = 0xff;

do
   {
   // check if we need debug output
   DosGetDateTime( &dt);
   if (dt.seconds != uchLastValue)
      {
      READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);
      uchLastValue = dt.seconds;
      }

   // bail out if messages are not activated
   if (!fDebugShowCommands)
      break;

   // produce output
   va_start (arg_ptr, pszMessage);
   vprintf( pszMessage, arg_ptr);
   va_end (arg_ptr);

   } while (FALSE);

return;
}

