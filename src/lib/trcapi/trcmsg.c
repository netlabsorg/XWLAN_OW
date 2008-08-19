/****************************** Module Header *******************************
*
* Module Name: debugmsg.c
*
* Wireless LAN Monitor trace library debug message module
*
* Copyright (c) WLan Project 2003
*
* $Id: trcmsg.c,v 1.6 2008-08-19 20:42:51 cla Exp $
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <trcapi.h>
#include <trcapi.ih>

// --------------------------------------------------------------------------

// structure to hold message type definitions
typedef struct _MSGTYPE {
  PSZ            pszKey;
  BOOL           fShowMessage;
  UCHAR          uchLastSec;
} MSGTYPE, *PMSGTYPE, MSGTYPELIST[];

// --------------------------------------------------------------------------

static VOID __initEntry( PMSGTYPE pmt, ULONG ulMsgType, PSZ pszKey)
{
         DATETIME       dt;

if (pmt)
   {
   pmt += ulMsgType;
   pmt->pszKey       = pszKey;
   READINITVALUE( pmt->pszKey, pmt->fShowMessage);
   DosGetDateTime( &dt);
   pmt->uchLastSec   = dt.seconds;
   }
return;
}

// - - - - - - - - - - - - - - - - - - -

#define INITENTRY(t,k)  __initEntry( pmtList,t,k)

static PMSGTYPE _getMessageType( ULONG ulMsgType)
{
         PMSGTYPE       pmtResult = NULL;
static   PMSGTYPE       pmtList = NULL;

do
   {
   // initialize
   if (!pmtList)
      {
      // get memory
      pmtList = calloc( TRCMSG__MAX + 1, sizeof( MSGTYPE));
      if (!pmtList)
         break;

      // initialize table entries
      INITENTRY( TRCMSG_TCPIPCMDS,               "Debug_TcpConfigCommands");
      INITENTRY( TRCMSG_CONNECTIONDATA,          "Debug_ConnectionData");
      INITENTRY( TRCMSG_NETWORKSELECTION,        "Debug_EnableNetworkSelection");
      INITENTRY( TRCMSG_WPASUPPLICANT,           "Debug_WPASupplicant");
      INITENTRY( TRCMSG_DHCPREJECTOPTIONS,       "Debug_DHCPRejectOptions");
      }

   // check upper limit
   if (ulMsgType > TRCMSG__MAX)
      break;

   // check entry - may not be empty
   pmtResult = pmtList + ulMsgType;
   if (!pmtResult->pszKey)
      pmtResult = NULL;

   } while (FALSE);

return pmtResult;
}

// --------------------------------------------------------------------------

VOID TrcMsg( ULONG ulMsgType, PSZ pszMessage, ...)
{
         va_list        arg_ptr;

va_start( arg_ptr, pszMessage);
TrcMsgV( ulMsgType, pszMessage, arg_ptr);
va_end( arg_ptr);
return;
}

// --------------------------------------------------------------------------

VOID TrcMsgV( ULONG ulMsgType, PSZ pszMessage, va_list arg_ptr)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         DATETIME       dt;
         PMSGTYPE       pmt;

do
   {
   // check parameters
   if ((!pszMessage) ||
       (!arg_ptr))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // determine message type
   pmt = _getMessageType( ulMsgType);
   if (!pmt)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // on every new second, check if we
   // need debug output for the message type
   DosGetDateTime( &dt);
   if (dt.seconds != pmt->uchLastSec)
      {
      READINITVALUE( pmt->pszKey, pmt->fShowMessage);
      pmt->uchLastSec = dt.seconds;
      }

   // bail out if messages are not activated
   if (!pmt->fShowMessage)
      break;

   // produce output
   vprintf( pszMessage, arg_ptr);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

BOOL TrcIsMsgTraceActive( ULONG ulMsgType)
{
         PMSGTYPE       pmt;

pmt = _getMessageType( ulMsgType);
return (pmt) ? pmt->fShowMessage : FALSE;
}

