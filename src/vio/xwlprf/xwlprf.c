/*****************Module Header *******************************
*
* Module Name: xwlprf.c
*
* Wireless LAN Monitor profile utility
*
* Copyright (c) WLan Project 2003
*
* $Id: xwlprf.c,v 1.25 2009-04-25 20:16:13 cla Exp $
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

#define __MODULE__ __APPNAME__ " XWLPRF"

#include "module.h"

#include <project.h>
#include <cprofile.h>

// define INI application used by this module
#define INI_APPNAME "Wireless LAN Monitor:Bindings"

#include <drvaccess.h>
#include <client.h>
#include <bindings.h>
#include <profile.h>
#include <properties.h>
#include <init.h>
#include <wpacli.h>
#include <wpactrl.h>

#define EVENT_WAITTIMEOUT  500
#define EVENT_WAITMAXCOUNT 60


typedef struct _CALLBACKDATA {
  HFILE          hfileDriver;
  ULONG          ulIpInterface;
} CALLBACKDATA, *PCALLBACKDATA;

typedef BOOL (FNCB)(PCALLBACKDATA pcd);
typedef FNCB *PFNCB;

#define SUPPLICANT_NOACTION 0
#define SUPPLICANT_KILL     1
#define SUPPLICANT_SHOW     2
#define SUPPLICANT_HIDE     3


// --------------------------------------------------------------------------

static VOID _triggerWanConnectionThread( VOID * pvParm)
{
printf( "- executing DNS request ... ");
fflush( stdout);
TcpCfgTriggerWanConnection();
_endthread();
}

static VOID _triggerWanConnection( VOID)
{
         APIRET         rc = NO_ERROR;
         TID            tid;

do
   {
   // start thread
   tid = _beginthread( _triggerWanConnectionThread, NULL, 32768, NULL);
   if (tid == (TID) -1)
      break;

   // give up some time
   DosSleep( 200);

   // kill thread
   rc = DosKillThread( tid);
   // printf( "kill %u ... ", rc);

   // check if thread has finished alreads
   if (rc == ERROR_INVALID_THREADID)
      break;

   // wait for thread
   rc = DosWaitThread( &tid, DCWW_WAIT);
   // printf( "wait %u ... ", rc);

   } while (FALSE);

printf( "done\n");
return;
}

// --------------------------------------------------------------------------

static VOID _showTasklistEntry( BOOL fShow)
{

         PPIB           ppib;
         PTIB           ptib;
         HSWITCH        hswitch;
         SWCNTRL        swcntrl;


// query pid
if (DosGetInfoBlocks( &ptib, &ppib) == NO_ERROR)
   {
   // query tasklist entry and hide entry
   hswitch =  WinQuerySwitchHandle( NULLHANDLE,  ppib->pib_ulpid);

   if (hswitch)
      if (!WinQuerySwitchEntry( hswitch, &swcntrl))
         {
         swcntrl.uchVisibility = (fShow) ? SWL_VISIBLE : SWL_INVISIBLE;
         WinChangeSwitchEntry( hswitch, &swcntrl);
         }
   }
return;
}

// --------------------------------------------------------------------------

static APIRET _checkBindings( BOOL fShow)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PNIFDRIVERLIST pndl = NULL;
         PNIFDRIVERDATA pndd;

         ULONG          ulInterface;

         BOOL           fMismatchFound = FALSE;
         BOOL           fInformationFound = FALSE;
         PSZ            pszStatus;

do
   {
   printf( "Checking current TCP/IP bindings with stored information...\n");

   // get bindings
   rc = WLanGetLanIpBindings( &pndl);
   if (rc != NO_ERROR)
      {
      printf( "- current TCP/IP bindings could not be determined!\n");
      break;
      }

   // check current bindings
   for (i = 0, pndd = pndl->andd; i < pndl->ulInterfaces; i++, pndd++)
      {

      // can cached value be found ?
      if (!READINITVALUE( pndd->szDriverName, ulInterface))
         {
         pszStatus = "not stored";
         fMismatchFound = TRUE;
         }
      else
         {
         fInformationFound = TRUE;
         pszStatus = "matching";

         // does it match ?
         if (pndd->ulInterface != ulInterface)
            {
            pszStatus = "mismatch";
            fMismatchFound = TRUE;
            }
         }

      if (fShow)
         printf( "%10s - lan%u (%s): %s\n", pszStatus, pndd->ulInterface, pndd->szDriverName, pndd->szDriverTitle);
      }

   // report error
   rc = ERROR_INVALID_FUNCTION;
   if (!fInformationFound)
      {
      printf( "- no TCP/IP binding information found\n");

      // don't report error, as XWLAN will recreate the
      // complete infomation anyway, if required
      rc = NO_ERROR;
      }
   else if (fMismatchFound)
      printf( "- current TCP/IP bindings do not match the stored binding information!\n");
   else
      {
      rc = NO_ERROR;
      printf( "- current TCP/IP binding information matches\n");
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static BOOL _isProfileApiAvailable( VOID)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         PSZ            pszIniName = getenv( "USER_INI");
         HFILE          hfile = -1;
         ULONG          ulAction;

do
   {
   if (!pszIniName)
      break;


   // open the file and read it
   rc = DosOpen( pszIniName,
                 &hfile,
                 &ulAction,
                 0,
                 FILE_NORMAL,
                 OPEN_ACTION_FAIL_IF_NEW | OPEN_ACTION_OPEN_IF_EXISTS,
                 OPEN_ACCESS_READWRITE | OPEN_SHARE_DENYREADWRITE,
                 (PEAOP2)NULL);
   fResult = ((rc == ERROR_ACCESS_DENIED) ||
              (rc == ERROR_SHARING_VIOLATION));

   } while (FALSE);

// cleanup
DosClose( hfile);
return fResult;
}


// --------------------------------------------------------------------------

static BOOL _isIpConfigured( PCALLBACKDATA pcd)
{
return TcpCfgIsIpInterfaceConfigured( pcd->ulIpInterface);
}

// --------------------------------------------------------------------------

static BOOL _isConnected( PCALLBACKDATA pcd)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          i;
         SIGNALDATA     sd;

// get signal info
rc = WLanGetSNRInfo( pcd->hfileDriver, &sd);
if ((rc == NO_ERROR) &&
    ((sd.usStatus == WLAN_STATUS_CONNECTEDIBBS) ||
     (sd.usStatus == WLAN_STATUS_CONNECTEDESS)))
   fResult = TRUE;

return fResult;
}

// --------------------------------------------------------------------------

static BOOL _waitForEvent( PFNCB pfncb, PCALLBACKDATA pcd, PSZ pszPrompt)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          i;

do
   {
   // check parms
   if ((!pfncb) ||
       (!pcd))
      break;

   // now wait some time
   printf( "- %s ", pszPrompt);
   fflush( stdout);
   for (i = 0;
           ((rc == NO_ERROR) &&
           (!fResult)        &&
           (i < EVENT_WAITMAXCOUNT));
              i++)
      {
      // wait some time
      DosSleep( EVENT_WAITTIMEOUT);
      printf( ".");
      fflush( stdout);

      // check for event
      fResult = pfncb( pcd);
      }

   if (!fResult)
      printf( " Timeout!\n");
   else
      printf( " Ok. \n");

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static APIRET _activateProfile( PSZ pszProfileName)
{
         APIRET         rc = NO_ERROR;
         BOOL           fResult = FALSE;

         PROPERTIESDATA pd;

         HFILE          hfileDriver = WLAN_NODRIVER;
         HEV            hevDriverAccess = NULLHANDLE;
         HEV            hevProfilesAccess = NULLHANDLE;

         DRIVERREVDATA  drd;
         BOOL           fEncryptionSupported = TRUE;

         PROFILEDATA    pdTmp;

         CHAR           szDriverTitle[ _MAX_PATH];
         ULONG          ulIpInterface = WLAN_UNKNOWNIPINTERFACE;
         CALLBACKDATA   cb;

         CHAR           szIpLabel[ 32];
         CHAR           szNetMask[ 32];

do
   {
   // check parm
   if ((!pszProfileName) ||
       (!*pszProfileName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // read current properties
   fResult = ReadProperties( &pd);
   if ((!fResult) || (!pd.szDriverName[0]))
      {
      rc = ERROR_INVALID_DATA;
      break;
      }

   // get exclusive access
   hevDriverAccess   = ClientGetExclusiveDriverAccess( pd.szDriverName);
   hevProfilesAccess = ClientGetExclusiveProfilesAccess();
   if ((!hevDriverAccess) || (!hevProfilesAccess))
      {
      rc = ERROR_ACCESS_DENIED;
      break;
      }

   printf( "activating profile \"%s\"\n", pszProfileName);

   // open driver
   hfileDriver = WLanOpenDriver( pd.szDriverName);
   if (hfileDriver == WLAN_NODRIVER)
      {
      rc = ERROR_INVALID_HANDLE;
      break;
      }

   // get driver title
   rc = WLanQueryDriverTitle( pd.szDriverName, szDriverTitle, sizeof( szDriverTitle));
   if (rc == NO_ERROR)
      printf( "- open driver \"%s\"\n", szDriverTitle);

   // get properties
   WLanGetDriverInfo( hfileDriver, &drd );
   fEncryptionSupported = ((drd.ulCapabilities & WLAN_CAP_WEP) != 0);

   // load the profile
   printf( "- loading profile\n");
   rc = LoadProfile( pszProfileName, &pdTmp);
   if (rc != NO_ERROR)
      {
      rc = ERROR_READ_FAULT;
      break;
      }

   // determine binding
   rc = WLanQueryIpInterface( hfileDriver, &ulIpInterface);
   if (rc != NO_ERROR)
      {
      rc = NO_ERROR;
      ulIpInterface = QueryBinding( pd.szDriverName, hfileDriver);
      }
   if (ulIpInterface == WLAN_UNKNOWNIPINTERFACE)
      {
      rc = ERROR_INVALID_DRIVE;
      break;
      }

   // write connection data to card
   printf( "- setting up WLAN connection\n");
   rc = WLanSetupConnection( hfileDriver, &pdTmp.cd,
                             (fEncryptionSupported) ?
                                &pdTmp.ed :
                                NULL);
   if (rc != NO_ERROR)
      break;

   // write back new profile name with properties
   strcpy( pd.szProfileName, pszProfileName);
   WriteProperties( &pd);

   // setup data for callback functions
   cb.hfileDriver   = hfileDriver;
   cb.ulIpInterface = ulIpInterface;

   // wait for connection
   if (!_waitForEvent( _isConnected, &cb, "wait for connection"))
      {
      rc = ERROR_PATH_NOT_FOUND;
      break;
      }

   // configure TCP/IP interface
   printf( "- configuring TCP/IP interface lan%u\n", ulIpInterface);
   ClientMergeDhcpProperties( &pdTmp, &pd);
   rc = WLanConfigureIpInterface( ulIpInterface, &pdTmp.tcd, &pdTmp.dhcpcfg,
                                  NULL, pd.fTCPIPSetLLAAddress);
   if (rc != NO_ERROR)
      break;

   if (!_waitForEvent( _isIpConfigured, &cb, "wait for TCP/IP configuration"))
      {
      rc = ERROR_PATH_NOT_FOUND;
      break;
      }

   // show configuration
   WLanGetInterfaceIpLabel( ulIpInterface, szIpLabel, sizeof( szIpLabel));
   WLanGetInterfaceIpNetmask( ulIpInterface, szNetMask, sizeof( szNetMask));
   printf( "- lan%u configured to %s netmask %s\n", ulIpInterface, szIpLabel, szNetMask);

   } while (FALSE);

// cleanup
if (hfileDriver != WLAN_NODRIVER)
   WLanCloseDriver( hfileDriver);
ClientReleaseExclusiveAccess( hevDriverAccess);
ClientReleaseExclusiveAccess( hevProfilesAccess);
return rc;
}

// --------------------------------------------------------------------------

static BOOL _listProfiles( VOID)
{
         BOOL           fResult = FALSE;
         PSZ            pszList = NULL;

do
   {
   // get list
   pszList = ClientGetProfileList();
   if (!pszList)
      break;

   printf( "available profiles\n"
           "------------------\n");
   while (*pszList)
      {
      printf( "%s\n", pszList);
      pszList += strlen( pszList) + 1;
      }

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static BOOL _queryProfile( VOID)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         PROPERTIESDATA pd;

do
   {
   // read current properties
   fResult = ReadProperties( &pd);
   if ((!fResult) || (!pd.szProfileName[0]))
      {
      rc = ERROR_INVALID_DATA;
      break;
      }

   printf( "current profile\n"
           "---------------\n"
           "%s\n",
           pd.szProfileName);

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

INT main( INT argc, CHAR *argv[])
{
         APIRET         rc = NO_ERROR;

         ULONG          i;
         PSZ           *ppszParm;

static   PSZ            pszParmList           = "/LIST";
static   PSZ            pszParmQuery          = "/QUERY";
static   PSZ            pszParmCheckBindings  = "/CHECK";
static   PSZ            pszParmTriggerWan     = "/TRIGGER";
static   PSZ            pszParmKillSupplicant = "/KILLSUP";
static   PSZ            pszParmShowSupplicant = "/SHOWSUP";
static   PSZ            pszParmHideSupplicant = "/HIDESUP";
static   PSZ            pszParmVerbose        = "/VERBOSE";
static   PSZ            pszParmNoLogo         = "/NOLOGO";
static   PSZ            pszParmHelp1          = "/HELP";
static   PSZ            pszParmHelp2          = "/?";

         BOOL           fList               = FALSE;
         BOOL           fQuery              = FALSE;
         BOOL           fCheckBindings      = FALSE;
         ULONG          ulSupplicantAction  = SUPPLICANT_NOACTION;
         BOOL           fTriggerWan         = FALSE;
         BOOL           fVerbose            = FALSE;
         BOOL           fNoLogo             = FALSE;
         BOOL           fHelp               = FALSE;


         ULONG          ulInstanceCount;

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

      if (strstr( pszParmList, *ppszParm) == pszParmList)
         fList = TRUE;

      else if (strstr( pszParmQuery, *ppszParm) == pszParmQuery)
         fQuery = TRUE;

      else if (strstr( pszParmCheckBindings, *ppszParm) == pszParmCheckBindings)
         fCheckBindings = TRUE;

      else if (strstr( pszParmTriggerWan, *ppszParm) == pszParmTriggerWan)
         fTriggerWan = TRUE;

      else if ((!ulSupplicantAction) && (strstr( pszParmKillSupplicant, *ppszParm) == pszParmKillSupplicant))
         ulSupplicantAction = SUPPLICANT_KILL;
      else if ((!ulSupplicantAction) && (strstr( pszParmShowSupplicant, *ppszParm) == pszParmShowSupplicant))
         ulSupplicantAction = SUPPLICANT_SHOW;
      else if ((!ulSupplicantAction) && (strstr( pszParmHideSupplicant, *ppszParm) == pszParmHideSupplicant))
         ulSupplicantAction = SUPPLICANT_HIDE;

      else if (strstr( pszParmVerbose, *ppszParm) == pszParmVerbose)
         fVerbose = TRUE;

      else if (strstr( pszParmNoLogo, *ppszParm) == pszParmNoLogo)
         fNoLogo = TRUE;

      else if (strstr( pszParmHelp1, *ppszParm) == pszParmHelp1)
         fHelp = TRUE;
      else if (strstr( pszParmHelp2, *ppszParm) == pszParmHelp2)
         fHelp = TRUE;
      else
         {
         printf( "error: invalid parameter specified: %s\n", *ppszParm);
         rc = ERROR_INVALID_PARAMETER;
         }
      }

   // introduction
   if (!fNoLogo)
      printf( "\n" __PROGNAME__ " " __VERSION__ " - " __PROJECT__ " " __YEARS__ "\n"
              "\n");

   // kill supplicant
   // don't display output on success - this is done by the install script
   if (ulSupplicantAction)
      {
      // perform action and setup used case specific err msg
      switch (ulSupplicantAction)
         {
         case SUPPLICANT_KILL:
            rc = WpaCtlKillSupplicant( &ulInstanceCount);
            pszMsg = "Could not kill WPA supplicant";
            break;

         case SUPPLICANT_SHOW:
            rc = WpaCtlShowSupplicantWindow( WPACLI_SUPPCTRL_SHOWWINDOW);
            pszMsg = "Could not show WPA supplicant";
            break;

         case SUPPLICANT_HIDE:
            rc = WpaCtlShowSupplicantWindow( WPACLI_SUPPCTRL_HIDEWINDOW);
            pszMsg = "Could not hide WPA supplicant";
            break;

         } // switch (ulSupplicantAction)

      switch (rc)
         {
         case NO_ERROR:
            // everyhing file, reset error msg
            pszMsg = NULL;
            break;

         case ERROR_FILE_NOT_FOUND:
            // msg for "no connection"
            pszMsg = "WPA supplicant is not active";
            break;

         default:
            // use error msg specific to used case
            break;
         }

      // we are done so far
      break;
      }

   // trigger wan connection
   if (fTriggerWan)
      {
      // make tasklist entry invisible
      _showTasklistEntry( FALSE);

      // execute trigger
      _triggerWanConnection();

      // make tasklist entry visible again
      // just in case it is executed manually
      _showTasklistEntry( TRUE);

      break;
      }

   // check if Prf API is available
   // this is not the case if PM is not up
   if (!_isProfileApiAvailable())
      {
      pszMsg = "Presentation Manager API is not yet available (PM not loaded).";
      rc  = ERROR_INVALID_FUNCTION;
      break;
      }

   // initialize dynamically linked IP interface for our driver lib
   rc = WLanDriverInitialize();
   if (rc != NO_ERROR)
      {
      switch (rc)
         {
         case ERROR_NO_MORE_FILES:
            pszMsg = "no Driver Interface Modules (*.DIM) could be found.";
            break;

         default:
            pszMsg = "the Driver Interface Module could not be initialized.";
            break;
         }
      break;
      }

   // --- special features --------------------------------

   if (fHelp)
      {
      printf( "Syntax: xwlprf <profilename>\n"
              "               [/List] [/Query] [/CheckBindings]  [/?|/Help]\n"
              "               [/KillSup|/Showsup|/Hidesup] [/Trigger]\n"
              "\n"
              "  profilename    - name of the profile to be activated\n"
              "                   Enclose in double quotes if blanks included.\n"
              "  /List          - list available profiles\n"
              "  /Query         - query current profile\n"
              "  /CheckBindings - check TCP/IP binding information for GenPrism style drivers\n"
              "                   (ignored when such drivers are not used on this system)\n"
              "  /Verbose       - display output in verbose mode\n"
              "  /Trigger       - trigger WAN connection by a DNS request\n"
              "  /KillSup       - kill all WPA supplicant instances\n"
              "  /Showsup       - shows active WPA supplicant\n"
              "  /Hidesup       - hides active WPA supplicant\n");
      break;
      }

   if (fList)
      {
      if (!_listProfiles())
         {
         pszMsg = "Cannot find any profile.\n";
         rc = ERROR_FILE_NOT_FOUND;
         }
      break;
      }

   if (fQuery)
      {
      if (!_queryProfile())
         {
         pszMsg = "Cannot find profile information.\n";
         rc = ERROR_INVALID_DATA;
         }
      break;
      }

   if (fCheckBindings)
      {
      rc = _checkBindings( fVerbose);
      break;
      }

   // --- init --------------------------------------------

   // initialize tracing
   TrcInitialize( &CPrfCallbackQueryTraceActive);

   // --- default case ------------------------------------

   // check parms
   if (argc > 1) pszProfileName = argv[ 1];
   rc = _activateProfile( pszProfileName);
   switch (rc)
      {
      case NO_ERROR:
         pszMsg = "Profile activated.";
         break;

      case ERROR_INVALID_HANDLE:
         pszMsg = "cannot open Wireless LAN driver.";
         break;

      case ERROR_ACCESS_DENIED:
         pszMsg = __PROGNAME__ " already active.";
         break;

      case ERROR_INVALID_DATA:
         pszMsg = "cannot find "__PROGNAME__ " properties.";
         break;

      case ERROR_INVALID_PARAMETER:
         pszMsg = "no profile specified.";
         break;

      case ERROR_READ_FAULT:
         pszMsg = "cannot read specified profile.";
         break;

      case ERROR_FILE_NOT_FOUND:
         pszMsg = "Profile not found.";
         break;

      case ERROR_PATH_NOT_FOUND:
         pszMsg = "Wireless LAN could not be connected, TCP/IP configuration did not take place.";
         break;

      case ERROR_INVALID_DRIVE:
         pszMsg = "Cannot determine TCP/IP interface for the Wireless LAN driver.";
         break;
      }

   } while (FALSE);

// cleanup
if (pszMsg)
   if (rc == NO_ERROR)
      printf( "%s\n", pszMsg);
   else
      printf( "error: %s\n", pszMsg);

WLanDriverTerminate();
return rc;
}

