/*****************Module Header *******************************
*
* Module Name: llaecs.c
*
* Wireless LAN Monitor LLA Address Initialization Utility
*
* Copyright (c) WLan Project 2008
*
* $Id: llaecs.c,v 1.11 2009-07-02 00:01:48 cla Exp $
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

#define INCL_WTK
#include <wtk.h>


#define EXENAME_DHCP_CLIENT  "DHCPCD.EXE"
#define SEM_DHCPCD_COM       "\\SEM32\\DHCPCOM"

static   PSZ            pszHelpText =

              "\n" __PROGNAME__ " " __VERSION__ " - " __AUTHOR__ " " __YEARS__ "\n\n"
              " Syntax: llaecs [/Set|/Reset [/Wait[:n]]] [/Quiet] [?/|/Help]\n"
              "\n"
              "  /S[et]       - configure unconfigured lan interfaces to a LLA address\n"
              "  /R[eset]     - delete lan interfaces which have a LLA address configured\n"
              "  /Q[uiet]     - suppress output\n"
              "  /W[ait][:n]] - wait for DHCPCD before configuration, wait max. n secs. \n"
              "                 Default: indefinite wait\n"
              "  /?|/H[elp]   - display this help\n";

// --------------------------------------------------------------------------

static BOOL _isClientDeamonReady( PULONG pulMaxWait)
{
         BOOL           fClientDeamonReady = FALSE;
         APIRET         rc = NO_ERROR;

         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         HMTX           hmtx = NULLHANDLE;

do
   {

   // initialize
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc != NO_ERROR)
      break;

   // execute verification steps
   do
      {
      // check for the executable
      rc = WtkQueryProcess( hp, EXENAME_DHCP_CLIENT, 0, &pi);
      if (rc != NO_ERROR)
         break;

      // check for the mutex semaphore securing
      // access to the message memory
      rc = DosOpenMutexSem( SEM_DHCPCD_COM, &hmtx);
      if (rc != NO_ERROR)
         break;

      // everything ready
      fClientDeamonReady = TRUE;

      // give up some more time to be sure
      DosSleep( 300);

      } while (FALSE);

   // exit if client ready
   if (fClientDeamonReady)
      break;

   // if wait time over, quit
   if (!*pulMaxWait)
      break;
   (*pulMaxWait)--;

   // sleep a sec
   DosSleep( 1000);

   } while (TRUE);

// on error, don't block anylonger
if (rc)
   fClientDeamonReady = TRUE;

// cleanup
if (hp) WtkTerminateProcessStatus( hp);
if (hmtx) DosCloseMutexSem( hmtx);
return fClientDeamonReady;
}

// --------------------------------------------------------------------------

static BOOL _areDHCPRequestsOpen( PULONG pulMaxWait)
{
         APIRET         rc = NO_ERROR;
         BOOL           fDHCPRequestsOpen = FALSE;
         ULONG          i;

do
   {
   // check for open DHCP leases
   fDHCPRequestsOpen = FALSE;
   for (i = 0; i < 10; i++)
      {
      if (TcpCfgIsIpInterfaceWaitingForDHCPConfig( i))
         fDHCPRequestsOpen = TRUE;
      } // for (i = 0; i < 10; i++)

   if (!fDHCPRequestsOpen)
      break;

   // if wait time over, quit
   if (!*pulMaxWait)
      break;
   (*pulMaxWait)--;

   // sleep a sec
   DosSleep( 1000);

   } while (TRUE);

// cleanup
return fDHCPRequestsOpen;
}

// --------------------------------------------------------------------------

INT main( INT argc, CHAR *argv[])
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         BOOL           fAddressChanged;
         CHAR           szIpLabel[ 32];
         PSZ            pszAction = NULL;
         ULONG          ulWait;

         PSZ           *ppszParm;
         PSZ            pszValue;
         PSZ            pszInvalid;

static   PSZ            pszParmSet            = "/SET";
static   PSZ            pszParmReset          = "/RESET";
static   PSZ            pszParmQuiet          = "/QUIET";
static   PSZ            pszParmWait           = "/WAIT";
static   PSZ            pszParmHelp1          = "/HELP";
static   PSZ            pszParmHelp2          = "/?";
         BOOL           fSet                  = FALSE;
         BOOL           fReset                = FALSE;
         BOOL           fQuiet                = FALSE;
         BOOL           fWait                 = FALSE;
         ULONG          ulMaxWait             = -1;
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

      pszValue = strchr( *ppszParm, ':');
      if (pszValue)
         {
         *pszValue++ = 0;
         }
      else
         pszValue = "";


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
      else if (strstr( pszParmWait, *ppszParm) == pszParmWait)
         {
         fWait = TRUE;
         if (*pszValue)
            {
            ulMaxWait = strtol( pszValue, &pszInvalid, 0);
            if (*pszInvalid != 0)
               {
               printf( "error: invalid value specified for parameter %s: %s\n", pszParmWait, pszValue);
               rc = ERROR_INVALID_PARAMETER;
               break;
               }
            }
         }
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
      if (fWait)
         {
         ulWait = ulMaxWait;
         if (!fQuiet)
            printf( "Waiting for DHCP client deamon\n");

         if (_isClientDeamonReady( &ulWait))
            {
            if (!fQuiet)
               {
               printf( "Waiting for open DHCP responses\n");
               _areDHCPRequestsOpen( &ulWait);
               }
            }
         if (!ulWait)
            printf( "Maximum Wait time of %u secs exceeded.\n", ulMaxWait);
         if (!fQuiet)
            printf( "\n");
         }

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

