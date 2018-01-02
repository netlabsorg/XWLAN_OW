/*****************Module Header *******************************
*
* Module Name: wlanstat.c
*
* Wireless LAN Monitor utility main module
*
* Copyright (c) WLan Project 2003
*
* $Id: wlanstat.c,v 1.6 2009-04-25 20:16:08 cla Exp $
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

#define INCL_LOADEXCEPTQ                // needed for exceptq.h
#include "exceptq.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// headers of this dir
#include "module.h"
#include "wlframe.h"
#include "wlclient.h"

// GUI lib
#include <common.h>

// trace init lib
#include <cprofile.h>

#define __MODULE__ __APPNAME__

#define SEM_EXEACTIVE        "\\SEM32\\"__APPNAME__"\\EXEACTIVE"

// --------------------------------------------------------------------------

INT main( INT argc, CHAR *argv[])
{
         EXCEPTIONREGISTRATIONRECORD exRegRec;
         APIRET         rc = NO_ERROR;
         ULONG          i;

         HAB            hab = NULLHANDLE;
         HMQ            hmq = NULLHANDLE;

         CHAR           szMessage[ 100];
         PSZ            pszDriverName;
         HEV            hevExeActiveSem = NULLHANDLE;

static   PSZ            pszParmReset = "/RESET";

LoadExceptq(&exRegRec, "I", "wlanstat build: "__DATE__" "__TIME__);
//strcpy( pszDriverName, "test exceptq"); // trap the application for testing exceptq

do
   {
   // get PM Resources
   hab = WinInitialize(0);
   if (!hab)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }
   hmq = WinCreateMsgQueue( hab,0);
   if (!hmq)
      {
      SHOWFATALERROR( HWND_DESKTOP,  "Internal error: cannot create PM message queue!");
      rc = LASTERROR;
      }

   // check if GUI is already active
   rc = DosCreateEventSem( SEM_EXEACTIVE, &hevExeActiveSem, 0L, FALSE);
   if (rc != NO_ERROR)
      {
      SHOWFATALERROR( HWND_DESKTOP,  "Error: " __APPNAME__ " already started!");
      break;
      }

   // check parameters
   for (i = 1; i < argc; i++)
      {
      if (strstr( pszParmReset, argv[ i]) == pszParmReset)
         DELETEINITDATA( INI_KEYNAME_INITDATA, 0);
      }

   // initialize tracing
   TrcInitialize( &CPrfCallbackQueryTraceActive);

   // initialize dynamically linked IP interface for our driver lib
   rc = WLanDriverInitialize();

   // parse the command line: there might be a driver name in argv[1]
   // launch application window
   pszDriverName = (argc > 1) ? argv[ 1] : NULL;
   rc = ExecuteFrame( pszDriverName);

   } while (FALSE);

// cleanup
WLanDriverTerminate();
if (hmq) WinDestroyMsgQueue( hmq);
if (hab) WinTerminate( hab);
if (hevExeActiveSem) DosCloseEventSem( hevExeActiveSem);
UninstallExceptq(&exRegRec);
return rc;
}

