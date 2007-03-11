/****************************** Module Header *******************************
*
* Module Name: _wpactrl.c
*
* Wireless LAN WPA Supplicant Control API module
*
* Copyright (c) WLan Project 2006
*
* $Id: wpactrl.c,v 1.3 2007-03-11 18:05:51 cla Exp $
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
#define INCL_WIN
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

// wtk headers
#define INCL_WTK
#include <wtk.h>

// include own header
#include <project.h>
#include <drvapi.h>
#include "wpactrl.h"

#define __MODULE__ "XWLAN WPACTRL"
#include <macros.h>

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

static   PSZ            pszWpaSupplicantQueueName = "\\QUEUES\\WPA_SUPPLICANT\\CONTROL";

// --------------------------------------------------------------------------

// definitions from eCS related code in WPA supplicant
// see hostap\hostapd\os_os2.c
#define WPASUPPCTRL_SHOWWINDOW        0x1234
#define WPASUPPCTRL_HIDEWINDOW        0x4321
#define WPASUPPCTRL_TOGGLESHOWWINDOW  0x5678

APIRET WpaCliShowSupplicantWindow( ULONG ulAction)
{
         APIRET         rc = NO_ERROR;
         HQUEUE         hq = NULLHANDLE;
         PID            pidQueue;
do
   {
   // check parms
   switch (ulAction)
      {
      case WPACLI_SUPPCTRL_SHOWWINDOW:       ulAction = WPASUPPCTRL_SHOWWINDOW;       break;
      case WPACLI_SUPPCTRL_HIDEWINDOW:       ulAction = WPASUPPCTRL_HIDEWINDOW;       break;
      case WPACLI_SUPPCTRL_TOGGLESHOWWINDOW: ulAction = WPASUPPCTRL_TOGGLESHOWWINDOW; break;

      default: 
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc != NO_ERROR)
      break;

   // open queue
   rc = DosOpenQueue( &pidQueue, &hq, pszWpaSupplicantQueueName);
   if (rc == ERROR_QUE_NAME_NOT_EXIST)
      rc = ERROR_FILE_NOT_FOUND;
   if (rc != NO_ERROR)
      break;

   // send action item
   rc = DosWriteQueue( hq, ulAction, 0, NULL, 0);
   if (rc != NO_ERROR)
      rc = ERROR_INVALID_FUNCTION;

   } while (FALSE);

// cleanup
if (hq) DosCloseQueue( hq);
return rc;
} 


// --------------------------------------------------------------------------

APIRET WpaIsSupplicantVisible( PBOOL pfIsVisible)
{
         APIRET         rc = NO_ERROR;
         HQUEUE         hq = NULLHANDLE;
         PID            pidQueue = 0;
         HSWITCH        hswitch = NULLHANDLE;
         SWCNTRL        swcntrl;
do
   {
   // check parms
   if (!pfIsVisible)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // open queue
   rc = DosOpenQueue( &pidQueue, &hq, pszWpaSupplicantQueueName);
   if (rc != NO_ERROR)
      break;

   // query handle for tasklist entry
   hswitch = WinQuerySwitchHandle( NULLHANDLE, pidQueue);
   if (!hswitch)
      break;

   // query details of tasklist entry
   rc = WinQuerySwitchEntry( hswitch, &swcntrl);
   if (rc != NO_ERROR)
      break;

   // return visibility state
   *pfIsVisible = ((swcntrl.uchVisibility & SWL_VISIBLE) > 0);

   } while (FALSE);

// cleanup
if (hq) DosCloseQueue( hq);
return rc;
} 

