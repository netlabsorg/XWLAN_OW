/*****************Module Header *******************************
*
* Module Name: keygen.c
*
* Wireless LAN Monitor GUI library key generator main module
*
* Copyright (c) WLan Project 2003
*
* $Id: keygen.c,v 1.3 2004-11-04 20:36:43 cla Exp $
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
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define INCL_WTK
#include <wtk.h>

// headers of this dir
#include <common.h>


#define __MODULE__ __APPNAME__ " Key Generator"    // macros
#include "macros.h"

typedef struct _PASSPHRASEDLG {
   HPOINTER       hptrSysIcon;
   CHAR           szPassphrase[ _MAX_PATH];
   ULONG          ulKeyGenerator;
   ULONG          ulKeyLen;
} PASSPHRASEDLG, *PPASSPHRASEDLG;

// definitions of keygenerators available
#define KEYGEN_NEESUSDATACOM    0

static PSZ   apszKeygenName[] = { "Neesus Datacom"};

#define KEYGEN_COUNT (sizeof( apszKeygenName) / sizeof( PSZ))

// include headers of key egenerator submodules
#include "nwepgen.h"


// --------------------------------------------------------------------------

static VOID _setupListbox( HWND hwnd, ULONG ulIstboxId, PSZ *apszEntries, ULONG ulEntryCount)
{
         ULONG          i;
         PSZ           *ppszItem;

for (i = 0, ppszItem = apszEntries; i < ulEntryCount; i++, ppszItem++)
   {
   if (*ppszItem)
      INSERTITEM( hwnd, ulIstboxId, *ppszItem);
   }
}

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _PassphraseDlgPageProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         BOOL           fResult;
         APIRET         rc;

         PPASSPHRASEDLG pppd = WinQueryWindowPtr( hwnd, QWL_USER);

switch (msg)
   {

   case WM_INITDLG:
      {


      // save window data ptr
      pppd = (PPASSPHRASEDLG) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, pppd);
      if (!pppd)
         {
         WinPostMsg( hwnd, WM_QUIT, 0, 0);
         break;
         }

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) pppd->hptrSysIcon, 0L);

      _setupListbox( hwnd, IDCBX_KEYGENTYPE, apszKeygenName, KEYGEN_COUNT);
      if (!SETSELECTION( hwnd, IDCBX_KEYGENTYPE, pppd->ulKeyGenerator))
         SETSELECTION( hwnd, IDCBX_KEYGENTYPE, QUERYTOPITEM( hwnd, IDCBX_KEYGENTYPE));

      // set focus to entry field
      SETTEXTLIMIT( hwnd, IDENT_PASSPHRASE, pppd->szPassphrase);
      SETFOCUS( hwnd, IDENT_PASSPHRASE);

      // disable ok button
      ENABLEWINDOW( hwnd, IDPBS_OK, FALSE);

      return (MRESULT) TRUE;
      }
      break; // case WM_INITDLG:


   // -------------------------------

   case WM_COMMAND:
      if (!pppd)
         break;

      switch (LONGFROMMP( mp1))
         {
         case IDPBS_OK:
            QUERYTEXTVALUE( hwnd, IDENT_PASSPHRASE, pppd->szPassphrase);
            pppd->ulKeyGenerator = QUERYSELECTION( hwnd, IDCBX_KEYGENTYPE, LIT_FIRST);
            WinDismissDlg( hwnd, DID_OK);
            break;

         case DID_CANCEL:
         case IDPBS_CANCEL:
            WinDismissDlg( hwnd, DID_CANCEL);
            break;

         case IDPBS_HELP:
            WinPostMsg( hwnd, WM_HELP, 0, 0);
            break;

         }
      return (MRESULT)0;

      break; // case WM_COMMAND:

   // -------------------------------

   case WM_CONTROL:


      switch( SHORT1FROMMP( mp1))
         {
         // enable/disable ok button depending of the length of passphrase
         case IDENT_PASSPHRASE:
            if (SHORT2FROMMP( mp1) == EN_CHANGE)
               ENABLEWINDOW( hwnd, IDPBS_OK, (WinQueryDlgItemTextLength( hwnd, IDENT_PASSPHRASE) > 0));
            break;
         }
      break; // case WM_CONTROL:

   // -------------------------------

   case WM_HELP:
      WtkDisplayHelpPanel( hwnd, IDPNL_KEYGEN);
      return (MRESULT) 0;
      break;

   } //switch (msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}

// --------------------------------------------------------------------------

ULONG KeyGenDialog( HWND hwndOwner, HWND hwndParent, HMODULE hmodResource,
                    HPOINTER hptrSysIcon, PKEYGEN pkg)
{
         ULONG          ulResult = DID_ERROR;
         ULONG          i;
         PASSPHRASEDLG  ppd;
         PBYTE          pbData;

do
   {
   // setup dialog data
   memset( &ppd, 0, sizeof( ppd));
   ppd.hptrSysIcon    = hptrSysIcon;
   ppd.ulKeyLen       = pkg->ulKeyLen;
   ppd.ulKeyGenerator = pkg->ulKeyGenerator;

   ulResult = WinDlgBox( hwndOwner, hwndParent, _PassphraseDlgPageProc, hmodResource, IDDLG_KEYGEN, &ppd);
   if (ulResult == DID_OK)
      {
      // save selected key generator
      pkg->ulKeyGenerator = ppd.ulKeyGenerator;

      // if no passphrase given, bail out
      if (!strlen( ppd.szPassphrase))
         {
         ulResult = DID_CANCEL;
         break;
         }

      // call requested key generator
      switch (ppd.ulKeyGenerator)
         {

         case KEYGEN_NEESUSDATACOM:
            {

                     UCHAR          auchKeyData[WLAN_KEY_COUNT][WLAN_KEY_WEP128LEN];

            // generate key
            nwepgen( ppd.szPassphrase, pkg->ulKeyLen, auchKeyData);

            // copy key prtions to one memory block
            for (i = 0; i < pkg->ulKeyCount; i++)
               {
               memcpy( ((PBYTE)pkg->pvData) + (i * pkg->ulKeyLen), auchKeyData[ i], pkg->ulKeyLen);
               }

            }
            break; // case KEYGEN_NEESUSDATACOM:

         default:
            ulResult = DID_CANCEL;
            break;

         } // switch (ppd.ulType)

      } // if (ulResult == DID_OK)

   } while (FALSE);

return ulResult;
}

