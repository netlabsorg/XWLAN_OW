/*****************Module Header *******************************
*
* Module Name: wlframe.c
*
* Wireless LAN Monitor utility frame module
*
* Copyright (c) WLan Project 2003
*
* $Id: wlframe.c,v 1.1 2004-06-21 20:39:37 warped Exp $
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

// headers of this dir
#include "module.h"
#include "wlframe.h"
#include "wlclient.h"
#include "wlanstat.rch"

// headers of common gui lib
#include <common.h>

#define __MODULE__ __APPNAME__
#include "macros.h"

static   PSZ            pszClientWindowClass = "WLanStatus";

// ---------------------------------------------------------------------

static MRESULT EXPENTRY _frameWindowProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{

         PCLIENTDATA    pcd = (PVOID) WinQueryWindowULong( WinWindowFromID( hwnd, FID_CLIENT), QWL_USER);
static   PFNWP          pfnFrameProc = NULL;

if (!pfnFrameProc)
   {
            CLASSINFO      ci;
   WinQueryClassInfo( hwnd, WC_FRAME, &ci);
   pfnFrameProc = ci.pfnWindowProc;
   }

if (!pcd)
   return 0;

switch (msg)
   {
   case WM_WINDOWPOSCHANGED:
      {
               PSWP           pswpNew = PVOIDFROMMP( mp1);

      if (!pcd->fWindowInitialized)
         break;

      if ((pcd) && (!(pswpNew->fl & (SWP_MINIMIZE | SWP_MAXIMIZE))))
         {
         memcpy( &pcd->wd.swp, pswpNew, sizeof( SWP));
         // dont save here, this occurs to often !
         }

      // let window be redrawn anyway - will also reset window pos
      WinInvalidateRect( WinWindowFromID( hwnd, FID_CLIENT), NULL, FALSE);
      }
      break;

   }

return pfnFrameProc( hwnd, msg, mp1, mp2);
}


// -----------------------------------------------------

APIRET ExecuteFrame( PSZ pszDriverName)
{

         APIRET         rc         = NO_ERROR;
         HAB            hab        = CURRENTHAB;
         HWND           hwndFrame  = NULLHANDLE;
         HWND           hwndClient = NULLHANDLE;
         QMSG           qmsg;

         CHAR           szMessage[ 128];
         FRAMECDATA     fcdata;
         SWCNTRL        sc;
         CLIENTDATA     cd;
         DRIVERREVDATA  drd;

do
   {
// // load NLS module
// cd.hmodResource = PkgLoadLanguageModule();
   // create frame and client area
   memset( &fcdata, 0, sizeof( fcdata));
   fcdata.cb            = sizeof( fcdata);
   fcdata.flCreateFlags = FCF_TASKLIST | FCF_NOBYTEALIGN | FCF_ACCELTABLE | FCF_BORDER;
   fcdata.idResources   = IDRES_FRAME;

   hwndFrame = WinCreateWindow( HWND_DESKTOP, WC_FRAME, __PROGNAME__, WS_VISIBLE,
                                0, 0, 0, 0, HWND_DESKTOP, HWND_TOP, IDRES_FRAME,
                                &fcdata, NULL);
   if (!hwndFrame)
      {
      SHOWFATALERROR( HWND_DESKTOP, "Cannot create frame window!");
      break;
      }

   if (!WinRegisterClass( hab, pszClientWindowClass, ClientDlgProc, 0, sizeof( PVOID)))
      {
      SHOWFATALERROR( HWND_DESKTOP, "Cannot register PM class!");
      break;
      }
   memset( &cd, 0, sizeof( cd));
   hwndClient = WinCreateWindow( hwndFrame, pszClientWindowClass, "", WS_VISIBLE,
                                 0, 0, 0, 0, hwndFrame, HWND_TOP, FID_CLIENT, &cd, NULL);
   if (!hwndClient)
      {
      sprintf( szMessage, "Cannot create application window! (rc=%u/0x%08x)", rc, rc);
      SHOWFATALERROR( HWND_DESKTOP, szMessage);
      break;
      }

   // make sure to keep track of window pos changes
   WinSubclassWindow( hwndFrame, _frameWindowProc);


   // let window run
   while (WinGetMsg( hab, &qmsg, NULLHANDLE, 0, 0))
      {
      WinDispatchMsg(hab, &qmsg);
      }


   } while ( FALSE);

// cleanup
if (hwndFrame) PmhDestroyTasklistEntry( hwndFrame);
if (hwndClient) WinDestroyWindow( hwndClient);
if (hwndFrame) WinDestroyWindow( hwndFrame);
WLanCloseDriver( cd.hfileDriver);
return rc;
}

