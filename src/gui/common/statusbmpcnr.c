/****************************** Module Header *******************************
*
* Module Name: statusbmpcnr.c
*
* Wireless LAN Monitor GUI library status bitmap container module
*
* Copyright (c) WLan Project 2003
*
* $Id: statusbmpcnr.c,v 1.18 2005-02-01 22:01:18 cla Exp $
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

#define INCL_ERRORS
#define INCL_DOS
#define INCL_WIN
#define INCL_GPI
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define AB_LOG  0
#include "ab_log.h"

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DIALOG
#include <trcapi.h>

// test conditions
#define DEBUG_DRAWCURSOR 0

#define INCL_WTK
#include <wtk.h>

#include <common.h>
#include "abtrace.h"

#define __MODULE__ __APPNAME__ " Status Bitmap Container"             // macros
#include "macros.h"

typedef struct _STATBMPDLG {
   // parameter part
   HMODULE        hmodResource;
   HPOINTER       hptrSysIcon;
   PSZ            pszHelpLibrary;
   PSZ            pszNewResource;
   PSTATUSBITMAPFILELIST psbflOriginal;
   PSTATUSBITMAPFILELIST psbflCurrent;
   PSTATUSBITMAPFILELIST psbflNew;
   // control part
   BOOL           fScrollActive;
   HACCEL         haccel;
} STATBMPDLG, *PSTATBMPDLG;

typedef struct _BMPRECORDCORE
   {
         RECORDCORE     rec;
         HBITMAP        hbmp16;
         HBITMAP        hbmp20;
         PSZ            pszDescription;
         PSZ            pszFile;
         CHAR           szNewFile[ _MAX_PATH];
   } BMPRECORDCORE, *PBMPRECORDCORE;

#define CNR_COLUMNS_COUNT 4

static   PSZ            apszBitmapName[] = STATUS_BITMAP_NAMELIST;
#define STATUS_NAMECOUNT   (sizeof( apszBitmapName) / sizeof( PSZ))

static   CHAR           aszDescription[ STATUS_NAMECOUNT][ 256];
static   CHAR           aszDetailsTitle[ CNR_COLUMNS_COUNT][ 256];
static   CHAR           srResourceBuiltIn[ 256];


// undefined symbol, search pmref for it
#define CMA_DATAWIDTH 0x200
#define QUERYCNRCOLWIDTH(i,pcfi)                 \
 ((LONG) WinSendMsg( WinWindowFromID( hwnd, i),  \
                     CM_QUERYDETAILFIELDINFO,    \
                     MPFROMP( pcfi),             \
                     MPFROMLONG( CMA_DATAWIDTH)) * 1.4);

// check style from RECORDCORE
#define RECORDATTR_SELECTED (pbrec->rec.flRecordAttr & CRA_SELECTED)
#define RECORDATTR_CURSORED (pbrec->rec.flRecordAttr & CRA_CURSORED)

// --------------------------------------------------------------------------

static VOID _deInitializeBitmapContainer( HWND hwnd, HMODULE hmodResource, ULONG ulCnrId)
{

         PBMPRECORDCORE pbrec;

// query first record
pbrec = (PBMPRECORDCORE) WinSendDlgItemMsg( hwnd, ulCnrId,
                                            CM_QUERYRECORD, 0,
                                            MPFROM2SHORT( CMA_FIRST, CMA_ITEMORDER));
// delete all loaded bitmaps
while (pbrec)
   {
   if (pbrec->hbmp16) GpiDeleteBitmap( pbrec->hbmp16);
   if (pbrec->hbmp20) GpiDeleteBitmap( pbrec->hbmp20);
   pbrec = (PBMPRECORDCORE) pbrec->rec.preccNextRecord;
   }

// remove all records from the container
WinSendDlgItemMsg( hwnd, ulCnrId, CM_REMOVERECORD, 0, MPFROM2SHORT( 0, CMA_FREE));

// remove details field info
WinSendDlgItemMsg( hwnd, ulCnrId, CM_REMOVEDETAILFIELDINFO, 0, MPFROM2SHORT( 0, CMA_FREE));

return;
}

// --------------------------------------------------------------------------

static BOOL _initializeBitmapContainer( HWND hwnd, HMODULE hmodResource,
                                              ULONG ulCnrId, PSTATUSBITMAPFILELIST psbfl,
                                              PSZ pszNewResource, PSTATUSBITMAPFILELIST psbflSource)
{
         BOOL           fResult = FALSE;
         APIRET         rc;
         HWND           hwndCnr = WinWindowFromID( hwnd, ulCnrId);
         HPS            hps     = NULLHANDLE;
         ULONG          i;


         PSZ            pszBitmapFile;
         PSZ            pszBitmapFileSource;
         ULONG          ulActualColumnCount = (pszNewResource) ? CNR_COLUMNS_COUNT - 1 : CNR_COLUMNS_COUNT;

         PRECORDCORE    prec;
         PBMPRECORDCORE pbrec;

         RECORDINSERT   recinsert;
         PFIELDINFO     pfi, pfiFirst, pfiLast;
         PFIELDINFO     pfi16pixel, pfi20pixel;
         FIELDINFOINSERT fii;
         CNRINFO        cnri;

do
   {
   // check parms
   if (!hwndCnr)
      break;

   // avoid flickering
   ENABLEWINDOWUPDATE( hwnd, ulCnrId, FALSE);

   // remove all items
   _deInitializeBitmapContainer( hwnd, hmodResource, ulCnrId);

   // get presentation space
   hps = WinGetPS( hwnd);
   if (!hps)
      break;

   // load description strings
   for (i = 0; i < STATUS_NAMECOUNT; i++)
      {
      LOADSTRING( hmodResource, IDSTR_STATUSBITMAP_CONNNONE + i, aszDescription[ i]);
      }

   // load titles
   for (i = 0; i < CNR_COLUMNS_COUNT; i++)
      {
      LOADSTRING( hmodResource, IDSTR_TITLE_16PIXEL + i, aszDetailsTitle[ i]);
      }

   // load default values
   LOADSTRING( hmodResource, IDSTR_DEFAULTSOURCE, srResourceBuiltIn);

   // get memory for container records
   prec = (PRECORDCORE)WinSendMsg( hwndCnr,
                                   CM_ALLOCRECORD,
                                   MPFROMLONG( RECORD_EXTRAMEMORY( BMPRECORDCORE)),
                                   MPFROMLONG( STATUS_NAMECOUNT));
   if (!prec)
      break;

   // setup record data
   for (i = 0, pbrec = (PBMPRECORDCORE) prec, pszBitmapFile = (psbfl) ? (PSZ)psbfl : "";
        i < STATUS_NAMECOUNT;
        i++, pbrec = (PBMPRECORDCORE) pbrec->rec.preccNextRecord,
        pszBitmapFile = (psbfl) ? (pszBitmapFile + _MAX_PATH) : "")
      {
      // everything readonly
      pbrec->rec.flRecordAttr      = CRA_RECORDREADONLY;

      // provide the data
      pbrec->pszDescription = aszDescription[ i];
      pbrec->pszFile        = pszBitmapFile;

      // use file of new resource, if directory is given
      if (pszNewResource)
         {
         rc = StatusGetBitmapFilename( apszBitmapName[ i], pszNewResource,
                                       pbrec->szNewFile, sizeof( pbrec->szNewFile));
         if (rc == NO_ERROR)
            pbrec->pszFile = pbrec->szNewFile;
         }

      // load the bitmaps, either stored ones ...
      if (!LoadAllSignalBitmaps( apszBitmapName[ i], hmodResource, pbrec->pszFile,
                                 &pbrec->hbmp16, &pbrec->hbmp20, TRUE))
         if (!pszNewResource)
            {
            // or default ones for "current" set
            LoadAllSignalBitmaps( apszBitmapName[ i], hmodResource, NULL,
                                  &pbrec->hbmp16, &pbrec->hbmp20, TRUE);

            // show that we loaded the internal bitmap
            pbrec->pszFile = 0;
            *pszBitmapFile = 0;
            }

      // for the "current images container" adjust the filename
      if ((!pszNewResource) && (!*pbrec->pszFile))
         pbrec->pszFile = srResourceBuiltIn;

      // when no bitmap was loaded ...
      if ((!pbrec->hbmp16) && (!pbrec->hbmp20))
         {
         // ... show no filename
         pbrec->pszFile = "";

         if (pszNewResource)
            // ... wipe out the entry in the status bitmap file list
            *pszBitmapFile = 0;
         }

      // in "new" container set selected on by default
      // if filename is not equal to active one
      if ((pszNewResource) && (psbflSource))
         {
         pszBitmapFileSource = (PSZ)psbflSource + (i * _MAX_PATH);

         if ((!pbrec->pszFile)  ||
             (!*pbrec->pszFile) ||
             (stricmp( pbrec->pszFile, pszBitmapFileSource)))
            pbrec->rec.flRecordAttr |= CRA_SELECTED;
         }

      } // for (i = 0, pbrec = (PBMPRECORDCORE) prec, pszBitmapFile = (PSZ)psbfl; ...


   // pass records to container
   recinsert.cb                 = sizeof( RECORDINSERT);
   recinsert.pRecordOrder       = (PVOID) CMA_END;
   recinsert.pRecordParent      = NULL;
   recinsert.fInvalidateRecord  = TRUE;
   recinsert.zOrder             = CMA_TOP;
   recinsert.cRecordsInsert     = STATUS_NAMECOUNT;
   if (!WinSendMsg( hwndCnr,
                    CM_INSERTRECORD,
                    MPFROMP( prec),
                    MPFROMP( &recinsert)))
      break;

   // confiure details view
   // get memory
   if ((pfi = WinSendMsg( hwndCnr,
                          CM_ALLOCDETAILFIELDINFO,
                          MPFROMLONG( ulActualColumnCount),
                          0L)) == NULL)
      break;

   pfiFirst = pfi;  // keep pointer to first structure

   // 16 pixel bitmap
   pfi->flData     = CFA_BITMAPORICON | CFA_CENTER | CFA_HORZSEPARATOR | CFA_SEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 0];
   pfi->offStruct  = FIELDOFFSET( BMPRECORDCORE, hbmp16);
   pfi->cxWidth    = 0;

   pfi16pixel      = pfi;

   // 20 pixel icon
   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_BITMAPORICON | CFA_CENTER | CFA_HORZSEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 1];
   pfi->offStruct  = FIELDOFFSET( BMPRECORDCORE, hbmp20);
   pfi->cxWidth    = 0;

   pfi20pixel      = pfi;
   pfiLast         = pfi;

   // include description only in container with "current stats images"
   // not for the one with the new files
   if (!pszNewResource)
      {
      // description
      pfi             = pfi->pNextFieldInfo;
      pfi->flData     = CFA_STRING | CFA_HORZSEPARATOR | CFA_SEPARATOR;
      pfi->flTitle    = CFA_CENTER | CFA_FITITLEREADONLY;
      pfi->pTitleData = aszDetailsTitle[ 2];
      pfi->offStruct  = FIELDOFFSET( BMPRECORDCORE, pszDescription);
      pfi->cxWidth    = 0;
      }


   // resource file
   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_STRING | CFA_HORZSEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 3];
   pfi->offStruct  = FIELDOFFSET( BMPRECORDCORE, pszFile);
   pfi->cxWidth    = 0;

   // send info to container
   memset (&fii, 0, sizeof (FIELDINFOINSERT));
   fii.cb                   = sizeof (FIELDINFOINSERT);
   fii.pFieldInfoOrder      = (PFIELDINFO) CMA_END;
   fii.cFieldInfoInsert     = (SHORT) ulActualColumnCount;
   fii.fInvalidateFieldInfo = TRUE;

   if (WinSendMsg( hwndCnr,
                   CM_INSERTDETAILFIELDINFO,
                   MPFROMP (pfiFirst),
                   MPFROMP (&fii)) != (MRESULT) ulActualColumnCount)
      break;

   // get container info attributes
   if ((ULONG) WinSendMsg( hwndCnr,
                           CM_QUERYCNRINFO,
                           MPFROMP (&cnri),
                           MPFROMLONG (sizeof( CNRINFO))) != sizeof (CNRINFO))
      break;

   // set new container info attributes
   cnri.flWindowAttr      = CA_DRAWICON | CA_DETAILSVIEWTITLES | CA_OWNERDRAW | CV_DETAIL;
   cnri.slBitmapOrIcon.cx = 20;  // maximum size is 20 pels
   cnri.slBitmapOrIcon.cy = 20;
   cnri.xVertSplitbar     = (PmhGetStringDrawLen( hps, aszDetailsTitle[ 0]) +
                             PmhGetStringDrawLen( hps, aszDetailsTitle[ 1])) + 45;
   cnri.pFieldInfoLast    = pfiLast;
   if (!WinSendMsg( hwndCnr,
                    CM_SETCNRINFO,
                    MPFROMP (&cnri),
                    MPFROMLONG (CMA_FLWINDOWATTR   |
                                CMA_SLBITMAPORICON |
                                CMA_XVERTSPLITBAR  |
                                CMA_PFIELDINFOLAST)))
      break;

   } while (FALSE);

// reenable window update
if (hwndCnr)
   ENABLEWINDOWUPDATE( hwnd, ulCnrId, TRUE);

// cleanup
if (hps) WinReleasePS( hps);
return fResult;
}

// --------------------------------------------------------------------------

// external function may not specify a new resource, this is only
// meant when used by the dialog provided in this module !!!
BOOL StatusInitializeBitmapContainer( HWND hwnd, HMODULE hmodResource,
                                      ULONG ulCnrId, PSTATUSBITMAPFILELIST psbfl)
{

return _initializeBitmapContainer( hwnd, hmodResource,
                                         ulCnrId, psbfl, NULL, NULL);
}

// --------------------------------------------------------------------------

static VOID _resetBitmapContainers( HWND hwnd, HMODULE hmodResource,
                                    PSTATUSBITMAPFILELIST psbfl, PSZ pszNewResource)
{
// fill container controls with current set
_initializeBitmapContainer( hwnd, hmodResource, IDCNR_CURRENTSET, psbfl, NULL, NULL);

// fill container controls with new set, returns modified list !
_initializeBitmapContainer( hwnd, hmodResource, IDCNR_NEWSET,
                                  NULL, pszNewResource, psbfl);
}


// --------------------------------------------------------------------------

// todo# check for system colors instead of CLR_*


MRESULT StatusDrawBitmapItem( HWND hwnd, MPARAM mp1, MPARAM mp2, BOOL fDrawSelection)
{
         MRESULT        mr = FALSE;
         BOOL           fResult;
         POWNERITEM     poi = PVOIDFROMMP( mp2);
         PCNRDRAWITEMINFO pcdii;
         PBMPRECORDCORE pbrec;

         HBITMAP        hbitmap;
         PSZ            pszText;

         BITMAPINFOHEADER2 bih2;
         POINTL         ptlTarget;

         ULONG          ulColumnWidth;
         BOOL           fSelected = FALSE;
         LONG           lSavedPs = 0;

         POINTL         ptl;

do
   {
   // check pointer to owner item
   if (!poi)
      break;

   // only draw within details area
   // (so the control still draws the titles)
   if ((WINDOWID( poi->hwnd) != CID_LEFTDVWND) &&
       (WINDOWID( poi->hwnd) != CID_RIGHTDVWND))
      break;

   // save attributes
   lSavedPs = GpiSavePS( poi->hps);

   // access corresponding RECORDCORE data
   pcdii = (PCNRDRAWITEMINFO)poi->hItem;
   pbrec = (PBMPRECORDCORE) pcdii->pRecord;

// xPmPrintf( "0x%08x: %s\n", pbrec->rec.flRecordAttr, pbrec->pszDescription);

   // check attributes for entries belonging to a non-empty record
   if ((fDrawSelection) &&
       ((pbrec->hbmp16) || (pbrec->hbmp20)))
      {
      // RECORDCORE
      if (RECORDATTR_SELECTED)
         {
         fSelected = TRUE;
         GpiSetColor( poi->hps, CLR_WHITE);
         }

      // draw selection and cursor according to attributes
      WinFillRect( poi->hps, &poi->rclItem, (fSelected) ? CLR_DARKGRAY : CLR_WHITE);

#if DEBUG_DRAWCURSOR
      if ((RECORDATTR_CURSORED) && (RECORDATTR_SELECTED))
         {
         GpiSetLineType( poi->hps, LINETYPE_ALTERNATE);

         ptl.x = poi->rclItem.xLeft;
         ptl.y = poi->rclItem.yTop - 2;
         GpiMove( poi->hps, &ptl);

         ptl.x = poi->rclItem.xRight;
         ptl.y = poi->rclItem.yTop - 2;
         GpiLine( poi->hps, &ptl);

         ptl.x = poi->rclItem.xLeft;
         ptl.y = poi->rclItem.yBottom + 1;
         GpiMove( poi->hps, &ptl);

         ptl.x = poi->rclItem.xRight;
         ptl.y = poi->rclItem.yBottom + 1;
         GpiLine( poi->hps, &ptl);
         }
#endif

      }

   if (pcdii->pFieldInfo->flData & CFA_BITMAPORICON)
      {
      // get bitmap and its dimensions
      hbitmap = *(PHBITMAP)((PBYTE)pbrec + pcdii->pFieldInfo->offStruct);
      memset( &bih2, 0, sizeof( bih2));
      bih2.cbFix =  sizeof( bih2);
      GpiQueryBitmapInfoHeader( hbitmap, &bih2);

      // make sure to always use the correct width of the column, as
      // poi->rclItem is variable (!!!) for columns left to a splitbar !
      ulColumnWidth = QUERYCNRCOLWIDTH( LONGFROMMP( mp1), pcdii->pFieldInfo);
      poi->rclItem.xRight = poi->rclItem.xLeft + ulColumnWidth;

      // determine centered target rectangle
      ptlTarget.x  = poi->rclItem.xLeft;
      ptlTarget.y  = poi->rclItem.yBottom;
      ptlTarget.x += (poi->rclItem.xRight - poi->rclItem.xLeft   - bih2.cx) / 2;
      ptlTarget.y += (poi->rclItem.yTop   - poi->rclItem.yBottom - bih2.cy) / 2;

      // draw bitmap
      fResult = WinDrawBitmap( poi->hps, hbitmap, NULL, &ptlTarget, 0, 0, DBM_NORMAL);

      }
   else if (pcdii->pFieldInfo->flData & CFA_STRING)
      {
      pszText = *(PSZ*)((PBYTE)pbrec + pcdii->pFieldInfo->offStruct);
      if (pszText)
         {
         poi->rclItem.xLeft  += 6;
         poi->rclItem.xRight -= 6;


         WinDrawText( poi->hps, strlen( pszText), pszText, &poi->rclItem, 0, 0,
                      DT_LEFT | DT_VCENTER | DT_TEXTATTRS);

         }
      }

   // we are finished, so don't let the control draw the item
   mr = (MRESULT) TRUE;

   } while (FALSE);


// cleanup
if (lSavedPs) GpiRestorePS( poi->hps, lSavedPs);
return mr;
}

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _bitmapStatusDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         BOOL           fResult;
         APIRET         rc;
         CHAR           szTmp[ 64];

         PSTATBMPDLG psbd = WinQueryWindowPtr( hwnd, QWL_USER);

switch (msg)
   {

   case WM_INITDLG:
      {
               ULONG          ulDefaultButton;
               LONG           lScreenX = WinQuerySysValue( HWND_DESKTOP, SV_CXSCREEN);
               CHAR           szHelpTitle[ 64];

      // save window data ptr
      psbd = (PSTATBMPDLG) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, psbd);
      if (!psbd)
         {
         WinDismissDlg( hwnd, DID_ERROR);
         break;
         }

      // load accel table (why the hell does the FCF_ACCELTABLE in the
      // dialog template not do this ???)
      psbd->haccel = WinLoadAccelTable( CURRENTHAB, psbd->hmodResource, IDDLG_STATUSBMP);
      xPmPrintf("acceltable %u\n", psbd->haccel);
      if (psbd->haccel)
         WinSetAccelTable( CURRENTHAB, psbd->haccel, hwnd);

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) psbd->hptrSysIcon, 0L);

      // make dialog larger if screen resolution larger than 640x480
      // but keep it below 800x600
      if (lScreenX > 640)
         {
                  SWP            swp;
                  HWND           hwndCtrl;

#define ENLARGE_WIDTH  168
#define ENLARGE_HEIGHT 118

         // make frame window larger
         WinQueryWindowPos( hwnd, &swp);
         swp.cx += ENLARGE_WIDTH;
         swp.cy += ENLARGE_HEIGHT;
         WinSetMultWindowPos( hwnd, &swp, 1);

         // reposition text fields
         hwndCtrl = WinWindowFromID( hwnd, IDTXT_CURRENTSET);
         WinQueryWindowPos( hwndCtrl, &swp);
         swp.y += ENLARGE_HEIGHT;
         WinSetMultWindowPos( hwndCtrl, &swp, 1);

         hwndCtrl = WinWindowFromID( hwnd, IDTXT_NEWSET);
         WinQueryWindowPos( hwndCtrl, &swp);
         swp.x += (ENLARGE_WIDTH / 2);
         swp.y += ENLARGE_HEIGHT;
         WinSetMultWindowPos( hwndCtrl, &swp, 1);

         // enlarge containers
         hwndCtrl = WinWindowFromID( hwnd, IDCNR_CURRENTSET);
         WinQueryWindowPos( hwndCtrl, &swp);
         swp.cx += (ENLARGE_WIDTH / 2);
         swp.cy += ENLARGE_HEIGHT;
         WinSetMultWindowPos( hwndCtrl, &swp, 1);

         hwndCtrl = WinWindowFromID( hwnd, IDCNR_NEWSET);
         WinQueryWindowPos( hwndCtrl, &swp);
         swp.x  += (ENLARGE_WIDTH / 2);
         swp.cx += (ENLARGE_WIDTH / 2);
         swp.cy += ENLARGE_HEIGHT;
         WinSetMultWindowPos( hwndCtrl, &swp, 1);
         }

      // create help instance
      if (psbd->pszHelpLibrary)
         {
         LOADSTRING( psbd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);
         WtkCreateHelpInstance( hwnd, szHelpTitle, psbd->pszHelpLibrary);
         }

      // center dialog
      WtkCenterWindow( hwnd, HWND_DESKTOP, WTK_CENTERWINDOW_BOTH);

      // execute undo, use current data
      WinSendMsg( hwnd, WM_COMMAND, MPFROMLONG( IDPBS_UNDO), 0);

      // set focus to default pushbutton
      SETFOCUS( hwnd, IDPBS_APPLY);


      return (MRESULT) TRUE;
      }
      break; // case WM_INITDLG:

   // -------------------------------

   case WM_CONTROL:
      if (SHORT2FROMMP( mp1) == CN_SCROLL)
         {
         switch (SHORT1FROMMP( mp1))
            {
            case IDCNR_CURRENTSET:
            case IDCNR_NEWSET:
               {

                        ULONG          ulOtherContainer;
                        PNOTIFYSCROLL  pns = PVOIDFROMMP( mp2);

               // check parms
               if (!pns)
                  break;

               // don't scroll if other container sent this message
               if (psbd->fScrollActive)
                  break;

               // clear all flags except required ones
               pns->fScroll &= (CMA_HORIZONTAL | CMA_VERTICAL);

               // act on other container
               ulOtherContainer = (SHORT1FROMMP( mp1) == IDCNR_CURRENTSET) ?
                                  IDCNR_NEWSET :
                                  IDCNR_CURRENTSET;

               // let it (sc)roll ;-)
               psbd->fScrollActive = TRUE;
               WinSendDlgItemMsg( hwnd, ulOtherContainer,
                                  CM_SCROLLWINDOW,
                                  MPFROMLONG( pns->fScroll),
                                  MPFROMLONG( pns->lScrollInc));
               psbd->fScrollActive = FALSE;
               }
               break;
            }
         }


      switch (SHORT1FROMMP( mp1))
         {
         case IDCNR_NEWSET:
            {
            // check for selection, en/disable apply button
            if ((SHORT2FROMMP( mp1) == CN_EMPHASIS) ||
                (SHORT2FROMMP( mp1) == CN_ENTER))
               {

                        ULONG          ulSelected = 0;
                        PBMPRECORDCORE pbrec = (PBMPRECORDCORE)CMA_FIRST;

               while (pbrec)
                  {
                  // search first/next selected record
                  pbrec = (PBMPRECORDCORE)WinSendDlgItemMsg( hwnd, IDCNR_NEWSET,
                                                            CM_QUERYRECORDEMPHASIS,
                                                            MPFROMLONG( pbrec),
                                                            MPFROMLONG( CRA_SELECTED));
                  // record may not be empty,
                  // otherwise selection attribute must be ignored !
                  if ((pbrec) && (pbrec->pszFile) && (*pbrec->pszFile))
                     ulSelected++;
                  }

               // en/disable apply button
               ENABLEWINDOW( hwnd, IDPBS_APPLY, (ulSelected > 0));
               }
            }
            break; // case IDCNR_NEWSET:
         }

      break; // case WM_CONTROL:

   // -------------------------------

   case WM_COMMAND:

      switch (LONGFROMMP( mp1))
         {
         case IDCMD_SELECTALL:
            {
                     ULONG          i;
                     ULONG          ulRecordCount = 0;
                     ULONG          ulSelectCount = 0;
                     BOOL           fSelectAllRecords;

                     PBMPRECORDCORE pbrec;
                     PBMPRECORDCORE pbrecFirst;

            // get recordcore base pointer
            pbrecFirst = (PBMPRECORDCORE)WinSendDlgItemMsg( hwnd, IDCNR_NEWSET, CM_QUERYRECORD,
                                                            0, MPFROM2SHORT( CMA_FIRST, CMA_ITEMORDER));
            // check how many records are selected
            pbrec = pbrecFirst;
            while (pbrec)
               {
               // count the record
               ulRecordCount++;

               // count record as selected
               if (pbrec->rec.flRecordAttr & CRA_SELECTED)
                  ulSelectCount++;

               // next record
               pbrec = (PBMPRECORDCORE) pbrec->rec.preccNextRecord;
               }

            // (de)select all if (not) selected
            fSelectAllRecords = (ulRecordCount != ulSelectCount);
            pbrec = pbrecFirst;
            while (pbrec)
               {
               // (re)set select emphasis
               WinSendDlgItemMsg( hwnd, IDCNR_NEWSET, CM_SETRECORDEMPHASIS,
                                  MPFROMP( pbrec), MPFROM2SHORT( fSelectAllRecords, CRA_SELECTED));

               // next record
               pbrec = (PBMPRECORDCORE) pbrec->rec.preccNextRecord;
               }
            }
            break;

         case IDPBS_APPLY:
            {
                     ULONG         i;
                     PBMPRECORDCORE pbrec;
                     PSZ            pszSource;
                     PSZ            pszTarget;

            // get recordcore base pointer
            pbrec = (PBMPRECORDCORE) WinSendDlgItemMsg( hwnd, IDCNR_NEWSET, CM_QUERYRECORD,
                                                        0, MPFROM2SHORT( CMA_FIRST, CMA_ITEMORDER));
            // apply selected ones
            for (i = 0, pszTarget = (PSZ)psbd->psbflNew;
                 i < STATUS_NAMECOUNT;
                 i++, pbrec = (PBMPRECORDCORE) pbrec->rec.preccNextRecord,
                    pszTarget += _MAX_PATH)
               {
               if (RECORDATTR_SELECTED)
                  strcpy( pszTarget, pbrec->pszFile);
               }

            // show updated containers
            _resetBitmapContainers( hwnd, psbd->hmodResource, psbd->psbflNew, psbd->pszNewResource);
            }
            break;

         case IDPBS_UNDO:
            memcpy( psbd->psbflNew, psbd->psbflCurrent, sizeof( STATUSBITMAPFILELIST));
            _resetBitmapContainers( hwnd, psbd->hmodResource, psbd->psbflNew, psbd->pszNewResource);
            break;

         case IDPBS_DEFAULT:
            memset( psbd->psbflNew, 0, sizeof( STATUSBITMAPFILELIST));
            _resetBitmapContainers( hwnd, psbd->hmodResource, psbd->psbflNew, psbd->pszNewResource);
            break;

         case IDPBS_HELP:
            WinPostMsg( hwnd, WM_HELP, 0, 0);
            break;
         }

      return (MRESULT)0;

      break; // case WM_COMMAND:

   // -------------------------------


   case WM_DRAWITEM:
      return StatusDrawBitmapItem( hwnd, mp1, mp2, (LONGFROMMP( mp1) == IDCNR_NEWSET));
      break; // case WM_DRAWITEM:

   // -------------------------------

   case WM_HELP:
      WtkDisplayHelpPanel( hwnd, IDPNL_CHANGEBITMAPS_DIALOG);
      return (MRESULT) 0;
      break; // case WM_HELP:

   // -------------------------------

   case WM_DESTROY:
      // destroy help instance
      if (psbd->pszHelpLibrary)
         WtkDestroyHelpInstance( hwnd);

      // deinitialize containers
      _deInitializeBitmapContainer( hwnd, psbd->hmodResource, IDCNR_CURRENTSET);
      _deInitializeBitmapContainer( hwnd, psbd->hmodResource, IDCNR_NEWSET);

      // destroy accel table
      if (psbd->haccel)
         WinDestroyAccelTable( psbd->haccel);

      break; // case WM_DESTROY:

   } //switch (msg)

return WinDefDlgProc( hwnd, msg, mp1, mp2);
}

// --------------------------------------------------------------------------

ULONG LaunchStatusBitmapsDialog( HWND hwnd, HMODULE hmodResource,
                                 HPOINTER hptrSysIcon, PSZ pszHelpLibrary,
                                 PSTATUSBITMAPFILELIST psbflCurrent, PSZ pszNewResource,
                                 PSTATUSBITMAPFILELIST psbflNew)
{
         ULONG          ulResult = MBID_CANCEL;
         APIRET         rc = NO_ERROR;
         STATBMPDLG     sbd;


do
   {
   // check parms
   if (!psbflCurrent)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   //setup data
   memset( &sbd, 0, sizeof( sbd));
   sbd.hmodResource   = hmodResource;
   sbd.hptrSysIcon    = hptrSysIcon;
   sbd.pszHelpLibrary = pszHelpLibrary;
   sbd.psbflCurrent   = psbflCurrent;
   sbd.pszNewResource = pszNewResource;
   sbd.psbflNew       = psbflNew;

   // launch dialog
   ulResult = WinDlgBox( HWND_DESKTOP, hwnd, _bitmapStatusDlgProc, hmodResource, IDDLG_STATUSBMP, &sbd);

   } while (FALSE);

// cleanup
return ulResult;
}

