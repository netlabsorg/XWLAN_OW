/*****************Module Header *******************************
*
* Module Name: bubblehelp.c
*
* Wireless LAN Monitor GUI library bubble help module
*
* Copyright (c) WLan Project 2003
*
* $Id: bubblehelp.c,v 1.1 2004-06-21 20:39:17 warped Exp $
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

#define INCL_WIN
#define INCL_GPI
#define INCL_DEV
#define INCL_DOS
#define INCL_ERRORS

#include <os2.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

#include "common.h"
#include "bubblehelp.h"

typedef struct _BUBBLEHELPWINDOWDATA {
  USHORT         cbSize;
  HWND           hwnd;             // handle of window that should bring up the bubble help
  HWND           hwndShadowFrame;  // handle of shadow window
  BUBBLEHELPDATA bhd;              // copy of bubble help data
  PSZ            pszText;          // current buffer for help text
  ULONG          ulMaxTextLen;     // length of currently allocated buffer
  ULONG          ulWidth;          // width of last displayed help windo
  ULONG          ulHeight;         // height of last displayed help window
  POINTL         ptlPointer;       // pointer position when las help window was displayed
  BOOL           fTimerActive;     // current status of help window timers
} BUBBLEHELPWINDOWDATA, *PBUBBLEHELPWINDOWDATA;

// define style masks
#define BHELP_STYLE__HMASK (BHELP_STYLE_HLEFT | BHELP_STYLE_HRIGHT | BHELP_STYLE_HCENTER)
#define BHELP_STYLE__VMASK (BHELP_STYLE_VTOP | BHELP_STYLE_VBOTTOM | BHELP_STYLE_VCENTER)
#define BHSHADOW_STYLE__MASK (BHSHADOW_STYLE_RECTL)

// --------------------------------------------------------------------------

// define magic resource id
#define FID_BUBBLETEXT        0x4833

// private window message
#define TIMERID_START        35
#define TIMERID_STOP         36

/* message ids for the bubble help window */
#define BHM_FIRST               (WM_USER + 0x2000)
#define BHM_ACTIVATEBHELP       (BHM_FIRST)
#define BHM_DEACTIVATEBHELP     (BHM_FIRST + 1)
#define BHM_UDATEBHELP          (BHM_FIRST + 2)

#ifdef DEBUG
#define BUBBLEDPRINTF(p) if ((pbhd) && (pbhd->fDebug))  { DPRINTF(p);}
#else
#define BUBBLEDPRINTF(p)
#endif

// --------------------------------------------------------------------------

static BOOL _getTextDimensions( HWND hwndStatic, PULONG pulWidth, PULONG pulHeight, PSZ pszText)
{
         BOOL           fResult = FALSE;
         HPS            hps = NULLHANDLE;
         ULONG          ulChars;

do
   {
   // check parms
   if ((!pulWidth)    ||
       (!pulHeight)   ||
       (!pszText))
      break;

   // get cached presentation space
   hps = WinGetPS( hwndStatic);
   if (!hps)
      break;

   // calculate required height, loop for all lines
   *pulWidth = 0;
   *pulHeight = 0;
   while (*pszText)
       {
                RECTL          rcl = { 0, 0, 32767, 32767};

       // simulate drawing one line
       // - specifying DT_WORDBREAK will produce tighter width value
       ulChars = WinDrawText( hps, -1, pszText, &rcl, 0, 0,
                              DT_LEFT | DT_QUERYEXTENT | DT_WORDBREAK );
       *pulWidth    = MAX( *pulWidth, rcl.xRight - rcl.xLeft);
       *pulHeight  += rcl.yTop - rcl.yBottom;
       pszText     += ulChars;
       }

   // done
   fResult = TRUE;

   } while (FALSE);

// cleanup
if (hps) WinReleasePS( hps);
return fResult;
}

// --------------------------------------------------------------------------

