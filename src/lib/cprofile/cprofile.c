/****************************** Module Header *******************************
*
* Module Name: cprofile.h
*
* Wireless LAN code profiling library main module
*
* Copyright (c) WLan Project 2003
*
* $Id: cprofile.c,v 1.4 2009-06-27 10:09:50 cla Exp $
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

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "cprofile.h"
#include <trcapi.h>
#include <tracedefs.h>

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

// --------------------------------------------------------------------------

BOOL CPrfCallbackQueryTraceActive( ULONG ulMsgType)
{
         BOOL    fResult = FALSE;
         PSZ     pszKey = NULL;

         APIRET  rc = NO_ERROR;
         HMODULE hmodule = NULLHANDLE;
static   BOOL    fInitialized = FALSE;
static   BOOL    fPmshellActive = FALSE;

do
   {

   // for vio programs executed in non-PMSHELL enrvironment:
   // don't call the Prf API, otherwise it will hang
   // to check for active PM, seek for PM Controls Support
   if (!fInitialized)
      {
      rc = DosQueryModuleHandle( "PMCTLS", &hmodule);
      fPmshellActive = (rc == NO_ERROR);
      fInitialized = TRUE;
      }
   if (!fPmshellActive)
      break;

   // select application specific key
   switch (ulMsgType)
      {

      default:                      pszKey =  NULL;                           break;

      // used options
      case TRCMSG_TCPIPCFG:         pszKey =  "Debug_TCPIPConfig";            break;
      case TRCMSG_DRIVERACCESS:     pszKey =  "Debug_DriverAccess";           break;
      case TRCMSG_DHCPREJECTOPTIONS:pszKey =  "Debug_DHCPRejectOptions";      break;
      
      case TRCMSG_DIALOG:           pszKey =  "Debug_Dialog";                 break;

      // yet unused options
      case TRCMSG_NETWORKSELECTION: pszKey =  "Debug_EnableNetworkSelection"; break;

      }
   if (!pszKey)
      break;

   // read ini value
   READINITVALUE( pszKey, fResult);

   } while (FALSE);

return fResult;
}

