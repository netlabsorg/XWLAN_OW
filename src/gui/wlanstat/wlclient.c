/*****************Module Header *******************************
*
* Module Name: wlclient.c
*
* Wireless LAN Monitor utility client module
*
* Copyright (c) WLan Project 2003
*
* $Id: wlclient.c,v 1.19 2005-01-29 15:43:50 cla Exp $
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

// user defined window message
#define WM_USER_LAUNCHWELCOME  (WM_USER + 0x1000)

// timer details and macos for blinking widget
#define TIMERID_BLINK                  100
#define TIMEOUT_BLINK                  200
#define _activateBlink(h)    WinStartTimer( CURRENTHAB, hwnd, TIMERID_BLINK, TIMEOUT_BLINK)
#define _deactivateBlink(h)  WinStopTimer( CURRENTHAB, hwnd, TIMERID_BLINK)

// global data
static   CHAR           szBubbleHelpText[ 256];

static   PSZ            pszVersion = __VERSION__;

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _welcomeDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         PCLIENTDATA    pcd = WinQueryWindowPtr( hwnd, QWL_USER);

switch (msg)
   {
   case WM_INITDLG:
      // save window data ptr
      pcd = (PCLIENTDATA) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, pcd);

      // set system icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) pcd->hptrSysIcon, 0L);

      // center window on screen
      WtkCenterWindow( hwnd, HWND_DESKTOP, 0);
      break;

   // ------------------------

   case WM_COMMAND:
      switch (LONGFROMMP( mp1))
         {
         case IDPBS_OK:
            WinDismissDlg( hwnd, DID_OK);
            break;

         case IDPBS_MOREINFO:
            ClientLoadInfFile( pcd->szInfLibrary, "_standalone");
            break;
         }

      return (MRESULT)0;
      break;
   }

return WinDefDlgProc( hwnd, msg, mp1, mp2);
}

// --------------------------------------------------------------------------

static VOID _executeBlink( HWND hwnd)
{

static   BOOL           fInvert = FALSE;

if (fInvert)
   {
            HPS            hps;
            RECTL          rcl;
            POINTL         aptl[ 3];

   // let window be inverted
   WinQueryWindowRect( hwnd, &rcl);
   aptl[ 0].x = rcl.xLeft;
   aptl[ 0].y = rcl.yBottom;
   aptl[ 1].x = rcl.xRight;
   aptl[ 1].y = rcl.yTop;
   aptl[ 2].x = aptl[ 0].x;
   aptl[ 2].y = aptl[ 0].y;

   hps = WinGetPS( hwnd);
   GpiBitBlt( hps, hps, 3, aptl, ROP_NOTSRCCOPY, 0);
   WinEndPaint( hps);
   }
else
   // force normal repaint
   WinInvalidateRect( hwnd, NULL, 0);

// next time do the opposite thing
fInvert = !fInvert;

return;
}

// --------------------------------------------------------------------------

static VOID _updateTooltipText( PCLIENTDATA pcd)
{
ClientDetermineTooltipText( pcd, szBubbleHelpText, sizeof( szBubbleHelpText));
WtkUpdateBubbleHelp( pcd->hwndBubbleHelp, szBubbleHelpText);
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
               BOOL           fDisplayWelcome = FALSE;
               CHAR           szVersionStored[ 20];

      // save window data ptr
      pcd = (PCLIENTDATA) mp1;
      WinSetWindowPtr( hwnd, QWL_USER, pcd);

      // check for driver and start update timer
#ifdef DEBUG
      ClientInitialize( hwnd, pcd, "xwlan\\wlst%s;wlst%s", "xwlan\\xwlan%s;xwlan%s;..\\compile\\xwlan%s");
#else
      ClientInitialize( hwnd, pcd, "xwlan\\wlst%s;wlst%s", "xwlan\\xwlan%s;xwlan%s");
#endif

      // initialize bubble help
      WtkInitializeBubbleHelp( hwnd, NULL, &pcd->hwndBubbleHelp);
      _updateTooltipText( pcd);

      // set defaults before loading settings
      pcd->wd.fShowSSID  = TRUE;

      // load the window position from the USER_INI profile
      fResult = READINITDATA( INI_KEYNAME_INITDATA, pcd->wd);
      if (!fResult)
         {

                  POINTL ptlPos = {WIDGET_INITIALPOS};

         // else place at initial pos
         pcd->wd.swp.x = ptlPos.x;
         pcd->wd.swp.y = ptlPos.y;

         // adjust window scale, must be at least one
         if (!pcd->wd.ulWindowScale)
            pcd->wd.ulWindowScale = 1;

         // make sure to launch welcome dialog
         fDisplayWelcome = TRUE;
         }

      // load the version number last stored
      fResult = READINITSTRING( INI_KEYNAME_INITVERSION, szVersionStored);
      if ((!fResult) || (strcmp( szVersionStored, pszVersion)))
         // make sure to launch welcome dialog on new version
         fDisplayWelcome = TRUE;

      // make sure to launch welcome dialog
      if (fDisplayWelcome)
         WinPostMsg( hwnd, WM_USER_LAUNCHWELCOME, 0, 0);

      // now size the standalone widget
      ClientSizeStandaloneWidget( hwnd, pcd);

      // enable executable attributes
      PmhShowTasklistEntry( HWNDFRAME, !pcd->wd.fHideTasklistEntry);
      WinSetVisibleRegionNotify( HWNDFRAME, pcd->wd.fStayOnTop);

      // start saving window positions
      pcd->fWindowInitialized = TRUE;

      return (MRESULT)FALSE;
      }
      break; // case WM_CREATE:

   // ------------------------

   case WM_USER_LAUNCHWELCOME:

      // activate widget blinking
      _activateBlink( hwnd);

      // launch welcome screen
      WinDlgBox(  HWND_DESKTOP, hwnd, _welcomeDlgProc, pcd->hmodResource, IDDLG_WELCOME, pcd);

      break; // case WM_USER_LAUNCHWELCOME:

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
            ClientLoadInfFile( pcd->szInfLibrary, NULL);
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
            if (pcd->wd.ulWindowScale > 1)
               pcd->wd.ulWindowScale = 1;
            else
               pcd->wd.ulWindowScale = 2;

            // determine new widget size
            ClientSizeStandaloneWidget( hwnd, pcd);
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
      break; // case WM_COMMAND:

   // -----------------------------------------

   case WM_MOUSEMOVE:
      WtkActivateBubbleHelp( pcd->hwndBubbleHelp);
      break; // case WM_MOUSEMOVE

   // -----------------------------------------


   case WM_TIMER:
      ClientExecuteTimer( hwnd, pcd, LONGFROMMP( mp1));
      _updateTooltipText( pcd);

      // let widget blink
      if (LONGFROMMP( mp1) == TIMERID_BLINK)
         _executeBlink( hwnd);

      break; // case WM_TIMER:

   // ---------------------------------

   case WM_BUTTON2DOWN:
      _deactivateBlink( hwnd);
      break; // case WM_BUTTON2DOWN

   // ---------------------------------

   case WM_BUTTON1DOWN:
      _deactivateBlink( hwnd);
      WtkDeactivateBubbleHelp( pcd->hwndBubbleHelp);
      WinSendMsg( HWNDFRAME, WM_TRACKFRAME, MPFROMLONG( TF_MOVE), 0);
      break; // case WM_BUTTON1DOWN

   // ------------------------

   case WM_BUTTON1DBLCLK:
      // stop bubble help
      WtkDeactivateBubbleHelp( pcd->hwndBubbleHelp);

      // execute configured mouse action
      ClientExecuteMouseAction( hwnd, pcd, WM_BUTTON1DBLCLK);
      break; // case WM_BUTTON1DBLCLK

   // ---------------------------------

   case WM_BUTTON2UP:
      if (pcd)
         {
                  ULONG          ulPopupMenuStyle = PU_HCONSTRAIN     | PU_VCONSTRAIN   |
                                                    PU_MOUSEBUTTON1   | PU_MOUSEBUTTON2 |
                                                    PU_MOUSEBUTTON3   | PU_KEYBOARD;

         // stop bubble help
         WtkDeactivateBubbleHelp( pcd->hwndBubbleHelp);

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

      break; // case WM_BUTTON2UP:

   // ------------------------

   case WM_INITMENU:
      ClientMaintainContextMenu( pcd, LONGFROMMP( mp2));
      SETMENUCHECKVALUE( LONGFROMMP( mp2), IDMEN_HIDETLENTRY, !PmhIsTasklistEntryVisible( HWNDFRAME));
      SETMENUCHECKVALUE( LONGFROMMP( mp2), IDMEN_STAYONTOP, pcd->wd.fStayOnTop);
      SETMENUCHECKVALUE( LONGFROMMP( mp2), IDMEN_LARGESIZE, (pcd->wd.ulWindowScale > 1));
      break; // WM_INITMENU:

   // -----------------------------------------

   case WM_VRNENABLED:
      // bring our window back to top
      WinSetWindowPos( HWNDFRAME, HWND_TOP, 0, 0, 0, 0, SWP_ZORDER);
      break; // case WM_VRNENABLED:

   // -----------------------------------------

   case WM_DESTROY:
      if (pcd)
         {
               SWP            swp;

         // destroy resources
         ClientDestroyResources( hwnd, pcd);
         WtkTerminateBubbleHelp( pcd->hwndBubbleHelp);

         // save the window position in the USER_INI profile
         WinQueryWindowPos( HWNDFRAME, &pcd->wd.swp);
         WRITEINITDATA( INI_KEYNAME_INITDATA, pcd->wd);

         // write version information
         WRITEINITSTRING( INI_KEYNAME_INITVERSION, pszVersion);
         }
      break; // case WM_DESTROY:

   // -----------------------------------------

#if COMPILE_GLOBAL_DRAGANDDROP_SUPPORT

   case DM_DRAGOVER:
   case DM_DROP:
      return ClientProcessManipulationRequest( pcd, PVOIDFROMMP( mp1), (msg == DM_DROP));
      break; // case DM_DRAGOVER: DM_DROP:

   case WM_USER_PERFORMDOPACTION:
      ClientPerformManipulationAction( pcd, PVOIDFROMMP( mp1));
      break; // case WM_USER_PERFORMDOPACTION:

#endif

   }

return WinDefWindowProc( hwnd, msg, mp1, mp2);
}
 
