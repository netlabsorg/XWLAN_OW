/****************************** Module Header *******************************
*
* Module Name: _wpactrl.c
*
* Wireless LAN WPA Supplicant Control API module
*
* Copyright (c) WLan Project 2006
*
* $Id: wpactrl.c,v 1.4 2007-03-17 17:18:54 cla Exp $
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
#include "wpacli.h"

#define __MODULE__ "XWLAN WPACTRL"
#include <macros.h>

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

// global data
static   PSZ            pszExeName = EXENAME_WPASUPPLICANT;

// --------------------------------------------------------------------------

APIRET WpaCliShowSupplicantWindow( ULONG ulAction)
{
         APIRET         rc = NO_ERROR;

         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         ULONG          ulIndex;

         HSWITCH        hswitch = NULLHANDLE;
         SWCNTRL        swcntrl;

         ULONG          ulEntryAction;
         UCHAR          uchNewVisibility;
         ULONG          ulWindowCommand;

do
   {
   // check parms
   switch (ulAction)
      {
      case WPACLI_SUPPCTRL_SHOWWINDOW:       break;
      case WPACLI_SUPPCTRL_HIDEWINDOW:       break;
      case WPACLI_SUPPCTRL_TOGGLESHOWWINDOW: break;
      default: 
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc != NO_ERROR)
      break;

   // get process status
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc != NO_ERROR)
      break;

   // process all instances of WPA supplicant
   ulIndex = 0;
   rc = WtkQueryProcess( hp, pszExeName, ulIndex++, &pi);
   while (rc == NO_ERROR)
      {
      do
         {
         // query handle for tasklist entry
         hswitch = WinQuerySwitchHandle( NULLHANDLE, pi.pid);
         if (!hswitch)
            break;

         // query details of tasklist entry
         rc = WinQuerySwitchEntry( hswitch, &swcntrl);
         if (rc != NO_ERROR)
            break;

         // determine action for this instance 
         if (ulAction == WPACLI_SUPPCTRL_TOGGLESHOWWINDOW)
            ulEntryAction = ((swcntrl.uchVisibility & SWL_VISIBLE) > 0) ?
                            WPACLI_SUPPCTRL_HIDEWINDOW :
                            WPACLI_SUPPCTRL_SHOWWINDOW;
         else
            ulEntryAction = ulAction;
         switch (ulEntryAction)
            {
            case WPACLI_SUPPCTRL_SHOWWINDOW:
               swcntrl.uchVisibility = SWL_VISIBLE;
               ulWindowCommand       = SC_RESTORE;
               break;

            case WPACLI_SUPPCTRL_HIDEWINDOW:
               swcntrl.uchVisibility = SWL_INVISIBLE;
               ulWindowCommand       = SC_MINIMIZE;
               break;

            } // switch (ulEntryAction)

         // perform action on this instance
         WinChangeSwitchEntry( hswitch, &swcntrl);
         WinPostMsg( swcntrl.hwnd, WM_SYSCOMMAND, MPFROMLONG( ulWindowCommand), 0);
         if (swcntrl.uchVisibility == SWL_VISIBLE)
            {
            WinSwitchToProgram( hswitch);
            WinShowWindow( swcntrl.hwnd, TRUE);
            }

         } while (FALSE);
   
      // select next instance
      rc = WtkQueryProcess( hp, pszExeName, ulIndex++, &pi);
      }
   rc = NO_ERROR;

   } while (FALSE);

// cleanup
if (hp) WtkTerminateProcessStatus( hp);
return rc;
} 

// --------------------------------------------------------------------------

APIRET WpaIsSupplicantVisible( PBOOL pfIsVisible)
{
         APIRET         rc = NO_ERROR;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         ULONG          ulIndex;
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

   // get process status
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc != NO_ERROR)
      break;

   // get first instance of WPA supplicant
   ulIndex = 0;
   rc = WtkQueryProcess( hp, pszExeName, ulIndex++, &pi);
   if (rc != NO_ERROR)
      break;

   // query handle for tasklist entry
   hswitch = WinQuerySwitchHandle( NULLHANDLE, pi.pid);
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
if (hp) WtkTerminateProcessStatus( hp);
return rc;
} 

