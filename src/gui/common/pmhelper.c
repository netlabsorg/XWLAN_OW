/*****************Module Header *******************************
*
* Module Name: pmhelper.c
*
* Wireless LAN Monitor GUI library PM helper module
*
* Copyright (c) WLan Project 2003
*
* $Id: pmhelper.c,v 1.2 2005-01-23 15:22:01 cla Exp $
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
#define INCL_GPI
#define INCL_ERRORS
#include <os2.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INCL_WTK
#include <wtk.h>

#include "common.h"
#include "macros.h"

typedef struct _NOTEBOOKDATA {
         HWND           hwndFrame;
         HWND           hwndNotebook;
         HPOINTER       hptrSysIcon;
         PNOTEBOOKINFO pni;
} NOTEBOOKDATA, *PNOTEBOOKDATA;

typedef struct _NOTEBOOKPAGEDATA {
         ULONG          ulPageIndex;
         HWND           hwndFrame;
         HWND           hwndNotebook;
         PNOTEBOOKINFO  pni;
         PNOTEBOOKPAGEINFO pnpi;
} NOTEBOOKPAGEDATA, *PNOTEBOOKPAGEDATA;

#define __MODULE__ "pmhelper"

// ---------------------------------------------------------------------

BOOL PmhToggleDialogBorder( HWND hwnd)
{
         ULONG          ulWindowStyle;
         BOOL           fBorder;

#define  ANYBORDER      (FS_BORDER | FS_DLGBORDER | FS_SIZEBORDER)

ulWindowStyle = WinQueryWindowULong( hwnd, QWL_STYLE);

fBorder = ( ulWindowStyle & ANYBORDER);

ulWindowStyle &= ~ANYBORDER;
ulWindowStyle |= (fBorder) ? 0 : FS_BORDER;
WinSetWindowULong( hwnd, QWL_STYLE, ulWindowStyle);
WinSendMsg( hwnd, WM_UPDATEFRAME, MPFROMLONG( ANYBORDER), 0);

// WinSendMsg( hwnd, WM_USER_NEWSIZE, 0, 0);
WinInvalidateRect( WinWindowFromID( hwnd, FID_CLIENT), NULL, FALSE);

return !fBorder;
}

// ---------------------------------------------------------------------

BOOL PmhShowTasklistEntry( HWND hwndFrame, BOOL fShow)
{
         APIRET         rc = NO_ERROR;
         HSWITCH        hswitch;
         SWCNTRL        swctl;

do
   {
   // get switch entry handle
   hswitch = WinQuerySwitchHandle( hwndFrame, 0);
   if (!hswitch)
      break;

   // query details
   rc = WinQuerySwitchEntry( hswitch, &swctl);
   if (rc != NO_ERROR)
      break;

   // change visibility
   swctl.uchVisibility = (fShow) ? SWL_VISIBLE : SWL_INVISIBLE;
   rc = WinChangeSwitchEntry( hswitch, &swctl);

   } while (FALSE);

return (rc == NO_ERROR);
}

// ---------------------------------------------------------------------

BOOL PmhIsTasklistEntryVisible( HWND hwndFrame)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         HSWITCH        hswitch;
         SWCNTRL        swctl;


do
   {
   // get switch entry handle
   hswitch = WinQuerySwitchHandle( hwndFrame, 0);
   if (!hswitch)
      break;

   // query details
   rc = WinQuerySwitchEntry( hswitch, &swctl);
   if (rc != NO_ERROR)
      break;

   // change visibility
   fResult = ((swctl.uchVisibility &  SWL_VISIBLE) > 0);

   } while (FALSE);

return fResult;
}

// ---------------------------------------------------------------------

BOOL PmhDestroyTasklistEntry( HWND hwndFrame)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         HSWITCH        hswitch;

do
   {
   // get switch entry handle
   hswitch = WinQuerySwitchHandle( hwndFrame, 0);
   if (!hswitch)
      break;

   rc = WinRemoveSwitchEntry( hswitch);

   } while (FALSE);

return (rc == NO_ERROR);
}

// ---------------------------------------------------------------------

BOOL PmhKeepFrameOnScreen( HWND hwndFrame)
{
         BOOL           fResult = TRUE;
         SWP            swpOld;
         SWP            swp;
         LONG           lScreenX, lScreenY;

do
   {
   // act if any part of the frame does not fit onto desktop
   WinQueryWindowPos( hwndFrame, &swp);
   memcpy( &swpOld, &swp, sizeof( swp));

   lScreenX = WinQuerySysValue( HWND_DESKTOP, SV_CXSCREEN);
   lScreenY = WinQuerySysValue( HWND_DESKTOP, SV_CYSCREEN);
   if (swp.x < 0) swp.x = 0;
   if (swp.y < 0) swp.y = 0;
   if (swp.x + swp.cx > lScreenX) swp.x = lScreenX - swp.cx;
   if (swp.y + swp.cy > lScreenY) swp.y = lScreenY - swp.cy;

   if (memcmp( &swpOld, &swp, sizeof( swp)))
      WinSetMultWindowPos( CURRENTHAB, &swp, 1);

   } while (FALSE);

return fResult;
}

// ---------------------------------------------------------------------

BOOL PmhWriteStringToWindow( HWND hwnd, ULONG ulFgColor, ULONG ulBgColor, PSZ pszString)
{
         BOOL           fResult = TRUE;
         HPS            hps = NULLHANDLE;
         RECTL          rcl;

do
   {

   // set color table to RGB and apply colors
   hps = WinBeginPaint( hwnd, NULLHANDLE, NULL);
   GpiCreateLogColorTable( hps, 0, LCOLF_RGB, 0, 0, NULL);
   GpiSetBackColor( hps, ulBgColor);
   GpiSetColor( hps, ulFgColor);

   WinQueryWindowRect( hwnd, &rcl);        // exclusive
   WinFillRect( hps, &rcl, ulBgColor);

   // draw string
   WinDrawText( hps, strlen( pszString), pszString, &rcl, ulFgColor, ulBgColor,
                DT_CENTER | DT_VCENTER);

   fResult = TRUE;

   } while (FALSE);

// cleanup
if (hps) WinEndPaint( hps);
return fResult;
}

// ---------------------------------------------------------------------

BOOL PmhSizeWindowToString( HWND hwnd, PSZ pszString)
{
         BOOL           fResult = TRUE;
         HPS            hps;
         SWP            swp;
         FONTMETRICS    fm;
         PPOINTL        paptl = NULL;
         PPOINTL        pptlLast;

         ULONG          ulHorzMargin;
         ULONG          ulVertMargin = 1;
         ULONG          ulCharHeight = 3;

do
   {
   // check parms
   if (!pszString)
      break;

   // get memory
   paptl = malloc( sizeof( POINTL) * (strlen( pszString) + 1));
   if (!paptl)
      break;

   // get pres. space
   hps = WinGetPS( hwnd);
   if (!hps)
      break;

   // get character height
   GpiQueryFontMetrics( hps, sizeof( fm), &fm);
   ulCharHeight = fm.lMaxBaselineExt; // fm.lMaxDescender

   // test draw the string to get max width
   if (!GpiQueryCharStringPos( hps, 0L, strlen( pszString), pszString, NULL, paptl))
      break;
   pptlLast  = paptl + strlen( pszString);

   // start position of non-centered string would be:
   // x = ulHorzMargin;
   // y = fm.lMaxDescender;

   // determine start pos
   WinQueryWindowPos( hwnd, &swp);

   // resize window if necessary
   WinSetWindowPos( HWNDFRAME, HWND_TOP,
                    0, 0,
                    pptlLast->x  + 2 * ulHorzMargin + 2,
                    ulCharHeight + 2 * ulVertMargin, // ## todo: calc correct values for margins !
                    SWP_SIZE);
   fResult = TRUE;

   } while (FALSE);

// cleanup
if (paptl) free( paptl);
if (hps) WinReleasePS( hps);
if (fResult) WinInvalidateRect( hwnd, NULL, FALSE);
return fResult;
}

// --------------------------------------------------------------------------

ULONG PmhGetStringDrawLen( HPS hps, PSZ pszString)
{
         ULONG          ulStrLen;
         PPOINTL        paptl = NULL;
         PPOINTL        pptlLast;

do
   {
   // get memory
   paptl = malloc( sizeof( POINTL) * (strlen( pszString) + 1));
   if (!paptl)
      break;

   // test draw the string to get max width
   if (!GpiQueryCharStringPos( hps, 0L, strlen( pszString), pszString, NULL, paptl))
      break;
   pptlLast  = paptl + strlen( pszString);


   ulStrLen = pptlLast->x;

   } while (FALSE);


// cleanup
if (paptl) free( paptl);
return ulStrLen;
}


