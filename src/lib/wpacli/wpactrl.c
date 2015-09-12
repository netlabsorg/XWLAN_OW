/****************************** Module Header *******************************
*
* Module Name: _wpactrl.c
*
* Wireless LAN WPA Supplicant Control API module
*
* Copyright (c) WLan Project 2006
*
* $Id: wpactrl.c,v 1.8 2009-04-25 20:16:13 cla Exp $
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
#include "wpacli.h"
#include "wpacli.ih"

#define __MODULE__ "XWLAN WPACTRL"
#include <macros.h>

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

// global data
static   PSZ            pszExeName = EXENAME_WPASUPPLICANT;

// --------------------------------------------------------------------------

APIRET WpaCtlShowSupplicantWindow( ULONG ulAction)
{
         APIRET         rc = NO_ERROR;

         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         ULONG          ulIndex;

         HSWITCH        hswitch = NULLHANDLE;
         SWCNTRL        swcntrl;

         ULONG          ulEntryAction;
         UCHAR          uchNewVisibility;
         ULONG          ulSetPosCommand;
         BOOL           fShowWindow;

do
   {
   // check parms
   switch (ulAction)
      {
      case WPACLI_SUPPCTRL_SHOWWINDOW:       break;
		  case WPACLI_SUPPCTRL_SHOWWINDOW_MAX:	 break;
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
               ulSetPosCommand       = SWP_RESTORE;
               fShowWindow           = TRUE;
               break;

						case WPACLI_SUPPCTRL_SHOWWINDOW_MAX:	 
               swcntrl.uchVisibility = SWL_VISIBLE;
               WinSetWindowPos( swcntrl.hwnd, HWND_BOTTOM, 30, 12, 0, 0, SWP_MAXIMIZE); 
							 ulSetPosCommand       = SWP_MOVE;
               fShowWindow           = TRUE;
							 break;
							 
            case WPACLI_SUPPCTRL_HIDEWINDOW:
               swcntrl.uchVisibility = SWL_INVISIBLE;
               ulSetPosCommand       = SWP_HIDE;
               fShowWindow           = FALSE;
               break;

            } // switch (ulEntryAction)

         // perform action on this instance
         WinChangeSwitchEntry( hswitch, &swcntrl);
				 // 20150222 AB x,y size and position are only honored with WPACLI_SUPPCTRL_SHOWWINDOW_MAX (SWP_MOVE)
         WinSetWindowPos( swcntrl.hwnd, HWND_BOTTOM, 8, 12, (USHORT) (WinQuerySysValue( HWND_DESKTOP, SV_CXSCREEN) - 48), 
																														(USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYSCREEN) -
																														(USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYTITLEBAR) -
																														(3 * (USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYBORDER)) - (USHORT) 12, ulSetPosCommand);		
																														// 20150222 AB ToDo: let user define initial position
         WinShowWindow( swcntrl.hwnd, fShowWindow);

         // perform additional action
         switch (ulEntryAction)
            {
            case WPACLI_SUPPCTRL_SHOWWINDOW:
						case WPACLI_SUPPCTRL_SHOWWINDOW_MAX:
               WinSwitchToProgram( hswitch);
               break;

            case WPACLI_SUPPCTRL_HIDEWINDOW:
               break;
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

APIRET WpaCtlIsSupplicantVisible( PBOOL pfIsVisible)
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

// --------------------------------------------------------------------------

APIRET WpaCtlKillSupplicant( PULONG pulInstanceCount)
{
         APIRET         rc = NO_ERROR;
         BOOL           fKilled = FALSE;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         ULONG          ulProcessInstance;


do
   {
   // get process list snapshot
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc != NO_ERROR)
      break;

   // kill all instances of supplicant
   ulProcessInstance = 0;
   while (!WtkQueryProcess( hp, EXENAME_WPASUPPLICANT, ulProcessInstance, &pi))
      {
      // kill the process
      rc = DosKillProcess( DKP_PROCESS, pi.pid);
      fKilled = TRUE;

      // next instance
      ulProcessInstance++;
      }

   // give up some time and wait for all instances to end
   if (fKilled)
      {
      do
         {
         // give up some time
         DosSleep( 500);

         // refesh status list snapshot
         rc = WtkRefreshProcessStatus( hp, WTK_PROCSTATUS_REFRESH_ALWAYS, NULL);
         if (rc != NO_ERROR)
            {
            DosSleep( 2000);
            break;
            }

         // bail out if no more instances active
         if (!WtkQueryProcess( hp, EXENAME_WPASUPPLICANT, 0, &pi))
            break;

         } while (TRUE);

      } // if (fKilled)

   // return result
   rc = (fKilled) ? NO_ERROR : ERROR_FILE_NOT_FOUND;
   if (pulInstanceCount)
      *pulInstanceCount = ulProcessInstance;

   } while (FALSE);

// cleanup
if (hp) WtkTerminateProcessStatus( hp);
return rc;
}