static VOID  _showHelp( HWND hwnd, PBUBBLEHELPWINDOWDATA pbhwd)
{
         BOOL           fResult   = FALSE;

         HPS            hps;
         RECTL          rclWin;

         HWND           hwndFrame = WinQueryWindow( hwnd, QW_PARENT);
         HWND           hwndText  = WinWindowFromID( hwnd, FID_BUBBLETEXT);

         PSZ            pszText   = "*** internal error ***";
         POINTL         ptl;

         SWP            swpFrame;
         SWP            swpText;
         SWP            swpShadow;
         HWND           hwndShadowClient;

         LONG           lScreenX, lScreenY;
         ULONG          ulWidth;
         ULONG          ulHeight;

do
   {
   if (!pbhwd)
      break;

   // display text if available
   if (pbhwd->pszText)
      pszText = pbhwd->pszText;

   // calculate required width and height
   if (!_getTextDimensions( hwndText, &ulWidth, &ulHeight, pszText))
      break;

   // get screen dimentsions
   lScreenX = WinQuerySysValue( HWND_DESKTOP, SV_CXSCREEN);
   lScreenY = WinQuerySysValue( HWND_DESKTOP, SV_CYSCREEN);

   // has window size changed ?
   if ((ulWidth  != pbhwd->ulWidth) ||
       (ulHeight != pbhwd->ulHeight) ||
       (!WinIsWindowVisible( hwndFrame)))
      {
      // hide help and shadow window
      WinShowWindow( hwndFrame, FALSE);
      if (pbhwd->hwndShadowFrame)
         WinShowWindow( pbhwd->hwndShadowFrame, FALSE);

      // give PM a timeslice to cleanup
      // previous bubble help windows
      DosSleep( 0);

      // check pointer pos
      WinQueryPointerPos( HWND_DESKTOP, &ptl);

      // calculate window size
      WinQueryWindowPos( hwndFrame, &swpFrame);
      swpFrame.hwndInsertBehind = HWND_TOP;
      swpFrame.fl = SWP_SIZE | SWP_MOVE | SWP_SHOW | SWP_ZORDER;
      swpFrame.cx = ulWidth + (2 * pbhwd->bhd.ulTextXMargin);
      swpFrame.cy = ulHeight + (2 * pbhwd->bhd.ulTextYMargin);

      // ----------------------------------------------

      // now calculate horizintal window pos depending
      switch (pbhwd->bhd.flStyle & BHELP_STYLE__HMASK)
         {
         default:
         case BHELP_STYLE_HLEFT:
            swpFrame.x  = ptl.x - swpFrame.cx - pbhwd->bhd.ptlOffset.x;
            break;

         case BHELP_STYLE_HRIGHT:
            swpFrame.x  = ptl.x + pbhwd->bhd.ptlOffset.x;
            break;

         case BHELP_STYLE_HCENTER:
            swpFrame.x  = ptl.x - (swpFrame.cx / 2);
            break;
         }

      // if window does not fit onto screen, make it fit
      if ((swpFrame.x + swpFrame.cx) > lScreenX)
         swpFrame.x = lScreenX - swpFrame.cx;

      if (swpFrame.x < 0)
         swpFrame.x = 0;

      // ----------------------------------------------

      // now calculate vertical window pos depending
      switch (pbhwd->bhd.flStyle & BHELP_STYLE__VMASK)
         {
         case BHELP_STYLE_VTOP:
            swpFrame.y  = ptl.y + pbhwd->bhd.ptlOffset.y;

            // if window does not fit onto screen, flip to style BHELP_STYLE_VBOTTOM
            if ((swpFrame.y + swpFrame.cy) > lScreenY)
               swpFrame.y  = ptl.y - swpFrame.cy - pbhwd->bhd.ptlOffset.y;
            break;

         default:
         case BHELP_STYLE_VBOTTOM:
            swpFrame.y  = ptl.y - swpFrame.cy - pbhwd->bhd.ptlOffset.y;

            // if window does not fit onto screen, flip to style BHELP_STYLE_VTOP
            if (swpFrame.y < 0)
               swpFrame.y  = ptl.y + pbhwd->bhd.ptlOffset.y;
            break;

         case BHELP_STYLE_VCENTER:
            swpFrame.y  = ptl.y - (swpFrame.cy / 2);

            // if window does not fit onto screen, make it fit
            if ((swpFrame.y + swpFrame.cy) > lScreenY)
               swpFrame.y = lScreenY - swpFrame.cy;

            if (swpFrame.y < 0)
               swpFrame.y = 0;
            break;
         }

      // ----------------------------------------------

      // calculate size of text window
      WinQueryWindowPos( hwndText, &swpText);
      swpText.hwndInsertBehind = HWND_TOP;
      swpText.fl = SWP_SIZE | SWP_MOVE | SWP_SHOW | SWP_ZORDER;
      swpText.x  = pbhwd->bhd.ulTextXMargin;
      swpText.y  = pbhwd->bhd.ulTextYMargin;
      swpText.cx = ulWidth;
      swpText.cy = ulHeight;

      // ----------------------------------------------

      if (pbhwd->hwndShadowFrame)
         {
         // determine new shadow position
         WinQueryWindowPos( pbhwd->hwndShadowFrame, &swpShadow);
         swpShadow.hwndInsertBehind = HWND_TOP;
         swpShadow.fl = SWP_SIZE | SWP_MOVE | SWP_SHOW | SWP_ZORDER;
         swpShadow.x  = swpFrame.x + pbhwd->bhd.ptlShadowOffset.x;
         swpShadow.y  = swpFrame.y + pbhwd->bhd.ptlShadowOffset.y;
         swpShadow.cx = swpFrame.cx;
         swpShadow.cy = swpFrame.cy;
         fResult = WinSetMultWindowPos( CURRENTHAB, &swpShadow, 1);
         }

      // ----------------------------------------------

      // set window positions
      fResult = WinSetMultWindowPos( CURRENTHAB, &swpFrame, 1);
      fResult = WinSetMultWindowPos( CURRENTHAB, &swpText, 1);

      // save new window dimensions
      pbhwd->ulWidth  = ulWidth;
      pbhwd->ulHeight = ulHeight;
      }

   // set string
   DosEnterCritSec();
   fResult = WinSetWindowText( hwndText, pszText);
   DosExitCritSec();

   // ----------------------------------------------

   // paint shadow and help window
   hps = WinBeginPaint( hwnd, NULLHANDLE, NULL);
   fResult = WinQueryWindowRect( hwnd, &rclWin);

   // siwtch to RGB if requested
   if (pbhwd->bhd.flStyle & BHELP_STYLE_RGBCOLOR)
      GpiCreateLogColorTable( hps, 0, LCOLF_RGB, 0, 0, NULL);

   // paint background
   WinFillRect( hps, &rclWin, pbhwd->bhd.ulBgColor);

   // paint frame border
   ptl.x = rclWin.xLeft;
   ptl.y = rclWin.yBottom;
   GpiMove( hps, &ptl);
   ptl.x = rclWin.xRight - 1;
   ptl.y = rclWin.yTop - 1;
   GpiSetColor( hps, pbhwd->bhd.ulBorderColor);
   GpiBox( hps, DRO_OUTLINE, &ptl, 0, 0);

   WinEndPaint( hps);

   // show all windows
   WinShowWindow( hwndFrame, TRUE);
   if (pbhwd->hwndShadowFrame)
      WinShowWindow( pbhwd->hwndShadowFrame, TRUE);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static VOID  _stopHelp( HWND hwnd, PBUBBLEHELPWINDOWDATA pbhwd)
{
         HWND           hwndFrame = WinQueryWindow( hwnd, QW_PARENT);

WinStopTimer( CURRENTHAB, hwnd, TIMERID_START);
WinStopTimer( CURRENTHAB, hwnd, TIMERID_STOP);
pbhwd->fTimerActive = FALSE;

if (WinIsWindowVisible( hwndFrame))
   WinShowWindow( hwndFrame, FALSE);

if ((pbhwd->hwndShadowFrame) &&
    ((WinIsWindowVisible( pbhwd->hwndShadowFrame))))
   WinShowWindow( pbhwd->hwndShadowFrame, FALSE);

return;
}

// --------------------------------------------------------------------------

static BOOL _hasPointerPosChanged( PPOINTL pptlPointer)
{

         BOOL           fResult = FALSE;
         POINTL         ptlPointerCurrent;
do
   {
   // check if mouse ptr is still over window
   if (!pptlPointer)
      break;

   // query current pointer position
   if (!WinQueryPointerPos( HWND_DESKTOP, &ptlPointerCurrent))
      break;

   // determine result flag
   fResult = (memcmp( pptlPointer, &ptlPointerCurrent, sizeof( POINTL)) != 0);

   // if changed, store new position
   if (fResult)
      memcpy( pptlPointer, &ptlPointerCurrent, sizeof( POINTL));

   } while (FALSE);

return fResult;
}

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

   // mouse still over control
   fResult = ((ptl.x >= aptlWindow[ 0].x) &&
              (ptl.x <= aptlWindow[ 1].x) &&
              (ptl.y >= aptlWindow[ 0].y) &&
              (ptl.y <= aptlWindow[ 1].y));


   } while (FALSE);

return fResult;
}

