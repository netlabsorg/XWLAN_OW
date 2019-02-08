/*****************Module Header *******************************
*
* Module Name: propertiesdlg.c
*
* Wireless LAN Monitor GUI library properties dialog module
*
* Copyright (c) WLan Project 2003
*
* $Id: propertiesdlg.c,v 1.60 2008-08-17 21:35:38 cla Exp $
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

#define INCL_WTK
#include <wtk.h>

#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DIALOG
#include <trcapi.h>
#include <wpacli.h>

// headers of this dir
#include <common.h>

// headers of drvapi lib
#include <drvapi.h>
#include "abtrace.h"

#define __MODULE__ __APPNAME__ " Properties Dialog Notebook"    // macros
#include "macros.h"

static ULONG          ulInterfaceNumber = WLAN_UNKNOWNIPINTERFACE;

// prototypes
static VOID _restoreGuiValues( HWND hwnd, PVOID pvData);

// ---------------------------------------------------------------------

static VOID _deleteUlongFromList( ULONG ulDeleteEntry, PULONG pulList, ULONG ulEntries)
{
         ULONG          i;
do
   {
   // check parms
   if ((!pulList) ||
       (!ulEntries))
      break;

   // delete id from ULONG list
   for (i = 0; i < ulEntries; i++)
      {
      if (*(pulList + i) == ulDeleteEntry)
         {
         memcpy( pulList + i,
                 pulList + i + 1,
                 (ulEntries - i - 1)  * sizeof( ULONG));
         }
      }

   } while (FALSE);

return;
}

// ---------------------------------------------------------------------

#define WM_USER_STOREPROC (WM_USER + 0x5000)
static MRESULT EXPENTRY _pageSubclassProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{

static   PFNWP          pfnwpOrgWindowProc = NULL;

switch( msg )
   {
   case WM_USER_STOREPROC:
      pfnwpOrgWindowProc = (PFNWP) PVOIDFROMMP( mp1);
      break;

   case WM_DRAWITEM:
      return StatusDrawBitmapItem( hwnd, mp1, mp2, FALSE);
      break;
   }

return pfnwpOrgWindowProc( hwnd, msg, mp1, mp2);
}

// --------------------------------------------------------------------------

static BOOL _setupDriverListbox( HWND hwnd, ULONG ulListboxId, PDRIVERLIST pdl, PSZ pszCurrentDriver)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PDRIVERCONFIG  pdc;
         ULONG          ulItem;

         ULONG          ulSelectItem = LIT_NONE;


// check parms
if ((!pdl) || (!pdl->ulDriverCount))
   return FALSE;

// add items to list
for (i = 0, pdc = pdl->adc; i < pdl->ulDriverCount; i++, pdc++)
   {
   // insert item
   ulItem = INSERTITEM( hwnd, ulListboxId, pdc->szDriverTitle);
   SETITEMHANDLE( hwnd, ulListboxId, ulItem, pdc->szDriverName);
   if (!strcmp( pszCurrentDriver, pdc->szDriverName))
      ulSelectItem = ulItem;
   }

// select current driver or top item
SETSELECTION( hwnd, ulListboxId,
              (ulSelectItem != LIT_NONE) ?
                 ulSelectItem :
                 QUERYTOPITEM( hwnd, ulListboxId));
return TRUE;
}

// --------------------------------------------------------------------------

#define STRIPCHAR '~'
#define CUTSTRING "..."

static BOOL _setupListbox( HWND hwnd, ULONG ulListboxId, HMODULE hmodResource,
                           ULONG ulBaseId, ULONG ulCount)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         CHAR           szItem[ 256];

         BOOL           fIsMenuItemText = FALSE;
         PSZ            p;
         ULONG          ulStripLen = strlen( CUTSTRING);

// add items to list
for (i = 0; i < ulCount; i++)
   {
   // load string
   if (!LOADSTRING( hmodResource, ulBaseId + i, szItem))
      continue;

   // if entry text is taken from a menu item
   // --- strip of all tilde chars
   fIsMenuItemText = FALSE;
   p = szItem;
   while (*p)
      {
      if (*p == STRIPCHAR)
         {
         strcpy( p, p+1);
         fIsMenuItemText = TRUE;
         }
      p++;
      }
   // --- cut off trailing three dots "..."
   if ((fIsMenuItemText) && (strlen( szItem) > ulStripLen))
      {
      p = &szItem[ strlen( szItem) - ulStripLen];
      if (!strcmp( p, CUTSTRING))
         *p = 0;
      }

   // insert item
   INSERTITEM( hwnd, ulListboxId, szItem);
   }

// select top item
SETSELECTION( hwnd, ulListboxId, QUERYTOPITEM( hwnd, ulListboxId));
return TRUE;
}

// --------------------------------------------------------------------------

static BOOL _setupBitmapSizeListbox( HWND hwnd, ULONG ulListboxId, HMODULE hmodResource)
{
         APIRET         rc = NO_ERROR;
         CHAR           szItem[ 256];

         ULONG          ulDefaultItem;
         ULONG          ulBitmapSize = WinQuerySysValue( HWND_DESKTOP, SV_CXICON) / 2;

// load all items separately, because of first two strings only one is used
switch (ulBitmapSize)
   {
   default:
   case 16: ulDefaultItem = IDSTR_DISPLAY_DEFAULT_16; break;
   case 20: ulDefaultItem = IDSTR_DISPLAY_DEFAULT_20; break;
   }

// either 16 or 20 pixel default item
if (LOADSTRING( hmodResource, ulDefaultItem, szItem))
  INSERTITEM( hwnd, ulListboxId, szItem);

if (LOADSTRING( hmodResource, IDSTR_DISPLAY_FORCE_16, szItem))
  INSERTITEM( hwnd, ulListboxId, szItem);

if (LOADSTRING( hmodResource, IDSTR_DISPLAY_FORCE_20, szItem))
  INSERTITEM( hwnd, ulListboxId, szItem);

// select top item
SETSELECTION( hwnd, ulListboxId, QUERYTOPITEM( hwnd, ulListboxId));
return TRUE;
}

// --------------------------------------------------------------------------

static VOID _getDriverInfo( PPROPERTIESDLGDATA  psdd, PSZ pszDriverName,
                            PDRIVERREVDATA pdrd, PBOOL pfNewDriver, PULONG pulInterface)
{
         HFILE          hfileDriver = WLAN_NODRIVER;
         BOOL           fNewDriver = FALSE;
         ULONG          ulIpInterface = 7;
         BOOL           fQueriedFromDriver = FALSE;
do
   {
   // check parms
   if ((!psdd)                ||
       (!pszDriverName)       ||
       (!*pszDriverName))
      break;

   // initialize
   if (pdrd)
      memset( pdrd, 0, sizeof( DRIVERREVDATA));

   // make sure to not open the currently used drivers
   fNewDriver = strcmp( pszDriverName, psdd->pd.szDriverName);
   if (fNewDriver)
      {
      hfileDriver = WLanOpenDriver( pszDriverName);
      if (hfileDriver == WLAN_NODRIVER)
         break;
      }
   else
      hfileDriver = psdd->pcd->hfileDriver;

   // now get the info
   if (pdrd)
      WLanGetDriverInfo( hfileDriver, pdrd);
   ulIpInterface = ClientGetIpInferfaceForDriver( pszDriverName,
                                                  hfileDriver,
                                                  &fQueriedFromDriver);
   *pulInterface = ulIpInterface;

   // hand over driver flag
   if (pfNewDriver)
      *pfNewDriver = fNewDriver;

   } while (FALSE);

// cleanup
if ((fNewDriver) && (hfileDriver != WLAN_NODRIVER))
   WLanCloseDriver( hfileDriver);
return;
}

// --------------------------------------------------------------------------

static VOID _initGuiControls( HWND hwnd, PVOID pvData)
{
         PPROPERTIESDLGDATA  psdd = pvData;
         ULONG             ulWindowId =  WINDOWID(hwnd);


// setup controls
switch (ulWindowId)
   {

   case IDDLG_PROPERTIES_PAGERADIO:
      _setupListbox( hwnd, IDCBX_RADIOSTARTUP,
                     psdd->hmodResource, IDSTR_RADIOPROFILE,
                     IDSTR_RADIOOFF - IDSTR_RADIOPROFILE + 1);
      DLGINITSPIN( hwnd, IDSPB_RADIOSTOPWAIT,
                   MAX_DISABLERADIOONDISCONNECTWAIT,
                   MIN_DISABLERADIOONDISCONNECTWAIT);
      CLICKEDBUTTON( hwnd, IDCHB_RADIOSTOP);
      break;

   case IDDLG_PROPERTIES_PAGESCAN:
      DLGINITSPIN( hwnd, IDSPB_SCANINTERVAL,  MAX_SCANINTERVAL, MIN_SCANINTERVAL);
      DLGINITSPIN( hwnd, IDSPB_SCANRETRIES,   MAX_SCANRETRIES,  MIN_SCANRETRIES);
      break;

   case IDDLG_PROPERTIES_PAGEDEVSELECT:
      // add driver to listbox
      if (!_setupDriverListbox( hwnd, IDCBX_DRVSELECT, psdd->pdl, psdd->pd.szDriverName))
         {
         ENABLEWINDOW( hwnd, IDTXT_DRVSELECT, FALSE);
         ENABLEWINDOW( hwnd, IDCBX_DRVSELECT, FALSE);
         ENABLEWINDOW( hwnd, IDTXT_DEVVERSION, FALSE);
         ENABLEWINDOW( hwnd, IDTXT_DEVCAP, FALSE);
         }

      // store selection for later undo
      psdd->ulItemDriver = QUERYSELECTION( hwnd, IDCBX_DRVSELECT, LIT_FIRST);

      break;

   case IDDLG_PROPERTIES_PAGETCPIP:
      // fill listbox
      _setupListbox( hwnd, IDCBX_CONFLRESOLVE,
                     psdd->hmodResource, IDSTR_CONFLRESOLVE_PROMPT,
                     IDSTR_CONFLRESOLVE_AUTO - IDSTR_CONFLRESOLVE_PROMPT + 1);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: init ulTCPIPConflictResolve=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulTCPIPConflictResolve);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: init ulDhIfOverrideNr=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulDhIfOverrideNr);
      SETTEXTLIMIT( hwnd, IDENT_GATEWAYNAME, psdd->pd.szTCPIPGatewayName);
      CLICKEDBUTTON( hwnd, IDCHB_GATEWAYNAME);
      CLICKEDBUTTON( hwnd, IDCHB_SETLLAADDRESS);
      break;

   case IDDLG_PROPERTIES_PAGETCPIP2:
      {  // 20131026 AB search for dhclient and show version in dialog
      char buffer[256];
      APIRET rc;
      ULONG color;

      color = CLR_RED;
      rc = TcpCheckDhClient(buffer, sizeof(buffer) );
      if ( !rc )
         {
         TrcMsgLine( TRC_MSGTYPE, "rc=%d, buffer='%s'", rc, buffer);
         buffer[64] = '\0';
         color = CLR_BLUE;
         if (!strstr(buffer, "isc-dhclient-V3") )
            {
            char buf2[256];

            TrcMsgLine( TRC_MSGTYPE, "dhclient version not tested");
            strcat (buffer, " ");
            QUERYTEXTVALUE( hwnd, IDTXT_NOTTESTED, buf2);
            strcat (buffer, buf2);
            color = CLR_RED;
            }
         SETTEXTVALUE( hwnd, IDTXT_DHCLIENTVERSION2, buffer);
         }
      else TrcMsgLine( TRC_MSGTYPE, "dhclient.exe not found");
      SETTEXTCOLOR (hwnd, IDTXT_DHCLIENTVERSION2, color);

      CLICKEDBUTTON( hwnd, IDCHB_DHCPLOG);
      CLICKEDBUTTON( hwnd, IDCHB_DHCPCONFIGURE);
      SETTEXTLIMIT( hwnd, IDENT_DHCPLOGFILE, psdd->pd.szLogfile);
      CLICKEDBUTTON( hwnd, IDCHB_DHCLIENTBEEP);
      // fill listbox
      _setupListbox( hwnd, IDCBX_DHIFOVERRIDENR,
                     psdd->hmodResource, IDSTR_DHIFOVERRIDENR_0, IDSTR_DHIFOVERRIDENR_9 - IDSTR_DHIFOVERRIDENR_0 + 1);
      CLICKEDBUTTON( hwnd, IDCHB_DHIFOVERRIDE);
      // 20131214 AB ToDo: temporarily disabled as currently not implemented with dhclient
      SETCHECKVALUE( hwnd, IDCHB_DHCPRESETCLIENTDB, FALSE);
      ENABLEWINDOW( hwnd, IDCHB_DHCPRESETCLIENTDB, FALSE);
      // end 20131214 AB ToDo: temporarily disabled as currently not implemented with dhclient

      break;
      }

   case IDDLG_PROPERTIES_PAGEWPASUPP:
      {  // 20131026 AB search for wpa supplicant and show version in dialog
      char buffer[_MAX_PATH] = "";
      char pszPath[_MAX_PATH] = "";
      char buf2[2 * _MAX_PATH];
      APIRET rc;
      ULONG color;
			char *XwlanTechPreview;

      CLICKEDBUTTON( hwnd, IDCHB_WPACONF);
      SETTEXTLIMIT( hwnd, IDENT_DHCPLOGFILE, _MAX_PATH);
      // 20181209 AB ToDo: enable when processing is implemented (and env var XWLAN_TECHNOLOGIE_PREVIEW is set)
			XwlanTechPreview=getenv("XWLAN_TECHNOLOGIE_PREVIEW");
			if (XwlanTechPreview != NULL) {
				ENABLEWINDOW( hwnd, IDCHB_WPACONF, TRUE);
				ENABLEWINDOW( hwnd, IDENT_WPACONFFILE, FALSE);		// 20181209 ToDo: allow conf file name change
				}
			else {
				ENABLEWINDOW( hwnd, IDCHB_WPACONF, FALSE);
				ENABLEWINDOW( hwnd, IDENT_WPACONFFILE, FALSE);
				}
			SETTEXTLIMIT (hwnd, IDTXT_WPAVERSION2, _MAX_PATH + 32);
      SETTEXTLIMIT (hwnd, IDTXT_WPAPATH, _MAX_PATH + 32);
      color = CLR_RED;
      rc = WpaCheckSupplicant(buffer, sizeof(buffer), pszPath, sizeof(pszPath) );
      if ( !rc )
         {
         TrcMsgLine( TRC_MSGTYPE, "rc=%d, buffer='%s'", rc, buffer);
         //buffer[64] = '\0';
         color = CLR_BLUE;
         SETTEXTVALUE( hwnd, IDTXT_WPAVERSION2, buffer);
         if (!strstr(buffer, "wpa_supplicant v2") )
            {

            TrcMsgLine( TRC_MSGTYPE, "wpa_supplicant version not tested");
            QUERYTEXTVALUE( hwnd, IDTXT_NOTTESTED, buf2);
            strcat (buf2, buffer);
            color = CLR_RED;
            SETTEXTVALUE( hwnd, IDTXT_WPAVERSION2, buf2);
            }
         }
      else
         {
         TrcMsgLine( TRC_MSGTYPE, "wpa_supplicant.exe not found");
         QUERYTEXTVALUE( hwnd, IDTXT_WPAVERSION2, buf2);
/*         strcat (buf2, "  -  ");
         strcat (buf2, buffer);
         SETTEXTVALUE( hwnd, IDTXT_WPAVERSION2, buf2); */
         }

      SETTEXTCOLOR (hwnd, IDTXT_WPAVERSION2, color);
      SETTEXTCOLOR (hwnd, IDTXT_WPAPATH, color);
      strcat(pszPath, "\\");
      SETTEXTVALUE( hwnd, IDTXT_WPAPATH, pszPath);

      _setupListbox( hwnd, IDCBX_WPADEBLEVEL,
                     psdd->hmodResource, IDSTR_WPA_DEBUGLEVEL_MSGDUMP,
                     IDSTR_WPA_DEBUGLEVEL_ERROR - IDSTR_WPA_DEBUGLEVEL_MSGDUMP + 1);

			DLGINITSPIN( hwnd, IDSPB_WPAWINCOL,  MAX_WPAWINCOLUMNS, MIN_WPAWINCOLUMNS);
			DLGINITSPIN( hwnd, IDSPB_WPAWINROW,  MAX_WPAWINROWS, MIN_WPAWINROWS);
      break;
      }

   case IDDLG_PROPERTIES_PAGESCRIPT:
      SETTEXTLIMIT( hwnd, IDENT_SCRIPTPATH, psdd->pd.szScriptPath);
      CLICKEDBUTTON( hwnd, IDCHB_ENABLESCRIPTS);
      break;

   case IDDLG_PROPERTIES_PAGEMOUSE:
      _setupListbox( hwnd, IDCBX_MB1DBLCLICK,
                     psdd->hmodResource, IDSTR_MB1DBL_NEXTPRFSCAN,
                     MOUSE__MAX_MB1DBL);

      _setupListbox( hwnd, IDCBX_SMB1DBLCLICK,
                     psdd->hmodResource, IDSTR_MB1DBL_NEXTPRFSCAN,
                     MOUSE__MAX_MB1DBL);

      _setupListbox( hwnd, IDCBX_CMB1DBLCLICK,
                     psdd->hmodResource, IDSTR_MB1DBL_NEXTPRFSCAN,
                     MOUSE__MAX_MB1DBL);

      _setupListbox( hwnd, IDCBX_AMB1DBLCLICK,
                     psdd->hmodResource, IDSTR_MB1DBL_NEXTPRFSCAN,
                     MOUSE__MAX_MB1DBL);
      break;

   case IDDLG_PROPERTIES_PAGEDISPLAY:
      _setupBitmapSizeListbox( hwnd, IDCBX_BITMAPSIZE, psdd->hmodResource);
      _setupListbox( hwnd, IDCBX_BITMAPROTATION,
                     psdd->hmodResource, IDSTR_ROTATION_0,
                     IDSTR_ROTATION_270 - IDSTR_ROTATION_0 + 1);
      break;

   case IDDLG_PROPERTIES_PAGEDISPLAY2:
      // subclass window and send address of old procedure right away
      WinSendMsg( hwnd, WM_USER_STOREPROC, MPFROMP( WinSubclassWindow( hwnd, _pageSubclassProc)), 0);
      break;

   case IDDLG_PROPERTIES_PAGEINFO:     // 20131001 AB added date/time and debug info
      {
      CHAR           szItemText[ _MAX_PATH];
      PSZ            p;
      APIRET         rc;
      int            i;

      szItemText[ 0] = 0;
      rc = QUERYTEXTVALUE( hwnd, IDTXT_WPSTKVER, szItemText);
      szItemText[sizeof (szItemText) - 40] = '\0';    // 20180107 AB ensure there is enough space for strings below
      strcat( szItemText, " v");
      WtkQueryVersion( &szItemText[ strlen( szItemText)], sizeof( szItemText) - strlen( szItemText));
/*  20180203 AB, no need to remove the . from wpstk version, 1.7.1 is fine as 1.71 was previously,
      p = strrchr( szItemText, '.');
      // strcpy( p, p + 1);   // 20180107 AB with some libraries this is not allowed for overlapping buffers so use memmove instead
      i = strlen (p + 1);
      if (i > 10) i = 10;     // 20180107 AB guard against overflow below
      memmove (  p, p + 1, i);
      szItemText[strlen(szItemText) - i] = '\0';
*/      SETTEXTVALUE( hwnd, IDTXT_WPSTKVER, szItemText);

      QUERYTEXTVALUE( hwnd, IDTXT_VERSION, szItemText);
      szItemText[sizeof (szItemText) - 40] = '\0';    // 20180107 AB ensure there is enough space for strings below
      strncat( szItemText, REVISION, 10);
      strcat( szItemText, " (" __DATE__ " " __TIME__ ")" );
      #ifdef DEBUG
         strcat( szItemText, " DEBUG");
      #endif
      SETTEXTVALUE( hwnd, IDTXT_VERSION, szItemText);
      }
      break;

   }

