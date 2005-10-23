/*****************Module Header *******************************
*
* Module Name: dimtest.c
*
* Wireless LAN Monitor profile utility
*
* Copyright (c) WLan Project 2003
*
* $Id: xwlprf.c,v 1.9 2005-10-23 22:00:43 cla Exp $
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

#define __MODULE__ __APPNAME__ " XWLPRF"

#include "module.h"

#include <project.h>

#include <drvaccess.h>

#include <client.h>
#include <bindings.h>
#include <profile.h>
#include <properties.h>

#define EVENT_WAITTIMEOUT  500
#define EVENT_WAITMAXCOUNT 60


typedef struct _CALLBACKDATA {
  HFILE          hfileDriver;
  ULONG          ulIpInterface;
} CALLBACKDATA, *PCALLBACKDATA;

typedef BOOL (FNCB)(PCALLBACKDATA pcd);
typedef FNCB *PFNCB;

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
return WLanIsIpInterfaceConfigured( pcd->ulIpInterface);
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
   rc = WLanConfigureIpInterface( ulIpInterface, &pdTmp.tcd, NULL);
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

static   PSZ            pszParmList  = "/LIST";
static   PSZ            pszParmQuery = "/QUERY";
static   PSZ            pszParmHelp1 = "/HELP";
static   PSZ            pszParmHelp2 = "/?";

         BOOL           fList  = FALSE;
         BOOL           fQuery = FALSE;
         BOOL           fHelp  = FALSE;

         PSZ            pszMsg = NULL;
         PSZ            pszProfileName = NULL;
         PSZ            pszErrorMsg;

do
   {
   // introduction
   printf( "\n" __PROGNAME__ " " __VERSION__ " - " __PROJECT__ " " __YEARS__ "\n"
           "\n");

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

   // check for flag parms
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
      else if (strstr( pszParmHelp1, *ppszParm) == pszParmHelp1)
         fHelp = TRUE;
      else if (strstr( pszParmHelp2, *ppszParm) == pszParmHelp2)
         fHelp = TRUE;
      }
   if (fHelp)
      {
      printf( "Syntax: xwlprf <profilename>\n"
              "               [/List] [/Query] [/?|/Help]\n"
              "\n"
              "  profilename - name of the profile to be activated\n"
              "                Enclose in double quotes if blanks included.\n"
              "  /List       - list available profiles\n"
              "  /Query      - query current profile\n");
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