// -----------------------------------------------------------------------------

static PFNWP _getWindowProcPtr( HWND hwnd)
{
         CHAR           szClassName[ 20];
         CLASSINFO      ci;

WinQueryClassName( hwnd, sizeof( szClassName), szClassName);
WinQueryClassInfo( CURRENTHAB, szClassName, &ci);
return ci.pfnWindowProc;
}

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _shadowWindowProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{

          PBUBBLEHELPWINDOWDATA pbhwd = (PBUBBLEHELPWINDOWDATA)WinQueryWindowULong( hwnd, QWL_USER);

switch (msg)
   {

   // -----------------------------------------

   case WM_CREATE:

      // save window data ptr
      pbhwd = (PBUBBLEHELPWINDOWDATA) mp1;
      WinSetWindowPtr( hwnd, QWL_USER, pbhwd);

      break; // case WM_CREATE:

   // -----------------------------------------

   case WM_PAINT:
      {

               HPS            hps;
               POINTL         ptl;
               RECTL          rclWin;

      hps = WinBeginPaint( hwnd, NULLHANDLE, NULL);
      WinQueryWindowRect( hwnd, &rclWin);

      if (pbhwd->bhd.flShadowStyle & BHSHADOW_STYLE_RGBCOLOR)
         GpiCreateLogColorTable( hps, 0, LCOLF_RGB, 0, 0, NULL);

      GpiSetColor( hps, pbhwd->bhd.ulShadowColor);
      GpiSetPattern( hps, pbhwd->bhd.ulShadowPattern);
      ptl.x = rclWin.xLeft;
      ptl.y = rclWin.yBottom;
      GpiMove( hps, &ptl);
      ptl.x = rclWin.xRight;
      ptl.y = rclWin.yTop;
      GpiBox( hps, DRO_FILL, &ptl, 0, 0);
      GpiSetPattern( hps, PATSYM_DEFAULT);

      WinEndPaint( hps);
      return 0;
      }
      break;
   }

return WinDefWindowProc( hwnd, msg, mp1, mp2);
}

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _bubbbleHelpWindowProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
          PBUBBLEHELPWINDOWDATA pbhwd = (PBUBBLEHELPWINDOWDATA)WinQueryWindowULong( hwnd, QWL_USER);