return;
}

// --------------------------------------------------------------------------

static VOID _controlGuiValues( HWND hwnd, PVOID pvData, MPARAM mp1, MPARAM mp2)
{
         PPROPERTIESDLGDATA  psdd = pvData;
         ULONG             ulWindowId =  WINDOWID(hwnd);

//TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: mp1=0x%0X", __FILE__, __LINE__, __FUNCTION__,  SHORT1FROMMP(mp1) );
	
switch( SHORT1FROMMP( mp1))
   {
   case IDCHB_RADIOSTOP:
      psdd->pd.fDisableRadioOnDisconnect = QUERYCHECKVALUE( hwnd, IDCHB_RADIOSTOP);
      ENABLEWINDOW( hwnd, IDTXT_RADIOSTOPWAIT, psdd->pd.fDisableRadioOnDisconnect);
      ENABLEWINDOW( hwnd, IDSPB_RADIOSTOPWAIT, psdd->pd.fDisableRadioOnDisconnect);
      break;

   case IDPBS_EDITSCRIPT:
      EditScript( psdd->pd.szScriptPath);
      break;

   case IDPBS_VIEWLOG:
      ViewScriptLog( psdd->pd.szScriptPath);
      break;

   case IDPBS_OPEN:
      {
               ULONG          i;
               HOBJECT        hobject;

      // open folder as object
      hobject = WinQueryObject( psdd->pd.szScriptPath);
      if (hobject)
         {
         for (i = 0; i < 2; i++)
            {
            WinSetObjectData( hobject, "CCVIEW=NO;OPEN=DEFAULT;");
            }
         }
      else
         WinAlarm( HWND_DESKTOP, WA_ERROR);
      }
      break;

   case IDPBS_MOREINFO:
      ClientLoadInfFile( psdd->pszInfLibrary, NULL);
      break;

   case IDPBS_LOADSET:
      {
               DIRDLG         dd;
               BOOL           fResult;
               CHAR           szTitle[ _MAX_PATH];

      // load title
      LOADSTRING( psdd->hmodResource, IDSTR_TITLE_LOADBITMAPSET, szTitle);

      // setup data
      memset( &dd, 0, sizeof( dd));
      dd.cbSize     = sizeof( dd);
      dd.fl         = WTK_DDS_CENTER;
      dd.pszTitle   = szTitle;
      strcpy( dd.szFullDir, psdd->pd.szLastBitmapDir);

      // launch dialog
      fResult = WtkDirDlg( HWND_DESKTOP, hwnd, &dd);
      if ((fResult) && (dd.lReturn == DID_OK))
         {
         if (ClientDetermineNewBitmapSet( psdd->pcd, dd.szFullDir, &psdd->pd.sbfl, &psdd->pd.sbfl))
            {
            psdd->fBitmapsChanged = TRUE;
            StatusInitializeBitmapContainer( hwnd, psdd->hmodResource, IDCNR_BITMAPSET, &psdd->pd.sbfl);
            }
         }
      }
      break;

   case IDCBX_DRVSELECT:

      if ((SHORT2FROMMP( mp1) == CBN_LBSELECT) ||
          (SHORT2FROMMP( mp1) == CBN_ENTER))
         {
                  ULONG          ulItem;
                  PSZ            pszDriverName;
                  DRIVERREVDATA  drd;
                  CHAR           szText[ _MAX_PATH];
                  HFILE          hfileDriver;
                  HEV            hevDriverAccess;
                  ULONG          ulIpInterface;
                  BOOL           fQueriedFromDriver;
                  BOOL           fNewDriver = FALSE;


         // get current selected drivername
         ulItem = QUERYSELECTION( hwnd, IDCBX_DRVSELECT, LIT_FIRST);
         pszDriverName = QUERYITEMHANDLE( hwnd, IDCBX_DRVSELECT, ulItem);
         if (!pszDriverName)
            break;

         // determine driver info
         _getDriverInfo( psdd, pszDriverName,
                         &drd, &fNewDriver, &ulInterfaceNumber);

         TrcMsgLine( TRC_MSGTYPE, "_getDriverInfo returned lan interface=%lu", ulInterfaceNumber);

         // assemble version info
         sprintf( szText, "%s  V%u.%02u", pszDriverName, drd.usMajorRev, drd.usMinorRev);
         SETTEXTVALUE( hwnd, IDSTA_DEVVERSION, szText);

         // assemble capabilities info
         szText[ 0] = 0;
         if (drd.ulCapabilities & WLAN_CAP_GET_SIGNAL)
            strcat( szText, ", get signal");
         if (drd.ulCapabilities & WLAN_CAP_WEP)
            strcat( szText, ", WEP encryption");
         if (drd.ulCapabilities & WLAN_CAP_WPA)
            strcat( szText, ", WPA encryption");
         if (drd.ulCapabilities & WLAN_CAP_TALLIES)
            strcat( szText, ", tallies");
         if (drd.ulCapabilities & WLAN_CAP_INF_SIGNAL)
            strcat( szText, ", signal info");
         if (drd.ulCapabilities & WLAN_CAP_SET_CONFIG)
            strcat( szText, ", set config");
         if (drd.ulCapabilities & WLAN_CAP_RAW_CMD)
            strcat( szText, ", raw commands");
         if (drd.ulCapabilities & WLAN_CAP_RADIO_CONTROL)
            strcat( szText, ", radio control");
         if (szText[ 0])
            {
            strcpy( szText, &szText[ 2]);
            strcat( szText, " ");
            }
         sprintf( &szText[ strlen( szText)], "(0x%04x)", drd.ulCapabilities);
         SETTEXTVALUE( hwnd, IDSTA_DEVCAP, szText);

         // store name of new driver for to be accessed on close of the notebook
         psdd->fDriverChanged = fNewDriver;
         strcpy( psdd->szNewDriverName, (psdd->fDriverChanged) ? pszDriverName : "");

         }
      break; // case IDCBX_DRVSELECT:

   case IDPBS_BROWSE:
      {
               DIRDLG         dd;
               BOOL           fResult;
               CHAR           szTitle[ _MAX_PATH];

      // load title
      LOADSTRING( psdd->hmodResource, IDSTR_TITLE_SETSCRIPTDIR, szTitle);

      // setup data
      memset( &dd, 0, sizeof( dd));
      dd.cbSize     = sizeof( dd);
      dd.fl         = WTK_DDS_CENTER;
      dd.pszTitle   = szTitle;
      strcpy( dd.szFullDir, psdd->pd.szScriptPath);

      // launch dialog
      fResult = WtkDirDlg( HWND_DESKTOP, hwnd, &dd);
      if ((fResult) && (dd.lReturn == DID_OK))
         {
         strcpy( psdd->pd.szScriptPath, dd.szFullDir);

         // update page by restore
         _restoreGuiValues( hwnd, pvData);
         }
      }
      break; // case IDPBS_BROWSE:

   case IDCHB_ENABLESCRIPTS:
      {
               BOOL           fEnableScripts;

      fEnableScripts = QUERYCHECKVALUE( hwnd, IDCHB_ENABLESCRIPTS);
      ENABLEWINDOW( hwnd, IDTXT_SCRIPTPATH,     fEnableScripts);
      ENABLEWINDOW( hwnd, IDENT_SCRIPTPATH,     fEnableScripts);
      ENABLEWINDOW( hwnd, IDPBS_BROWSE,         fEnableScripts);
      ENABLEWINDOW( hwnd, IDPBS_OPEN,           fEnableScripts);
      ENABLEWINDOW( hwnd, IDCHB_WAITFORSCRIPTS, fEnableScripts);

      if (fEnableScripts)
         {
                  CHAR           szFile[ _MAX_PATH];

         QueryScriptName( psdd->pd.szScriptPath, szFile, sizeof( szFile));
         ENABLEWINDOW( hwnd, IDPBS_EDITSCRIPT, WtkFileExists( szFile));

         QueryScriptLogName( psdd->pd.szScriptPath, szFile, sizeof( szFile));
         ENABLEWINDOW( hwnd, IDPBS_VIEWLOG, WtkFileExists( szFile));
         }
      else
         {
         ENABLEWINDOW( hwnd, IDPBS_EDITSCRIPT, FALSE);
         ENABLEWINDOW( hwnd, IDPBS_VIEWLOG,    FALSE);
         }
      }
      break; // case IDCHB_ENABLESCRIPTS:

   case IDCHB_GATEWAYNAME:
      {
               BOOL           fActivate;

      fActivate = QUERYCHECKVALUE( hwnd, IDCHB_GATEWAYNAME);
      ENABLEWINDOW( hwnd, IDTXT_GATEWAYNAME, fActivate);
      ENABLEWINDOW( hwnd, IDENT_GATEWAYNAME, fActivate);
      }
      break; // case IDCHB_GATEWAYNAME:

   case IDCHB_DHCPCONFIGURE:
      {
      BOOL           fConfigEnable;
      BOOL           fLoggingEnable;
      BOOL           fDhclientBeepEnable;
      BOOL           fDhIfOverride;
      ULONG          ulDhIfOverrideNr;
      char           buffer[256];
      char *         p;

      fConfigEnable = QUERYCHECKVALUE( hwnd, IDCHB_DHCPCONFIGURE);
      fLoggingEnable = QUERYCHECKVALUE( hwnd, IDCHB_DHCPLOG) && fConfigEnable;
      fDhclientBeepEnable = QUERYCHECKVALUE( hwnd, IDCHB_DHCLIENTBEEP);
      fDhIfOverride = QUERYCHECKVALUE( hwnd, IDCHB_DHIFOVERRIDE);

      // replace interface number reported by driver in dialog text
      if (ulInterfaceNumber <= 9)
         {
         QUERYTEXTVALUE( hwnd, IDCHB_DHIFOVERRIDE, buffer );
         if ( p = strstr (buffer, "lanX") ) *(p + 3) = ulInterfaceNumber + 0x30;    // replace lanX with current lan number
         SETTEXTVALUE( hwnd, IDCHB_DHIFOVERRIDE, buffer );
         }

      // ENABLEWINDOW( hwnd, IDCHB_DHCPRESETCLIENTDB, fConfigEnable);       // 20131214 AB ToDo: temporarily disabled as currently not implemented with dhclient
      ENABLEWINDOW( hwnd, IDCHB_DHCPLOG,           fConfigEnable);
      ENABLEWINDOW( hwnd, IDTXT_DHCPLOGFILE,       fLoggingEnable);
      ENABLEWINDOW( hwnd, IDENT_DHCPLOGFILE,       fLoggingEnable);
      ENABLEWINDOW( hwnd, IDCHB_DHCPRESETLOG,      fLoggingEnable);
      ENABLEWINDOW( hwnd, IDCHB_DHIFOVERRIDE,      fConfigEnable);
//      ENABLEWINDOW( hwnd, IDTXT_DHIFOVERRIDENR,    fConfigEnable);
      ENABLEWINDOW( hwnd, IDCBX_DHIFOVERRIDENR,    fConfigEnable && fDhIfOverride);
      }
      break; // case IDCHB_CONFIGURE:

   case IDCHB_DHCPLOG:
      {
               BOOL           fLoggingEnable;

      fLoggingEnable = QUERYCHECKVALUE( hwnd, IDCHB_DHCPLOG);
      ENABLEWINDOW( hwnd, IDTXT_DHCPLOGFILE,       fLoggingEnable);
      ENABLEWINDOW( hwnd, IDENT_DHCPLOGFILE,       fLoggingEnable);
      ENABLEWINDOW( hwnd, IDCHB_DHCPRESETLOG,      fLoggingEnable);
      }
      break; // case IDCHB_LOG:

   case IDCHB_DHIFOVERRIDE:
      {
      BOOL           fConfigEnable;
      BOOL           fDhIfOverride;

      fConfigEnable = QUERYCHECKVALUE( hwnd, IDCHB_DHCPCONFIGURE);
      fDhIfOverride = QUERYCHECKVALUE( hwnd, IDCHB_DHIFOVERRIDE);

      ENABLEWINDOW( hwnd, IDCBX_DHIFOVERRIDENR,    fConfigEnable && fDhIfOverride);
      }
      break; // case IDCHB_DHIFOVERRIDE:
			
	case IDSPB_WPAWINCOL:
			{
			if (SHORT2FROMMP( mp1) == SPBN_ENDSPIN )
				{
				DLGQUERYSPINNUMVALUE( hwnd, IDSPB_WPAWINCOL, &psdd->pd.ulWpaWinColumns);
				// check if window size is bigger than possible with VIO
				while (psdd->pd.ulWpaWinColumns * psdd->pd.ulWpaWinRows > 8160)
					{
					psdd->pd.ulWpaWinRows--;
					}
				DLGSETSPIN( hwnd, IDSPB_WPAWINROW, psdd->pd.ulWpaWinRows);
				}
			}
      break; // IDSPB_WPAWINCOL
	
	case IDSPB_WPAWINROW:
			{
			if (SHORT2FROMMP( mp1) == SPBN_ENDSPIN )
				{
				DLGQUERYSPINNUMVALUE( hwnd, IDSPB_WPAWINROW, &psdd->pd.ulWpaWinRows);
				// check if window size is bigger than possible with VIO
				while (psdd->pd.ulWpaWinColumns * psdd->pd.ulWpaWinRows > 8160)
					{
					psdd->pd.ulWpaWinColumns--;
					}
				DLGSETSPIN( hwnd, IDSPB_WPAWINCOL, psdd->pd.ulWpaWinColumns);
				}
			}
      break; // IDSPB_WPAWINROW

	case IDCHB_WPACONF:
			{	// 20181216 AB ToDo:
      BOOL           fWpaConfigFile;
			
      fWpaConfigFile = QUERYCHECKVALUE( hwnd, IDCHB_WPACONF);
			}
      break; // IDCHB_WPACONF
	
	 } // switch( SHORT1FROMMP( mp1))
return;
}

