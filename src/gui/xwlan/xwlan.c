/****************************** Module Header *******************************
*
* Module Name: xwlan.c
*
* Wireless LAN Monitor XCenter Widget main module.
*
* Based on work of Markus Montkowski
*
* Copyright (c) WLan Project 2003
*
* $Id: xwlan.c,v 1.20 2009-04-25 20:16:08 cla Exp $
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

#pragma strings(readonly)

#define INCL_DOS
#define INCL_WIN
#define INCL_GPI
#define INCL_ERRORS
#include <os2.h>
#include <builtin.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INCL_WTK
#include <wtk.h>

#include "module.h"
#include "xwlclient.h"
#include "xwlproperties.h"

#include <drvapi.h>                     // driver lib
#include <common.h>                     // common lib
#include <cprofile.h>                   // trace init lib

#include "abtrace.h"

#define __MODULE__ "WLan"               // macros

#pragma hdrstop                         // Ulrich Moellers VAC++ keeps crashing otherwise ;-) (not mine)

#pragma pack(1)


#define MAXLEN_TOOLTIPTEXT 256

static   CHAR           szTTip[ MAXLEN_TOOLTIPTEXT];
static   HMODULE        g_hResDLL;
// --------------------------------------------------------------------------

static BOOL _isMouseOverWindow( HWND hwnd)
{
         BOOL           fResult = FALSE;
         SWP            swp;
         POINTL         aptlWindow[ 2];
         POINTL         ptl;
do
   {


   // check if mouse ptr is still over window
   if (!WinQueryWindowPos( hwnd, &swp))
      break;


   // check mouse position
   aptlWindow[ 0].x = swp.x;
   aptlWindow[ 0].y = swp.y;
   aptlWindow[ 1].x = swp.x + swp.cx;
   aptlWindow[ 1].y = swp.y + swp.cy;
   WinMapWindowPoints( hwnd, HWND_DESKTOP, aptlWindow, 2);
   WinQueryPointerPos( HWND_DESKTOP, &ptl);

   // don't map x coordinates, as hwnd represents the complete
   // XCenter window instead of only the widget
   aptlWindow[ 0].x = swp.x;
   aptlWindow[ 1].x = swp.x + swp.cx;

   // mouse still over control
   fResult = ((ptl.x >= aptlWindow[ 0].x) &&
              (ptl.x <= aptlWindow[ 1].x) &&
              (ptl.y >= aptlWindow[ 0].y) &&
              (ptl.y <= aptlWindow[ 1].y));


   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

#define _startTooltipText(pWidget)  _activateTooltipText( pWidget, TRUE)
#define _stopTooltipText(pWidget)   _activateTooltipText( pWidget, FALSE)

static VOID _activateTooltipText( PXCENTERWIDGET pWidget, BOOL fEnable)
{
WinSendMsg( pWidget->pGlobals->hwndTooltip, TTM_ACTIVATE, (MPARAM)fEnable, 0);
}

// --------------------------------------------------------------------------

static VOID _updateTooltipText( HWND hwnd, PXCENTERWIDGET pWidget, PCLIENTDATA pcd)
{
if (_isMouseOverWindow( hwnd))
   {
   ClientDetermineTooltipText( pcd, szTTip, sizeof( szTTip));
   WinSendMsg( pWidget->pGlobals->hwndTooltip, TTM_UPDATETIPTEXT, (MPARAM)szTTip, 0);
   }
}

// --------------------------------------------------------------------------

MRESULT EXPENTRY fnwpWLanWidget( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         MRESULT        mrc = 0;
         PXCENTERWIDGET pWidget = (PXCENTERWIDGET) WinQueryWindowPtr( hwnd, QWL_USER);
         PWLANPRIVATE   pPrivate = (pWidget) ? (PWLANPRIVATE)pWidget->pUser : NULL;
         PCLIENTDATA    pcd = (pPrivate) ? &pPrivate->cd : NULL;

switch (msg)
   {

   case WM_CREATE:
      {
               APIRET         rc = NO_ERROR;
               BOOL           fResult;
               PWLANPRIVATE   pPrivate;
               HPS            hps = NULLHANDLE;

      // store window data pointer of the widget
      WinSetWindowPtr(hwnd, QWL_USER, mp1);
      pWidget = (PXCENTERWIDGET)mp1;
      // 2026: was '&&', which dereferenced a NULL pWidget
      if ((!pWidget) || (!pWidget->pfnwpDefWidgetProc))
         // stop window creation!!
         return (MPARAM)TRUE;

      // allocate memory for private data
      pPrivate = malloc( sizeof( WLANPRIVATE));
      // 2026: no memory: stop window creation instead of writing to NULL
      if (!pPrivate)
         return (MPARAM)TRUE;
      memset( pPrivate, 0, sizeof( WLANPRIVATE));
      pcd = (pPrivate) ? &pPrivate->cd : NULL;

      // store ptrs in global data and vice versa :-(
      pWidget->pUser = pPrivate;
      pPrivate->pWidget = pWidget;
      pPrivate->hwndWidget = hwnd;
      pcd->hmodResource = g_hResDLL;

      // check for driver and start update timer
      ClientInitialize( hwnd, pcd, XWLAN_CLIENTTYPE_WGT);

      // let XCenter know about the help file
      if (strlen( pcd->szHelpLibrary))
         {
         pWidget->pcszHelpLibrary = pcd->szHelpLibrary;
         pWidget->ulHelpPanelID   = 1;
         }
      }
      break;

   // ------------------------

   case WM_CONTROL:

      // get private data from that widget data
      if (pPrivate)
         {
         // is this from the XCenter client?
         switch (SHORT1FROMMP(mp1))
            {

            case ID_XCENTER_CLIENT:

               switch (SHORT2FROMMP(mp1))
                  {
                  case XN_QUERYSIZE:
                     {
                       PSIZEL pszl = (PSIZEL)mp2;
                       WIDGETDIMENSIONS wd;

                     ClientDetermineWidgetDimensions( pcd, &wd);
                     pszl->cx = pszl->cy = wd.ulWidgetSize;
                     return (MRESULT) TRUE;
                     }
                   break;

                  } // switch (SHORT2FROMMP(mp1))

               break; // case ID_XCENTER_CLIENT:

            case ID_XCENTER_TOOLTIP:
               {
               switch (SHORT2FROMMP(mp1))
                 {
                 case TTN_NEEDTEXT:
                    {
                             PTOOLTIPTEXT pttt;

                    ClientDetermineTooltipText( &pPrivate->cd, szTTip, sizeof( szTTip));

                    pttt = (PTOOLTIPTEXT)mp2;
                    pttt->pszText  = szTTip;
                    pttt->ulFormat = TTFMT_PSZ;
                    }
                  break; // case TTN_NEEDTEXT:

            case TTN_SHOW:
                  // 2026: show the connection information in the system default font
                  if ((pWidget) && (pWidget->pGlobals))
                     ClientSetDefaultFont( pWidget->pGlobals->hwndTooltip);
                  pPrivate->fTooltipShowing = TRUE;
                  break;

            case TTN_POP:
                  pPrivate->fTooltipShowing = FALSE;
                  break;

               } // switch (SHORT2FROMMP(mp1))
            }
            break; //  case ID_XCENTER_TOOLTIP:

         } // switch (SHORT1FROMMP(mp1))

      }
      break;

   // ------------------------

   case WM_PAINT:
      ClientPaint( hwnd, pcd);
      break;

   // ------------------------

   case WM_COMMAND:
      ClientExecuteCommands( hwnd, pcd, LONGFROMMP( mp1));
      break;

   // ------------------------

    case WM_USER_CLIENT_UPDATE:
      // 2026: the status timers run on the XWLAN worker thread, which posts
      // this after each change (redraw, new tooltip text, bitmap changes)
      ClientProcessUpdate( hwnd, pcd, LONGFROMMP( mp1));

      // update tooltip text
      if ((pPrivate) && (pPrivate->fTooltipShowing))
         _updateTooltipText( hwnd, pWidget, pcd);
      return (MRESULT)TRUE;
      break;

   // ------------------------

   case WM_BUTTON1DBLCLK:
      // execute configured mouse action
      ClientExecuteMouseAction( hwnd, pcd, WM_BUTTON1DBLCLK, SHORT2FROMMP( mp2));
      break;

   // ------------------------

   case WM_CONTEXTMENU:
      {
      if (!pPrivate->fContextMenuExtended)
         {
         // store handle of widget context menu
         pcd->hwndMenu = pWidget->hwndContextMenu;

         WtkInsertMenu( hwnd, pWidget->hwndContextMenu, ID_CRMI_PROPERTIES,
                        pPrivate->cd.hmodResource, IDMEN_POPUP,
                        WTK_INSERTMENU_TOPSEPARATOR);

         pPrivate->fContextMenuExtended = TRUE;
         }

      }
      break;

   // ------------------------

   case WM_INITMENU:
      ClientMaintainContextMenu( pcd, LONGFROMMP( mp2));
      break;

   // ------------------------

   case WM_DESTROY:
      if (pPrivate)
         {
         // 2026: if the worker thread is still busy, it may still use
         // pPrivate->cd, so the memory is left allocated
         if (ClientDestroyResources( hwnd, pcd))
            free( pPrivate);
         pWidget->pUser = NULL;
         }
       break;

   // ------------------------

   case DM_DRAGOVER:
   case DM_DROP:
      return ClientProcessManipulationRequest( pcd, PVOIDFROMMP( mp1), (msg == DM_DROP));
      break; // case DM_DRAGOVER: DM_DROP:

   case WM_USER_PERFORMDOPACTION:
      ClientPerformManipulationAction( pcd, PVOIDFROMMP( mp1));
      break; // case WM_USER_PERFORMDOPACTION:

  } // end switch(msg)

// 2026: messages that arrive before WM_CREATE have no widget data yet
if (!pWidget)
   return WinDefWindowProc( hwnd, msg, mp1, mp2);
return pWidget->pfnwpDefWidgetProc(hwnd, msg, mp1, mp2);
}

// --------------------------------------------------------------------------

ULONG EXPENTRY WgtInitModule( HAB hab,               // XCenter's anchor block
                              HMODULE hmodPlugin,    // module handle of the widget DLL
                              HMODULE hmodXFLDR,     // XFLDR.DLL module handle
                              PXCENTERWIDGETCLASS *ppaClasses,
                              PSZ pszErrorMsg)       // if 0 is returned, 500 bytes of error msg
{

         ULONG          ulClassCount = 0; // return zero classes on error
static   XCENTERWIDGETCLASS wc = { WLAN_PMCLASSNAME,
                                   0,
                                   WLAN_WIDGETCLASSNAME,
                                   WLAN_DISPLAYNAME,
                                   WGTF_UNIQUEGLOBAL |
                                   WGTF_TOOLTIP,
                                   ShowPropertiesDlg};

// store global data
g_hResDLL = hmodPlugin;

// register our PM window class
if (!WinRegisterClass( hab,
                       WLAN_PMCLASSNAME,
                       fnwpWLanWidget,
                       CS_PARENTCLIP | CS_SIZEREDRAW | CS_SYNCPAINT,
                       sizeof( PWLANPRIVATE))) // extra memory to reserve for QWL_USER
  strcpy( pszErrorMsg, "WinRegisterClass failed.");
else
   {
   // return widget classes
   *ppaClasses = &wc;

   // return no. of classes in this DLL (one here):
   ulClassCount = 1;

   // initialize tracing
   TrcInitialize( &CPrfCallbackQueryTraceActive);

   // initialize dynamically linked IP interface for our driver lib
   WLanDriverInitialize();
   }

//   FUNCEXIT;
return ulClassCount;
}

// --------------------------------------------------------------------------

VOID EXPENTRY WgtUnInitModule(VOID)
{

//   FUNCEXIT;

WLanDriverTerminate();
}

// --------------------------------------------------------------------------

VOID EXPENTRY WgtQueryVersion(PULONG pulMajor, PULONG pulMinor, PULONG pulRevision)
{
// report 0.9.9 as minimum required xcenter widget
*pulMajor = 0;
*pulMinor = 9;
*pulRevision = 9;

//   FUNCEXIT;
}

