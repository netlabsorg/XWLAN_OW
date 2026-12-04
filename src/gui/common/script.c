/****************************** Module Header *******************************
*
* Module Name: script.c
*
* Wireless LAN Monitor GUI library script module
*
* Copyright (c) WLan Project 2003
*
* $Id: script.c,v 1.16 2005-12-13 16:21:08 cla Exp $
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
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define INCL_REXXSAA
#include <rexxsaa.h>

#define INCL_WTK
#include <wtk.h>

#include <common.h>
#include <script.h>

#define SCRIPT_STEM "XWLAN"
#define SCRIPT_EDITOR "E.EXE"

#define ENVVAR_VALUE_DELIMITER '='

// --------------------------------

#ifdef __WATCOMC__

// IBM's C runtime (VisualAge) provides _threadstore(): the address of one
// void * of storage that is private to the calling thread.  OpenWatcom's runtime
// has no such function, but OS/2 itself does: thread-local memory is allocated
// once per process, and the SAME address then refers to a DIFFERENT copy in every
// thread.  (It is used here only to hold the per-script-thread THREADDATA.)
static void **_threadstore( void)
{
static PULONG pulSlot = NULL;
static PVOID  pvFallback = NULL;

if (!pulSlot)
   {
   // the first caller may be one of several script threads started at the
   // same time: allocate exactly once
   DosEnterCritSec();
   if (!pulSlot)
      DosAllocThreadLocalMemory( 1, &pulSlot);
   DosExitCritSec();
   }

// only 8 thread-local DWORDs exist per process; if they are all taken, fall
// back to a single shared slot rather than dereferencing NULL
return (pulSlot) ? (void **) pulSlot : &pvFallback;
}

#endif

// --------------------------------

#define REXX_QUEUENAMEBASE "\\QUEUES\\WTKREXX\\TERMINATE\\"

#define REXX_INITHANDLERNAME "RWLINIT"

#define REXX_VARNAME_STEM    "WLan._"
#define REXX_ENVVARNAME_STEM "WLAN_"

// --------------------------------

typedef struct _SCRIPTDATA {
  CHAR          szScriptPath[ _MAX_PATH];
  PSZ           pszEnvVars;
  USHORT        rc;
  PTID          ptid;
} SCRIPTDATA, *PSCRIPTDATA;

typedef struct _THREADDATA {
  HMODULE        hmodRexx;
  HMODULE        hmodRexxApi;
  PFN            pfnRexxVariablePool;
  PFN            pfnRexxQueryExit;
  PFN            pfnRexxRegisterExitExe;
  PFN            pfnRexxStart;
  PFN            pfnRexxDeregisterExit;
  PSZ            pszEnvVars;
} THREADDATA, *PTHREADDATA;

// --------------------------------

typedef LHANDLE HREDIRECTION;
typedef HREDIRECTION *PHREDIRECTION;

typedef struct _REDIRECTIONDATA {
  HFILE         hfStdIn;
  HFILE         hfStdOut;
  HFILE         hfStdErr;
  HFILE         hfStdInBak;
  HFILE         hfStdOutBak;
  HFILE         hfStdErrBak;
} REDIRECTIONDATA, *PREDIRECTIONDATA;

#define HF_STDIN  0
#define HF_STDOUT 1
#define HF_STDERR 2

// global vars of this module
static   HEV            hevScript = NULLHANDLE;
static   PSZ            pszSemName = "\\SEM32\\"__PROGSTEM__"\\Script";

// define to max wait 30 secs for another script to end
// before giving up
#define SCRIPTSTART_WAITPERIOD    100
#define SCRIPTSTART_MAXRETRIES    300

// ==========================================================================

#define RexxVariablePool     ptd->pfnRexxVariablePool
#define RexxQueryExit        ptd->pfnRexxQueryExit
#define RexxRegisterExitExe  ptd->pfnRexxRegisterExitExe
#define RexxStart            ptd->pfnRexxStart
#define RexxDeregisterExit   ptd->pfnRexxDeregisterExit

// ==========================================================================

static APIRET _initializeRexxScriptSupport( PTHREADDATA ptd)
{
         APIRET         rc = NO_ERROR;
         CHAR           szError[ 20];
do
   {
   // check parms
   if (!ptd)
      break;

   if (!ptd->hmodRexx)
      {
      rc = DosLoadModule( szError, sizeof( szError), "REXX", &ptd->hmodRexx);
      if (rc != NO_ERROR) break;
      }

   if (!ptd->hmodRexxApi)
      {
      rc = DosLoadModule( szError, sizeof( szError), "REXXAPI", &ptd->hmodRexxApi);
      if (rc != NO_ERROR) break;
      }

   rc = DosQueryProcAddr( ptd->hmodRexx,    0, "RexxVariablePool",    &ptd->pfnRexxVariablePool);
   if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( ptd->hmodRexxApi, 0, "RexxQueryExit",       &ptd->pfnRexxQueryExit);
   if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( ptd->hmodRexxApi, 0, "RexxRegisterExitExe", &ptd->pfnRexxRegisterExitExe);
   if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( ptd->hmodRexx,    0, "RexxStart",           &ptd->pfnRexxStart);
   if (rc != NO_ERROR) break;
   rc = DosQueryProcAddr( ptd->hmodRexxApi, 0, "RexxDeregisterExit",  &ptd->pfnRexxDeregisterExit);
   if (rc != NO_ERROR) break;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static VOID _terminateRexxScriptSupport( PTHREADDATA ptd)
{

do
   {
   // check parms
   if (!ptd)
      break;

   if (ptd->hmodRexx)
      {
      DosFreeModule( ptd->hmodRexx);
      ptd->hmodRexx = NULLHANDLE;
      }
   if (ptd->hmodRexxApi)
      {
      DosFreeModule( ptd->hmodRexxApi);
      ptd->hmodRexxApi = NULLHANDLE;
      }
   } while (FALSE);

return;
}

// ==========================================================================

#define REXX_HEADERLEN 2

static BOOL _isRexxScript( PSZ pszName)
{
         BOOL           fIsRexxScript = FALSE;
         APIRET         rc = NO_ERROR;

         HFILE          hfile = -1;
         ULONG          ulAction;
         ULONG          ulBytesRead;

         CHAR           szHeader[ REXX_HEADERLEN + 1];
static   PSZ            pszRexxScriptheader = "/*";

do
   {
   // check parms
   if ((!pszName)  ||
       (!*pszName))
      break;

   // open the file and read it
   rc = DosOpen( pszName,
                 &hfile,
                 &ulAction,
                 0,
                 FILE_NORMAL,
                 OPEN_ACTION_FAIL_IF_NEW | OPEN_ACTION_OPEN_IF_EXISTS,
                 OPEN_ACCESS_READONLY | OPEN_SHARE_DENYWRITE,
                 (PEAOP2)NULL);
   if (rc != NO_ERROR)
      break;

   // read file
   memset( szHeader, 0, sizeof( szHeader));
   rc = DosRead( hfile, szHeader, REXX_HEADERLEN, &ulBytesRead);
   if ((rc != NO_ERROR) || (ulBytesRead != REXX_HEADERLEN))
      break;

   fIsRexxScript = (strcmp( szHeader, pszRexxScriptheader) == 0);

   } while (FALSE);

// cleanup
DosClose( hfile);

return fIsRexxScript;
}

// --------------------------------------------------------------------------

static VOID _duplicateStandardHandle( HFILE hfStandard, PSZ pszFile, HFILE hfileDuplicate,
                                      PHFILE phfile, PHFILE phfileBak)
{
         APIRET         rc = NO_ERROR;
         HFILE          hfileSet;
         ULONG          ulAction;
         ULONG          ulFilePtr;
         BOOL           fWrite;
         ULONG          ulFlags;
         ULONG          ulOptions;

#define  FLAGS_READ  (OPEN_ACTION_FAIL_IF_NEW | OPEN_ACTION_OPEN_IF_EXISTS)
#define  FLAGS_WRITE (OPEN_ACTION_CREATE_IF_NEW | OPEN_ACTION_OPEN_IF_EXISTS)

#define OPTIONS_READ  (OPEN_SHARE_DENYWRITE | OPEN_ACCESS_READONLY)
#define OPTIONS_WRITE (OPEN_SHARE_DENYWRITE | OPEN_ACCESS_WRITEONLY)

do
   {
   // check parms
   if ((!phfile)    ||
       (!phfileBak))
      break;
   if ((!pszFile) && (hfileDuplicate == -1))
      break;

   // redirect to new file ?
   if (pszFile)
      {
      // select handle type
      switch (hfStandard)
         {
         case HF_STDIN:  ulFlags = FLAGS_READ;  ulOptions = OPTIONS_READ;  fWrite = FALSE; break;
         case HF_STDOUT: ulFlags = FLAGS_WRITE; ulOptions = OPTIONS_WRITE; fWrite = TRUE;  break;
         case HF_STDERR: ulFlags = FLAGS_WRITE; ulOptions = OPTIONS_WRITE; fWrite = TRUE;  break;

         default:
            rc = ERROR_INVALID_PARAMETER;
            break;
         }
      if (rc != NO_ERROR)
         break;


      // open the file
      rc = DosOpen( pszFile, phfile, &ulAction, 0,
                    FILE_NORMAL, ulFlags, ulOptions, NULL);
      if (rc != NO_ERROR)
         break;

      if (!*phfile)
         {
         rc = ERROR_OPEN_FAILED;
         break;
         }

      // when a file is to be written, move to
      // end of file to append new contents
      if (fWrite)
         DosSetFilePtr( *phfile, 0, FILE_END, &ulFilePtr);

      }
   else
      {
      // redirect to file already being open
      *phfile = hfileDuplicate;
      }

   // backup current standard handle
   *phfileBak  = -1;
   rc = DosDupHandle( hfStandard, phfileBak);

   // force the standard handle to the file handle
   hfileSet = hfStandard;
   rc = DosDupHandle( *phfile, &hfileSet);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static VOID _restoreStandardHandle( HFILE hfStandard, PHFILE phfile, PHFILE phfileBak)
{
         APIRET         rc = NO_ERROR;
         HFILE          hfileSet;
do
   {
   // check parms
   if ((!phfileBak)  ||
       (!*phfileBak))
      break;

   // restore standard handle
   hfileSet = hfStandard;
   rc = DosDupHandle( *phfileBak, &hfileSet);

   // close redirection file
   if (phfile)
      rc = DosClose( *phfile);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------


static APIRET _initializeRedirection( PHREDIRECTION phredir, PSZ pszStdInFile,
                                        PSZ pszStdOutFile, PSZ pszStdErrFile)
{
         APIRET         rc = NO_ERROR;

         PREDIRECTIONDATA prd = NULL;
         ULONG          ulBufSize;
         ULONG          ulRedirCount = 0;
         PSZ            pszFile;

         HFILE          hfDuplStdErr = NULLHANDLE;

do
   {
   // check parms
   if (!phredir)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // check for empty strings
   // at least one file must be given to start any redirection
   if ((pszStdInFile)  && (!*pszStdInFile))  pszStdInFile  = NULL;
   if ((pszStdOutFile) && (!*pszStdOutFile)) pszStdOutFile = NULL;
   if ((pszStdErrFile) && (!*pszStdErrFile)) pszStdErrFile = NULL;

   if ((!pszStdInFile) && (!pszStdOutFile) && (!pszStdErrFile))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get memory for internal data
   ulBufSize = sizeof( REDIRECTIONDATA);
   prd = malloc( ulBufSize);
   if (!prd)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( prd, 0, ulBufSize);

   // open files and duplicate handles for stdin and stdout
   _duplicateStandardHandle( HF_STDIN,  pszStdInFile,  -1,           &prd->hfStdIn, &prd->hfStdInBak);
   _duplicateStandardHandle( HF_STDOUT, pszStdOutFile, -1,           &prd->hfStdOut, &prd->hfStdOutBak);

   // check if stdout and stderr point to the same filename
   if ((pszStdOutFile) && (pszStdErrFile))
      {

               CHAR           szOutFile[ _MAX_PATH];
               CHAR           szErrFile[ _MAX_PATH];

      rc = WtkQueryFullname( pszStdOutFile, szOutFile, sizeof( szOutFile));
      rc = WtkQueryFullname( pszStdErrFile, szErrFile, sizeof( szErrFile));

      if (!(strcmp( szOutFile, szErrFile)))
         {
         pszStdErrFile = NULL;
         hfDuplStdErr  = prd->hfStdOut;
         }
      }

   // open file and duplicate handle for stderr
   _duplicateStandardHandle( HF_STDERR, pszStdErrFile, hfDuplStdErr, &prd->hfStdErr, &prd->hfStdErrBak);

   // hand over handle to result
   *phredir = (HREDIRECTION) prd;

   } while (FALSE);

// cleanup
if (rc != NO_ERROR)
   if (prd) free( prd);
return rc;
}

// --------------------------------------------------------------------------

static APIRET _terminateRedirection( HREDIRECTION hredir)
{
         APIRET         rc = NO_ERROR;
         PREDIRECTIONDATA prd = (PREDIRECTIONDATA) hredir;
         PHFILE          phfileErr;
do
   {
   // check parms
   if (!hredir)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // restore standard handles
   _restoreStandardHandle( HF_STDIN,  &prd->hfStdIn, &prd->hfStdInBak);
   _restoreStandardHandle( HF_STDOUT, &prd->hfStdOut, &prd->hfStdOutBak);

   phfileErr = (prd->hfStdOut == prd->hfStdErr) ? NULL : &prd->hfStdErr;
   _restoreStandardHandle( HF_STDERR, phfileErr, &prd->hfStdErrBak);

   // release memory
   free( prd);

   // give up some time
   DosSleep( 50);

   } while (FALSE);

return rc;
}


// ==========================================================================

static INT _setRexxVariable(  PTHREADDATA ptd, PSZ pszName,  PSZ pszValue)
{
         SHVBLOCK       block;

block.shvcode = RXSHV_SYSET;
block.shvret  = (UCHAR)0;
block.shvnext = (PSHVBLOCK)0;

MAKERXSTRING( block.shvname, pszName, strlen( pszName));
MAKERXSTRING( block.shvvalue, pszValue, strlen( pszValue));
block.shvvaluelen = strlen( pszValue);
return RexxVariablePool( &block);
}

// --------------------------------------------------------------------------

static LONG _rxscript_initialize_ExitHandler( LONG lExitNumber, LONG lSubfunction, PEXIT pexParmBlock)
{
         LONG           lResult = RXEXIT_NOT_HANDLED;
         PTHREADDATA    ptd = *_threadstore();

         APIRET         rc = NO_ERROR;
         USHORT         usQueryFlag;

         PSZ            pszVar;
         PSZ            pszDelimiter;

         CHAR           szInternalName[ 64];

do
   {
   // memory available ?
   if (!ptd)
      break;

   // add all variables passed by application
   pszVar = ptd->pszEnvVars;
   while (*pszVar)
      {
      // tokenize value by delimiter and add it to variable pool
      pszDelimiter = strchr( pszVar, ENVVAR_VALUE_DELIMITER);
      if (pszDelimiter)
         {
         *pszDelimiter = 0;
         strcpy( szInternalName, REXX_VARNAME_STEM);
         strcat( szInternalName, pszVar);
         _setRexxVariable( ptd, szInternalName, pszDelimiter + 1);
         *pszDelimiter = ENVVAR_VALUE_DELIMITER;
         }

      // next please
      pszVar += strlen( pszVar) + 1;
      }

   // we are done
   lResult = RXEXIT_HANDLED;

   } while (FALSE);


return lResult;
}

// ==========================================================================

static ULONG _getEnvSize( PSZ pszEnv, ULONG ulStemLen)
{
         ULONG          ulEnvSize = 0;
         ULONG          ulVarSize;

while (*pszEnv)
   {
   ulVarSize = strlen( pszEnv) + 1;
   ulEnvSize += ulVarSize + ulStemLen;
   pszEnv    += ulVarSize;
   }

return ulEnvSize;
}

// --------------------------------------------------------------------------

static BOOL _isVarInEnv( PSZ pszEnv, PSZ pszVar)
{
         BOOL           fInEnv = FALSE;
         CHAR           szVarName[ 64];
         PSZ            pszDelimiter;

while (*pszEnv)
   {
   // assemble stemmed varname
   memset( szVarName, 0, sizeof( szVarName));
   strcpy( szVarName, REXX_ENVVARNAME_STEM);
   pszDelimiter = strchr( pszEnv, ENVVAR_VALUE_DELIMITER);
   strncpy( &szVarName[ strlen( szVarName)], pszEnv, pszDelimiter - pszEnv);
   strupr( szVarName);

   // compare var
   if (!strcmp( szVarName, pszVar))
      {
      fInEnv = TRUE;
      break;
      }

   // next var
   pszEnv += strlen( pszEnv) + 1;
   }

return fInEnv;
}

// --------------------------------------------------------------------------

static ULONG _copyEnv( PSZ pszNewEnv, PSZ pszEnv, PSZ pszStem, PSZ pszSkipEnv)
{
         ULONG          ulVarSize;
         PSZ            pszDelimiter;
         ULONG          ulStemLen;
         BOOL           fSkipVar = FALSE;

         PSZ            pszStart = pszNewEnv;

// check optional parm
if (!pszStem)
   pszStem = "";
ulStemLen = strlen( pszStem);

while (*pszEnv)
   {
   ulVarSize = strlen( pszEnv) + 1;
   strcpy( pszNewEnv, pszStem);
   strcat( pszNewEnv, pszEnv);

   // uppercase varname for own vars only
   pszDelimiter = strchr( pszNewEnv, ENVVAR_VALUE_DELIMITER);
   if (pszDelimiter)
      {
      *pszDelimiter = 0;
      strupr( pszNewEnv);

      if (pszSkipEnv)
         fSkipVar = _isVarInEnv( pszSkipEnv, pszNewEnv);

      *pszDelimiter = ENVVAR_VALUE_DELIMITER;
      }

   // next var
   pszEnv += ulVarSize;
   if (!fSkipVar)
      pszNewEnv += ulVarSize + ulStemLen;
   }

return (pszNewEnv - pszStart);
}

// --------------------------------------------------------------------------

static APIRET _executeCmdScript( PSZ pszScriptFile, PSZ pszEnvVars, PUSHORT prc)
{
         APIRET         rc = NO_ERROR;

         PSZ            pszNewEnvData = NULL;
         ULONG          ulEnvSize;

         PSZ            pszExeName = getenv( "COMSPEC");
         CHAR           szParms[2 * _MAX_PATH];
         CHAR           chNullByte = 0; // prevents bug
         RESULTCODES    resc;

         PPIB           ppib;
         PTIB           ptib;

         PSZ            pszEnvVarNameStem = REXX_ENVVARNAME_STEM;
         PSZ            pszOrgEnv;
         PSZ            pszNewEnv;
         PSZ            pszEnv = NULL;

do
   {
   // check parms
   if ((!pszScriptFile)  ||
       (!*pszScriptFile) ||
       (!prc))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   *prc = 0;

   // check for Command interpreter
   if (!pszExeName)
      pszExeName = "CMD.EXE";

   if (pszEnvVars)
      {
      // get current environment
      DosGetInfoBlocks( &ptib, &ppib);
      pszOrgEnv = ppib->pib_pchenv;

      // get memory for new env
      ulEnvSize = _getEnvSize( pszOrgEnv, 0) +
                  _getEnvSize( pszEnvVars, strlen( pszEnvVarNameStem)) + 1;
      pszNewEnvData = malloc( ulEnvSize);
      if (pszNewEnvData)
         {
         memset( pszNewEnvData, 0, ulEnvSize);
         pszNewEnv = pszNewEnvData;

         pszNewEnv += _copyEnv( pszNewEnv, pszOrgEnv,  NULL,              pszEnvVars);
         pszNewEnv += _copyEnv( pszNewEnv, pszEnvVars, pszEnvVarNameStem, NULL);

         // use modified environment
         pszEnv = pszNewEnvData;
         }

      } // if (pszEnv)

   // assemble parms
   sprintf( szParms, "%s%c /c %s%c", pszExeName, 0, pszScriptFile, 0);

   rc = DosExecPgm(  0L, chNullByte,        // 20170809 can only start apps of the same type, otherwise use DosStartSession
                    EXEC_SYNC, szParms,
                    pszEnv, &resc,
                    pszExeName);
   if (rc != NO_ERROR)
      break;

   // return rc from child
   *prc = resc.codeResult;

   } while (FALSE);

// cleanup
if (pszNewEnvData) free( pszNewEnvData);
return rc;
}

// --------------------------------------------------------------------------

static APIRET _executeRexxScript( PSZ pszScriptFile, PSZ pszEnvVars, PUSHORT prc)
{

         APIRET         rc = NO_ERROR;
         PTHREADDATA    ptd = NULL;

         BOOL           fInitHandlerRegistered = FALSE;
         PRXSYSEXIT     prxsysexit = NULL;
         RXSYSEXIT      arxsysexit[] = { { REXX_INITHANDLERNAME, RXINI},
                                         { NULL,                 RXENDLST} };

do
   {
   // check parms
   if ((!pszScriptFile)  ||
       (!*pszScriptFile) ||
       (!prc))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   *prc = 0;

   // create per thread data
   ptd = malloc( sizeof( THREADDATA));
   if (!ptd)
      break;
   memset( ptd, 0, sizeof( THREADDATA));
   *_threadstore() = ptd;

   // link REXX APIs dynamically
   rc = _initializeRexxScriptSupport( ptd);
   if (rc != NO_ERROR)
      break;

   // if we need to pass variables, register exit handler for INIT exit
   if (pszEnvVars)
      {
      ptd->pszEnvVars = pszEnvVars;
      rc = RexxRegisterExitExe( REXX_INITHANDLERNAME, (PFN)&_rxscript_initialize_ExitHandler, NULL);
      if (rc != NO_ERROR)
         break;
      fInitHandlerRegistered = TRUE;
      prxsysexit = arxsysexit;
      }

   // run the script
   rc = RexxStart( 0, NULL,            // no arguments
                   pszScriptFile,      // file to execute
                   NULL,               // execute plain source, no compiled image
                   "CMD",              // use CMD.EXE environment
                   RXCOMMAND,          // call type (does not matter here)
                   prxsysexit,         // list of handlers (may be NULL, see above)
                   (PSHORT)prc,        // REXX return code
                   NULL);              // no REXX return string used

   } while (FALSE);

// cleanup
if (fInitHandlerRegistered)
   RexxDeregisterExit( REXX_INITHANDLERNAME, NULL);

if (ptd)
   {
   _terminateRexxScriptSupport( ptd);
   free( ptd);
   }

return rc;
}

// --------------------------------------------------------------------------

static VOID _Optlink _executeScriptThread( PVOID pvParm)
{

         APIRET         rc = NO_ERROR;
         USHORT         usScripRc = NO_ERROR;
         ULONG          ulRetries;

         PSCRIPTDATA    psd = (PSCRIPTDATA)pvParm;
         HREDIRECTION   hredir = NULLHANDLE;

         CHAR           szScriptFile[ _MAX_PATH];
         CHAR           szStdInFile[ _MAX_PATH];
         CHAR           szStdOutFile[ _MAX_PATH];
         CHAR           szTmpOutFile[ _MAX_PATH];
         BOOL           fTmpFileUsed = FALSE;

         CHAR           szHeader[ 1024];
static   PSZ            pszTimeStampMask = "\r\n\r\n%s on %04u/%02u/%02u %02u.%02u.%02u\r\n\r\n";
         DATETIME       dt;

         PSZ            pszLogData = NULL;
         ULONG          ulLogDataLen;

do
   {
   // check parms
   if ((!psd)                 ||
       (!psd->szScriptPath[ 0]))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // check for file to execute
   sprintf( szScriptFile,  "%s\\%s.cmd", psd->szScriptPath, SCRIPT_STEM);
   if (!WtkFileExists( szScriptFile))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }
   strlwr( szScriptFile);

   // make sure only one script is running at a time
   // as th redirection of standard file handles can work
   // only once at a time
   rc = -1;
   ulRetries = 0;
   while ((rc) && (ulRetries < SCRIPTSTART_MAXRETRIES))
      {
      DosSleep( SCRIPTSTART_WAITPERIOD);
      rc = DosCreateEventSem( pszSemName, &hevScript, DC_SEM_SHARED, 0);
      ulRetries++;
      }
   if (rc != NO_ERROR)
      break;

   // assemble filenames
   sprintf( szStdInFile, "%s\\%s.in", psd->szScriptPath, SCRIPT_STEM);
   sprintf( szStdOutFile, "%s\\%s.log", psd->szScriptPath, SCRIPT_STEM);
   strlwr( szStdOutFile);

   sprintf( szTmpOutFile, "%s\\%s.???", psd->szScriptPath, SCRIPT_STEM);
   rc = WtkCreateTmpFile( szTmpOutFile, szTmpOutFile, sizeof( szTmpOutFile));
   if (rc == NO_ERROR)
      fTmpFileUsed = TRUE;
   else
      strcpy( szTmpOutFile, szStdOutFile);

   // prepare header
   memset( szHeader, 0, sizeof( szHeader));
   memset( szHeader, '-', 72);
   strncpy( szHeader, "\r\n", 2);
   DosGetDateTime( &dt);
   sprintf( &szHeader[ strlen( szHeader)], pszTimeStampMask,
            szScriptFile,
            dt.year,  dt.month,   dt.day,
            dt.hours, dt.minutes, dt.seconds);
   WtkWriteFile( szTmpOutFile, szHeader, strlen( szHeader), TRUE);

   // redirect output
   _initializeRedirection( &hredir, szStdInFile, szTmpOutFile, szTmpOutFile);

   // run script
   if (_isRexxScript( szScriptFile))
      rc = _executeRexxScript( szScriptFile, psd->pszEnvVars, &usScripRc);
   else
      rc = _executeCmdScript( szScriptFile, psd->pszEnvVars, &usScripRc);

   // append temporary file to logfile
   if (fTmpFileUsed)
      {
      // close files
      _terminateRedirection( hredir);
      hredir = NULLHANDLE;

      // append tmp file to log file and delete it
      // don't use DosCopy, this will fail if logfile is in read access
      rc = WtkReadFile( szTmpOutFile, &pszLogData, &ulLogDataLen);
      if (rc == NO_ERROR)
         {
         rc = WtkWriteFile( szStdOutFile, pszLogData, ulLogDataLen, TRUE);
         if (rc == NO_ERROR)
            {
            rc = DosDelete( szTmpOutFile);
            }
         }
      }

   } while (FALSE);

// cleanup
if (hredir) _terminateRedirection( hredir);
if (pszLogData) free( pszLogData);
if (hevScript) DosCloseEventSem( hevScript);

DosEnterCritSec();
if (psd)
   {
   // reset thread identifier
   *psd->ptid = 0;

   // cleanup resources
   if (psd->pszEnvVars)
      free( psd->pszEnvVars);
   free( psd);
   }
DosExitCritSec();

_endthread();
}

// --------------------------------------------------------------------------

APIRET ExecuteScript( PSZ pszScriptPath, PTID ptid, ULONG ulAction, PSZ pszEnvVars)
{
         APIRET         rc = NO_ERROR;
         PSCRIPTDATA    psd;

do
   {
   // check parms
   if ((!pszScriptPath)  ||
       (!*pszScriptPath) ||
       (!ptid))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   switch (ulAction)
      {
      case SCRIPT_ACTION_CONNECT:
      case SCRIPT_ACTION_DISCONNECT:
         break;

      default:
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc != NO_ERROR)
      break;

   // get memory for script parms
   psd = malloc( sizeof( SCRIPTDATA));
   memset( psd, 0, sizeof( SCRIPTDATA));
   strcpy( psd->szScriptPath, pszScriptPath);
   psd->ptid = ptid;

   // transform variable list (delimited by CR) to ASCIZZ
   psd->pszEnvVars = strdup( pszEnvVars);
   if (psd->pszEnvVars)
      {
               PSZ            p;
      p = psd->pszEnvVars;
      while (*p) { if (*p == '\r') *p = 0; p++;}
      }

   // execute script in second thread
   *ptid = _beginthread( &_executeScriptThread, NULL, 8192, psd);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static APIRET _queryScriptName( PSZ pszScriptPath, PSZ pszExt, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         CHAR           szScriptFile[ _MAX_PATH];

do
   {
   // check parms
   if ((!pszScriptPath)  ||
       (!*pszScriptPath) ||
       (!pszExt)         ||
       (!pszBuffer))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   sprintf( szScriptFile,  "%s\\%s%s", pszScriptPath, SCRIPT_STEM, pszExt);
   if (strlen( szScriptFile) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   strcpy( pszBuffer, szScriptFile);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET QueryScriptName( PSZ pszScriptPath, PSZ pszBuffer, ULONG ulBuflen)
{
return _queryScriptName( pszScriptPath, ".cmd", pszBuffer, ulBuflen);
}

// --------------------------------------------------------------------------

APIRET QueryScriptLogName( PSZ pszScriptPath, PSZ pszBuffer, ULONG ulBuflen)
{
return _queryScriptName( pszScriptPath, ".log", pszBuffer, ulBuflen);
}

// --------------------------------------------------------------------------

#define ACTION_EDITSCRIPTFILE 0x0000
#define ACTION_VIEWLOGFILE    0x0001

static APIRET _executeScriptFileAction( PSZ pszScriptPath, ULONG ulAction)
{
         APIRET         rc = NO_ERROR;
         CHAR           szFile[ _MAX_PATH];

         STARTDATA      stdata;
         ULONG          ulSession;
         PID            pid;

do
   {
   // check parms
   if ((!pszScriptPath)  ||
       (!*pszScriptPath))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get scriptfile
   switch (ulAction)
      {
      case ACTION_EDITSCRIPTFILE:
         rc = QueryScriptName( pszScriptPath, szFile, sizeof( szFile));
         break;

      case ACTION_VIEWLOGFILE:
         rc = QueryScriptLogName( pszScriptPath, szFile, sizeof( szFile));
         break;
      }

   // launch editor - ignore error
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length    = sizeof( stdata);
   stdata.PgmName   = SCRIPT_EDITOR;
   stdata.PgmInputs = szFile;
   DosStartSession( &stdata, &ulSession, &pid);
   if ((rc != NO_ERROR) && (rc != ERROR_SMG_START_IN_BACKGROUND))
      break;


   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET EditScript( PSZ pszScriptPath)
{
return _executeScriptFileAction( pszScriptPath, ACTION_EDITSCRIPTFILE);
}

// --------------------------------------------------------------------------

APIRET ViewScriptLog( PSZ pszScriptPath)
{
return _executeScriptFileAction( pszScriptPath, ACTION_VIEWLOGFILE);
}