switch (msg)
   {

   // -----------------------------------------

   case WM_CREATE:
      // save window data ptr
      pbhwd = (PBUBBLEHELPWINDOWDATA) mp1;
      WinSetWindowPtr( hwnd, QWL_USER, pbhwd);
      break; // case WM_CREATE:

   // -----------------------------------------

   case BHM_ACTIVATEBHELP:
      {
      if (!_isMouseOverWindow( pbhwd->hwnd))
         {
         _stopHelp( hwnd, pbhwd);
         return (MRESULT) FALSE;
         }

      if (pbhwd->fTimerActive)
         {
         // check mouse position
         if (_hasPointerPosChanged(  &pbhwd->ptlPointer))
            {
            // pointerpos changed, stop help
            _stopHelp( hwnd, pbhwd);

            // start START timer again
            WinStartTimer( CURRENTHAB, hwnd, TIMERID_START, pbhwd->bhd.ulStartTimeout);
            }
         }
      else
         {
         // save current mouse pointer position and start timer
         WinQueryPointerPos( HWND_DESKTOP, &pbhwd->ptlPointer);
         WinStartTimer( CURRENTHAB, hwnd, TIMERID_START, pbhwd->bhd.ulStartTimeout);
         pbhwd->fTimerActive = TRUE;
         }
      }
      return (MRESULT) TRUE;
      break; // case WM_USER_ACTIVATEBHELP:

   // -----------------------------------------

   case BHM_DEACTIVATEBHELP:
      // deactivate help
      _stopHelp( hwnd, pbhwd);
      // check for reactivation again (restarting timers...)
      return WinSendMsg( hwnd, BHM_ACTIVATEBHELP, 0, 0);
      break;

   // -----------------------------------------

   case BHM_UDATEBHELP:
      {
               PSZ            pszNewText = PVOIDFROMMP( mp1);
               ULONG          ulNewBufferLen;
               PSZ            pszNewBuffer;


      if (!pszNewText)
         return (MRESULT) FALSE;

      // reallocate memory, if new text is too large
      ulNewBufferLen = strlen( pszNewText) + 1;
      if (ulNewBufferLen > pbhwd->ulMaxTextLen)
         {

         if (pbhwd->pszText)
            pszNewBuffer = realloc( pbhwd->pszText, ulNewBufferLen);
         else
            pszNewBuffer = malloc( ulNewBufferLen);

         if (!pszNewBuffer)
            {
            pbhwd->pszText      = NULL;
            pbhwd->ulMaxTextLen = 0;
            return (MRESULT) FALSE;
            }

         // store new pointer and maxsize
         pbhwd->pszText      = pszNewBuffer;
         pbhwd->ulMaxTextLen = ulNewBufferLen;
         }

      // copy text
      DosEnterCritSec();
      strcpy( pbhwd->pszText, pszNewText);
      DosExitCritSec();

      // update window
      WinInvalidateRect( hwnd, NULL, TRUE);

      }
      return (MRESULT) TRUE;
      break;

   // -----------------------------------------

   case WM_TIMER:
      switch (LONGFROMMP( mp1))
         {
         case TIMERID_START:
            // mouse pointer may already have left the window
            if (!_isMouseOverWindow( pbhwd->hwnd))
               {
               _stopHelp( hwnd, pbhwd);
               break;
               }

            // start help window here
            WinStopTimer( CURRENTHAB, hwnd, TIMERID_START);
            _showHelp( hwnd, pbhwd);
            WinStartTimer( CURRENTHAB, hwnd, TIMERID_STOP, pbhwd->bhd.ulStopTimeout);
            break;

         case TIMERID_STOP:
            // check if window has to be stopped
            WinPostMsg( hwnd, BHM_ACTIVATEBHELP, 0, 0);
            break;

         }
      break; // case WM_TIMER:

   // -----------------------------------------

   case WM_PAINT:
      // set current text
      _showHelp( hwnd, pbhwd);
      break; // case WM_PAINT:

   // -----------------------------------------

   case WM_DESTROY:

      if (pbhwd)
         {
         free( pbhwd);
         WinSetWindowPtr( hwnd, QWL_USER, NULL);
         }
      break; // case WM_DESTROY

   }

return WinDefWindowProc( hwnd, msg, mp1, mp2);
}

// --------------------------------------------------------------------------


#ifdef notused

// ############################################################################

static VOID _stopHelp( HWND hwnd, PBUBBLEHELPDATA pbhd)
{
WinStopTimer( CURRENTHAB, hwnd, pbhd->usIdTimer);
pbhd->usIdTimer = 0;
pbhd->ulResId   = 0;
WinShowWindow( pbhd->hwndHelp, FALSE);
pbhd->fHelpActive = FALSE;

#if DESTROY_WINDOW_ON_STOP
if (pbhd->hwndHelp)
   {
   WinDestroyWindow( pbhd->hwndText);
   WinDestroyWindow( pbhd->hwndClient);
   WinDestroyWindow( pbhd->hwndHelp);
   pbhd->hwndText   = NULLHANDLE;
   pbhd->hwndClient = NULLHANDLE;
   pbhd->hwndHelp   = NULLHANDLE;
   }
#endif
}

// - - - - - - - - - - - - - - - - - - - - - -

#define DEBUG_SETFONT 0