// --------------------------------------------------------------------------

static VOID _saveGuiValues( HWND hwnd, PVOID pvData)
{
         PPROPERTIESDLGDATA  psdd = pvData;
         ULONG             ulWindowId =  WINDOWID(hwnd);

ulWindowId =  WINDOWID( hwnd);
switch (ulWindowId)
   {
   case IDDLG_PROPERTIES_PAGERADIO:
      psdd->pd.ulEnableRadioOnStartup    = QUERYSELECTION( hwnd, IDCBX_RADIOSTARTUP, LIT_FIRST);
      psdd->pd.fDisableRadioOnShutdown   = QUERYCHECKVALUE( hwnd, IDCHB_RADIOSHUTDOWN);
      psdd->pd.fDisableRadioOnDisconnect = QUERYCHECKVALUE( hwnd, IDCHB_RADIOSTOP);
      DLGQUERYSPINNUMVALUE( hwnd, IDSPB_RADIOSTOPWAIT, &psdd->pd.ulDisableRadioOnDisconnectWait);
      break;

   case IDDLG_PROPERTIES_PAGESCAN:
      psdd->pd.fScanProfilesOnStartup     = QUERYCHECKVALUE( hwnd, IDCHB_SCANONSTARTUP);
      psdd->pd.fScanProfilesOnReinsertion = QUERYCHECKVALUE( hwnd, IDCHB_SCANONREINSERT);
      DLGQUERYSPINNUMVALUE( hwnd, IDSPB_SCANINTERVAL, &psdd->pd.ulScanIntervalSeconds);
      DLGQUERYSPINNUMVALUE( hwnd, IDSPB_SCANRETRIES, &psdd->pd.ulScanRetries);
      break;

   case IDDLG_PROPERTIES_PAGEMOUSE:
      psdd->pd.ulActionMB1DBL  = QUERYSELECTION( hwnd, IDCBX_MB1DBLCLICK,  LIT_FIRST);
      psdd->pd.ulActionSMB1DBL = QUERYSELECTION( hwnd, IDCBX_SMB1DBLCLICK, LIT_FIRST);
      psdd->pd.ulActionCMB1DBL = QUERYSELECTION( hwnd, IDCBX_CMB1DBLCLICK, LIT_FIRST);
      psdd->pd.ulActionAMB1DBL = QUERYSELECTION( hwnd, IDCBX_AMB1DBLCLICK, LIT_FIRST);
      break;

   case IDDLG_PROPERTIES_PAGEDISPLAY:
      psdd->pd.ulBitmapStyle    = QUERYSELECTION( hwnd, IDCBX_BITMAPSIZE,     LIT_FIRST);
      psdd->pd.ulBitmapRotation = QUERYSELECTION( hwnd, IDCBX_BITMAPROTATION, LIT_FIRST);
      break;

   case IDDLG_PROPERTIES_PAGETCPIP:
      psdd->pd.ulTCPIPTriggerWan      = QUERYCHECKVALUE( hwnd, IDCHB_TRIGGERWAN);
      psdd->pd.fTCPIPExecuteSetup     = QUERYCHECKVALUE( hwnd, IDCHB_EXECSETUP);
      psdd->pd.ulTCPIPConflictResolve = QUERYSELECTION( hwnd, IDCBX_CONFLRESOLVE, LIT_FIRST);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: restore ulTCPIPConflictResolve=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulTCPIPConflictResolve);
      psdd->pd.fTCPIPSetGatewayName   = QUERYCHECKVALUE( hwnd, IDCHB_GATEWAYNAME);
      psdd->pd.fTCPIPSetLLAAddress    = QUERYCHECKVALUE( hwnd, IDCHB_SETLLAADDRESS);
      QUERYTEXTVALUE( hwnd, IDENT_GATEWAYNAME, psdd->pd.szTCPIPGatewayName);
      break;

   case IDDLG_PROPERTIES_PAGETCPIP2:
      psdd->pd.fEnableConfigure     = QUERYCHECKVALUE( hwnd, IDCHB_DHCPCONFIGURE);
      psdd->pd.fResetClientDb       = QUERYCHECKVALUE( hwnd, IDCHB_DHCPRESETCLIENTDB);
      psdd->pd.fEnableLog           = QUERYCHECKVALUE( hwnd, IDCHB_DHCPLOG);
      psdd->pd.fDhclientBeepEnable  = QUERYCHECKVALUE( hwnd, IDCHB_DHCLIENTBEEP);
      psdd->pd.fDhIfOverride        = QUERYCHECKVALUE( hwnd, IDCHB_DHIFOVERRIDE);
      psdd->pd.ulDhIfOverrideNr     = QUERYSELECTION( hwnd, IDCBX_DHIFOVERRIDENR, LIT_FIRST);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: ulDhIfOverrideNr=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulDhIfOverrideNr);
      QUERYTEXTVALUE( hwnd, IDENT_DHCPLOGFILE, psdd->pd.szLogfile);
      psdd->pd.fResetLog        = QUERYCHECKVALUE( hwnd, IDCHB_DHCPRESETLOG);

      // 20141024 AB override interface for dhclient if enabled
			if (psdd->pd.fEnableConfigure && psdd->pd.fDhIfOverride)
        {
        psdd->pd.ulIpInterface = psdd->pd.ulDhIfOverrideNr;
        TrcMsgLine( TRC_MSGTYPE, "%s:%u interface number override to=%lu", __FUNCTION__, __LINE__, psdd->pd.ulIpInterface);
        }
      else psdd->pd.ulIpInterface = ulInterfaceNumber;

      break;

   case IDDLG_PROPERTIES_PAGEWPASUPP:
      psdd->pd.fWpaSupplicantVisible = QUERYCHECKVALUE( hwnd, IDCHB_WPASHOW);
      psdd->pd.ulWpaSupplicantDebuglevel = QUERYSELECTION( hwnd, IDCBX_WPADEBLEVEL, LIT_FIRST);
      DLGQUERYSPINNUMVALUE( hwnd, IDSPB_WPAWINCOL, &psdd->pd.ulWpaWinColumns);
      DLGQUERYSPINNUMVALUE( hwnd, IDSPB_WPAWINROW, &psdd->pd.ulWpaWinRows);
      // 20181209 AB ToDo: settings for wpa_supplicant.conf
      psdd->pd.fWpaConfigFile        = QUERYCHECKVALUE( hwnd, IDCHB_WPACONF);
      QUERYTEXTVALUE( hwnd, IDENT_WPACONFFILE, psdd->pd.szWpaConfigFile);
			break;

   case IDDLG_PROPERTIES_PAGESCRIPT:
      psdd->pd.fEnableScripts   = QUERYCHECKVALUE( hwnd, IDCHB_ENABLESCRIPTS);
      psdd->pd.fWaitForScripts  = QUERYCHECKVALUE( hwnd, IDCHB_WAITFORSCRIPTS);
      QUERYTEXTVALUE( hwnd, IDENT_SCRIPTPATH, psdd->pd.szScriptPath);
      break;

   case IDDLG_PROPERTIES_PAGEERROR:
      psdd->pd.fEnableProfileErrorBeep = QUERYCHECKVALUE( hwnd, IDCHB_BEEPPROFILEERR);
      psdd->pd.fEnableConfigErrorBeep = QUERYCHECKVALUE( hwnd, IDCHB_BEEPCONFIGERR);
      psdd->pd.fEnableRangeBeep  = QUERYCHECKVALUE( hwnd, IDCHB_BEEPRANGE);
      break;
   }

