/*****************Module Header *******************************
*
* Module Name: selectdlg.c
*
* Wireless LAN Monitor GUI library select dialog module
*
* Copyright (c) WLan Project 2003
*
* $Id: selectdlg.c,v 1.3 2004-07-07 17:49:25 cla Exp $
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

#define __MODULE__ __APPNAME__ " Select"    // macros
#include "macros.h"

// global strings (setup in WM_INITDLG)
static   CHAR           szNewProfile[ STRING_MAXLEN];
static   CHAR           szUnnamedProfile[ STRING_MAXLEN];
static   CHAR           szPromptDelete[ STRING_MAXLEN];
static   CHAR           szPromptOverwrite[ STRING_MAXLEN];

// --------------------------------------------------------------------------

static VOID _transformFilename( PSZ pszFilename)
{
static   PSZ            pszInvalidChars = "\\/";
if (pszFilename)
   {
   while (*pszFilename)
      {
      if (strchr( pszInvalidChars, *pszFilename))
         *pszFilename = '!';
      pszFilename++;
      }
   }
return;
}

// --------------------------------------------------------------------------

static ULONG _saveActiveProfileName( PNAMEDATA pnd, PSZ pszProfileName, ULONG ulSelectedProfile)
{
strcpy( pnd->szProfileName, pszProfileName);
pnd->usProfileNo = ulSelectedProfile;
return ulSelectedProfile;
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

static MRESULT EXPENTRY _RadioBtnProc(HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
static   PFNWP          pfnwpOrgWindowProc = NULL;

if (!pfnwpOrgWindowProc)
   pfnwpOrgWindowProc = _getWindowProcPtr( hwnd);



switch(msg)
   {
   // -------------------------

   case WM_BUTTON1DBLCLK:
      {
         HWND           hwndFrame = WinQueryWindow( hwnd, QW_PARENT);
         USHORT         usWindowId = WINDOWID( hwnd);

      // let dialog act as if radio button has been selected and
      // then Edit button has been pressed
      WinPostMsg( hwndFrame, WM_CONTROL, MPFROM2SHORT( usWindowId, BN_CLICKED), 0);
      WinPostMsg( hwndFrame, WM_COMMAND, MPFROMLONG( IDPBS_EDITPROFILE), 0);
      }
      break; // case WM_BUTON1DBLCICK:

   } // switch(msg)

return pfnwpOrgWindowProc( hwnd, msg, mp1, mp2);

}

// --------------------------------------------------------------------------

MRESULT EXPENTRY SelectDlgProc(HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         APIRET         rc;
         BOOL           fResult;
         PSELECTDLGDATA psdd = WinQueryWindowPtr( hwnd, QWL_USER);
         ULONG          ProfileLength;
         INT            i;

switch(msg)
   {

   case WM_INITDLG:
      {
//             NAMEDATA       ndTmp;
               CHAR           szProfileName[ 32];
               PSZ            pszName;
               CHAR           szHelpTitle[ 64];

      // save window data ptr
      psdd = (PSELECTDLGDATA) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, psdd);

      // make help available
      LOADSTRING( psdd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);
      WtkCreateHelpInstance( hwnd, szHelpTitle, psdd->pszHelpLibrary);

      // load resources
      LOADSTRING( psdd->hmodResource, IDSTR_NEWPROFILE,      szNewProfile);
      LOADSTRING( psdd->hmodResource, IDSTR_UNNAMEDPROFILE,  szUnnamedProfile);
      LOADSTRING( psdd->hmodResource, IDSTR_PROMPTDELETE,    szPromptDelete);
      LOADSTRING( psdd->hmodResource, IDSTR_PROMPTOVERWRITE, szPromptOverwrite);

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) psdd->hptrSysIcon, 0L);

      // subclass radio buttons to react on double click
      WinSubclassWindow( WinWindowFromID( hwnd, IDRBT_PROFILE1), _RadioBtnProc);
      WinSubclassWindow( WinWindowFromID( hwnd, IDRBT_PROFILE2), _RadioBtnProc);
      WinSubclassWindow( WinWindowFromID( hwnd, IDRBT_PROFILE3), _RadioBtnProc);
      WinSubclassWindow( WinWindowFromID( hwnd, IDRBT_PROFILE4), _RadioBtnProc);

      // load all available profiles from the ini file
      for (i = 1; i < WLAN_KEY_COUNT + 1; i++)
         {
         rc = LoadLegacyProfileName( i, szProfileName, sizeof( szProfileName));
         if (rc == NO_ERROR)
            {
            pszName = szProfileName;
            psdd->afProfilePresent[ i - 1] = TRUE;
            }
         else
            pszName = szNewProfile;
         WinSetDlgItemText( hwnd, IDRBT_PROFILE1 + i - 1, pszName);
         }

      if (psdd->usActiveProfileID)
         {
                  ULONG          ulButtonId = IDRBT_PROFILE1 + psdd->usActiveProfileID - 1;

         SETCHECKVALUE( hwnd, ulButtonId, TRUE);
         CLICKEDBUTTON( hwnd, ulButtonId);
         SETFOCUS( hwnd, ulButtonId);
         return (MRESULT) TRUE;
         }

      return (MRESULT) FALSE;
      }
      break; // case WM_INITDLG:

   // -------------------------

   case WM_CONTROL:

      switch( SHORT1FROMMP( mp1))
         {
         // store index of selected profile
         case IDRBT_PROFILE1:
         case IDRBT_PROFILE2:
         case IDRBT_PROFILE3:
         case IDRBT_PROFILE4:
            {

                     ULONG          ulProfileId = SHORT1FROMMP( mp1) - IDRBT_PROFILE1 + 1;
                     ULONG          fProfilePresent = psdd->afProfilePresent[ ulProfileId - 1];

            // store selected id
            psdd->ulSelectedProfileNo = ulProfileId;

            // en/disable buttons depending on presence of profile
            ENABLEWINDOW( hwnd, IDPBS_DELETEPROFILE, fProfilePresent);
            ENABLEWINDOW( hwnd, IDPBS_IMPORTPROFILE, !fProfilePresent);
            ENABLEWINDOW( hwnd, IDPBS_EXPORTPROFILE, fProfilePresent);
            }

            break;
         }

      break; // case WM_CONTROL:

   // -------------------------

   case WM_COMMAND:
      {
      switch (LONGFROMMP( mp1))
         {
         case DID_OK:
         case DID_CANCEL:
         case IDPBS_CLOSE:
            WinDismissDlg( hwnd, LONGFROMMP( mp1));
            break;

         case IDPBS_HELP:
            WinPostMsg( hwnd, WM_HELP, 0, 0);
            break;

         // - - - - - - -

         case IDPBS_DELETEPROFILE:
            {
                     CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
                     CHAR           szPrompt[ 128];
                     ULONG          ulButtonId;

            // security prompt
            ulButtonId = IDRBT_PROFILE1 + psdd->ulSelectedProfileNo - 1;
            WinQueryDlgItemText( hwnd, ulButtonId, sizeof( szProfileName), szProfileName);
            sprintf( szPrompt, szPromptDelete, szProfileName);
            if (WinMessageBox( HWND_DESKTOP, hwnd, szPrompt, __PROGNAME__,
                               IDPNL_MAIN, MB_QUERY | MB_MOVEABLE | MB_YESNO) == MBID_NO)
               break;

            // delete profile and set new status
            DeleteLegacyProfile( psdd->ulSelectedProfileNo);
            WinSetDlgItemText( hwnd, ulButtonId, szNewProfile);
            psdd->afProfilePresent[ psdd->ulSelectedProfileNo - 1] = FALSE;

            // execute control behaviour 
            CLICKEDBUTTON( hwnd, ulButtonId);
            }
            break; // case IDPBS_DELETEPROFILE:

         // - - - - - - -

         case IDPBS_EDITPROFILE:
            {
                     ULONG           ulResult;
                     PROFILEDLGDATA  pdd;
                     NAMEDATA        nd;
                     ULONG          ulButtonId;

            // edit profile here
            memset( &pdd, 0,sizeof( pdd));
            pdd.hptrSysIcon     = psdd->hptrSysIcon;
            pdd.hmodResource    = psdd->hmodResource;
            pdd.ulProfileNo     = psdd->ulSelectedProfileNo;
            pdd.pszHelpLibrary  = psdd->pszHelpLibrary;
            pdd.pszInfLibrary   = psdd->pszInfLibrary;
            pdd.pszTitleUnnamed = szUnnamedProfile;
            LoadLegacyProfile( pdd.ulProfileNo, &pdd.lpd);

            ulResult = LaunchProfileNotebook( hwnd, &pdd);

            if (pdd.fChanged)
               {
               // set new name to entry
               ulButtonId = IDRBT_PROFILE1 + psdd->ulSelectedProfileNo - 1;
               SETTEXTVALUE( hwnd, ulButtonId, pdd.lpd.nd.szProfileName);

               // if current profile has been changed, set flag
               if (psdd->ulSelectedProfileNo == psdd->usActiveProfileID)
                  {
                  psdd->fCurrentProfileChanged = TRUE;
                  psdd->fTcpCfgChanged = pdd.fTcpCfgChanged;
                  }

               // mark profile as present
               psdd->afProfilePresent[ psdd->ulSelectedProfileNo - 1] = TRUE;

               // execute control behaviour 
               CLICKEDBUTTON( hwnd, ulButtonId);
               }

            return (MRESULT)0;
            }

            break; // case IDPBS_EDITPROFILE:

         // - - - - - - -

         case IDPBS_EXPORTPROFILE:
            {

                     APIRET         rc = NO_ERROR;
                     FILEDLG        fd;
                     CHAR           szProfileName[ 64];
                     CHAR           szPrompt[ 128];

            // launch dialog
            memset( &fd, 0, sizeof( fd));
            fd.cbSize = sizeof( fd);
            fd.fl = FDS_ENABLEFILELB  | FDS_SAVEAS_DIALOG | FDS_CENTER;

            strcpy( fd.szFullFile, psdd->szProfilePath);
            if (fd.szFullFile[ 0])
               strcat( fd.szFullFile, "\\");

            rc = LoadLegacyProfileName( psdd->ulSelectedProfileNo, szProfileName, sizeof( szProfileName));
            if (rc == NO_ERROR)
               _transformFilename( szProfileName);
            strcat( fd.szFullFile, (rc == NO_ERROR) ? szProfileName : "*");
            strcat( fd.szFullFile, WLAN_PROFILE_FILEEXT);
            
            fResult = WinFileDlg( HWND_DESKTOP, hwnd, &fd);
            if ((fResult) && (fd.lReturn == DID_OK))
               {
               // store path
               strcpy( psdd->szProfilePath, fd.szFullFile);
               strcpy( strrchr( psdd->szProfilePath, '\\'), "");

               // does file already exist ?
               if (WtkFileExists( fd.szFullFile))
                  {
                  // check if existing file maybe overwritten
                  sprintf( szPrompt, szPromptOverwrite, fd.szFullFile);
                  if (WinMessageBox( HWND_DESKTOP, hwnd, szPrompt, __PROGNAME__,
                                     IDPNL_MAIN, MB_QUERY | MB_MOVEABLE | MB_YESNO) == MBID_NO)
                     break;
                  }

               // go and export
               rc = ExportLegacyProfile( psdd->ulSelectedProfileNo, fd.szFullFile);
               if (rc != NO_ERROR)
                  {
                           CHAR           szPromptError[ 256];
                           CHAR           szPrompt[ 256];

                  LOADSTRING( psdd->hmodResource, IDSTR_PROMPTERROREXPORT, szPromptError);
                  sprintf( szPrompt, szPromptError, 
                           szProfileName, fd.szFullFile, rc, rc);
                  WinMessageBox( HWND_DESKTOP, hwnd, szPrompt, __PROGNAME__,
                                 IDPNL_MAIN, MB_ERROR | MB_MOVEABLE | MB_CANCEL);
                  }
               }
            }
            break; // case IDPBS_EXPORTPROFILE:

         // - - - - - - -

         case IDPBS_IMPORTPROFILE:
            {

                     APIRET         rc = NO_ERROR;
                     FILEDLG        fd;
                     CHAR           szProfileName[ 32];
                     ULONG          ulButtonId;

            // launch dialog
            memset( &fd, 0, sizeof( fd));
            fd.cbSize = sizeof( fd);
            fd.fl = FDS_ENABLEFILELB  | FDS_OPEN_DIALOG | FDS_CENTER;

            strcpy( fd.szFullFile, psdd->szProfilePath);
            if (fd.szFullFile[ 0])
               strcat( fd.szFullFile, "\\");
            strcat( fd.szFullFile, "*"WLAN_PROFILE_FILEEXT);

            fResult = WinFileDlg( HWND_DESKTOP, hwnd, &fd);
            if ((fResult) && (fd.lReturn == DID_OK))
               {
               // store path
               strcpy( psdd->szProfilePath, fd.szFullFile);
               strcpy( strrchr( psdd->szProfilePath, '\\'), "");

               rc = ImportLegacyProfile( psdd->ulSelectedProfileNo, fd.szFullFile);
               if (rc != NO_ERROR)
                  {
                           CHAR           szPromptError[ 256];
                           CHAR           szPrompt[ 256];

                  LOADSTRING( psdd->hmodResource, IDSTR_PROMPTERRORIMPORT, szPromptError);
                  sprintf( szPrompt, szPromptError, 
                           fd.szFullFile, rc, rc);
                  WinMessageBox( HWND_DESKTOP, hwnd, szPrompt, __PROGNAME__,
                                 IDPNL_MAIN, MB_ERROR | MB_MOVEABLE | MB_CANCEL);
                  }

               // mark profile as present
               psdd->afProfilePresent[ psdd->ulSelectedProfileNo - 1] = TRUE;

               // set title !
               rc = LoadLegacyProfileName( psdd->ulSelectedProfileNo, szProfileName, sizeof( szProfileName));
               if (rc == NO_ERROR)
                  {
                  ulButtonId = IDRBT_PROFILE1 + psdd->ulSelectedProfileNo - 1;
                  SETTEXTVALUE( hwnd, ulButtonId, szProfileName);
                  }

               // execute control behaviour 
               CLICKEDBUTTON( hwnd, ulButtonId);
               }

            }
            break; // case IDPBS_IMPORTPROFILE:

         } // switch (LONGFROMMP( mp1))

      return (MRESULT)0;
      }
      break; // case WM_COMMAND:

   // -------------------------------

   case WM_HELP:
      WtkDisplayHelpPanel( hwnd, IDPNL_PROFILE);
      return (MRESULT) 0;
      break;

   // -------------------------------

   case WM_DESTROY:
      WtkDestroyHelpInstance( hwnd);
      break;


   } // switch(msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}
   
