/*****************Module Header *******************************
*
* Module Name: wlclient.c
*
* Wireless LAN Monitor utility client module
*
* Copyright (c) WLan Project 2003
*
* $Id: wlclient.c,v 1.4 2004-07-19 19:47:31 cla Exp $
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

#define INCL_WTK
#include <wtk.h>

// headers of this dir
#include "module.h"
#include "wlclient.h"
#include "wlanstat.rch"

// headers of common gui lib
#include <common.h>

#define __MODULE__ __APPNAME__

#define TID_UPDATE 0x0001

// #definitions for INI settings
#define INI_KEYNAME_INITDATA       "InitData"


static   CHAR           szBubbleHelpText[ 256];

// --------------------------------------------------------------------------

static VOID _updateTooltipText( PCLIENTDATA pcd)
{
ClientDetermineTooltipText( pcd, szBubbleHelpText, sizeof( szBubbleHelpText));
UpdateBubbleHelp( pcd->hwndBubbleHelp, szBubbleHelpText);
}

// --------------------------------------------------------------------------

MRESULT EXPENTRY ClientDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         APIRET         rc = NO_ERROR;
         PCLIENTDATA    pcd = WinQueryWindowPtr( hwnd, QWL_USER);

// DPRINTF(( "msg 0x%04x\n", msg));

switch (msg)
   {

   // -----------------------------------------

   case WM_CREATE:
      {
               BOOL           fResult;
               ULONG          i;
               PULONG         pulResId;
               POINTL         ptlSize = {WIDGET_DIMENSIONS};

      // save window data ptr
      pcd = (PCLIENTDATA) mp1;
      WinSetWindowPtr( hwnd, QWL_USER, pcd);

      // set defaults before loading settings
      pcd->wd.fShowSSID  = TRUE;

      // load the window position from the USER_INI profile
      fResult = READINITDATA( INI_KEYNAME_INITDATA, pcd->wd);
      pcd->wd.swp.fl = SWP_MOVE | SWP_SIZE | SWP_ACTIVATE | SWP_SHOW;

      // determine scale factor
      if (pcd->wd.ulWindowScale)
         {
         ptlSize.x += (pcd->wd.ulWindowScale - 1) * WIDGET_BITMAPSIZE;
         ptlSize.y += (pcd->wd.ulWindowScale - 1) * WIDGET_BITMAPSIZE;
         }

      if (fResult)
         {
         pcd->wd.swp.hwnd = HWNDFRAME;
         pcd->wd.swp.cx   = ptlSize.x;
         pcd->wd.swp.cy   = ptlSize.y;
         WinSetMultWindowPos( CURRENTHAB, &pcd->wd.swp, 1);
         }
      else
         {
         WinSetWindowPos( HWNDFRAME, HWND_TOP,
                          WIDGET_INITIALPOS,
                          ptlSize.x, ptlSize.y,
                          pcd->wd.swp.fl);
         }
      WinQueryWindowPos( HWNDFRAME, &pcd->wd.swp);

      // enable executable attributes
      PmhShowTasklistEntry( HWNDFRAME, !pcd->wd.fHideTasklistEntry);
      WinSetVisibleRegionNotify( HWNDFRAME, pcd->wd.fStayOnTop);

      // start saving window positions
      pcd->fWindowInitialized = TRUE;

      // check for driver and start update timer
#ifdef DEBUG
      ClientInitialize( hwnd, pcd, "xwlan\\wlst%s;wlst%s", "xwlan\\xwlan%s;xwlan%s;..\\compile\\xwlan%s");
#else
      ClientInitialize( hwnd, pcd, "xwlan\\wlst%s;wlst%s", "xwlan\\xwlan%s;xwlan%s");
#endif

      // initialize bubble help
      InitializeBubbleHelp( hwnd, NULL, &pcd->hwndBubbleHelp);
      _updateTooltipText( pcd);

      return (MRESULT)FALSE;
      }
      break; // case WM_CREATE:

   // ------------------------

   case WM_PAINT:
      PmhKeepFrameOnScreen( HWNDFRAME);
      ClientPaint( hwnd, pcd);

      // compensate for bubble help not implementing a callback
      // like the XCenter API does with
      // WM_CONTROL, id ID_XCENTER_TOOLTIP, notifier id TTN_NEEDTEXT
      if (WinIsWindowVisible( pcd->hwndBubbleHelp))
         _updateTooltipText( pcd);

      break; // case WM_PAINT:

   // ------------------------

   case WM_COMMAND:
      ClientExecuteCommands( hwnd, pcd, LONGFROMMP( mp1));
      switch (LONGFROMMP( mp1))
         {
         case IDMEN_PROPERTIES:
            ClientLaunchPropertiesNotebook( hwnd, pcd);
            break;

         case IDMEN_HELP:
            ClientLoadInfFile( pcd->szInfLibrary);
            break;

         case IDMEN_STAYONTOP:
            pcd->wd.fStayOnTop = !pcd->wd.fStayOnTop;
            WinSetVisibleRegionNotify( HWNDFRAME, pcd->wd.fStayOnTop);
            break;

         case IDMEN_HIDETLENTRY:
            pcd->wd.fHideTasklistEntry = PmhIsTasklistEntryVisible( HWNDFRAME);
            PmhShowTasklistEntry( HWNDFRAME, !pcd->wd.fHideTasklistEntry);
            break;

         case IDMEN_LARGESIZE:
            {
                     POINTL         ptlSize = {WIDGET_DIMENSIONS};

            if (pcd->wd.ulWindowScale > 1)
               pcd->wd.ulWindowScale = 1;
            else
               pcd->wd.ulWindowScale = 2;

            // resize window
            WinQueryWindowPos( HWNDFRAME, &pcd->wd.swp);
            pcd->wd.swp.hwnd = HWNDFRAME;
            pcd->wd.swp.cx   = ptlSize.x + ((pcd->wd.ulWindowScale - 1) * WIDGET_BITMAPSIZE);
            pcd->wd.swp.cy   = ptlSize.y + ((pcd->wd.ulWindowScale - 1) * WIDGET_BITMAPSIZE);
            WinSetMultWindowPos( CURRENTHAB, &pcd->wd.swp, 1);

            // WinInvalidateRect( hwnd, NULL, TRUE);
            }
            break;


         case IDMEN_EXIT:
            WinPostMsg( hwnd, WM_CLOSE, 0, 0);
            break;

         case IDMEN_SCANCONNECTION:
            if (pcd->fProfileScanActive)
               ClientStopProfilesScan( pcd);
            else
               ClientStartProfilesScan( pcd, CLIENT_PROFILESCAN_STARTATONCE);
            break;
         }

      return (MRESULT)0;
      break;

   // -----------------------------------------

   case WM_MOUSEMOVE:
      ActivateBubbleHelp( pcd->hwndBubbleHelp);
      break;

   // -----------------------------------------


   case WM_TIMER:
      ClientExecuteTimer( hwnd, pcd, LONGFROMMP( mp1));
      _updateTooltipText( pcd);
      break; // case WM_TIMER:

   // ---------------------------------

   case WM_BUTTON1DOWN:
      DeactivateBubbleHelp( pcd->hwndBubbleHelp);
      WinSendMsg( HWNDFRAME, WM_TRACKFRAME, MPFROMLONG( TF_MOVE), 0);
      break;

   // ------------------------

   case WM_BUTTON1DBLCLK:
      {
               BOOL           fExit = FALSE;

      // stop bubble help
      DeactivateBubbleHelp( pcd->hwndBubbleHelp);

      // for certain actions, check for radio and available profiles first
      switch (pcd->pd.ulActionMB1DBL)
         {
         case CLIENT_MB1DBL_NEXTPRFSCAN:
         case CLIENT_MB1DBL_NEXTPRF:
            if ((!CLIENT_RADIOISACTIVE( pcd)) || (!IsProfileAvailable( ANYPROFILE)))
               {
               WinAlarm( HWND_DESKTOP, WA_ERROR);
               fExit = TRUE;
               }
            break;
         }
      if (fExit)
         break;

      switch (pcd->pd.ulActionMB1DBL)
         {
         case CLIENT_MB1DBL_NEXTPRFSCAN:
            // emulate "scan now menu item"
            if (CLIENT_SEARCHING(pcd))
               WinSendMsg( hwnd, WM_COMMAND, MPFROMLONG( IDMEN_SCANCONNECTION), 0);
            else
               ClientActivateNextProfile( pcd, FALSE);
            break;

         case CLIENT_MB1DBL_NEXTPRF:
            if ( CLIENT_SCANNING(pcd))
               ClientStopProfilesScan( pcd);
            ClientActivateNextProfile( pcd, FALSE);
            break;

         case CLIENT_MB1DBL_ENABLERADIO:
            WinPostMsg( hwnd, WM_COMMAND, MPFROMLONG( IDMEN_ENABLERADIO), 0);
            break;

         } // switch (pcd->pd.ulActionMB1DBL)

      }
      break;

   // ---------------------------------

   case WM_BUTTON2UP:
      if (pcd)
         {
                  ULONG          ulPopupMenuStyle = PU_HCONSTRAIN     | PU_VCONSTRAIN   |
                                                    PU_MOUSEBUTTON1   | PU_MOUSEBUTTON2 |
                                                    PU_MOUSEBUTTON3   | PU_KEYBOARD;

         // stop bubble help
         DeactivateBubbleHelp( pcd->hwndBubbleHelp);

         // destroy old menu
         if (pcd->hwndMenu)
            WinDestroyWindow( pcd->hwndMenu);

         // (re)load the popup menu
         pcd->hwndMenu = WinLoadMenu( hwnd, pcd->hmodResource, IDMEN_POPUP);

         // launch it
         WinPopupMenu( hwnd, hwnd, pcd->hwndMenu,
                       (LONG)SHORT1FROMMP(mp1),
                       (LONG)SHORT2FROMMP(mp1),
                       0, ulPopupMenuStyle);

         return (MRESULT) TRUE;
         }
      else
         return (MRESULT) FALSE;

      break; // case WM_BUTTON2DOWN:

   // ------------------------

   case WM_INITMENU:
      ClientMaintainContextMenu( pcd, LONGFROMMP( mp2));
      SETMENUCHECKVALUE( LONGFROMMP( mp2), IDMEN_HIDETLENTRY, !PmhIsTasklistEntryVisible( HWNDFRAME));
      SETMENUCHECKVALUE( LONGFROMMP( mp2), IDMEN_STAYONTOP, pcd->wd.fStayOnTop);
      SETMENUCHECKVALUE( LONGFROMMP( mp2), IDMEN_LARGESIZE, (pcd->wd.ulWindowScale > 1));
      break;

   // -----------------------------------------

   case WM_VRNENABLED:
      // bring our window back to top
      WinSetWindowPos( HWNDFRAME, HWND_TOP, 0, 0, 0, 0, SWP_ZORDER);
      break;

   // -----------------------------------------

   case WM_DESTROY:
      if (pcd)
         {
               SWP            swp;

         // destroy resources
         ClientDestroyResources( hwnd, pcd);
         TerminateBubbleHelp( pcd->hwndBubbleHelp);

         // save the window position in the USER_INI profile
         WinQueryWindowPos( HWNDFRAME, &pcd->wd.swp);
         WRITEINITDATA( INI_KEYNAME_INITDATA, pcd->wd);
         }
      break; //case WM_DESTROY:

   }

return WinDefWindowProc( hwnd, msg, mp1, mp2);
}
 
