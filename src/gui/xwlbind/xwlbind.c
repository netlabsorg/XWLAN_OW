/****************************** Module Header *******************************
*
* Module Name: xwlbind.c
*
* Wireless LAN Monitor Module for determining TCP/IP Bindings
*
* Copyright (c) WLan Project 2003
*
* $Id: xwlbind.c,v 1.6 2005-10-04 16:58:55 cla Exp $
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

#pragma strings(readonly)

#define INCL_DOS
#define INCL_WIN
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INCL_WTK
#include <wtk.h>

#define __MODULE__ "WLan TCP/IP Bindings determination"   // macros

// define INI application used by this module
#define INI_APPNAME "Wireless LAN Monitor:Bindings"

#include "common.h"                     // common lib
#include <drvbindings.h>


#ifndef __WATCOMC__
// define CRT start and stop functions, since these
// prototypes not provided by headers of compiler
int _CRT_init(void);
void _CRT_term(void);
#endif

// --------------------------------------------------------------------------

static APIRET _getSystemDllDir( PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         BOOL           fDirFound = FALSE;
         PSZ           *ppszThisDir;
         CHAR           szThisDir[ _MAX_PATH];

static   PSZ            apszSystemDirMasks[] = { "?:\\ECS\\DLL",
                                                 "?:\\OS2\\DLL",
                                                 NULL};

do
   {
   // check parms
   if (!pszBuffer)
      {
      rc= ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pszBuffer, 0, ulBuflen);


   for ( ppszThisDir = apszSystemDirMasks;
         *ppszThisDir != NULL;
         ppszThisDir++)
      {
      // determine full dir name
      rc = WtkQueryFullname( *ppszThisDir,
                             szThisDir, sizeof( szThisDir));
      if (rc != NO_ERROR)
         continue;

      // check if directory exists
      if (!WtkDirExists( szThisDir))
         continue;

      // found !
      fDirFound = TRUE;
      break;
      }

   // did we find it ?
   if (!fDirFound)
      {
      rc = ERROR_PATH_NOT_FOUND;
      break;
      }

   // check buffer
   if (strlen( szThisDir) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szThisDir);

   } while (FALSE);

return rc;
}
// --------------------------------------------------------------------------

static VOID _registerSysDll( HMODULE hmodule)
{
         APIRET         rc = NO_ERROR;


         CHAR           szDllSystemDir[ _MAX_PATH];

         CHAR           szModuleName[ _MAX_PATH];
         CHAR           szModuleBaseName[ _MAX_PATH];
         PSZ            p;

static   PSZ            pszAppNameSysDll  = "SYS_DLLS";
static   PSZ            pszKeyNameRunOnce = "LoadOneTime";

         PSZ            pszDllList = NULL;
         ULONG          ulListSize;

         BOOL           fCopyDll = FALSE;
         FILESTATUS3    fs3Installed;
         FILESTATUS3    fs3New;

do
   {
   // determine system DLL directory
   rc = _getSystemDllDir( szDllSystemDir, sizeof( szDllSystemDir));
   if (rc != NO_ERROR)
      break;

   // query module name
   rc = DosQueryModuleName( hmodule, sizeof( szModuleName), szModuleName);
   if (rc != NO_ERROR)
      break;
   strcpy( szModuleBaseName, szModuleName);

   // cut off path
   p = strrchr( szModuleBaseName, '\\');
   if (p)
      strcpy( szModuleBaseName, p + 1);

   // copy full basename  to new target path
   strcat( szDllSystemDir, "\\");
   strcat( szDllSystemDir, szModuleBaseName);

   // cut off extension to have basename only for the list
   p = strchr( szModuleBaseName, '.');
   if (p)
      *p = 0;
   strupr( szModuleBaseName);

   // --- extend system DLL list

   // load current DLL list
   ulListSize = QueryInitDataSize( pszAppNameSysDll, pszKeyNameRunOnce);

   if (!ulListSize)
      {
      // write only element of the list
      WriteInitString( pszAppNameSysDll, pszKeyNameRunOnce, szModuleBaseName);
      }
   else
      {
      // get memory
      ulListSize += strlen( szModuleBaseName) + 1;
      pszDllList = malloc( ulListSize);
      if (!pszDllList)
         break;

      // read current list
      if (!ReadInitString( pszAppNameSysDll, pszKeyNameRunOnce,
                           pszDllList, ulListSize))
         break;

      // add to list only if not already in the list
      if (!strstr( pszDllList, szModuleBaseName))
         {
         // add this module to list and write back
         strcat( pszDllList, " ");
         strcat( pszDllList, szModuleBaseName);
         WriteInitString( pszAppNameSysDll, pszKeyNameRunOnce, pszDllList);
         }
      }

   // --- copy DLL to ?:\OS2\DLL

   // copy file if ...
   if (!WtkFileExists( szDllSystemDir))
      // ... not already installed ...
      fCopyDll = TRUE;
   else
      {
      // ... or timestamp different
      DosQueryPathInfo( szDllSystemDir, FIL_STANDARD,
                        &fs3Installed, sizeof( fs3Installed));
      DosQueryPathInfo( szModuleName, FIL_STANDARD,
                        &fs3New, sizeof( fs3New));

      fCopyDll = (BOOL)memcmp( &fs3Installed.fdateLastWrite,
                               &fs3New.fdateLastWrite,
                               sizeof( FDATE) + sizeof( FTIME));
      }

   if (fCopyDll)
      rc = DosCopy( szModuleName, szDllSystemDir, DCPY_EXISTING);

   } while (FALSE);

// cleanup
if (pszDllList) free( pszDllList);
return;
}

// --------------------------------------------------------------------------

#define DLLINIT 0
#define DLLEXIT 1

#ifdef __WATCOMC__

// OpenWatcom version of the DLL entry point.
//
// IBM's runtime has the application define _DLL_InitTerm() and bring the C
// runtime up by hand with _CRT_init() / _CRT_term().  OpenWatcom's DLL startup
// (__DLLstart_) does it the other way round: it initialises the C runtime FIRST
// and then calls the user hook LibMain( hmodule, termination), so no _CRT_init
// is needed (nor available).  The contract is otherwise the same: termination
// is 0 on attach, and returning 0 makes the loader reject - and unload - the DLL,
// which is exactly what this module wants (it does its work on the first load
// and must NOT stay in memory).  See samples\os2\dll\dllsamp.c in OpenWatcom.
unsigned APIENTRY LibMain( unsigned hmodule, unsigned ulFlag)
{
// act on initialization only; on detach there is nothing to undo
if (ulFlag != DLLINIT)
   return 1;

// determine and store TCP/IP bindings
DetermineBindings();

// register our DLL to PM startup
_registerSysDll( hmodule);

// always return an error, since we don't want to keep DLL in memory !
return 0;
}

#else

BOOL _System _DLL_InitTerm( HMODULE hmodule, ULONG ulFlag)
{
         BOOL           fCrtInitialized = FALSE;

do
   {
   // act on initialization only
   if (ulFlag != DLLINIT)
      break;

   // we need the C runtime
   if (_CRT_init() == -1)
     break;
   fCrtInitialized = TRUE;

   // determine and store TCP/IP bindings
   DetermineBindings();

   // register our DLL to PM startup
   _registerSysDll( hmodule);

   } while (FALSE);

// always end C runtime and return an error,
// since we don't want to keep DLL in memory !
if (fCrtInitialized) _CRT_term();
return FALSE;
}

#endif // __WATCOMC__