return;
}

// --------------------------------------------------------------------------

static VOID _defaultGuiValues( HWND hwnd, PVOID pvData)
{
         PPROPERTIESDLGDATA  psdd = pvData;
         ULONG             ulWindowId =  WINDOWID(hwnd);
         CHAR              szFilename[ CCHMAXPATH];

switch (ulWindowId)
   {

   case IDDLG_PROPERTIES_PAGERADIO:
      SETSELECTION( hwnd, IDCBX_RADIOSTARTUP, DEFAULT_ENABLERADIOONSTARTUP);
      SETCHECKVALUE( hwnd, IDCHB_RADIOSHUTDOWN, DEFAULT_DISABLERADIOONSHUTDOWN);
      SETCHECKVALUE( hwnd, IDCHB_RADIOSTOP, DEFAULT_DISABLERADIOONDISCONNECT);
      DLGSETSPIN( hwnd, IDSPB_RADIOSTOPWAIT, DEFAULT_DISABLERADIOONDISCONNECTWAIT);
      break;

   case IDDLG_PROPERTIES_PAGESCAN:
      SETCHECKVALUE( hwnd, IDCHB_SCANONSTARTUP,  DEFAULT_SCANONSTARTUP);
      SETCHECKVALUE( hwnd, IDCHB_SCANONREINSERT, DEFAULT_SCANONREINSERT);
      DLGSETSPIN( hwnd, IDSPB_SCANINTERVAL, DEFAULT_SCANINTERVALSECONDS);
      DLGSETSPIN( hwnd, IDSPB_SCANRETRIES,  DEFAULT_SCANRETRIES);
      break;

   case IDDLG_PROPERTIES_PAGEMOUSE:
      SETSELECTION( hwnd, IDCBX_MB1DBLCLICK,  DEFAULT_MB1DBLCLICK);
      SETSELECTION( hwnd, IDCBX_SMB1DBLCLICK, DEFAULT_SMB1DBLCLICK);
      SETSELECTION( hwnd, IDCBX_CMB1DBLCLICK, DEFAULT_CMB1DBLCLICK);
      SETSELECTION( hwnd, IDCBX_AMB1DBLCLICK, DEFAULT_AMB1DBLCLICK);
      break;

   case IDDLG_PROPERTIES_PAGEDISPLAY:
      SETSELECTION( hwnd, IDCBX_BITMAPSIZE,     DEFAULT_BITMAPSTYLE);
      SETSELECTION( hwnd, IDCBX_BITMAPROTATION, DEFAULT_BITMAPROTATION);
      break;

   case IDDLG_PROPERTIES_PAGEDISPLAY2:
      memset( &psdd->pd.sbfl, 0, sizeof( psdd->pd.sbfl));
      StatusInitializeBitmapContainer( hwnd, psdd->hmodResource, IDCNR_BITMAPSET, &psdd->pd.sbfl);
      break;

   case IDDLG_PROPERTIES_PAGETCPIP:
      SETCHECKVALUE( hwnd, IDCHB_TRIGGERWAN, DEFAULT_TCPIPTRIGGERWAN);
      SETCHECKVALUE( hwnd, IDCHB_EXECSETUP, DEFAULT_TCPIPEXECUTESETUP);
      SETSELECTION( hwnd, IDCBX_CONFLRESOLVE, DEFAULT_TCPIPCONFLICTRESOLVE);
      SETCHECKVALUE( hwnd, IDCHB_GATEWAYNAME, DEFAULT_TCPIPSETGATEWAYNAME);
      SETCHECKVALUE( hwnd, IDCHB_SETLLAADDRESS, DEFAULT_TCPIPSETLLAADDRESS);
      CLICKEDBUTTON( hwnd, IDCHB_GATEWAYNAME);
      break;

   case IDDLG_PROPERTIES_PAGETCPIP2:
      SETCHECKVALUE( hwnd, IDCHB_DHCPCONFIGURE ,    DEFAULT_DHCPCFG_ENABLECONFIGURE);
      SETCHECKVALUE( hwnd, IDCHB_DHCPRESETCLIENTDB, DEFAULT_DHCPCFG_RESETCLIENTDB);
      SETCHECKVALUE( hwnd, IDCHB_DHCPLOG,           DEFAULT_DHCPCFG_ENABLELOG);
      SETCHECKVALUE( hwnd, IDCHB_DHCLIENTBEEP,      DEFAULT_DHCPCFG_DHCLIENTBEEP);
      SETCHECKVALUE( hwnd, IDCHB_DHIFOVERRIDE,      DEFAULT_DHCPCFG_DHIFOVERRIDE);
      SETSELECTION( hwnd, IDCBX_DHIFOVERRIDENR,     DEFAULT_DHCPCFG_DHIFOVERRIDENR);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) default ulDhIfOverrideNr=%lu, Default=%lu", __FILE__, __LINE__, psdd->pd.ulDhIfOverrideNr, DEFAULT_DHCPCFG_DHIFOVERRIDENR);
      GetDefaultDHCPLogFile( szFilename, sizeof( szFilename));
      SETTEXTVALUE( hwnd, IDENT_DHCPLOGFILE,        szFilename);
      SETCHECKVALUE( hwnd, IDCHB_DHCPRESETLOG,      DEFAULT_DHCPCFG_RESETLOG);
      CLICKEDBUTTON( hwnd, IDCHB_DHCPLOG);
      CLICKEDBUTTON( hwnd, IDCHB_DHCPCONFIGURE);
      CLICKEDBUTTON( hwnd, IDCHB_DHCLIENTBEEP);
      CLICKEDBUTTON( hwnd, IDCHB_DHIFOVERRIDE);

      ENABLEWINDOW( hwnd, IDCHB_DHCPRESETCLIENTDB, FALSE);            // 20131214 AB ToDo: temporarily disabled as currently not implemented with dhclient
      break;

   case IDDLG_PROPERTIES_PAGEWPASUPP:
      SETCHECKVALUE( hwnd, IDCHB_WPASHOW, DEFAULT_WPASUPPLICANTVISIBLE);
      SETSELECTION( hwnd, IDCBX_WPADEBLEVEL, DEFAULT_WPASUPPLICANTDEBUGLEVEL);
      DLGSETSPIN( hwnd, IDSPB_WPAWINCOL,  DEFAULT_WPAWINCOLUMNS);
      DLGSETSPIN( hwnd, IDSPB_WPAWINROW,  DEFAULT_WPAWINROWS);
      SETCHECKVALUE( hwnd, IDCHB_WPACONF, DEFAULT_WPAWPACONF);
      SETTEXTVALUE( hwnd, IDENT_WPACONFFILE, DEFAULT_WPAWPACONFFILE);
      break;

   case IDDLG_PROPERTIES_PAGESCRIPT:
      {
               APIRET         rc = NO_ERROR;
               CHAR           szScriptPath[ _MAX_PATH];


      SETCHECKVALUE( hwnd, IDCHB_ENABLESCRIPTS, DEFAULT_ENABLESCRIPTS);

      rc = PropertiesGetScriptPath( szScriptPath, sizeof( szScriptPath));
      if (rc == NO_ERROR)
         SETTEXTVALUE( hwnd, IDENT_SCRIPTPATH, szScriptPath);

      SETCHECKVALUE( hwnd, IDCHB_WAITFORSCRIPTS, DEFAULT_WAITFORSCRIPTS);
      CLICKEDBUTTON( hwnd, IDCHB_ENABLESCRIPTS);
      }
      break;

   case IDDLG_PROPERTIES_PAGEERROR:
      SETCHECKVALUE( hwnd, IDCHB_BEEPPROFILEERR, DEFAULT_BEEPCONFIGERR);
      SETCHECKVALUE( hwnd, IDCHB_BEEPCONFIGERR,  DEFAULT_BEEPCONFIGERR);
      SETCHECKVALUE( hwnd, IDCHB_BEEPRANGE,      DEFAULT_ENABLEBEEPRANGE);
      break;
   }

