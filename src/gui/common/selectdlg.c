/*****************Module Header *******************************
*
* Module Name: selectdlg.c
*
* Wireless LAN Monitor GUI library select dialog module
*
* Copyright (c) WLan Project 2003
*
* $Id: selectdlg.c,v 1.24 2008-08-17 21:35:39 cla Exp $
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
static   CHAR           szPromptDelete[ STRING_MAXLEN];
static   CHAR           szPromptOverwrite[ STRING_MAXLEN];
static   CHAR           szUnnamedProfile[ STRING_MAXLEN];


// --------------------------------------------------------------------------

static VOID _fillProfileListbox( HWND hwnd, PSZ pszCurrentProfile)
{
         APIRET         rc;
         ULONG          ulListboxId = IDLBX_SELECTPROFILE;
         PSZ            pszList = NULL;
         PSZ            pszEntry;
         ULONG          ulItem;
         ULONG          ulItemSelected = LIT_NONE;

do
   {
   // get profile list
   pszList = ClientGetProfileList();
   if (!pszList)
      break;

   pszEntry = pszList;
   while (*pszEntry)
      {
      ulItem = INSERTITEM_S( hwnd, ulListboxId, pszEntry);
      if (!strcmp( pszCurrentProfile, pszEntry))
         ulItemSelected = ulItem;

      pszEntry = NEXTSTR( pszEntry);
      }

   // select top item
   if (ulItemSelected == LIT_NONE)
      ulItemSelected = QUERYTOPITEM( hwnd, ulListboxId);
   SETSELECTION(hwnd, ulListboxId, ulItemSelected);

   } while (FALSE);

// cleanup
if (pszList) free( pszList);
return;
}

// --------------------------------------------------------------------------

static VOID _transformFilename( PSZ pszFilename)
{
static   PSZ            pszInvalidChars = "\\/:";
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
               CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
               PSZ            pszName;
               CHAR           szHelpTitle[ 64];

      // save window data ptr
      psdd = (PSELECTDLGDATA) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, psdd);

      // load resources
      LOADSTRING( psdd->hmodResource, IDSTR_PROMPTDELETE,    szPromptDelete);
      LOADSTRING( psdd->hmodResource, IDSTR_PROMPTOVERWRITE, szPromptOverwrite);
      LOADSTRING( psdd->hmodResource, IDSTR_UNNAMEDPROFILE,  szUnnamedProfile);

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) psdd->hptrSysIcon, 0L);

      // fill the listbox
      _fillProfileListbox( hwnd, psdd->szProfileName);

      // create help instance
      if (psdd->pszHelpLibrary)
         {
         LOADSTRING( psdd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);
         WtkCreateHelpInstance( hwnd, szHelpTitle, psdd->pszHelpLibrary);
         }

      // ecexute control code for buttons
      SELECTEDLBITEM( hwnd, IDLBX_SELECTPROFILE);

      return (MRESULT) FALSE;
      }
      break; // case WM_INITDLG:

   // -------------------------

   case WM_CONTROL:

      switch( SHORT1FROMMP( mp1))
         {
         case IDLBX_SELECTPROFILE:
            {
            switch (SHORT2FROMMP( mp1))
               {
               case LN_ENTER:
                  WinPostMsg( hwnd, WM_COMMAND, MPFROMLONG( IDPBS_EDITPROFILE), 0);
                  break;

               case LN_SELECT:
                  {
   
                           ULONG          ulItemCount = QUERYITEMCOUNT( hwnd, IDLBX_SELECTPROFILE);
                           CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
                           ULONG          ulItem;
                           BOOL           fCurrentProfileSelected = FALSE;

                  // disable buttons if list is empty
                  ENABLEWINDOW( hwnd, IDPBS_EDITPROFILE,   ulItemCount);
                  ENABLEWINDOW( hwnd, IDPBS_DELETEPROFILE, ulItemCount);
                  ENABLEWINDOW( hwnd, IDPBS_EXPORTPROFILE, ulItemCount);
                  if (!ulItemCount)
                     break;

                  // disable certain buttons for current profile
                  ulItem = QUERYSELECTION( hwnd, IDLBX_SELECTPROFILE, LIT_FIRST);
                  QUERYITEMTEXT( hwnd, IDLBX_SELECTPROFILE, ulItem, szProfileName);
                  fCurrentProfileSelected = (!strcmp( szProfileName, psdd->szProfileName));
                  ENABLEWINDOW( hwnd, IDPBS_SELECTPROFILE, !fCurrentProfileSelected);
                  ENABLEWINDOW( hwnd, IDPBS_DELETEPROFILE, !fCurrentProfileSelected);

                  }
                  break;

               }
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

         case IDPBS_SELECTPROFILE:
            {
                     ULONG          ulItem;
                     CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];

            ulItem = QUERYSELECTION( hwnd, IDLBX_SELECTPROFILE, LIT_FIRST);
            QUERYITEMTEXT( hwnd, IDLBX_SELECTPROFILE, ulItem, szProfileName);

            // mark profile as to be selected
            strcpy( psdd->szProfileName, szProfileName);
            psdd->fCurrentProfileChanged = TRUE;

            // close dialog
            WinDismissDlg( hwnd, LONGFROMMP( mp1));

            }
            break; // case IDPBS_SELECTPROFILE:

         // - - - - - - -

         case IDPBS_DELETEPROFILE:
            {
                     ULONG          ulItem;
                     CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
                     CHAR           szPrompt[ 128];
                     ULONG          ulItemCount;

            // security prompt
            ulItem = QUERYSELECTION( hwnd, IDLBX_SELECTPROFILE, LIT_FIRST);
            QUERYITEMTEXT( hwnd, IDLBX_SELECTPROFILE, ulItem, szProfileName);
            sprintf( szPrompt, szPromptDelete, szProfileName);
            if (WinMessageBox( HWND_DESKTOP, hwnd, szPrompt, __PROGNAME__,
                               IDPNL_MAIN, MB_QUERY | MB_MOVEABLE | MB_YESNO) == MBID_NO)
               break;

            // delete profile and set new status
            DeleteProfile( szProfileName);

            // remove the item from the listbox
            DELETEITEM( hwnd, IDLBX_SELECTPROFILE, ulItem);

            // select the nearest item, if any
            ulItemCount = QUERYITEMCOUNT( hwnd, IDLBX_SELECTPROFILE);
            ulItem = (ulItem >= ulItemCount) ? ulItemCount - 1 : ulItem;
            SETSELECTION(hwnd, IDLBX_SELECTPROFILE, ulItem);

            // ecexute control code for buttons
            SELECTEDLBITEM( hwnd, IDLBX_SELECTPROFILE);
            }
            break; // case IDPBS_DELETEPROFILE:

         // - - - - - - -

         case IDPBS_CREATEPROFILE:
            {
                     ULONG           ulResult;
                     PROFILEDLGDATA  pdd;
                     ULONG           ulItem;
  
            // create profile here
            memset( &pdd, 0,sizeof( pdd));
            pdd.hptrSysIcon          = psdd->hptrSysIcon;
            pdd.hmodResource         = psdd->hmodResource;
            // pdd.szProfileName - no profile name yet
            pdd.fMultipleNetworks    = psdd->fMultipleNetworks;
            pdd.pszHelpLibrary       = psdd->pszHelpLibrary;
            pdd.pszInfLibrary        = psdd->pszInfLibrary;
            pdd.pszTitleUnnamed      = szUnnamedProfile;
            pdd.ulGlobalCapabilities = psdd->ulGlobalCapabilities;
            pdd.fDHCPClientCfgActive = psdd->fDHCPClientCfgActive;

            // load default profile
            LoadProfile( NULL, &pdd.pd);

            ulResult = LaunchProfileNotebook( hwnd, &pdd, PROFILE_ACTION_EDIT);

            if (pdd.fChanged)
               {
               // add new item and select it
               ulItem = INSERTITEM_S( hwnd, IDLBX_SELECTPROFILE, pdd.szProfileName);
               SETSELECTION(hwnd, IDLBX_SELECTPROFILE, ulItem);
               }

            // ecexute control code for buttons
            SELECTEDLBITEM( hwnd, IDLBX_SELECTPROFILE);

            return (MRESULT)0;
            }

            break; // case IDPBS_EDITPROFILE:


         // - - - - - - -

         case IDPBS_COPYPROFILE:
            {
                     ULONG           ulResult;
                     CHAR            szProfileName[ PROFILE_NAME_MAXLEN + 1];
                     PROFILEDLGDATA  pdd;
                     ULONG           ulItem;

            // edit profile here
            ulItem = QUERYSELECTION( hwnd, IDLBX_SELECTPROFILE, LIT_FIRST);
            QUERYITEMTEXT( hwnd, IDLBX_SELECTPROFILE, ulItem, szProfileName);

            memset( &pdd, 0,sizeof( pdd));
            pdd.hptrSysIcon          = psdd->hptrSysIcon;
            pdd.hmodResource         = psdd->hmodResource;
            strcpy( pdd.szProfileName, szProfileName);
            pdd.fMultipleNetworks    = psdd->fMultipleNetworks;
            pdd.pszHelpLibrary       = psdd->pszHelpLibrary;
            pdd.pszInfLibrary        = psdd->pszInfLibrary;
            // pdd.pszTitleUnnamed - no unnamed title req.
            pdd.ulGlobalCapabilities = psdd->ulGlobalCapabilities;
            pdd.fDHCPClientCfgActive = psdd->fDHCPClientCfgActive;

            // load profile
            LoadProfile( pdd.szProfileName, &pdd.pd);
  
            ulResult = LaunchProfileNotebook( hwnd, &pdd, PROFILE_ACTION_COPY);

            // add new item and select it
            ulItem = INSERTITEM_S( hwnd, IDLBX_SELECTPROFILE, pdd.pd.nd.szProfileName);
            SETSELECTION(hwnd, IDLBX_SELECTPROFILE, ulItem);
            }

            break; // case IDPBS_COPYPROFILE:


         // - - - - - - -

         case IDPBS_EDITPROFILE:
            {
                     ULONG           ulResult;
                     CHAR            szProfileName[ PROFILE_NAME_MAXLEN + 1];
                     PROFILEDLGDATA  pdd;
                     ULONG           ulItem;
                     BOOL            fIsCurrentProfile = FALSE;

            // edit profile here
            ulItem = QUERYSELECTION( hwnd, IDLBX_SELECTPROFILE, LIT_FIRST);
            QUERYITEMTEXT( hwnd, IDLBX_SELECTPROFILE, ulItem, szProfileName);
            fIsCurrentProfile = (!strcmp( psdd->szProfileName, szProfileName));

            memset( &pdd, 0,sizeof( pdd));
            pdd.hptrSysIcon          = psdd->hptrSysIcon;
            pdd.hmodResource         = psdd->hmodResource;
            strcpy( pdd.szProfileName, szProfileName);
            pdd.fMultipleNetworks    = psdd->fMultipleNetworks;
            pdd.pszHelpLibrary       = psdd->pszHelpLibrary;
            pdd.pszInfLibrary        = psdd->pszInfLibrary;
            pdd.pszTitleUnnamed      = szUnnamedProfile;
            pdd.ulGlobalCapabilities = psdd->ulGlobalCapabilities;
            pdd.fDHCPClientCfgActive = psdd->fDHCPClientCfgActive;

            // load profile
            LoadProfile( pdd.szProfileName, &pdd.pd);
  
            ulResult = LaunchProfileNotebook( hwnd, &pdd, PROFILE_ACTION_EDIT);

            if (pdd.fChanged)
               {
               // "rename" profile data
               if (strcmp( pdd.szProfileName, szProfileName))
                  {
                  // remove and reinsert item to ensure sort
                  DELETEITEM( hwnd, IDLBX_SELECTPROFILE, ulItem);
                  ulItem = INSERTITEM_S( hwnd, IDLBX_SELECTPROFILE, pdd.szProfileName);
                  SETSELECTION(hwnd, IDLBX_SELECTPROFILE, ulItem);

                  // transfer profile data
                  DeleteProfile( szProfileName);
                  SaveProfile( pdd.szProfileName, &pdd.pd);

                  if (fIsCurrentProfile)
                     {
                     // make new name of current profile known to caller
                     // for to reload the profile under new name
                     strcpy( psdd->szProfileName, pdd.szProfileName);
                     }
                  }

               // if current profile has been changed, set flag
               if (fIsCurrentProfile)
                  {
                  psdd->fCurrentProfileChanged = TRUE;
                  psdd->fTcpCfgChanged = pdd.fTcpCfgChanged;
                  }
               }

            return (MRESULT)0;
            }

            break; // case IDPBS_EDITPROFILE:

         // - - - - - - -

         case IDPBS_EXPORTPROFILE:
            {

                     APIRET         rc = NO_ERROR;
                     ULONG           ulItem;
                     FILEDLG        fd;
                     CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
                     CHAR           szProfileFileName[ PROFILE_NAME_MAXLEN + 1];
                     CHAR           szPrompt[ 128];

            // determine profile to export
            ulItem = QUERYSELECTION( hwnd, IDLBX_SELECTPROFILE, LIT_FIRST);
            QUERYITEMTEXT( hwnd, IDLBX_SELECTPROFILE, ulItem, szProfileName);
            strcpy( szProfileFileName, szProfileName);
            _transformFilename( szProfileFileName);

            // launch dialog
            memset( &fd, 0, sizeof( fd));
            fd.cbSize = sizeof( fd);
            fd.fl = FDS_ENABLEFILELB  | FDS_SAVEAS_DIALOG | FDS_CENTER;

            strcpy( fd.szFullFile, psdd->szProfilePath);
            if (fd.szFullFile[ 0])
               strcat( fd.szFullFile, "\\");

            strcat( fd.szFullFile, (rc == NO_ERROR) ? szProfileFileName : "*");
            strcat( fd.szFullFile, WLAN_PROFILE_FILEEXT);

            fResult = WinFileDlg( HWND_DESKTOP, hwnd, &fd);
            if ((fResult) && (fd.lReturn == DID_OK))
               {
               // store path
               strcpy( psdd->szProfilePath, fd.szFullFile);
               strcpy( strrchr( psdd->szProfilePath, '\\'), "");

               // append extension, if not given
               if (!strchr( &fd.szFullFile[ strlen( psdd->szProfilePath)], '.'))
                  {
                  if (strlen( fd.szFullFile) + strlen( WLAN_PROFILE_FILEEXT) + 1 < sizeof( fd.szFullFile))
                     strcat( fd.szFullFile, WLAN_PROFILE_FILEEXT);
                  }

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
               rc = ExportProfile( szProfileName, fd.szFullFile);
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
                     CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
                     ULONG          ulItem;
                     PROFILEDATA    pd;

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

               rc = ImportProfile( fd.szFullFile, szProfileName, sizeof( szProfileName));
               if (rc == NO_ERROR)
                  {
                  // add new item and select it
                  ulItem = INSERTITEM_S( hwnd, IDLBX_SELECTPROFILE, szProfileName);
                  SETSELECTION(hwnd, IDLBX_SELECTPROFILE, ulItem);
                  }
               else
                  {
                           CHAR           szPromptError[ 256];
                           CHAR           szPrompt[ 256];

                  // display error message
                  LOADSTRING( psdd->hmodResource, IDSTR_PROMPTERRORIMPORT, szPromptError);
                  sprintf( szPrompt, szPromptError, 
                           fd.szFullFile, rc, rc);
                  WinMessageBox( HWND_DESKTOP, hwnd, szPrompt, __PROGNAME__,
                                 IDPNL_MAIN, MB_ERROR | MB_MOVEABLE | MB_CANCEL);
                  }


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
      // destroy help instance
      if (psdd->pszHelpLibrary)
         WtkDestroyHelpInstance( hwnd);
      break;

   } // switch(msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}
    

// --------------------------------------------------------------------------

ULONG LaunchSelectDialog( HWND hwndOwner, PSELECTDLGDATA psdd)
{
         ULONG          ulResult = DID_CANCEL;

do
   {
   if (!psdd)
      break;

   ulResult = WinDlgBox( HWND_DESKTOP, hwndOwner, SelectDlgProc,
                         psdd->hmodResource, IDDLG_SELECTPRF, psdd);

   } while (FALSE);

return ulResult;
}
