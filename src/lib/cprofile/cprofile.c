/****************************** Module Header *******************************
*
* Module Name: cprofile.h
*
* Wireless LAN code profiling library main module
*
* Copyright (c) WLan Project 2003
*
* $Id: cprofile.c,v 1.2 2009-03-19 22:51:07 cla Exp $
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

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "cprofile.h"
#include "trcmsg.h"

// some macro
#define  EOS(s)  (s + strlen( s))
#define CPRF_INDENTLEN 3

// module global vars
static   ULONG          ulOutputFlags = CPROFILE_FLAGS_DEFAULT;
static   ULONG          ulIndentLevel = 0;
static   PSZ            pszStem = NULL;

// --------------------------------------------------------------------------

VOID CPrfSetOutputFlags( ULONG ulNewOutputFlags)
{
DosEnterCritSec();
ulOutputFlags = ulNewOutputFlags;
DosExitCritSec();
}

ULONG CPrfGetOutputFlags( VOID)
{
         ULONG          ulResult;

DosEnterCritSec();
ulResult= ulOutputFlags;
DosExitCritSec();
return ulResult;
}

// --------------------------------------------------------------------------

VOID CPrfSetOutputStem( PSZ pszNewStem)
{
DosEnterCritSec();
pszStem = pszNewStem;
DosExitCritSec();
}

// --------------------------------------------------------------------------

VOID CPrfModifyIndent( LONG lIndentModify)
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

APIRET CPrfWriteLine( PSZ pszFileName, ULONG ulLineNo,
                      PSZ pszFunctionName, PSZ pszLine, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start (arg_ptr, pszLine);
rc = CPrfWriteLineV( pszFileName, ulLineNo, pszFunctionName, pszLine, arg_ptr);
va_end (arg_ptr);
return rc;
}

// --------------------------------------------------------------------------

APIRET CPrfWriteLineV( PSZ pszFileName, ULONG ulLineNo,
                       PSZ pszFunctionName, PSZ pszLine, va_list arg_ptr)
{
         APIRET         rc = NO_ERROR;
         PSZ            pszBuffer = NULL;

         BOOL           fDisplayFunctionMessages = TRUE;
         ULONG          ulCurrentOutputFlags;

do
   {
   // if it is a function enter/exit message,
   // check if we should call query function
   fDisplayFunctionMessages = TrcIsMsgTraceActive( TRCMSG_FUNCTIONS);
   if ((pszFileName) || (ulLineNo) || (pszFunctionName))
      {
      if (!fDisplayFunctionMessages)
         break;
      }

   // get buffer
   pszBuffer = malloc( CPRF_MAXBUF);
   if (!pszBuffer)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // create log entry header
   *pszBuffer = 0;

   DosEnterCritSec();
   if ((pszStem) && (pszStem))
      {
      sprintf( pszBuffer, "%s:", pszStem);
      }
   DosExitCritSec();

   strcat( pszBuffer, " ");
   ulCurrentOutputFlags = CPrfGetOutputFlags();

   // determine indentation
   if (fDisplayFunctionMessages)
      if (ulCurrentOutputFlags & CPROFILE_FLAGS_INDENT)
         {
         sprintf( EOS( pszBuffer), "%*s", CPRF_INDENTLEN * ulIndentLevel, "");
         }

   // create log entry
   vsprintf( EOS( pszBuffer), pszLine, arg_ptr);

   // append data
   strcat( pszBuffer, "    ");
   if ((pszFileName) &&
       (*pszFileName) &&
       (ulCurrentOutputFlags & CPROFILE_FLAGS_FILE))
      {
      sprintf( EOS( pszBuffer), "%s", pszFileName);
      if (ulCurrentOutputFlags & CPROFILE_FLAGS_LINENO)
         sprintf( EOS( pszBuffer), "(%u)", ulLineNo);
      strcat( pszBuffer, ":");
      }
   if ((pszFunctionName) &&
       (*pszFunctionName) &&
       (ulCurrentOutputFlags & CPROFILE_FLAGS_FUNCTION))
      {
      sprintf( EOS( pszBuffer), "%s:", pszFunctionName);
      }

   // send output
   printf( "%s\n", pszBuffer);


   } while (FALSE);

// cleanup
if (pszBuffer)
   free( pszBuffer);
return rc;
}