return;
}

// --------------------------------------------------------------------------

static VOID _restoreGuiValues( HWND hwnd, PVOID pvData)
{
         PPROPERTIESDLGDATA  psdd = pvData;
         ULONG             ulWindowId =  WINDOWID(hwnd);

ulWindowId =  WINDOWID( hwnd);
switch (ulWindowId)
   {
   case IDDLG_PROPERTIES_PAGERADIO:
      SETSELECTION( hwnd, IDCBX_RADIOSTARTUP, psdd->pd.ulEnableRadioOnStartup);
      SETCHECKVALUE( hwnd, IDCHB_RADIOSHUTDOWN, psdd->pd.fDisableRadioOnShutdown);
      SETCHECKVALUE( hwnd, IDCHB_RADIOSTOP, psdd->pd.fDisableRadioOnDisconnect);
      DLGSETSPIN( hwnd, IDSPB_RADIOSTOPWAIT, psdd->pd.ulDisableRadioOnDisconnectWait);
      break;

   case IDDLG_PROPERTIES_PAGESCAN:
      SETCHECKVALUE( hwnd, IDCHB_SCANONSTARTUP,  psdd->pd.fScanProfilesOnStartup);
      SETCHECKVALUE( hwnd, IDCHB_SCANONREINSERT, psdd->pd.fScanProfilesOnReinsertion);
      DLGSETSPIN( hwnd, IDSPB_SCANINTERVAL, psdd->pd.ulScanIntervalSeconds);
      DLGSETSPIN( hwnd, IDSPB_SCANRETRIES, psdd->pd.ulScanRetries);
      break;

   case IDDLG_PROPERTIES_PAGEDEVSELECT:
      SETSELECTION( hwnd, IDCBX_DRVSELECT, psdd->ulItemDriver);
      break;

   case IDDLG_PROPERTIES_PAGEMOUSE:
      SETSELECTION( hwnd, IDCBX_MB1DBLCLICK,  psdd->pd.ulActionMB1DBL);
      SETSELECTION( hwnd, IDCBX_SMB1DBLCLICK, psdd->pd.ulActionSMB1DBL);
      SETSELECTION( hwnd, IDCBX_CMB1DBLCLICK, psdd->pd.ulActionCMB1DBL);
      SETSELECTION( hwnd, IDCBX_AMB1DBLCLICK, psdd->pd.ulActionAMB1DBL);
      break;

   case IDDLG_PROPERTIES_PAGEDISPLAY:
      SETSELECTION( hwnd, IDCBX_BITMAPSIZE,     psdd->pd.ulBitmapStyle);
      SETSELECTION( hwnd, IDCBX_BITMAPROTATION, psdd->pd.ulBitmapRotation);
      break;

   case IDDLG_PROPERTIES_PAGEDISPLAY2:
      memcpy( &psdd->pd.sbfl, &psdd->sbflOrg, sizeof( STATUSBITMAPFILELIST));
      StatusInitializeBitmapContainer( hwnd, psdd->hmodResource, IDCNR_BITMAPSET, &psdd->pd.sbfl);
      break;

   case IDDLG_PROPERTIES_PAGETCPIP:
      SETCHECKVALUE( hwnd, IDCHB_TRIGGERWAN, psdd->pd.ulTCPIPTriggerWan);
      SETCHECKVALUE( hwnd, IDCHB_EXECSETUP,  psdd->pd.fTCPIPExecuteSetup);
      SETSELECTION( hwnd, IDCBX_CONFLRESOLVE, psdd->pd.ulTCPIPConflictResolve);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: restore ulTCPIPConflictResolve=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulTCPIPConflictResolve);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: restore ulDhIfOverrideNr=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulDhIfOverrideNr);
      SETCHECKVALUE( hwnd, IDCHB_GATEWAYNAME, psdd->pd.fTCPIPSetGatewayName);
      SETTEXTVALUE( hwnd, IDENT_GATEWAYNAME, psdd->pd.szTCPIPGatewayName);
      CLICKEDBUTTON( hwnd, IDCHB_GATEWAYNAME);
      SETCHECKVALUE( hwnd, IDCHB_SETLLAADDRESS, psdd->pd.fTCPIPSetLLAAddress);
      break;

   case IDDLG_PROPERTIES_PAGETCPIP2:
      SETCHECKVALUE( hwnd, IDCHB_DHCPCONFIGURE,     psdd->pd.fEnableConfigure);
      SETCHECKVALUE( hwnd, IDCHB_DHCPRESETCLIENTDB, psdd->pd.fResetClientDb);
      SETCHECKVALUE( hwnd, IDCHB_DHCPLOG,           psdd->pd.fEnableLog);
      SETCHECKVALUE( hwnd, IDCHB_DHCLIENTBEEP,      psdd->pd.fDhclientBeepEnable);
      SETCHECKVALUE( hwnd, IDCHB_DHIFOVERRIDE,      psdd->pd.fDhIfOverride);
      SETSELECTION( hwnd, IDCBX_DHIFOVERRIDENR,    psdd->pd.ulDhIfOverrideNr);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: restore2 ulTCPIPConflictResolve=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulTCPIPConflictResolve);
      TrcMsgLine( TRC_MSGTYPE, "%s(%d) %s: restore23 ulDhIfOverrideNr=%lu", __FILE__, __LINE__, __FUNCTION__, psdd->pd.ulDhIfOverrideNr);
      SETTEXTVALUE( hwnd, IDENT_DHCPLOGFILE,        psdd->pd.szLogfile);
      SETCHECKVALUE( hwnd, IDCHB_DHCPRESETLOG,      psdd->pd.fResetLog);
      CLICKEDBUTTON( hwnd, IDCHB_DHCPLOG);
      CLICKEDBUTTON( hwnd, IDCHB_DHCPCONFIGURE);
      CLICKEDBUTTON( hwnd, IDCHB_DHCLIENTBEEP);
      CLICKEDBUTTON( hwnd, IDCHB_DHIFOVERRIDE);

      ENABLEWINDOW( hwnd, IDCHB_DHCPRESETCLIENTDB, FALSE);            // 20131214 AB ToDo: temporarily disabled as currently not implemented with dhclient
      break;

   case IDDLG_PROPERTIES_PAGEWPASUPP:
      SETCHECKVALUE( hwnd, IDCHB_WPASHOW, psdd->pd.fWpaSupplicantVisible);
      SETSELECTION( hwnd, IDCBX_WPADEBLEVEL, psdd->pd.ulWpaSupplicantDebuglevel);
      DLGSETSPIN( hwnd, IDSPB_WPAWINCOL, psdd->pd.ulWpaWinColumns);
      DLGSETSPIN( hwnd, IDSPB_WPAWINROW, psdd->pd.ulWpaWinRows);
      SETCHECKVALUE( hwnd, IDCHB_WPACONF, psdd->pd.fWpaConfigFile);
      SETTEXTVALUE( hwnd, IDENT_WPACONFFILE, psdd->pd.szWpaConfigFile);
      CLICKEDBUTTON( hwnd, IDCHB_WPACONF);
      break;

   case IDDLG_PROPERTIES_PAGESCRIPT:
      SETCHECKVALUE( hwnd, IDCHB_ENABLESCRIPTS, psdd->pd.fEnableScripts);
      SETTEXTVALUE( hwnd, IDENT_SCRIPTPATH, psdd->pd.szScriptPath);
      SETCHECKVALUE( hwnd, IDCHB_WAITFORSCRIPTS, psdd->pd.fWaitForScripts);
      CLICKEDBUTTON( hwnd, IDCHB_ENABLESCRIPTS);
      break;

   case IDDLG_PROPERTIES_PAGEERROR:
      SETCHECKVALUE( hwnd, IDCHB_BEEPPROFILEERR,  psdd->pd.fEnableProfileErrorBeep);
      SETCHECKVALUE( hwnd, IDCHB_BEEPCONFIGERR,   psdd->pd.fEnableConfigErrorBeep);
      SETCHECKVALUE( hwnd, IDCHB_BEEPRANGE,       psdd->pd.fEnableRangeBeep);
      break;
   }

