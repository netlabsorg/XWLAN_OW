/*****************Module Header *******************************
*
* Module Name: dimtest.c
*
* Wireless LAN Monitor DIM test utility
*
* Copyright (c) WLan Project 2003
*
* $Id: dimtest.c,v 1.5 2009-04-25 20:16:13 cla Exp $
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
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>


#include <project.h>
#include <cprofile.h>
#include <drvaccess.h>
#include <bindings.h>

#define __MODULE__ __APPNAME__ " DIMTEST"


// --------------------------------------------------------------------------

static APIRET _printresult( APIRET rc)
{
if (rc == NO_ERROR)
   printf( "Ok.\n");
else
   printf( "Error, rc=%u\n", rc);
return rc;
}

// --------------------------------------------------------------------------

INT main( INT argc, CHAR *argv[])
{
         APIRET         rc = NO_ERROR;
         BOOL           fInitialized = FALSE;
         ULONG          i;

         ULONG          ulDriverCount;
         ULONG          ulListSize;
         PDRIVERLIST    pdl = NULL;
         PDRIVERCONFIG  pdc;

         CHAR           szModuleName[ _MAX_PATH];

do
   {

   printf( "\n" __PROGNAME__ " DIM Test executable - " __PROJECT__ " " __YEARS__ "\n\n");

   // initialize tracing
   TrcInitialize( &CPrfCallbackQueryTraceActive);

   printf( "- initializing WLan driver access ... ");
   rc = WLanDriverAccessInitialize();
   if (_printresult( rc) != NO_ERROR)
      {
      if (rc == ERROR_NO_MORE_FILES)
         printf( "  No DIM modules could be found!\n");
      break;
      }
   fInitialized = TRUE;

   // query amount of available drivers
   printf( "- querying number of available WLan drivers ... ");
   rc = WLanQueryAvailableDrivers( NULL, &ulDriverCount);
   if (_printresult( rc) != NO_ERROR)
      break;
   if (!ulDriverCount)
      {
      printf( "error: no driver reported\n");
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // get memory
   ulListSize = WLAN_DRIVERLIST_SIZE( ulDriverCount);
   pdl =  malloc( ulListSize);
   if (!pdl)
      {
      printf( "error: not enough memory!\n");
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   printf( "- querying information of available WLan drivers ... ");
   rc = WLanQueryAvailableDrivers( pdl, &ulDriverCount);
   if (_printresult( rc) != NO_ERROR)
      break;


   for (i = 0, pdc = pdl->adc; i < pdl->ulDriverCount; i++, pdc++)
      {
      DosQueryModuleName( pdc->hmod, sizeof( szModuleName), szModuleName);


      // query binding
      if (pdc->ulIpInterface == WLAN_UNKNOWNIPINTERFACE)
         pdc->ulIpInterface = QueryBinding( pdc->szDriverName, pdc->hfileDriver);

      // not there, so determine them now
      if (pdc->ulIpInterface == WLAN_UNKNOWNIPINTERFACE)
         {
         // install the PM system DLL
         rc = InstallBindingsModule();
         if (rc != NO_ERROR)
            // if that fails, at least get the bindings
            DetermineBindings();

         // now redetermine the IP interface
         pdc->ulIpInterface = QueryBinding( pdc->szDriverName, pdc->hfileDriver);
         }

      printf( "\n"
              "  DIM Module: %s\n"
              " Driver Name: %s\n"
              "Driver Title: %s\n"
              "IP interface: lan%u\n",
              szModuleName,
              pdc->szDriverName,
              pdc->szDriverTitle,
              pdc->ulIpInterface);
      }

   } while (FALSE);

// cleanup
if (pdl) free( pdl);
if (fInitialized)
   {
            APIRET         rc2;
   printf( "\n- termination WLan driver access ... ");
   rc2 = WLanDriverAccessTerminate();
   _printresult( rc2);
   printf( "\n");
   }
return rc;
}

