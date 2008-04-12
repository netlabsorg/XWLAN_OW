/****************************** Module Header *******************************
*
* Module Name: tcpsetup.c
*
* Wireless LAN TCP/IP setup API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpsetup.c,v 1.1 2008-04-12 00:32:43 cla Exp $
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

#define INCL_WTK
#include <wtk.h>

#define OS2
#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <tcpcfg.h>
#include <tcpcfg.ih>

// --------------------------------------------------------------------------

APIRET TcpCfgExecuteSetup( VOID)
{
         APIRET         rc = NO_ERROR;
         CHAR           szSetupFile[ _MAX_PATH];
         CHAR           szCommand[ _MAX_PATH + 20];

do
   {
   // determine command file
   rc = _getTcpIpConfigFile( TCPCFG_CONFIG_SETUP, szSetupFile, sizeof( szSetupFile));
   if (rc != NO_ERROR)
      break;

   // check if it exists
   if (!WtkFileExists( szSetupFile))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // execute it in background
   sprintf( szCommand, "detach %s", szSetupFile);
   if (system( szCommand) == -1)
      rc = _doserrno;
   DosSleep( 100);

   } while (FALSE);

TcpDebugMsg( "XWLAN: %3u: executed LAN startup script\n", rc);
return rc;
}

