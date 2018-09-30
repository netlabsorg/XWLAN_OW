/****************************** Module Header *******************************
*
* Module Name: debugmsg.c
*
* Wireless LAN Monitor trace library debug message module
*
* Copyright (c) WLan Project 2003
*
* $Id: trcmsg.c,v 1.10 2009-04-25 20:16:12 cla Exp $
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
#include <os2.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AB_LOG  0
#include "ab_log.h"
#include "abtrace.h"

#include <trcapi.h>
#include <trcapi.ih>
#include <builtin.h>

// some macro
#define EOS(s)  (s + strlen( s))
#define TRC_INDENTLEN 3
#define TRC_MAXBUF 2048         // 20180401 AB ToDo: increased from 512 for test

// module global vars
static   ULONG          ulOutputFlags = TRC_FLAGS_DEFAULT;
static   ULONG          ulIndentLevel = 0;
static   PSZ            pszStem = NULL;
static   PFNTRCQUERYACTIVE pfnqa = NULL;

// --------------------------------------------------------------------------

// structure to hold message type definitions
typedef struct _MSGTYPE {
  BOOL           fShowMessage;
  UCHAR          uchLastSec;
} MSGTYPE, *PMSGTYPE, MSGTYPELIST[];

// --------------------------------------------------------------------------

static VOID __initEntry( PMSGTYPE pmt, ULONG ulMsgType)
{

if (pmt)
   {
   pmt += ulMsgType;
   pmt->fShowMessage = FALSE;
   pmt->uchLastSec   = -1;
   }
return;
}

// - - - - - - - - - - - - - - - - - - -

#define INITENTRY(t)  __initEntry( pmtList,t)

static PMSGTYPE _getMessageType( ULONG ulMsgType)
{
         PMSGTYPE       pmtResult = NULL;
static   PMSGTYPE       pmtList = NULL;
         DATETIME       dt;

do
   {
   // initialize
   if (!pmtList)
      {
      // get memory
      pmtList = calloc( MAX_MESSAGETYPES + 1, sizeof( MSGTYPE));
      if (!pmtList)
         break;
      }

   // check upper limit
   if (ulMsgType > MAX_MESSAGETYPES)
      break;

   // get ptr to entry
   pmtResult = pmtList + ulMsgType;

   // on every new second, check if we
   // need debug output for the message type
   DosGetDateTime( &dt);
   if (dt.seconds != pmtResult->uchLastSec)
      {
      pmtResult->fShowMessage = (pfnqa) ?
                                   pfnqa( ulMsgType) :
                                   FALSE;
      pmtResult->uchLastSec = dt.seconds;
      }

   } while (FALSE);

return pmtResult;
}

// --------------------------------------------------------------------------

VOID TrcSetOutputFlags( ULONG ulNewOutputFlags)
{
DosEnterCritSec();
ulOutputFlags = ulNewOutputFlags;
DosExitCritSec();
}

ULONG TrcGetOutputFlags( VOID)
{
         ULONG          ulResult;

DosEnterCritSec();
ulResult= ulOutputFlags;
DosExitCritSec();
return ulResult;
}

// --------------------------------------------------------------------------

VOID TrcSetOutputStem( PSZ pszNewStem)
{
DosEnterCritSec();
pszStem = pszNewStem;
DosExitCritSec();
}

// --------------------------------------------------------------------------

VOID TrcInitialize( PFNTRCQUERYACTIVE pfnqaNew)
{
DosEnterCritSec();
TraceAB("TrcInitialize\n");
pfnqa = pfnqaNew;
DosExitCritSec();
}

// --------------------------------------------------------------------------

VOID TrcModifyIndent( LONG lIndentModify)
{
DosEnterCritSec();
if (lIndentModify != 0)
   {
   if (lIndentModify > 0)
      ulIndentLevel += lIndentModify;
   else
      {
      if (ulIndentLevel > -lIndentModify)
         ulIndentLevel += lIndentModify;
      else
         ulIndentLevel = 0;
      }
   }
DosExitCritSec();
return;
}

// --------------------------------------------------------------------------

APIRET TrcMsgLine( ULONG ulMsgType, PSZ pszLine, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start( arg_ptr, pszLine);
rc = TrcMsgV( ulMsgType, NULL, 0, NULL, pszLine, arg_ptr);
va_end( arg_ptr);
return rc;
}

// --------------------------------------------------------------------------

APIRET TrcMsg( ULONG ulMsgType, PSZ pszFileName, ULONG ulLineNo,
               PSZ pszFunctionName, PSZ pszLine, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start( arg_ptr, pszLine);
rc = TrcMsgV( ulMsgType, pszFileName, ulLineNo, pszFunctionName, pszLine, arg_ptr);
va_end( arg_ptr);
return rc;
}

// --------------------------------------------------------------------------

APIRET TrcMsgV( ULONG ulMsgType, PSZ pszFileName, ULONG ulLineNo,
                PSZ pszFunctionName, PSZ pszLine, va_list arg_ptr)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PMSGTYPE       pmt;
         PSZ            pszBuffer = NULL;
         ULONG          ulCurrentOutputFlags;
         ULONG          ulMemSize = 1;
         ULONG          ulMemFlags;

do
   {
   // check parameters
   if ((!pszLine)  ||
       (!*pszLine) ||
       (!arg_ptr))
      {
      rc = ERROR_INVALID_PARAMETER;
      if (pszFileName && pszFunctionName) TraceAB("TrcMsgV - invalid params (%s %s)\n", pszFileName, pszFunctionName);
      break;
      }

   // determine message type
   pmt = _getMessageType( ulMsgType);
   if (!pmt)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // bail out if messages are not activated
   if (!pmt->fShowMessage)
      break;

   // get buffer
   pszBuffer = malloc( TRC_MAXBUF);
   if (!pszBuffer)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // create log entry header
   *pszBuffer = 0;

   DosEnterCritSec();
//   if ((pszStem) && (pszStem))                        // 20180401 AB what's that?
   if ((pszStem) && (*pszStem))                         // 20180401 AB ToDo: changed
      {
      if (strlen(pszStem) > 10) *(pszStem + 10) = '\0';    // 20180401 AB safety against buffer overflow in sprintf below
      sprintf( pszBuffer, "%s:", pszStem);
      }

   strcat( pszBuffer, " ");
   ulCurrentOutputFlags = TrcGetOutputFlags();

   if (ulCurrentOutputFlags & TRC_FLAGS_INDENT)
      {
      sprintf( EOS( pszBuffer), "%*s", TRC_INDENTLEN * ulIndentLevel, "");  // 20180401 AB no overflow check, but unlikely
      }
   DosExitCritSec();

   // create log entry
  rc = DosQueryMem(arg_ptr, &ulMemSize, &ulMemFlags);
  if ( rc != NO_ERROR || !(ulMemFlags & PAG_READ) )
    { // invalid mem
    if (pszBuffer) TraceAB("\n ***** ERROR DosQueryMem: %s\n", pszBuffer);
    // TriggerTrap and let exceptq handle the problem ;-)
      { char bBuf[10]; char *pP; int i;
      for (i = 0; i < 200000; i++) { *(char*)0 = i; bBuf[i] = i; } }
    _interrupt(3);  // just in case ...
    }
  else {
    vsprintf( EOS( pszBuffer), pszLine, arg_ptr);
    }

   // append data
   TraceAB("len1=%d, ", strlen(pszBuffer));
   strcat( pszBuffer, "    ");
   if ((pszFileName) &&
       (*pszFileName) &&
       (ulCurrentOutputFlags & TRC_FLAGS_FILE))
      {
      sprintf( EOS( pszBuffer), "%s", pszFileName);       // 20180401 AB no overflow check,
      if (ulCurrentOutputFlags & TRC_FLAGS_LINENO)
         sprintf( EOS( pszBuffer), "(%u)", ulLineNo);     // 20180401 AB no overflow check,
      strcat( pszBuffer, ":");                            // 20180401 AB no overflow check,
      }
   if ((pszFunctionName) &&
       (*pszFunctionName) &&
       (ulCurrentOutputFlags & TRC_FLAGS_FUNCTION))
      {
      sprintf( EOS( pszBuffer), "%s:", pszFunctionName);   // 20180401 AB no overflow check,
      }

   // send output
   if (pszBuffer) TraceAB("len2=%d (%s)\n", strlen(pszBuffer), pszBuffer);
//   if (pszBuffer) printf( "%s\n", pszBuffer);		// old code which used xwlans version of printf
   if (pszBuffer) xPmPrintf( "%s", pszBuffer);

   } while (FALSE);

// cleanup
if (pszBuffer)
   free( pszBuffer);
return rc;
}

// --------------------------------------------------------------------------

BOOL TrcIsMsgTraceActive( ULONG ulMsgType)
{
         PMSGTYPE       pmt;

pmt = _getMessageType( ulMsgType);
return (pmt) ? pmt->fShowMessage : FALSE;
}