static BOOL _setFont( HWND hwnd, PSZ pszFont, PSZ pszType)
{
         BOOL           fResult;
#if DEBUG_SETFONT
         CHAR           szFont[48];
         ULONG          ulRetLen;
#endif

fResult = WinSetPresParam( hwnd,   PP_FONTNAMESIZE, strlen( pszFont), pszFont);

#if  DEBUG_SETFONT
DPRINTF(( "- font set for %s window is \"%s\", result %u\n", pszType, pszFont, fResult));
memset( szFont, 32, sizeof( szFont));
szFont[ sizeof( szFont) - 1] = 0;
ulRetLen = WinQueryPresParam( hwnd, PP_FONTNAMESIZE, 0, NULL, strlen( szFont), szFont, 0);
szFont[ ulRetLen ] = 0;
DPRINTF(( "- %s window font name is \"%s\", len is %u\n", pszType, szFont, ulRetLen ));
#endif

return fResult;
}

// - - - - - - - - - - - - - - - - - - - - - -

static BOOL _getTextDimensions( HWND hwndStatic, PULONG pulWidth, PULONG pulHeight, ULONG ulMaxWidth, PSZ pszText)
{
         BOOL           fResult = FALSE;
         HPS            hps = NULLHANDLE;
         ULONG          ulChars;

do
   {
   // check parms
   if ((!ulMaxWidth)  ||
       (!pulWidth)    ||
       (!pulHeight)   ||
       (!pszText))
      break;

   // get cached presentation space
   hps = WinGetPS( hwndStatic);
   if (!hps)
      break;

   // calculate required height
   *pulWidth = 0;
   *pulHeight = 0;
   while (*pszText)
       {
                RECTL          rcl = { 0, 0, ulMaxWidth, 32767 };

       // simulate drawing one line
       ulChars = WinDrawText( hps, -1, pszText, &rcl, 0, 0,
                              DT_LEFT | DT_QUERYEXTENT | DT_WORDBREAK );
       *pulWidth    = MAX( *pulWidth, rcl.xRight - rcl.xLeft);
       *pulHeight  += rcl.yTop - rcl.yBottom;
       pszText     += ulChars;
       }

   // done
   fResult = TRUE;

   } while (FALSE);

// cleanup
if (hps) WinReleasePS( hps);
return fResult;
}

// - - - - - - - - - - - - - - - - - - - - - -

MRESULT EXPENTRY PageSubclassProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)

