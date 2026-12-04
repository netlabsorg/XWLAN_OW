/****************************** Module Header *******************************
*
* Module Name: drvapi.c
*
* Wireless LAN driver API library dummy main module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvapi.c,v 1.5 2009-04-25 20:16:10 cla Exp $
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

#define COMPILE_PROFILEINIT 0

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DRIVERACCESS
#include <trcapi.h>
#define AB_LOG  0
#include "ab_log.h"

#include <drvapi.h>
#include <drvapi.ih>

// --------------------------------------------------------------------------

static VOID _printfTimestamp( PSZ pszMessage)
{

#ifdef DEBUG
         PPIB           ppib;
         PTIB           ptib;
         DATETIME       dt;
static   PSZ            pszTimeStampMask = "(0x%08x:%u) %s %02u.%02u.%02u,%02u\n";

if (!pszMessage)
   pszMessage = "";

DosGetInfoBlocks( &ptib, &ppib);
DosGetDateTime( &dt);
TrcMsgLine( TRC_MSGTYPE, pszTimeStampMask, ppib->pib_ulpid, ptib->tib_ordinal, pszMessage, dt.hours, dt.minutes, dt.seconds, dt.hundredths);
#endif
return;
}

// --------------------------------------------------------------------------

// The TCP/IP stack can hold the interface configuration calls made by
// WLanIpApiInitialize() for about 10 seconds EACH (seen on ArcaOS with the
// widget loaded in XCenter), and sometimes blocks for minutes.  The widget
// DLL initialises in XCenter's own PM thread, so a slow call froze XCenter and
// the desktop.  The loop only tidies unused interface slots and nothing in the
// start-up depends on its result, so run it in a background thread.
static VOID _ipApiInitThread( PVOID pvArg)
{
         APIRET         rc;

rc = WLanIpApiInitialize();
return;
}

APIRET WLanDriverInitialize( VOID)

{
         APIRET         rc = NO_ERROR;

#if COMPILE_PROFILEINIT
_printfTimestamp( __FUNCTION__ " >>>" );
#endif

do
   {
   // do not wait for it, see above
   if (_beginthread( _ipApiInitThread, NULL, 65536, NULL) == -1)
      {
      // no thread available: fall back to the synchronous call
      rc = WLanIpApiInitialize();
      if (rc != NO_ERROR)
         break;
      }

   rc = WLanDriverAccessInitialize();
   if (rc != NO_ERROR)
      break;
   } while (FALSE);


#if COMPILE_PROFILEINIT
_printfTimestamp( __FUNCTION__ " <<<" );
#endif
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanDriverTerminate( VOID)

{
WLanIpApiTerminate();
WLanDriverAccessTerminate();
return NO_ERROR;
}

