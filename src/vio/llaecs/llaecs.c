/*****************Module Header *******************************
*
* Module Name: llaecs.c
*
; Wireless LAN Monitor LLA Address Initialization Utility 
*
* Copyright (c) WLan Project 2008
*
* $Id: llaecs.c,v 1.1 2008-04-16 21:45:21 cla Exp $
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

#include <project.h>
#include <tcpcfg.h>

static   PSZ            pszHelpText = 

              "\n" LLAECS_PROGNAME " " LLAECS_VERSIONLIT " - " LLAECS_VENDOR " " LLAECS_YEARS "\n\n"
              "  Syntax: llaecs <lan_interface> [/Verbose] [/Reset] [?/|/Help]\n"
              "\n"
              "     <lan_interface>   - interface to act on (Default: act on all interfaces)\n"
              "     /V[erbose]        - display addresses\n"
              "     /R[eset]          - remove LLA addresses where set\n"
              "     /? or /H[elp]     - display this help\n";

// --------------------------------------------------------------------------

INT main( INT argc, CHAR *argv[])
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         BOOL           fAddressChanged;
         CHAR           szIpLabel[ 32];

         PSZ           *ppszParm;
static   PSZ            pszParmVerbose        = "/VERBOSE";
static   PSZ            pszParmReset          = "/RESET";
static   PSZ            pszParmHelp1          = "/HELP";
static   PSZ            pszParmHelp2          = "/?";
         BOOL           fVerbose              = FALSE;
         BOOL           fReset                = FALSE;
         BOOL           fHelp                 = FALSE;
         PSZ            pszMsg = NULL;
         PSZ            pszProfileName = NULL;
         PSZ            pszErrorMsg;

do
   {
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
      else if (strstr( pszParmVerbose, *ppszParm) == pszParmVerbose)
         fVerbose = TRUE;
      else if (strstr( pszParmReset, *ppszParm) == pszParmReset)
         fReset = TRUE;
      else
         {
         printf( "error: invalid parameter specified: %s\n", *ppszParm);
         rc = ERROR_INVALID_PARAMETER;
         }
      }

   // --- special features --------------------------------

   if (fHelp)
      {
      printf( "%s", pszHelpText);
      break;
      }

   // --- default case ------------------------------------
   for (i = 0; i < 10; i++)
      {
      if (TcpCfgIsIpInterfaceAvailable( i))
         {
         if (fReset)
            {
            fAddressChanged = FALSE;
            if (TcpCfgIsLLAAddressSet( i))
               TcpCfgDeleteInterface( i);
            }
         else
            {
            // change address, if necessary
            // - TcpCfgSetLLAAddress configures only if no
            //   adddress is set for that interface
            fAddressChanged = TcpCfgSetLLAAddress( i);
            }

         if (fVerbose)
            {
            // get label
            if (TcpCfgIsIpInterfaceUp( i))
               strcpy( szIpLabel, TcpCfgGetInterfaceConfigItemLabel( i, TCPCFG_IF_ITEM_ADDRESS));
            else
               strcpy( szIpLabel, "<unconfigured>");
      
            // display address, mark all LLA addresses with '>'
            printf("lan%u %c %s\n", i, (fAddressChanged) ? '>' : ':', szIpLabel);

            } // if (fVerbose)

         } // if (TcpCfgIsIpInterfaceAvailable( i))

      } // for (i = 0; i < 10; i++)

   } while (FALSE);

// cleanup
if (pszMsg)
   if (rc == NO_ERROR)
      printf( "%s\n", pszMsg);
   else
      printf( "error: %s\n", pszMsg);

return rc;
}