{
         PFNWP          pfnwpOrg;
         BOOL           fResult;
         BOOL           fIsWarp4;

         // expect structure BUBBLEHELPDATA at top of
         // data pointed to by ptr stored at QWL_USER
         // see pgdata.h
         PBUBBLEHELPDATA pbhd = (PBUBBLEHELPDATA)WinQueryWindowULong( hwnd, QWL_USER);


switch (msg)
   {
   case WM_CONTROLPOINTER:
      {
               HWND           hwndCtrl;
               CHAR           szClassName[ 10];
               CHAR           szMessage[ 2];

      // make sure we have our data
      if (!pbhd)
         break;

      // is bubble help active ?
      if (!pbhd->fShowHelp)
         break;

      // control already checked ?
      if (pbhd->ulResId == LONGFROMMP( mp1))
         break;
      pbhd->ulResId = LONGFROMMP( mp1);

      // if timer is already active, reset
      if (pbhd->usIdTimer)
         _stopHelp( hwnd, pbhd);

      // check class of control
      hwndCtrl = WinWindowFromID( hwnd, pbhd->ulResId);
      if (!WinIsWindowEnabled( hwndCtrl))
         break;

      // check class of control, only use (check)buttons and entryfields
      WinQueryClassName( hwndCtrl, sizeof( szClassName), szClassName);
      if ((strcmp( szClassName, "#3")) &&    // WC_BUTTON
          (strcmp( szClassName, "#5")))      // WC_STATIC
         break;

      // is help string available for this control anyway ?
      // search string with same ID
      if (!WinLoadString( CURRENTHAB, pbhd->hmodResource, pbhd->ulResId,
                          sizeof( szMessage), szMessage))
         break;

      // start timer with no timeout, if window already exists
      pbhd->usIdTimer = WinStartTimer( CURRENTHAB, hwnd,
                                       TIMERID_START,
                                       (WinIsWindow( CURRENTHAB, pbhd->hwndHelp)) ?
                                          0 : TIMER_START_TIMEOUT);
      }
      break;

   // - - - - - - - - - - - - - - - - - - - - - - - -

   case WM_TIMER:
      {

               HWND           hwndCtrl;
static         ULONG          ulFgColor = 0x000000;
static         ULONG          ulBgColor = 0xFFFFBB;
               CHAR           szFont[ 32];
               CHAR           szHelpText[ 256];


      // make sure we
      // - we have our data
      // - and a running timer
      //-  and the called timer is ours
      if ((!pbhd) || (!pbhd->usIdTimer) || (SHORT1FROMMP( mp1) != pbhd->usIdTimer))
         break;

      hwndCtrl = WinWindowFromID( hwnd, pbhd->ulResId);
      if (pbhd->fHelpActive)
         {

               SWP            swp;
               POINTL         aptlWindow[ 2];
               POINTL         ptl;

         // check if mouse ptr is still over window
         if (WinQueryWindowPos( hwndCtrl, &swp))
            {
            aptlWindow[ 0].x = swp.x;
            aptlWindow[ 0].y = swp.y;
            aptlWindow[ 1].x = swp.x + swp.cx;
            aptlWindow[ 1].y = swp.y + swp.cy;
            WinMapWindowPoints( hwnd, HWND_DESKTOP, aptlWindow, 2);
            WinQueryPointerPos( HWND_DESKTOP, &ptl);

            // mouse still over control: break;
            if ((ptl.x >= aptlWindow[ 0].x) &&
                (ptl.x <= aptlWindow[ 1].x) &&
                (ptl.y >= aptlWindow[ 0].y) &&
                (ptl.y <= aptlWindow[ 1].y))
               {
               // make sure we stay on top
               WinSetWindowPos( pbhd->hwndHelp, HWND_TOP,
                                0,0,0,0, SWP_ZORDER);
               break;
               }
            }

         // stop it
         _stopHelp( hwnd, pbhd);

         }
      else
         {
                  HPS            hps;
                  ULONG          ulFrameStyle = FCF_BORDER;
                  ULONG          ulTextStyle  = SS_TEXT | DT_LEFT | DT_TOP | DT_WORDBREAK;
                  SWP            swp;
                  POINTL         ptl;
                  POINTL         ptlBottom;

                  ULONG          ulWidth;
                  ULONG          ulHeight;
                  ULONG          ulLines;

         // load string
         WinLoadString( CURRENTHAB, pbhd->hmodResource, pbhd->ulResId, sizeof( szHelpText), szHelpText);

         // create window, if not yet there
         if (!pbhd->hwndHelp)
            {

            // create window
            pbhd->hwndHelp = WinCreateStdWindow( HWND_DESKTOP,
                                                 0,
                                                 &ulFrameStyle,
                                                 WC_STATIC,
                                                 "",
                                                 SS_TEXT,
                                                 NULLHANDLE,
                                                 -1,
                                                 &pbhd->hwndClient);

            pbhd->hwndText = WinCreateWindow( pbhd->hwndClient,
                                              WC_STATIC,
                                              "",
                                              SS_TEXT | DT_LEFT | DT_TOP | DT_WORDBREAK,
                                              0,0,0,0,
                                              pbhd->hwndClient,
                                              HWND_TOP,
                                              -1,
                                              NULL,
                                              NULL);

            BUBBLEDPRINTF(( "-> help 0x%08p client 0x%08p  text 0x%08p\n", pbhd->hwndHelp, pbhd->hwndClient, pbhd->hwndText));

            // set window color attributes
            WinSetPresParam( pbhd->hwndClient, PP_BACKGROUNDCOLOR, sizeof( ulBgColor), &ulBgColor);
            WinSetPresParam( pbhd->hwndText,   PP_BACKGROUNDCOLOR, sizeof( ulBgColor), &ulBgColor);
            WinSetPresParam( pbhd->hwndText,   PP_FOREGROUNDCOLOR, sizeof( ulFgColor), &ulFgColor);

            // determine font to use
            fIsWarp4 = IsWarp4();
            strcpy( szFont, WARP4_DIALOGFONT);
            if ((!fIsWarp4) && (!IsfontAvailable( hwnd, szFont)))
               strcpy( szFont, WARP3_DIALOGFONT);


            // set font attribute for all windows
            _setFont( pbhd->hwndHelp,   szFont, "help");
            _setFont( pbhd->hwndClient, szFont, "client");
            _setFont( pbhd->hwndText,   szFont, "text");
         }

         // - determine the size required
         //   - use a given percentage of dialog width as maximum
         //     width of bubble help
         if (!WinQueryWindowPos( hwnd, &swp))
            break;
         if (!_getTextDimensions( pbhd->hwndText, &ulWidth, &ulHeight,
                                  swp.cx * BUBBLE_WIDTH_PERCENT / 100,
                                  szHelpText))
            break;

         // move and show window
         WinQueryPointerPos( HWND_DESKTOP, &ptl);
         WinQueryWindowPos( hwndCtrl, &swp);
         ptlBottom.x = swp.x;
         ptlBottom.y = swp.y;
         WinMapWindowPoints( hwnd, HWND_DESKTOP, &ptlBottom, 1);

         fResult = WinSetWindowPos( pbhd->hwndHelp, HWND_TOP,
                                    ptl.x, ptlBottom.y - ulHeight - (2 * BUBBLE_MARGIN) - 2,
                                    ulWidth + (3 * BUBBLE_MARGIN), ulHeight + (2 * BUBBLE_MARGIN),
                                    SWP_SIZE | SWP_MOVE | SWP_SHOW | SWP_ZORDER);

         // set string
         WinSetWindowText( pbhd->hwndText, szHelpText);

         // let some margin for inner text window,
         // taking one pel border of frame into account
         fResult = WinSetWindowPos( pbhd->hwndText, HWND_TOP,
                                    BUBBLE_MARGIN, BUBBLE_MARGIN,
                                    ulWidth,
                                    ulHeight,
                                    SWP_SIZE | SWP_MOVE | SWP_SHOW | SWP_ZORDER);

         // start timer for stopping it later
         WinStopTimer( CURRENTHAB, hwnd, pbhd->usIdTimer);
         pbhd->usIdTimer = WinStartTimer( CURRENTHAB, hwnd, TIMERID_STOP, TIMER_STOP_TIMEOUT);
         pbhd->fHelpActive = TRUE;
         }
      }
      break;

   // - - - - - - - - - - - - - - - - - - - - - - - -

   case WM_DESTROY:
      if (pbhd)
         {
         if (pbhd->usIdTimer)
            {
            WinStopTimer( CURRENTHAB, hwnd, pbhd->usIdTimer);
            pbhd->usIdTimer = 0;
            }

         if (pbhd->hwndHelp)
            {
            WinDestroyWindow( pbhd->hwndText);
            WinDestroyWindow( pbhd->hwndClient);
            WinDestroyWindow( pbhd->hwndHelp);
            pbhd->hwndText   = NULLHANDLE;
            pbhd->hwndClient = NULLHANDLE;
            pbhd->hwndHelp   = NULLHANDLE;
            }
         }

      break;

   // ---------------------------------------------------------------

   case WM_SYSCOMMAND:
      if (LONGFROMMP( mp1) == SC_CLOSE)
         WinPostMsg( hwnd, WM_QUIT, 0, 0);
      break;

   }

// use default proc, if not yet initialized
// DPRINTF(( "sublcass org window ptr %s\n", (pbhd) ? "org" : "WinDefDlgProc"));
pfnwpOrg = (pbhd) ? pbhd->pfnwpDialog : &WinDefDlgProc;
return pfnwpOrg( hwnd, msg, mp1, mp2);
}

