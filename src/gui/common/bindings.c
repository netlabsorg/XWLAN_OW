/****************************** Module Header *******************************
*
* Module Name: bindings.h
*
* Wireless LAN Monitor GUI bindings module
*
* Copyright (c) WLan Project 2003
*
* $Id: bindings.c,v 1.6 2005-12-22 17:56:50 cla Exp $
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

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define INCL_WTK
#include <wtk.h>

// define INI application used by this module
#define INI_APPNAME "Wireless LAN Monitor:Bindings"

#include "common.h"                     // common lib
#include <drvbindings.h>

#define __MODULE__ __APPNAME__ " Bindings"   // macros

// --------------------------------------------------------------------------

ULONG QueryBinding( PSZ pszDriverName, HFILE hfileDriver)
{
         ULONG          ulInterface = WLAN_UNKNOWNIPINTERFACE;
         APIRET         rc = NO_ERROR;

do
   {
   if ((!pszDriverName) ||
       (!*pszDriverName))
      break;

   if (hfileDriver != WLAN_NODRIVER)
      {
      // first ask driver
      rc = WLanQueryIpInterface( hfileDriver, &ulInterface);
      DPRINTF(( "XWLBIND:	got interface=%u from WLanQueryIpInterface\n", ulInterface));
			if (rc == NO_ERROR)
         break;
      }

   // read interface stored on system startup
   if (!READINITVALUE( pszDriverName, ulInterface))
      ulInterface = WLAN_UNKNOWNIPINTERFACE;

	 DPRINTF(( "XWLBIND:	now interface=%u\n", ulInterface));
   } while (FALSE);

return ulInterface;
}

// --------------------------------------------------------------------------

// NOTE: call only on system startup !!!

APIRET DetermineBindings( VOID)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PNIFDRIVERLIST pndl = NULL;
         PNIFDRIVERDATA pndd;

do
   {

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

return rc;
}

// --------------------------------------------------------------------------

APIRET InstallBindingsModule( VOID)
{

         APIRET         rc = NO_ERROR;
         HMODULE        hmodule;
         ULONG          ulModuleCount;

// load DLL directly from installation package
// this will run the initialization routine, which will
// determine bindings, install itself as a PM System DLL,
// and report an error in order not to keep the DLL in memory
ulModuleCount = 1;
rc = WtkLoadModules( (PFN)__FUNCTION__, &hmodule, &ulModuleCount, "xwlbind.dll;xwlan\\xwlbind.dll");

return rc;
}

