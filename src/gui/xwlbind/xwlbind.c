/****************************** Module Header *******************************
*
* Module Name: xwlbind.c
*
* Wireless LAN Monitor Module for determining TCP/IP Bindings
*
* Copyright (c) WLan Project 2003
*
* $Id: xwlbind.c,v 1.2 2005-10-03 13:38:23 cla Exp $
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


// define CRT start and stop functions, since these
// prototypes not provided by headers of compiler
int _CRT_init(void);
void _CRT_term(void);

// --------------------------------------------------------------------------

static VOID _determineBindings( VOID)
{
         HAB            hab = NULLHANDLE;
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PNIFDRIVERLIST pndl = NULL;
         PNIFDRIVERDATA pndd;

DosBeep( 400,100);
do
   {

   // get PM resources
   hab = WinInitialize( 0);
   if (!hab)
      break;

   // get bindings
   rc = WLanGetLanIpBindings( &pndl);
   if (rc != NO_ERROR)
      {
      DPRINTF(( "XWLBIND: error: cannot retrieve bindings, rc=%u\n", rc));
      break;
      }

   // delete old bindings data
   DELETEINITAPP();

   // write current bindings
   for (i = 0, pndd = pndl->andd; i < pndl->ulInterfaces; i++, pndd++)
      {
      DPRINTF(( "lan%u (%s): %s\n", pndd->ulInterface, pndd->szDriverName, pndd->szDriverTitle));
      WRITEINITVALUE( pndd->szDriverName, pndd->ulInterface);
      }

   } while (FALSE);

// cleanup
if (hab) WinTerminate( hab);
return;
}

// --------------------------------------------------------------------------

#define DLLINIT 0
#define DLLEXIT 1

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
   _determineBindings();

   } while (FALSE);

// always end C runtime and return an error,
// since we don't want to keep DLL in memory !
if (fCrtInitialized) _CRT_term();
return FALSE;
}

