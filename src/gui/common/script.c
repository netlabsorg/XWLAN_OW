/****************************** Module Header *******************************
*
* Module Name: script.c
*
* Wireless LAN Monitor GUI library script module
*
* Copyright (c) WLan Project 2003
*
* $Id: script.c,v 1.6 2004-10-28 21:32:07 cla Exp $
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

#define COMPILE_EXECUTE_IN_SEPTRHEAD 0
#define COMPILE_USE_REXXHANDLER 1

#define COMPILE_USEDYNLINKAGE 1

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

// --------------------------------

#define REXX_QUEUENAMEBASE "\\QUEUES\\WTKREXX\\TERMINATE\\"

#define REXX_ENVNAME         "CMD"
#define REXX_INITHANDLERNAME "RWLINIT"

#define REXX_VARNAME_STEM    "WLan._"
#define REXX_ENVVARNAME_STEM "WLAN_"

#define REXX_SCRIPTHEADER    "/*"
#define REXX_VALUE_DELIMITER '='

typedef struct _RXHANDLERPARMS {
  PVOID          pvUser1;
  PVOID          pvUser2;
} RXHANDLERPARMS, *PRXHANDLERPARMS;

// --------------------------------

typedef struct _SCRIPTDATA {
  PSZ           pszScriptFile;
  PSZ           pszStdInFile;
  PSZ           pszStdOutFile;
  PSZ           pszStdErrFile;
  PSZ           pszEnv;
  USHORT        rc;
} SCRIPTDATA, *PSCRIPTDATA;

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


#if COMPILE_USEDYNLINKAGE
#define RexxVariablePool     pfnRexxVariablePool
#define RexxQueryExit        pfnRexxQueryExit
#define RexxRegisterExitExe  pfnRexxRegisterExitExe
#define RexxStart            pfnRexxStart
#define RexxDeregisterExit   pfnRexxDeregisterExit

static   HMODULE        hmodRexx               = NULLHANDLE;
static   HMODULE        hmodRexxApi            = NULLHANDLE;
static   PFN            pfnRexxVariablePool    = NULL;
static   PFN            pfnRexxQueryExit       = NULL;
static   PFN            pfnRexxRegisterExitExe = NULL;
static   PFN            pfnRexxStart           = NULL;
static   PFN            pfnRexxDeregisterExit  = NULL;

#endif

// ==========================================================================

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
   DosDupHandle( hfStandard, phfileBak);

   // force the standard handle to the file handle
   hfileSet = hfStandard;
   DosDupHandle( *phfile, &hfileSet);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static VOID _restoreStandardHandle( HFILE hfStandard, PHFILE phfile, PHFILE phfileBak)
{
         HFILE          hfileSet;
do
   {
   // check parms
   if ((!phfile)     ||
       (!*phfile)    ||
       (!*phfileBak) ||
       (!phfileBak))
      break;

   // restore standard handle
   hfileSet = hfStandard;
   DosDupHandle( *phfileBak, &hfileSet);

   // close redirection file
   DosClose( *phfile);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static APIRET _initializeIoRedirection( PHREDIRECTION phredir, PSZ pszStdInFile,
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

   // check for empty strings - at least one file must be given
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

   // hand over result
   *phredir = (HREDIRECTION) prd;

   } while (FALSE);

// cleanup
if (rc != NO_ERROR)
   if (prd) free( prd);
return rc;
}

// --------------------------------------------------------------------------

static APIRET _terminateIoRedirection( HREDIRECTION hredir)
{
         APIRET         rc = NO_ERROR;
         PREDIRECTIONDATA prd = (PREDIRECTIONDATA) hredir;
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
   _restoreStandardHandle( HF_STDERR, &prd->hfStdErr, &prd->hfStdErrBak);

   // release memory
   free( prd);

   } while (FALSE);

return rc;
}


// ==========================================================================

static INT _setRexxVariable( PSZ pszName,  PSZ pszValue)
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

static LONG _rxscript_Initialize_ExitHandler( LONG lExitNumber, LONG lSubfunction, PEXIT pexParmBlock)
{
         LONG           lResult = RXEXIT_NOT_HANDLED;
         APIRET         rc = NO_ERROR;
         RXHANDLERPARMS rxhp;
         USHORT         usQueryFlag;

         PSZ            pszVar;
         PSZ            pszDelimiter;

         CHAR           szInternalName[ 64];

do
   {
   // query parameter for handler
   rc = RexxQueryExit( REXX_INITHANDLERNAME, NULL, &usQueryFlag, (PSZ)&rxhp);
   if (rc != NO_ERROR)
      break;

   pszVar = rxhp.pvUser1;
   if ((!pszVar) ||
       (!*pszVar))
      break;

   // add all variables passed by application
   while (*pszVar)
      {
      // tokenize value by delimiter and add it to variable pool
      pszDelimiter = strchr( pszVar, REXX_VALUE_DELIMITER);
      if (pszDelimiter)
         {
         *pszDelimiter = 0;
         strcpy( szInternalName, REXX_VARNAME_STEM);
         strcat( szInternalName, pszVar);
         _setRexxVariable( szInternalName, pszDelimiter + 1);
         *pszDelimiter = REXX_VALUE_DELIMITER;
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
   pszDelimiter = strchr( pszEnv,'=');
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
   pszDelimiter = strchr( pszNewEnv, '=');
   *pszDelimiter = 0;
   strupr( pszNewEnv);

   if (pszSkipEnv)
      fSkipVar = _isVarInEnv( pszSkipEnv, pszNewEnv);

   *pszDelimiter = '=';

   // next var
   pszEnv += ulVarSize;
   if (!fSkipVar)
      pszNewEnv += ulVarSize + ulStemLen;
   }

return (pszNewEnv - pszStart);
}

// --------------------------------------------------------------------------

static APIRET _executeCmdScript( PSCRIPTDATA psd)
{
         APIRET         rc = NO_ERROR;

         PSZ            pszNewEnvData = NULL;
         ULONG          ulEnvSize;

         PSZ            pszExeName = getenv( "COMSPEC");
         CHAR           szParms[2 *  _MAX_PATH];
         CHAR           chNullByte = 0; // prevents bug
         RESULTCODES    resc;

         PPIB           ppib;
         PTIB           ptib;

         PSZ            pszEnvVarNameStem = REXX_ENVVARNAME_STEM;
         PSZ            pszEnv;
         PSZ            pszNewEnv;

do
   {
   // check parms
   if (!psd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   psd->rc = 0;

   // check for Command interpreter
   if (!pszExeName)
      pszExeName = "CMD.EXE";

   // get current environment
   DosGetInfoBlocks( &ptib, &ppib);
   pszEnv = ppib->pib_pchenv;

   // get memory for new env
   ulEnvSize = _getEnvSize( pszEnv, 0) +
               _getEnvSize( psd->pszEnv, strlen( pszEnvVarNameStem)) + 1;
   pszNewEnvData = malloc( ulEnvSize);
   if (pszNewEnvData)
      {
      memset( pszNewEnvData, 0, ulEnvSize);
      pszNewEnv = pszNewEnvData;

      pszNewEnv += _copyEnv( pszNewEnv, pszEnv,      NULL,              psd->pszEnv);
      pszNewEnv += _copyEnv( pszNewEnv, psd->pszEnv, pszEnvVarNameStem, NULL);

      // use modified environment
      pszEnv = pszNewEnvData;
      }

   // assemble parms
   sprintf( szParms, "%s%c /c %s%c", pszExeName, 0, psd->pszScriptFile, 0);

   rc = DosExecPgm(  0L, chNullByte,
                    EXEC_SYNC, szParms,
                    pszEnv, &resc,
                    pszExeName);
   if (rc != NO_ERROR)
      break;

   // return rc from child
   psd->rc = resc.codeResult;

   } while (FALSE);

// cleanup
if (pszNewEnvData) free( pszNewEnvData);
return rc;
}

// --------------------------------------------------------------------------

static APIRET _executeRexxScript( PSCRIPTDATA psd)
{

         APIRET         rc = NO_ERROR;

         BOOL           fInitHandlerRegistered = FALSE;
         RXSYSEXIT      arxsysexit[] = { { REXX_INITHANDLERNAME, RXINI},
                                         { NULL,                 RXENDLST} };
         RXHANDLERPARMS rxhp;
         RXSTRING       rxsReturnValue;
         BOOL           fRexxInitialized = FALSE;

do
   {
   if (!psd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   psd->rc = 0;

#if COMPILE_USEDYNLINKAGE

   // init REXX linkage
   if (!fRexxInitialized)
      {
               CHAR           szError[ 20];

      rc = DosLoadModule( szError, sizeof( szError), "REXX", &hmodRexx);
      if (rc != NO_ERROR) break;
      rc = DosLoadModule( szError, sizeof( szError), "REXXAPI", &hmodRexxApi);
      if (rc != NO_ERROR) break;

      rc = DosQueryProcAddr( hmodRexx,    0, "RexxVariablePool",    &pfnRexxVariablePool);
      if (rc != NO_ERROR) break;
      rc = DosQueryProcAddr( hmodRexxApi, 0, "RexxQueryExit",       &pfnRexxQueryExit);
      if (rc != NO_ERROR) break;
      rc = DosQueryProcAddr( hmodRexxApi, 0, "RexxRegisterExitExe", &pfnRexxRegisterExitExe);
      if (rc != NO_ERROR) break;
      rc = DosQueryProcAddr( hmodRexx,    0, "RexxStart",           &pfnRexxStart);
      if (rc != NO_ERROR) break;
      rc = DosQueryProcAddr( hmodRexxApi, 0, "RexxDeregisterExit",  &pfnRexxDeregisterExit);
      if (rc != NO_ERROR) break;

      fRexxInitialized = TRUE;
      }
#endif

   // with RXSTRING.strlen = 0 force the interpreter to
   // allocate memory for the return value
   memset( &rxsReturnValue, 0, sizeof( rxsReturnValue));

#if COMPILE_USE_REXXHANDLER
   // register exit handler,pass over pointer list to variables
   rxhp.pvUser1 = psd->pszEnv;
   rxhp.pvUser2 = NULL;
   rc = RexxRegisterExitExe( REXX_INITHANDLERNAME, (PFN)&_rxscript_Initialize_ExitHandler, (PSZ)&rxhp);
   if (rc != NO_ERROR)
      break;
   fInitHandlerRegistered = TRUE;
#endif

   // run the script
   rc = RexxStart( 0, NULL,            // no arguments
                   psd->pszScriptFile, // execute this file
                   NULL,               // no INSTORE used, we execute from disk
                   REXX_ENVNAME,       // name of our environment
                   RXCOMMAND,          // call type (does not matter here)
                   arxsysexit,         // list of used handlers
                   (PSHORT)&psd->rc,   // REXX return code
                   &rxsReturnValue);   // REXX return string (not really used)

#if COMPILE_USE_REXXHANDLER
   // deregister handler
   rc = RexxDeregisterExit( REXX_INITHANDLERNAME, NULL);
#endif

   } while (FALSE);

// cleanup
if (rxsReturnValue.strptr)
   DosFreeMem( rxsReturnValue.strptr);

#if COMPILE_USE_REXXHANDLER
if (fInitHandlerRegistered)
   RexxDeregisterExit( REXX_INITHANDLERNAME, NULL);
#endif

if (fRexxInitialized)
   {
   DosFreeModule( hmodRexx);
   DosFreeModule( hmodRexxApi);
   hmodRexx               = NULLHANDLE;
   hmodRexxApi            = NULLHANDLE;
   pfnRexxVariablePool    = NULL;
   pfnRexxQueryExit       = NULL;
   pfnRexxRegisterExitExe = NULL;
   pfnRexxStart           = NULL;
   pfnRexxDeregisterExit  = NULL;
   }

return rc;
}

// --------------------------------------------------------------------------

#if COMPILE_EXECUTE_IN_SEPTRHEAD
static VOID _Optlink _executeScript( PVOID pvParm)
#else
static APIRET _executeScript( PSCRIPTDATA psd)
#endif
{

#if COMPILE_EXECUTE_IN_SEPTRHEAD
         PSCRIPTDATA    psd = (PSCRIPTDATA)pvParm;
#endif


         APIRET         rc = NO_ERROR;

         PSZ            pszData = NULL;
         ULONG          ulDataSize;

static   PSZ            pszRexxScriptheader = REXX_SCRIPTHEADER;
         BOOL           fIsRexxScript = FALSE;

         HREDIRECTION   hredir = NULLHANDLE;

do
   {
   // check parms
   if ((!psd)                 ||
       (!psd->pszScriptFile)  ||
       (!*psd->pszScriptFile))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   if (!WtkFileExists( psd->pszScriptFile))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // read file into memory - ### needs optimization - we need only 2 bytes here !
   rc = WtkReadFile( psd->pszScriptFile, &pszData, &ulDataSize);
   if (rc = NO_ERROR)
      break;
   fIsRexxScript = (strncmp( pszData, pszRexxScriptheader, strlen( pszRexxScriptheader)) == 0);

   // free memory before calling script
   free( pszData);

   // redirect output
   _initializeIoRedirection( &hredir, psd->pszStdInFile, psd->pszStdOutFile, psd->pszStdErrFile);

   if (fIsRexxScript)
      rc = _executeRexxScript( psd);
   else
      rc = _executeCmdScript( psd);

   } while (FALSE);

// cleanup
if (hredir)
   _terminateIoRedirection( hredir);


#if COMPILE_EXECUTE_IN_SEPTRHEAD
_endthread();
#else
return rc;
#endif
}


// --------------------------------------------------------------------------

APIRET ExecuteScript( PSZ pszScriptPath, ULONG ulAction, PSZ pszVars)
{
         APIRET         rc = NO_ERROR;
         PSZ            p;
         SCRIPTDATA     sd;

         CHAR           szScriptFile[ _MAX_PATH];
         CHAR           szInputFile[ _MAX_PATH];
         CHAR           szOutputFile[ _MAX_PATH];
         CHAR           szHeader[ 1024];

static   PSZ            pszTimeStampMask = "\r\n\r\n%s on %04u/%02u/%02u %02u.%02u.%02u\r\n\r\n";
         DATETIME       dt;

do
   {
   // check parms
   if ((!pszScriptPath)  ||
       (!*pszScriptPath))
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

   // check for file to execute
   sprintf( szScriptFile,  "%s\\%s.cmd", pszScriptPath, SCRIPT_STEM);
   if (!WtkFileExists( szScriptFile))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // assemble logfile name
   sprintf( szInputFile, "%s\\%s.in", pszScriptPath, SCRIPT_STEM);
   sprintf( szOutputFile, "%s\\%s.log", pszScriptPath, SCRIPT_STEM);
   strlwr( szOutputFile);

   // prepare header
   strlwr( szScriptFile);
   memset( szHeader, 0, sizeof( szHeader));
   memset( szHeader, '-', 72);
   strncpy( szHeader, "\r\n", 2);
   DosGetDateTime( &dt);
   sprintf( &szHeader[ strlen( szHeader)], pszTimeStampMask,
            szScriptFile,
            dt.year,  dt.month,   dt.day,
            dt.hours, dt.minutes, dt.seconds);
   WtkWriteFile( szOutputFile, szHeader, strlen( szHeader), TRUE);

   // transform variable list (delimited by CR) to ASCIZZ
   if (pszVars)
      {
      p = pszVars;
      while (*p) { if (*p == '\r') *p = 0; p++; }
      }

   // execute script in second thread
   memset( &sd, 0, sizeof( sd));
   sd.pszScriptFile = szScriptFile;
   sd.pszStdInFile  = szInputFile;
   sd.pszStdOutFile = szOutputFile;
   sd.pszStdErrFile = szOutputFile;
   sd.pszEnv        = pszVars;

#if COMPILE_EXECUTE_IN_SEPTRHEAD
   _beginthread( &_executeScript, NULL, 16384, &sd);
#else
   rc = _executeScript( &sd);
#endif

   } while (FALSE);

return rc;
}
 