#endif


// ############################################################################

// --------------------------------------------------------------------------

BOOL InitializeBubbleHelp( HWND hwnd, PBUBBLEHELPDATA pbhd, PHWND phwndBubbleHelp)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         FRAMECDATA     fcdata;

         HWND           hwndBubbleHelp = NULLHANDLE;
         HWND           hwndClient = NULLHANDLE;
         HWND           hwndText = NULLHANDLE;
         HWND           hwndShadowClient;

         PBUBBLEHELPWINDOWDATA pbhwd = NULL;

         ULONG          ulFgColorType;
         ULONG          ulBgColorType;
         PSZ            pszFont;

static   PSZ            pszClientWindowClass = "BubbleHelpClientClass";
static   PSZ            pszShadowClientWindowClass = "BubbleHelpShadowClientClass";

do
   {
   // check parms
   if ((!WinIsWindow( CURRENTHAB, hwnd)) ||
       (!phwndBubbleHelp))
      break;

   // init targets
   *phwndBubbleHelp = NULLHANDLE;

   // get window memory
   pbhwd = malloc( sizeof( BUBBLEHELPWINDOWDATA));
   if (!pbhwd)
      break;
   memset( pbhwd, 0, sizeof( BUBBLEHELPWINDOWDATA));
   pbhwd->cbSize = sizeof( BUBBLEHELPWINDOWDATA);
   pbhwd->hwnd   = hwnd;

   // get memory for help text
   pbhwd->ulMaxTextLen   = 256;
   pbhwd->pszText = malloc( pbhwd->ulMaxTextLen);
   if (!pbhwd->pszText)
      break;
   memset( pbhwd->pszText, 0, pbhwd->ulMaxTextLen);


   // --------------------------------------------------

   // set details data of request or use default values
   if (pbhd)
      memcpy( &pbhwd->bhd, pbhd, sizeof( BUBBLEHELPDATA));
   else
      {
      pbhwd->bhd.cbSize         = sizeof( BUBBLEHELPDATA);

      pbhwd->bhd.flStyle        = BHELP_STYLE_HCENTER | BHELP_STYLE_VBOTTOM;

      pbhwd->bhd.ptlOffset.x    = 0;
      pbhwd->bhd.ptlOffset.y    = 28;

      pbhwd->bhd.ulFgColor      = CLR_BLACK;
      pbhwd->bhd.ulBgColor      = CLR_WHITE;
      pbhwd->bhd.ulBorderColor  = CLR_BLACK;

      strcpy( pbhwd->bhd.szFont, "9.WarpSans");

      pbhwd->bhd.ulTextXMargin     = 6;
      pbhwd->bhd.ulTextYMargin     = 3;

      pbhwd->bhd.ulStartTimeout    = 1000;
      pbhwd->bhd.ulStopTimeout     = 100;

      pbhwd->bhd.flShadowStyle     = BHSHADOW_STYLE_RECTL;
      pbhwd->bhd.ulShadowColor     = CLR_BLACK;
      pbhwd->bhd.ulShadowPattern   = PATSYM_HALFTONE;

      pbhwd->bhd.ptlShadowOffset.x = 10;
      pbhwd->bhd.ptlShadowOffset.y = -13;
      }

   // --------------------------------------------------

   // create class for client
   if (!WinRegisterClass( CURRENTHAB, pszClientWindowClass, _bubbbleHelpWindowProc, 0, sizeof( PVOID)))
      break;

   // create windows
   memset( &fcdata, 0, sizeof( FRAMECDATA));
   fcdata.cb            = sizeof( FRAMECDATA);
   fcdata.flCreateFlags = FCF_NOBYTEALIGN;
   fcdata.idResources   = 0;

   hwndBubbleHelp = WinCreateWindow( HWND_DESKTOP, WC_FRAME, "", WS_VISIBLE,
                                     0, 0, 0, 0, hwnd, HWND_TOP, -1,
                                     &fcdata, NULL);
   if (!hwndBubbleHelp)
      break;

   hwndClient = WinCreateWindow( hwndBubbleHelp, pszClientWindowClass, "", WS_VISIBLE,
                                 0, 0, 0, 0, hwndBubbleHelp, HWND_TOP, FID_CLIENT, pbhwd, NULL);
   if (!hwndClient)
      break;

   // create text window
   hwndText = WinCreateWindow( hwndClient, WC_STATIC, "", SS_TEXT | DT_LEFT | DT_TOP | DT_WORDBREAK,
                               0, 0, 0, 0, hwndClient, HWND_TOP, FID_BUBBLETEXT, NULL, NULL);
   if (!hwndText)
      break;

   // set fonts of all windows
   pszFont = pbhwd->bhd.szFont;
   WinSetPresParam( hwndBubbleHelp, PP_FONTNAMESIZE, strlen( pszFont) + 1, pszFont);
   WinSetPresParam( hwndClient,     PP_FONTNAMESIZE, strlen( pszFont) + 1, pszFont);
   WinSetPresParam( hwndText,       PP_FONTNAMESIZE, strlen( pszFont) + 1, pszFont);

   // set window color attributes
   if (pbhwd->bhd.flStyle & BHELP_STYLE_RGBCOLOR)
      {
      ulBgColorType = PP_BACKGROUNDCOLOR;
      ulFgColorType = PP_FOREGROUNDCOLOR;
      }
   else
      {
      ulBgColorType = PP_BACKGROUNDCOLORINDEX;
      ulFgColorType = PP_FOREGROUNDCOLORINDEX;
      }

   WinSetPresParam( hwndClient, ulBgColorType, sizeof( ULONG), &pbhwd->bhd.ulBgColor);
   WinSetPresParam( hwndText,   ulBgColorType, sizeof( ULONG), &pbhwd->bhd.ulBgColor);
   WinSetPresParam( hwndText,   ulFgColorType, sizeof( ULONG), &pbhwd->bhd.ulFgColor);

   // --------------------------------------------------

   // create shadow frame
   if (pbhwd->bhd.flShadowStyle & BHSHADOW_STYLE__MASK)
      {

      if (!WinRegisterClass( CURRENTHAB, pszShadowClientWindowClass, _shadowWindowProc, 0, sizeof( PVOID)))
         break;

      // create windows
      memset( &fcdata, 0, sizeof( FRAMECDATA));
      fcdata.cb            = sizeof( FRAMECDATA);
      fcdata.flCreateFlags = FCF_NOBYTEALIGN;
      fcdata.idResources   = 0;

      pbhwd->hwndShadowFrame = WinCreateWindow( HWND_DESKTOP, WC_FRAME, "", WS_VISIBLE,
                                                0, 0, 0, 0, hwnd, HWND_TOP, -1,
                                                &fcdata, NULL);
      if (!pbhwd->hwndShadowFrame)
         break;

      hwndShadowClient = WinCreateWindow( pbhwd->hwndShadowFrame, pszShadowClientWindowClass,
                                          "", WS_VISIBLE, 0, 0, 0, 0,
                                          pbhwd->hwndShadowFrame, HWND_TOP, FID_CLIENT,
                                          pbhwd, NULL);
      if (!hwndShadowClient)
         break;
      }

   // --------------------------------------------------


   // successfully done
   fResult = TRUE;
   *phwndBubbleHelp = hwndBubbleHelp;

   } while (FALSE);

