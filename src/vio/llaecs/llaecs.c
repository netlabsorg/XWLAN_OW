/*****************Module Header *******************************
*
* Module Name: llaecs.c
*
* Wireless LAN Monitor LLA Address Initialization Utility
*
* Copyright (c) WLan Project 2008
*
* $Id: llaecs.c,v 1.7 2009-04-25 20:16:13 cla Exp $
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
#define INCL_WIN
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include <config_llaecs.h>
#include <tcpcfg.h>
#include <cprofile.h>

static   PSZ            pszHelpText =

              "\n" __PROGNAME__ " " __VERSION__ " - " __AUTHOR__ " " __YEARS__ "\n\n"
              " Syntax: llaecs [/Set|/Reset] [/Quiet] [?/|/Help]\n"
              "\n"
              "  /S[et]     - configure unconfigured lan interfaces to a LLA address\n"
              "  /R[eset]   - delete lan interfaces which have a LLA address configured\n"
              "  /Q[uiet]   - suppress output\n"
              "  /?|/H[elp] - display this help\n";

// --------------------------------------------------------------------------

INT main( INT argc, CHAR *argv[])
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         BOOL           fAddressChanged;
         CHAR           szIpLabel[ 32];
         PSZ            pszAction = NULL;

         PSZ           *ppszParm;
static   PSZ            pszParmSet            = "/SET";
static   PSZ            pszParmReset          = "/RESET";
static   PSZ            pszParmQuiet          = "/QUIET";
static   PSZ            pszParmHelp1          = "/HELP";
static   PSZ            pszParmHelp2          = "/?";
         BOOL           fSet                  = FALSE;
         BOOL           fReset                = FALSE;
         BOOL           fQuiet                = FALSE;
         BOOL           fHelp                 = FALSE;
         PSZ            pszMsg = NULL;
         PSZ            pszProfileName = NULL;
         PSZ            pszErrorMsg;

do
   {
   // initialize tracing
   TrcInitialize( &CPrfCallbackQueryTraceActive);

   // check for parmameters
   for (i = 1, ppszParm = &argv[ 1]; i < argc; i++, ppszParm++)
      {
      // skip other parms
      if (**ppszParm != '/')
         continue;

      strupr( *ppszParm);

      /**/ if (strstr( pszParmHelp1, *ppszParm) == pszParmHelp1)
         fHelp = TRUE;
      else if (strstr( pszParmHelp2, *ppszParm) == pszParmHelp2)
         fHelp = TRUE;
      else if (strstr( pszParmSet, *ppszParm) == pszParmSet)
         {
         pszAction = "Setting LLA addresses";
         fSet = TRUE;
         }
      else if (strstr( pszParmReset, *ppszParm) == pszParmReset)
         {
         pszAction = "Resetting LLA addresses";
         fReset = TRUE;
         }
      else if (strstr( pszParmQuiet, *ppszParm) == pszParmQuiet)
         fQuiet = TRUE;
      else
         {
         printf( "error: invalid parameter specified: %s\n", *ppszParm);
         rc = ERROR_INVALID_PARAMETER;
         break;
         }
      }
   if (rc != NO_ERROR)
      break;

   // check exclusions
   if ((fSet) && (fReset))
      {
      printf( "error: %s and %s may not be specified together.\n", pszParmSet, pszParmReset);
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // if no action specified, display help
   if (!pszAction)
      fHelp = TRUE;

   // --- special features --------------------------------

   if (fHelp)
      {
      printf( "%s", pszHelpText);
      break;
      }

   // --- default case ------------------------------------

   if ((fSet) || (fReset))
      {
      printf( "%s:\n", pszAction);
      for (i = 0; i < 10; i++)
         {
         fAddressChanged = FALSE;
         if (TcpCfgIsIpInterfaceAvailable( i))
            {
            if (fReset)
               {
               if (TcpCfgIsLLAAddressSet( i))
                  {
                  fAddressChanged = TRUE;
                  TcpCfgDeleteInterface( i);
                  }
               }
            else
               {
               if (!TcpCfgIsLLAAddressSet( i))
                  {
                  // change address, if necessary
                  // - TcpCfgSetLLAAddress configures only if no
                  //   adddress is set for that interface
                  fAddressChanged = TcpCfgSetLLAAddress( i);
                  }
               }

            if (!fQuiet)
               {
               // get label
               if (TcpCfgIsIpInterfaceUp( i))
                  strcpy( szIpLabel, TcpCfgGetInterfaceConfigItemLabel( i, TCPCFG_IF_ITEM_ADDRESS));
               else
                  strcpy( szIpLabel, "<unconfigured>");

               // display address, mark all LLA addresses with '>'
               printf("lan%u %c %s\n", i, (fAddressChanged) ? '>' : ':', szIpLabel);

               } // if (fQuiet)

            } // if (TcpCfgIsIpInterfaceAvailable( i))

         } // for (i = 0; i < 10; i++)

      } // if ((fSet) || (fReset))

   } while (FALSE);

// cleanup
if (pszMsg)
   if (rc == NO_ERROR)
      printf( "%s\n", pszMsg);
   else
      printf( "error: %s\n", pszMsg);

return rc;
}