return;
}

// --------------------------------------------------------------------------

ULONG LaunchPropertiesNotebook( HWND hwndOwner, PPROPERTIESDLGDATA psdd)
{

         ULONG          ulResult = MBID_ERROR;
         ULONG          i;
         NOTEBOOKINFO   ni;

         ULONG          ulIpInterfaceTmp;
         STATUSBITMAPFILELIST sbflTmp;

         CHAR           szHelpTitle[ 64];
         CHAR           szStatusMask[ 64];

static   ULONG          aulPageId[] = { IDDLG_PROPERTIES_PAGERADIO,
                                        IDDLG_PROPERTIES_PAGESCAN,
                                        IDDLG_PROPERTIES_PAGEDEVSELECT,
                                        IDDLG_PROPERTIES_PAGETCPIP,
                                        IDDLG_PROPERTIES_PAGETCPIP2,
                                        IDDLG_PROPERTIES_PAGEWPASUPP,
                                        IDDLG_PROPERTIES_PAGESCRIPT,
                                        IDDLG_PROPERTIES_PAGEMOUSE,
                                        IDDLG_PROPERTIES_PAGEERROR,
                                        IDDLG_PROPERTIES_PAGEDISPLAY,
                                        IDDLG_PROPERTIES_PAGEDISPLAY2,
                                        IDDLG_PROPERTIES_PAGEINFO};

static   ULONG          aulHelpId[] = { IDPNL_PROPERTIES_PAGERADIO,
                                        IDPNL_PROPERTIES_PAGESCAN,
                                        IDPNL_PROPERTIES_PAGEDEVSELECT,
                                        IDPNL_PROPERTIES_PAGETCPIP,
                                        IDPNL_PROPERTIES_PAGETCPIP2,
                                        IDPNL_PROPERTIES_PAGEWPASUPP,
                                        IDPNL_PROPERTIES_PAGESCRIPT,
                                        IDPNL_PROPERTIES_PAGEMOUSE,
                                        IDPNL_PROPERTIES_PAGEERROR,
                                        IDPNL_PROPERTIES_PAGEDISPLAY,
                                        IDPNL_PROPERTIES_PAGEDISPLAY2,
                                        IDPNL_PROPERTIES_PAGEINFO};

#define NOTEBOOK_PAGECOUNT (sizeof( aulPageId) / sizeof( ULONG))
         NOTEBOOKPAGEINFO anpi[ NOTEBOOK_PAGECOUNT];

         ULONG          ulNotebookPageCount = NOTEBOOK_PAGECOUNT;
         BOOL           fInterfacePageRequired = FALSE;
         PULONG         pulScanId;
         PDRIVERCONFIG  pdc;

do
   {
   // check parm
   if (!psdd)
      break;

   // remove WPA page if WPA not supported
   if (!psdd->fWpaSupported)
      {
      _deleteUlongFromList( IDDLG_PROPERTIES_PAGEWPASUPP, aulPageId, NOTEBOOK_PAGECOUNT);
      _deleteUlongFromList( IDPNL_PROPERTIES_PAGEWPASUPP, aulHelpId, NOTEBOOK_PAGECOUNT);
      ulNotebookPageCount--;
			}


   // load page status string mask
   // and setup page status strings required
   LOADSTRING( psdd->hmodResource, IDSTR_PAGEOFPAGES, szStatusMask);

   // backup old interface
   ulIpInterfaceTmp = psdd->pd.ulIpInterface;

   // backup old status bitmap filelist
   memcpy( &sbflTmp, &psdd->pd.sbfl, sizeof( sbflTmp));

   // load title of help panel
   LOADSTRING( psdd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);

   // prepare notebook page info
   memset( anpi, 0, sizeof( anpi));
   for (i = 0; i < ulNotebookPageCount; i++)
      {

      // select page style and status text
      switch (aulPageId[ i])
         {
         default:
            anpi[ i].usPageStyle   = BKA_MAJOR;
            break;

         case IDDLG_PROPERTIES_PAGETCPIP2:
         case IDDLG_PROPERTIES_PAGEDISPLAY2:
            anpi[ i].usPageStyle   = BKA_MINOR;
            break;
         }

      // setup generic part (same for all pages)
      anpi[ i].cbFix              = sizeof( NOTEBOOKPAGEINFO);
      anpi[ i].ulDlgResId         = aulPageId[ i];
      anpi[ i].usPageStyle       |= BKA_AUTOPAGESIZE | BKA_STATUSTEXTON;
      anpi[ i].usPageOrder        = BKA_LAST;
      anpi[ i].pszTabText         = NULL;
      anpi[ i].pszMinorTabText    = NULL;
      anpi[ i].ulHelpPanel        = aulHelpId[ i];
      anpi[ i].ulFocusId          = IDPBS_UNDO;
      anpi[ i].ulUndoButtonId     = IDPBS_UNDO;
      anpi[ i].ulDefaultButtonId  = IDPBS_DEFAULT;
      anpi[ i].ulHelpButtonId     = IDPBS_HELP;
      }

   // prepare notebook
   memset( &ni, 0, sizeof( ni));

   ni.cbFix             = sizeof( NOTEBOOKINFO);
   ni.hwndParent        = HWND_DESKTOP;
   ni.hwndOwner         = hwndOwner;
   ni.ulDlgResId        = IDDLG_PROPERTIES;
   ni.ulNotebookResId   = IDNBK_PROPERTIES;
   ni.ulSysIconId       = IDICO_XWLAN;
   ni.hmodResource      = psdd->hmodResource;
   ni.pszHelpTitle      = szHelpTitle;
   ni.pszStatusMask     = szStatusMask;
   ni.pvData            = psdd;
   ni.ulNbPageCount     = ulNotebookPageCount;
   ni.panpi             = anpi;
   ni.pfnwcmdInitialize = _initGuiControls;
   ni.pfnwcntControl    = _controlGuiValues;
   ni.pfnwcmdSave       = _saveGuiValues;
   ni.pfnwcmdRestore    = _restoreGuiValues;
   ni.pfnwcmdDefault    = _defaultGuiValues;
   ni.pszHelpLibrary    = psdd->pszHelpLibrary;
   ni.fUndoAllPages     = FALSE;
   ni.fDefaultAllPages  = FALSE;

   ulResult = WtkNotebookDlg( &ni);

   // did TCP/IP config change ?
   psdd->fTcpCfgChanged = (ulIpInterfaceTmp != psdd->pd.ulIpInterface);

   // did status bitmap filelist change ?
   psdd->fBitmapsChanged = memcmp( &sbflTmp, &psdd->pd.sbfl, sizeof( sbflTmp));

   } while (FALSE);

return ulResult;
}