// cleanup
if (!fResult)
   {
   if (pbhwd)
      {
      if (pbhwd->pszText) free( pbhwd->pszText);
      free( pbhwd);
      }
   if (hwndText)       WinDestroyWindow( hwndText);
   if (hwndClient)     WinDestroyWindow( hwndClient);
   if (hwndBubbleHelp) WinDestroyWindow( hwndBubbleHelp);
   }

return fResult;
}

// --------------------------------------------------------------------------

BOOL TerminateBubbleHelp( HWND hwndBubbleHelp)
{
         BOOL           fResult = FALSE;

do
   {
   // check parm
   if (!WinIsWindow( CURRENTHAB, hwndBubbleHelp))
      break;

   WinDestroyWindow( hwndBubbleHelp);

   // successfully done
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL ActivateBubbleHelp( HWND hwndBubbleHelp)
{
return (BOOL) WinSendMsg( hwndBubbleHelp, BHM_ACTIVATEBHELP, 0, 0);
}

// --------------------------------------------------------------------------

BOOL DeactivateBubbleHelp( HWND hwndBubbleHelp)
{
return (BOOL) WinSendMsg( hwndBubbleHelp, BHM_DEACTIVATEBHELP, 0, 0);
}

// --------------------------------------------------------------------------

BOOL UpdateBubbleHelp( HWND hwndBubbleHelp, PSZ pszText)
{
if (!pszText)
   return FALSE;
else
   return (BOOL) WinSendMsg( hwndBubbleHelp, BHM_UDATEBHELP, MPFROMP( pszText), 0);
}

