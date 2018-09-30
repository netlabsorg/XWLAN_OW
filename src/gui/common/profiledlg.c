/*****************Module Header *******************************
*
* Module Name: profiledlg.c
*
* Wireless LAN Monitor GUI library profile dialog module
*
* Copyright (c) WLan Project 2003
*
* $Id: profiledlg.c,v 1.34 2009-08-14 19:13:31 cla Exp $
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
#include "abtrace.h"

// headers of XWLAN libraries
#include <drvapi.h>
#include <trcapi.h>

#define __MODULE__ __APPNAME__ " Profile Dialog"    // macros
#include "macros.h"

// ----------------------------------------

// --- define strings for comboboxes

// station mode (keep this order !!!)
static   ULONG          aulStationModeStrId[] = { IDSTR_STATIONMODE_BSS, IDSTR_STATIONMODE_ADHOC};
#define STATIONMODE_COUNT (sizeof( aulStationModeStrId) / sizeof( ULONG))
static   PSZ            apszStationMode[ STATIONMODE_COUNT];

// network types (keep this order !!!)
static   ULONG          aulNetworkTypeStrId[] = { IDSTR_NETWORK_ANY, IDSTR_NETWORK_80211B_11MBIT,
                                                  IDSTR_NETWORK_80211G_54MBIT, IDSTR_NETWORK_80211A_54MBIT};
#define NETWORKTYPE_COUNT (sizeof( aulNetworkTypeStrId) / sizeof( ULONG))
static   PSZ            apszNetworkType[ NETWORKTYPE_COUNT];

// WEP mode (keep this order !!!)
static   ULONG          aulEncModeStrId[] = {IDSTR_WEPMODE_DISABLED, IDSTR_WEPMODE_WEP64, IDSTR_WEPMODE_WEP128,
                                             IDSTR_WEPMODE_WPA_PSK, IDSTR_WEPMODE_WPA2_PSK};
#define ENCMODE_COUNT (sizeof( aulEncModeStrId) / sizeof( ULONG))
static   PSZ            apszEncMode[ ENCMODE_COUNT];

// MTU types (keep this order !!!)
static   ULONG          aulMTUTypeStrId[] = { IDSTR_MTUTYPE_ETHERNETMAX, IDSTR_MTUTYPE_DSL, IDSTR_MTUTYPE_USERDEFINED};
#define MTUTYPE_COUNT (sizeof( aulMTUTypeStrId) / sizeof( ULONG))
static   PSZ            apszMTUType[ MTUTYPE_COUNT];

// config types (keep in this order)
static   ULONG          aulConfigTypeStrId[] = { IDSTR_CONFIGTYPE_NONE, IDSTR_CONFIGTYPE_DHCP, IDSTR_CONFIGTYPE_MANUALLY};
#define CONFIGTYPE_COUNT (sizeof( aulConfigTypeStrId) / sizeof( ULONG))
static   PSZ            apszConfigType[ CONFIGTYPE_COUNT];

// ----------------------------------------

// --- define control lists for profile security dialog

static  ULONG          aulWepControl[] = {IDTXT_TXKEYCAPTION,
                                          IDSPB_TXKEY,
                                          IDPBS_GENERATE,
                                          IDTXT_KEY1CAPTION,
                                          IDTXT_KEY2CAPTION,
                                          IDTXT_KEY3CAPTION,
                                          IDTXT_KEY4CAPTION,
                                          IDENT_KEY1,
                                          IDENT_KEY2,
                                          IDENT_KEY3,
                                          IDENT_KEY4};
static  ULONG          aulWpaControl[] = {IDTXT_WPAPSK,
                                          IDENT_WPAPSK};

// ----------------------------------------

// --- define control lists for profile TCP/IP dialog

static  ULONG          aulDHCPCfgControl[] = {IDCHB_OPTIONDNS,
                                              IDCHB_OPTIONSTATICROUTES,
                                              IDCHB_OPTIONHOSTNAME,
                                              0};

static  ULONG          aulManCfgControl[]  = {IDTXT_TCPIPADDRESS,
                                              IDENT_TCPIPADDRESS,
                                              IDTXT_NETMASK,
                                              IDENT_NETMASK,
                                              IDPBS_CONFIGMORETCPIP,
                                              0};

// ----------------------------------------


// global flag to enable network selection property
static   BOOL           fEnableNetworkSelection = FALSE;
#define COMPILE_DISABLENETWORKSELECTION 1

typedef struct _CONFIGMOREDLG {
  HPOINTER       hptrSysIcon;
  HMODULE        hmodResource;
  TCPCFGDATA     tcd;
  PSZ            pszProfileName;
} CONFIGMOREDLG, *PCONFIGMOREDLG;

// --------------------------------------------------------------------------

#define CHRCPY(b,s)  _chrcpy(b, sizeof(b), s)
static VOID _chrcpy( PCHAR pchString, ULONG ulMaxchars, PSZ pszString)
{
memset( pchString, 0, ulMaxchars);
memcpy( pchString, pszString, MIN( strlen( pszString), ulMaxchars));
}

// --------------------------------------------------------------------------

static BOOL _loadStrings( HMODULE hmodResource, ULONG ulStrCount, PSZ *papszStrings, PULONG paulStrIds)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         ULONG          i;
         PULONG         pulResId;
         PSZ           *ppszStr;
         CHAR           szString[ 256];

do
   {
   // initialize memory
   memset( papszStrings, 0, sizeof( PSZ) * ulStrCount);

   // load resources
   for (i = 0, pulResId = paulStrIds,  ppszStr = papszStrings; i < ulStrCount; i++, pulResId++, ppszStr++)
      {
      if (LOADSTRING( hmodResource, *pulResId, szString))
         {
#if COMPILE_LOGRESOURCELOAD
         DPRINTF("%s: loading string 0x%04x -> %s", __FUNCTION__, *pulResId, szString);
#endif
         *ppszStr = strdup( szString);
         }
      else
         {
         DPRINTF("%s: ERROR: loading string 0x%04x", __FUNCTION__, *pulResId);
         break;
         }
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

// don't process the last entry in the control list
#define SHOWWINDOWLIST(h,l,f)  _showWindowList(h,l,((sizeof(l)/sizeof(ULONG))), f)

static VOID _showWindowList( HWND hwnd, PULONG pulControlList, ULONG ulControlCount, BOOL fShow)
{
         ULONG          i;
for (i = 0; i < ulControlCount; i++)
   {
   // DPRINTF(( "%s: %s window 0x%08x\n", __FUNCTION__,
   //          (fShow) ? "show" : "hide",  *(pulControlList + i)));

   SHOWWINDOW( hwnd, *(pulControlList + i), fShow);
   }
return;
}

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

static MRESULT EXPENTRY _configMoreDlgPageProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         BOOL           fResult;
         APIRET         rc;
         CHAR           szTmp[ 64];

         PCONFIGMOREDLG pcmd = WinQueryWindowPtr( hwnd, QWL_USER);

switch (msg)
   {

   case WM_INITDLG:
      {
               ULONG          i;
               CHAR           szTitleMask[ 64];
               CHAR           szTitle[ 64];

      // save window data ptr
      pcmd = (PCONFIGMOREDLG) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, pcmd);
      if (!pcmd)
         {
         WinPostMsg( hwnd, WM_QUIT, 0, 0);
         break;
         }

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) pcmd->hptrSysIcon, 0L);

      // add profile name to current title
      QUERYTEXTVALUE( hwnd, FID_TITLEBAR, szTitleMask);
      sprintf( szTitle, szTitleMask, pcmd->pszProfileName);
      SETTEXTVALUE( hwnd, FID_TITLEBAR, szTitle);

      // set focus to entry field
      SETFOCUS( hwnd, IDENT_GATEWAY);

      // initialize controls
      SETTEXTLIMIT( hwnd, IDENT_DOMAIN, pcmd->tcd.szDomainName);

      // setup combobox for MTU types
      DLGINITSPIN( hwnd, IDSPB_MTUSIZE, WLAN_MTUSIZE_MAX, WLAN_MTUSIZE_MIN);
      _loadStrings( pcmd->hmodResource, MTUTYPE_COUNT, apszMTUType, aulMTUTypeStrId);
      _setupListbox( hwnd, IDCBX_MTUTYPE, apszMTUType, MTUTYPE_COUNT);

      // reset to stored valus
      WinSendMsg( hwnd, WM_COMMAND, MPFROMLONG( IDPBS_UNDO), 0);

      return (MRESULT) TRUE;
      }
      break; // case WM_INITDLG:

   // -------------------------------

   case WM_COMMAND:
      if (!pcmd)
         break;

      switch (LONGFROMMP( mp1))
         {

         case IDPBS_OK:

            // save here

            // --- gateway address
            QUERYTEXTVALUE( hwnd, IDENT_GATEWAY, szTmp);
            pcmd->tcd.fCfgGateway = TcpCfgIsItemLabelValid( szTmp);
            if (pcmd->tcd.fCfgGateway)
               pcmd->tcd.ulGatewayAddress = TcpCfgGetItemNum( szTmp);
            else
               pcmd->tcd.ulGatewayAddress = -1;

            // --- DNS config
            pcmd->tcd.fCfgNameserver = QUERYCHECKVALUE( hwnd, IDCHB_CONFIGDNS);
            if (pcmd->tcd.fCfgNameserver)
               {
               // --- DNS address
               QUERYTEXTVALUE( hwnd, IDENT_DNS, szTmp);
               if (TcpCfgIsItemLabelValid( szTmp))
                  pcmd->tcd.ulNameserverAddress = TcpCfgGetItemNum( szTmp);
               else
                  pcmd->tcd.ulNameserverAddress = -1;

               // --- TCP/IP domain name
               QUERYTEXTVALUE( hwnd, IDENT_DOMAIN, pcmd->tcd.szDomainName);

               }

            // MTU size
            pcmd->tcd.ulMTUType = QUERYSELECTION( hwnd, IDCBX_MTUTYPE, LIT_FIRST);
            if (pcmd->tcd.ulMTUType == WLAN_MTUTYPE_MANUALLY)
               DLGQUERYSPINNUMVALUE( hwnd, IDSPB_MTUSIZE, &pcmd->tcd.ulMTUSize);

            WinDismissDlg( hwnd, DID_OK);
            break;

         // - - - - - - - - - - - - - - - -

         case IDPBS_UNDO:

            // restore here

            // --- gateway address
            if ((pcmd->tcd.fCfgGateway) &&
                (pcmd->tcd.ulGatewayAddress) &&
                (pcmd->tcd.ulGatewayAddress != -1))
               {
               strcpy( szTmp, TcpCfgGetItemLabel( pcmd->tcd.ulGatewayAddress));
               SETTEXTVALUE( hwnd, IDENT_GATEWAY, szTmp);
               }

            // --- DNS config
            if (pcmd->tcd.fCfgNameserver)
               {
               // --- set checkmark
               SETCHECKVALUE( hwnd, IDCHB_CONFIGDNS, TRUE);

               // --- DNS address
               if ((pcmd->tcd.ulNameserverAddress) &&
                   (pcmd->tcd.ulNameserverAddress != -1))
                  {
                  strcpy( szTmp, TcpCfgGetItemLabel( pcmd->tcd.ulNameserverAddress));
                  SETTEXTVALUE( hwnd, IDENT_DNS, szTmp);
                  }

               // --- TCP/IP domain name
               SETTEXTVALUE( hwnd, IDENT_DOMAIN, pcmd->tcd.szDomainName);
               }
            else
               // execute control code for checkmark
               CLICKEDBUTTON( hwnd, IDCHB_CONFIGDNS);

            // MTU size
            DLGSETSPIN( hwnd,   IDSPB_MTUSIZE, pcmd->tcd.ulMTUSize);
            SETSELECTION( hwnd, IDCBX_MTUTYPE, pcmd->tcd.ulMTUType);
            break;

         // - - - - - - - - - - - - - - - -

         case DID_CANCEL:
         case IDPBS_CANCEL:
            WinDismissDlg( hwnd, DID_CANCEL);
            break;

         // - - - - - - - - - - - - - - - -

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
         case IDCHB_CONFIGDNS:
            if ((SHORT2FROMMP( mp1) == BN_CLICKED)    ||
                (SHORT2FROMMP( mp1) == BN_DBLCLICKED))
               {
                        BOOL           fConfigureDns;

               fConfigureDns = QUERYCHECKVALUE( hwnd, IDCHB_CONFIGDNS);
               ENABLEWINDOW( hwnd, IDTXT_DOMAIN, fConfigureDns);
               ENABLEWINDOW( hwnd, IDENT_DOMAIN, fConfigureDns);
               ENABLEWINDOW( hwnd, IDTXT_DNS,    fConfigureDns);
               ENABLEWINDOW( hwnd, IDENT_DNS,    fConfigureDns);
               }
            break;

         case IDCBX_MTUTYPE:
            if ((SHORT2FROMMP( mp1) == CBN_LBSELECT) ||
                (SHORT2FROMMP( mp1) == CBN_ENTER))
               {
                        ULONG          ulValue;
                        ULONG          fEnableSpin;

               // set the MTU value accordingly to the selected setting type
               // (default, dsl or user defined)
               pcmd->tcd.ulMTUType = QUERYSELECTION( hwnd, IDCBX_MTUTYPE, LIT_FIRST);
               switch (pcmd->tcd.ulMTUType)
                  {
                  case WLAN_MTUTYPE_ETHERNETMAX:
                     ulValue     = WLAN_MTUSIZE_MAX;
                     fEnableSpin = FALSE;
                     break;

                  default:
                  case WLAN_MTUTYPE_DSL:
                     ulValue = WLAN_MTUSIZE_DSL;
                     fEnableSpin = FALSE;
                     break;

                  case WLAN_MTUTYPE_MANUALLY:
                     ulValue = pcmd->tcd.ulMTUSize;
                     fEnableSpin = TRUE;
                     break;
                  }
                  DLGSETSPIN( hwnd, IDSPB_MTUSIZE, ulValue);
                  ENABLEWINDOW( hwnd, IDSPB_MTUSIZE, fEnableSpin);
               }
            break;
         }
      break; // case WM_CONTROL:


   // -------------------------------

   case WM_HELP:
      WtkDisplayHelpPanel( hwnd, IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP);
      return (MRESULT) 0;
      break;

   } //switch (msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}


// --------------------------------------------------------------------------

ULONG _configMoreDialog( HWND hwndOwner, HWND hwndParent, HMODULE hmodResource, HPOINTER hptrSysIcon,
                         PSZ pszProfileName, PTCPCFGDATA ptcd)
{
         ULONG          ulResult = DID_ERROR;
         CONFIGMOREDLG  cmd;

do
   {
   // check parms
   if (!ptcd)
      break;

   //setup data
   memset( &cmd, 0, sizeof( cmd));
   cmd.hptrSysIcon    = hptrSysIcon;
   cmd.hmodResource   =  hmodResource;
   cmd.pszProfileName = pszProfileName;
   memcpy( &cmd.tcd, ptcd, sizeof( cmd.tcd));
   ulResult = WinDlgBox( hwndOwner, hwndParent, _configMoreDlgPageProc, hmodResource, IDDLG_CONFIGMORETCPIP, &cmd);

   // copy data back
   if (ulResult == DID_OK)
      memcpy(  ptcd, &cmd.tcd, sizeof( cmd.tcd));

   } while (FALSE);

return ulResult;
}

// --------------------------------------------------------------------------

static BOOL _updateTitleFromProfileName( HWND hwndPage)
{

         BOOL           fResult = FALSE;
         CHAR           szClassname[ 32];
         HWND           hwndFrame;
         ULONG          ulNameLen;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         CHAR           szTmp[ 64];

static   CHAR           szTitleMask[ 256];
static   BOOL           fTitleMaskDetermined = FALSE;

do
   {
   // get text from entryfield
   WinQueryDlgItemText( hwndPage, IDENT_NAME, sizeof( szProfileName), szProfileName);

   // search for frame window handle
   fResult = TRUE;
   hwndFrame = hwndPage;
   while (strcmp( szClassname, "#1"))
      {

      // check next parent
      hwndFrame = WinQueryWindow( hwndFrame, QW_PARENT);
      if (!hwndFrame)
         {
         fResult = FALSE;
         break;
         }

      // query classname
      ulNameLen = WinQueryClassName( hwndFrame, sizeof( szClassname), szClassname);
      if (!ulNameLen)
         {
         fResult = FALSE;
         break;
         }
      }
   if (!fResult)
      break;

   // get mask from notebook frame once
   if (!fTitleMaskDetermined)
      {
      memset( szTitleMask, 0, sizeof( szTitleMask));
      QUERYTEXTVALUE( hwndFrame, FID_TITLEBAR, szTitleMask);
      fTitleMaskDetermined = TRUE;
      }

   // get text from entryfield and set title of frame window
   QUERYTEXTVALUE( hwndPage, IDENT_NAME, szProfileName);
   sprintf( szTmp, szTitleMask, szProfileName);
   SETTEXTVALUE( hwndFrame, FID_TITLEBAR, szTmp);

   } while (FALSE);

fResult = (szProfileName[ 0] != 0);
return fResult;
}

// --------------------------------------------------------------------------

static BOOL _queryAndEncodeWepKey( HWND hwnd, ULONG ulControl,
                                   PBYTE pbBuffer, ULONG ulBuflen,
                                   USHORT usEncType, PUSHORT pusKeyType)
{
         CHAR           szTmp[ 36];
         HWND           hwndControl = WinWindowFromID( hwnd, ulControl);

memset( szTmp, 0, sizeof( szTmp));
QUERYTEXTVALUE( hwnd, ulControl, szTmp);
return WLanEncodeWepKey( pbBuffer, ulBuflen, szTmp, usEncType, pusKeyType);
}

// --------------------------------------------------------------------------

static VOID _decodeAndSetWepKey( HWND hwnd, ULONG ulControl,
                                 PBYTE pbKey, USHORT usEncType, USHORT usKeyType)
{
         CHAR           szTmp[ WLAN_KEYSTRING_MAXLEN + 1];
         HWND           hwndControl = WinWindowFromID( hwnd, ulControl);

memset( szTmp, 0, sizeof( szTmp));
WLanDecodeWepKey( szTmp, sizeof( szTmp), pbKey, usEncType, usKeyType);
SETTEXTVALUE( hwnd, ulControl, szTmp);
SETTEXTLIMIT( hwnd, ulControl, szTmp);
}

// --------------------------------------------------------------------------

static VOID _initGuiControls( HWND hwnd, PVOID pvData)
{
         PPROFILEDLGDATA   ppdd = pvData;
         ULONG             ulWindowId =  WINDOWID(hwnd);

// setup controls
switch (ulWindowId)
   {
   case IDDLG_PROFILE_PAGECONNECTION:
      // setup profile name entryfield
      SETTEXTLIMITA( hwnd, IDENT_NAME, PROFILE_NAME_MAXLEN);

      // setup network name entryfield
      SETTEXTLIMITA( hwnd, IDENT_SSID, WLAN_SSID_MAXLEN);

      // setup combobox for station modes
      _loadStrings( ppdd->hmodResource, STATIONMODE_COUNT, apszStationMode, aulStationModeStrId);
      _setupListbox( hwnd, IDCBX_MODE, apszStationMode, STATIONMODE_COUNT);

      SETFOCUS( hwnd, IDENT_NAME);
      break;

   case IDDLG_PROFILE_PAGECONNECTION2:
      _loadStrings( ppdd->hmodResource, NETWORKTYPE_COUNT, apszNetworkType, aulNetworkTypeStrId);
      _setupListbox( hwnd, IDCBX_SELNETWORK, apszNetworkType, NETWORKTYPE_COUNT);

      if (fEnableNetworkSelection)
         {
         if (!ppdd->fMultipleNetworks)
            {
            SETSELECTION( hwnd, IDCBX_SELNETWORK, 1);
            ENABLEWINDOW( hwnd, IDCBX_SELNETWORK, FALSE);
            }
         }
      else
         {
         SETSELECTION( hwnd, IDCBX_SELNETWORK, (ppdd->fMultipleNetworks) ? 0 : 1);
         ENABLEWINDOW( hwnd, IDTXT_SELNETWORK, FALSE);
         ENABLEWINDOW( hwnd, IDCBX_SELNETWORK, FALSE);
         }

      break;

   case IDDLG_PROFILE_PAGESECURITY:
      {
         BOOL           fOfferWPA;

      // check if any driver supports WPA
      fOfferWPA = ((ppdd->ulGlobalCapabilities & WLAN_CAP_WPA) > 0);

      // if profile is configured to WPA, offer it anyway
      switch (ppdd->pd.ed.usEncType)
         {
         case WLAN_ENC_WPA_PSK:
         case WLAN_ENC_WPA2_PSK:
            fOfferWPA = TRUE;
         }

      // setup combobox for WEP modes and execute control code
      _loadStrings( ppdd->hmodResource, ENCMODE_COUNT, apszEncMode, aulEncModeStrId);
      _setupListbox( hwnd, IDCBX_WEP, apszEncMode,
                     (fOfferWPA) ? ENCMODE_COUNT : ENCMODE_COUNT - 2);

      // setup combobox for transmission key
      DLGINITSPIN( hwnd, IDSPB_TXKEY, WLAN_KEY_COUNT, 1);
      }
      break;

   case IDDLG_PROFILE_PAGETCPIP:
      // setup combobox for config types and execute control code
      _loadStrings( ppdd->hmodResource, CONFIGTYPE_COUNT, apszConfigType, aulConfigTypeStrId);
      _setupListbox( hwnd, IDCBX_CONFIGTYPE, apszConfigType,
                     CONFIGTYPE_COUNT);

      break;
   }

return;
}

// --------------------------------------------------------------------------

static VOID _controlGuiValues( HWND hwnd, PVOID pvData, MPARAM mp1, MPARAM mp2)
{
         PPROFILEDLGDATA   ppdd = pvData;
         ULONG             ulWindowId =  WINDOWID(hwnd);

switch (ulWindowId)
   {

   case IDDLG_PROFILE_PAGECONNECTION:

      switch( SHORT1FROMMP( mp1))
         {
         case IDENT_NAME:
            _updateTitleFromProfileName( hwnd);

            break; // case IDENT_NAME:
         }

      break; // case IDDLG_PROFILE_PAGECONNECTION:

   // -------------------------

   case IDDLG_PROFILE_PAGESECURITY:

      switch( SHORT1FROMMP( mp1))
         {
         case IDPBS_GENERATE:
            {
                     ULONG        i;
                     KEYGEN       kg;
                     USHORT       usEncType;
                     BYTE         abKeyData[ WLAN_KEY_COUNT * WLAN_KEY_WEP128LEN];

            // determine current ecryption type
            usEncType = QUERYSELECTION( hwnd, IDCBX_WEP, LIT_FIRST);

            // setup dialog data
            kg.ulKeyCount     = WLAN_KEY_COUNT;
            kg.ulKeyGenerator = ppdd->pd.cfgd.ulKeyGenerator;
            kg.pvData         = abKeyData;
            switch (usEncType)
               {
               case WLAN_ENC_WEP64:    kg.ulKeyLen = WLAN_KEY_WEP64LEN;  break;
               case WLAN_ENC_WEP128:   kg.ulKeyLen = WLAN_KEY_WEP128LEN; break;
               }

            if (KeyGenDialog( HWND_DESKTOP, hwnd, ppdd->hmodResource, ppdd->hptrSysIcon, &kg) == DID_OK)
               {
               // store the key generator selected
               ppdd->pd.cfgd.ulKeyGenerator = kg.ulKeyGenerator;

               // set the encryption keys from the new data
               for (i = 0; i < WLAN_KEY_COUNT; i++)
                  {
                  _decodeAndSetWepKey( hwnd,
                                       IDENT_KEY1 + i,
                                       &abKeyData[ i * kg.ulKeyLen],
                                       usEncType,
                                       WLAN_KEYTYPE_HEX);
                  }
               }
            }
            break;

         case IDCBX_WEP:

            if ((SHORT2FROMMP( mp1) == CBN_LBSELECT) ||
                (SHORT2FROMMP( mp1) == CBN_ENTER))
               {
                        ULONG          i;
                        USHORT         usEncType;
                        BOOL           fWepEnabled = FALSE;
                        BOOL           fWpaEnabled = FALSE;
                        ULONG          ulKeyLen    = 0;


               usEncType = QUERYSELECTION( hwnd, IDCBX_WEP, LIT_FIRST);
               switch (usEncType)
                  {
                  default:
                  case WLAN_ENC_DISABLED:
                     break;

                  case WLAN_ENC_WEP64:
                     ulKeyLen = (WLAN_KEY_WEP64LEN * 2) + 2;
                     fWepEnabled = TRUE;
                     break;

                  case WLAN_ENC_WEP128:
                     ulKeyLen = (WLAN_KEY_WEP128LEN * 2) + 2;
                     fWepEnabled = TRUE;
                     break;

                  case WLAN_ENC_WPA_PSK:
                  case WLAN_ENC_WPA2_PSK:
                     fWpaEnabled = TRUE;
                     break;

                  } // switch (usEncType)

               if (fWepEnabled)
                  {
                  // show WEP controls
                  SHOWWINDOWLIST( hwnd, aulWepControl, TRUE);
                  SHOWWINDOWLIST( hwnd, aulWpaControl, FALSE);

                  // set textlimit for entryfields
                  // allow to enter hex value with leading "0x"
                  SETTEXTLIMITA( hwnd, IDENT_KEY1, ulKeyLen);
                  SETTEXTLIMITA( hwnd, IDENT_KEY2, ulKeyLen);
                  SETTEXTLIMITA( hwnd, IDENT_KEY3, ulKeyLen);
                  SETTEXTLIMITA( hwnd, IDENT_KEY4, ulKeyLen);

                  // reset the encryption keys to the values from the ini file
                  for (i = 0; i < WLAN_KEY_COUNT; i++)
                     {
                     _decodeAndSetWepKey( hwnd,
                                          IDENT_KEY1 + i,
                                          ppdd->pd.ed.keydata.wep.auchKey[ i],
                                          ppdd->pd.ed.usEncType,
                                          ppdd->pd.ed.keydata.wep.auchKeyType[ i]);
                     }
                  }
               else if (fWpaEnabled)
                  {
                  // show WPA controls
                  SHOWWINDOWLIST( hwnd, aulWepControl, FALSE);
                  SHOWWINDOWLIST( hwnd, aulWpaControl, TRUE);
                  SETTEXTLIMITA( hwnd, IDENT_WPAPSK, WLAN_PSK_MAXLEN);
                  }
               else
                  {
                  // hide all encryption related controls
                  SHOWWINDOWLIST( hwnd, aulWepControl, FALSE);
                  SHOWWINDOWLIST( hwnd, aulWpaControl, FALSE);
                  }

               } // if ((SHORT2FROMMP( mp1) == CBN_LBSELECT) ..

            break; // case IDCBX_WEP:
         }

      break; // case IDDLG_PROFILE_PAGESECURITY:

   // -------------------------

   case IDDLG_PROFILE_PAGETCPIP:

      switch( SHORT1FROMMP( mp1))
         {
         case IDCBX_CONFIGTYPE:
            if ((SHORT2FROMMP( mp1) == CBN_LBSELECT) ||
                (SHORT2FROMMP( mp1) == CBN_ENTER))
               {
                        BOOL           fShowDHCPCfgControls;
                        BOOL           fShowNoDhcpControls;
                        BOOL           fShowManCfgControls;

               ppdd->pd.tcd.ulCfgType = QUERYSELECTION( hwnd, IDCBX_CONFIGTYPE, LIT_FIRST);
               switch (ppdd->pd.tcd.ulCfgType)
                  {
                  case WLAN_TCPCFG_NONE:
                     fShowDHCPCfgControls = FALSE;
                     fShowNoDhcpControls  = FALSE;
                     fShowManCfgControls  = FALSE;
                     break;

                  case WLAN_TCPCFG_DHCP:
                     fShowDHCPCfgControls = ppdd->fDHCPClientCfgActive;
                     fShowNoDhcpControls  = !fShowDHCPCfgControls;
                     fShowManCfgControls  = FALSE;
                     break;

                  case WLAN_TCPCFG_MANUALLY:
                     fShowDHCPCfgControls = FALSE;
                     fShowNoDhcpControls  = FALSE;
                     fShowManCfgControls  = TRUE;
                     break;
                  }

               // show / hide controls
               SHOWWINDOWLIST( hwnd, aulDHCPCfgControl, fShowDHCPCfgControls);
               SHOWWINDOW( hwnd, IDTXT_DHCPNOTACTIVE,   fShowNoDhcpControls);
               SHOWWINDOWLIST( hwnd, aulManCfgControl,  fShowManCfgControls);
               }
            break; // case IDCBX_CONFIGTYPE:

         case IDPBS_CONFIGMORETCPIP:
            _configMoreDialog( HWND_DESKTOP, hwnd, ppdd->hmodResource, ppdd->hptrSysIcon,
                               ppdd->pd.nd.szProfileName, &ppdd->pd.tcd);
            break; // case IDPBS_CONFIGDNS:
         }

      break; // case IDDLG_PROFILE_PAGETCPIP:

   } switch( SHORT1FROMMP( mp1))

return;
}

// --------------------------------------------------------------------------

static VOID _saveGuiValues( HWND hwnd, PVOID pvData)
{
         PPROFILEDLGDATA   ppdd = pvData;
         ULONG          ulWindowId =  WINDOWID(hwnd);
         PPROFILEDATA   ppd = &ppdd->pd;
         CHAR           szTmp[ WLAN_NETNAME_MAXLEN + 1];


switch (ulWindowId)
   {
   case IDDLG_PROFILE_PAGECONNECTION:
      {
               APIRET         rc;
               ULONG          i;
               BOOL           fError = FALSE;

      // retrieve name data
      QUERYTEXTVALUE( hwnd, IDENT_NAME, ppd->nd.szProfileName);
      strcpy( ppdd->szProfileName, ppd->nd.szProfileName);

      // retrieve connection data
      ppd->cd.usConnType = SHORT1FROMMP( WinSendDlgItemMsg( hwnd, IDCBX_MODE, LM_QUERYSELECTION, MPFROMLONG(LIT_FIRST), 0));
      ppd->cd.usCreateNetwork = QUERYCHECKVALUE( hwnd, IDCHB_CREATEIBSS);
      ppd->cd.usNameLength = QUERYTEXTVALUE( hwnd, IDENT_SSID, szTmp);
      CHRCPY( ppd->cd.auchNetworkName, szTmp);
      ppd->cfgd.fIncludeInAutoScan = QUERYCHECKVALUE( hwnd, IDCHB_INCLUDEINSCAN);

      }
      break;

   case IDDLG_PROFILE_PAGECONNECTION2:
      if (fEnableNetworkSelection)
         if (ppdd->fMultipleNetworks)
            ppdd->pd.cd2.ulNetworkType = QUERYSELECTION( hwnd, IDCBX_SELNETWORK, LIT_FIRST);
      break;

   case IDDLG_PROFILE_PAGESECURITY:
      {
               APIRET         rc;
               ULONG          i;
               BOOL           fError = FALSE;

      // retrieve encryption data
      ppd->ed.usEncType = QUERYSELECTION( hwnd, IDCBX_WEP, LIT_FIRST);

      // reset key data bufer
      memset( &ppd->ed.keydata, 0, sizeof( ppd->ed.keydata));
      switch (ppd->ed.usEncType)
         {
         case WLAN_ENC_WEP64:
         case WLAN_ENC_WEP128:
            // store WEP key data
            DLGQUERYSPINNUMVALUE( hwnd, IDSPB_TXKEY, &ppd->ed.keydata.wep.usTransmitKey);
            for (i = 0; i < WLAN_KEY_COUNT; i++)
               {
               if (!_queryAndEncodeWepKey( hwnd,
                                           IDENT_KEY1 + i,
                                           ppd->ed.keydata.wep.auchKey[i],
                                           WLAN_KEY_MAXLEN,
                                           ppd->ed.usEncType,
                                           &ppd->ed.keydata.wep.auchKeyType[ i]))
                  {

                           CHAR           szMessage[ 64];

                  sprintf( szMessage, "Format error in key %u!", i + 1);
                  SHOWERROR( hwnd, szMessage);
                  WinSetFocus( HWND_DESKTOP, SETFOCUS( hwnd, IDENT_KEY1 + i));
                  break;
                  }
               }
            break;

         case WLAN_ENC_WPA_PSK:
         case WLAN_ENC_WPA2_PSK:
            // store WPA key data
            QUERYTEXTVALUE( hwnd, IDENT_WPAPSK, ppd->ed.keydata.wpa.szPsk);
            break;
         }

      }
      break;

   case IDDLG_PROFILE_PAGETCPIP:
      {
      // cfg type is already retrieved by WM_CONTROL
      ppdd->pd.dhcpcfg.fOptionDNS          = QUERYCHECKVALUE( hwnd, IDCHB_OPTIONDNS);
      ppdd->pd.dhcpcfg.fOptionStaticRoutes = QUERYCHECKVALUE( hwnd, IDCHB_OPTIONSTATICROUTES);
      ppdd->pd.dhcpcfg.fOptionHostname     = QUERYCHECKVALUE( hwnd, IDCHB_OPTIONHOSTNAME);

      QUERYTEXTVALUE( hwnd, IDENT_TCPIPADDRESS, szTmp);
      if (TcpCfgIsItemLabelValid( szTmp))
         ppdd->pd.tcd.ulIpAddress = TcpCfgGetItemNum( szTmp);
      else
         ppdd->pd.tcd.ulIpAddress = -1;

      QUERYTEXTVALUE( hwnd, IDENT_NETMASK, szTmp);
      if (TcpCfgIsItemLabelValid( szTmp))
         ppdd->pd.tcd.ulNetmask = TcpCfgGetItemNum( szTmp);
      else
         ppdd->pd.tcd.ulNetmask = -1;
      }
      break;

   case IDDLG_PROFILE_PAGEAUTOSTART:
      {
      ppdd->pd.cfgd.fLaunchWebBrowser = QUERYCHECKVALUE( hwnd, IDCHB_LAUNCHBROWSER);
      }
      break;

   } // switch (ulWindowId)

return;
}

// --------------------------------------------------------------------------

static VOID _defaultGuiValues( HWND hwnd, PVOID pvData)
{
         ULONG          ulWindowId =  WINDOWID(hwnd);
         PPROFILEDLGDATA   ppdd = pvData;

switch (ulWindowId)
   {
   case IDDLG_PROFILE_PAGECONNECTION:
      {
      SETTEXTVALUE( hwnd, IDENT_SSID, "");
      SETTEXTVALUE( hwnd, IDENT_NAME, "");
      SETSELECTION( hwnd, IDCBX_MODE, WLAN_STATIONMODE_BSS);
      SETCHECKVALUE( hwnd, IDCHB_CREATEIBSS, FALSE);
      SETCHECKVALUE( hwnd, IDCHB_INCLUDEINSCAN, FALSE);
      _updateTitleFromProfileName( hwnd);
      }
      break;

   case IDDLG_PROFILE_PAGECONNECTION2:
      if (fEnableNetworkSelection)
         if (ppdd->fMultipleNetworks)
            SETSELECTION( hwnd, IDCBX_SELNETWORK, 0);
      break;

   case IDDLG_PROFILE_PAGESECURITY:
      {
      SETSELECTION( hwnd, IDCBX_WEP, WLAN_ENC_DISABLED);
      DLGSETSPIN( hwnd, IDSPB_TXKEY, 1);
      SETTEXTVALUE( hwnd, IDENT_KEY1, "");
      SETTEXTVALUE( hwnd, IDENT_KEY2, "");
      SETTEXTVALUE( hwnd, IDENT_KEY3, "");
      SETTEXTVALUE( hwnd, IDENT_KEY4, "");
      }
      break;

   case IDDLG_PROFILE_PAGETCPIP:
      {
      SETSELECTION( hwnd,  IDCBX_CONFIGTYPE,         WLAN_TCPCFG_DHCP);
      SETCHECKVALUE( hwnd, IDCHB_OPTIONDNS,          DEFAULT_DHCPCFG_OPTION_DNS);
      SETCHECKVALUE( hwnd, IDCHB_OPTIONHOSTNAME,     DEFAULT_DHCPCFG_OPTIONS_HOSTNAME);
      SETCHECKVALUE( hwnd, IDCHB_OPTIONSTATICROUTES, DEFAULT_DHCPCFG_STATICROUTES);
      SETTEXTVALUE( hwnd, IDENT_TCPIPADDRESS,        "");
      SETTEXTVALUE( hwnd, IDENT_NETMASK,             "");
      }
      break;

   case IDDLG_PROFILE_PAGEAUTOSTART:
      {
      SETCHECKVALUE( hwnd, IDCHB_LAUNCHBROWSER,     FALSE);
      }

   } // switch (ulWindowId)

return;
}

// --------------------------------------------------------------------------

static VOID _restoreGuiValues( HWND hwnd, PVOID pvData)
{
         PPROFILEDLGDATA   ppdd = pvData;
         ULONG          ulWindowId =  WINDOWID(hwnd);
         CHAR           szTmp[ 128];

// reload profile data
LoadProfile( ppdd->szProfileName, &ppdd->pd);

switch (ulWindowId)
   {
   case IDDLG_PROFILE_PAGECONNECTION:
      {
               APIRET         rc = NO_ERROR;
               ULONG          i;


      memcpy( szTmp, ppdd->pd.cd.auchNetworkName, sizeof ( ppdd->pd.cd.auchNetworkName));
      ppdd->pd.cd.auchNetworkName[ ppdd->pd.cd.usNameLength] = 0;
      SETTEXTVALUE( hwnd, IDENT_SSID, szTmp);
      SETTEXTVALUE( hwnd, IDENT_NAME, ppdd->pd.nd.szProfileName);

      SETSELECTION( hwnd, IDCBX_MODE, ppdd->pd.cd.usConnType);

      SETCHECKVALUE( hwnd, IDCHB_CREATEIBSS, ppdd->pd.cd.usCreateNetwork);
      SETCHECKVALUE( hwnd, IDCHB_INCLUDEINSCAN, ppdd->pd.cfgd.fIncludeInAutoScan);

      // enable OK button, if name set
//    ENABLEWINDOW( hwnd, DID_OK, _updateTitleFromProfileName( hwnd));
      _updateTitleFromProfileName( hwnd);
      }
      break;

   case IDDLG_PROFILE_PAGECONNECTION2:
      if (fEnableNetworkSelection)
         if (ppdd->fMultipleNetworks)
            SETSELECTION( hwnd, IDCBX_SELNETWORK, ppdd->pd.cd2.ulNetworkType);
      break;

   case IDDLG_PROFILE_PAGESECURITY:
      {
               APIRET         rc = NO_ERROR;
               ULONG          i;

      // load profile data
      LoadProfile( ppdd->szProfileName, &ppdd->pd);
      SETSELECTION( hwnd, IDCBX_WEP, ppdd->pd.ed.usEncType);

      switch (ppdd->pd.ed.usEncType)
         {
         case WLAN_ENC_WEP64:
         case WLAN_ENC_WEP128:
            DLGSETSPIN( hwnd, IDSPB_TXKEY, (ULONG)ppdd->pd.ed.keydata.wep.usTransmitKey);
            // set the encryption keys from the ini file
            for (i = 0; i < WLAN_KEY_COUNT; i++)
               {
               _decodeAndSetWepKey( hwnd,
                                    IDENT_KEY1 + i,
                                    ppdd->pd.ed.keydata.wep.auchKey[ i],
                                    ppdd->pd.ed.usEncType,
                                    ppdd->pd.ed.keydata.wep.auchKeyType[ i]);
               }
            break;

         case WLAN_ENC_WPA_PSK:
         case WLAN_ENC_WPA2_PSK:
            // store WPA key data
            SETTEXTVALUE( hwnd, IDENT_WPAPSK, ppdd->pd.ed.keydata.wpa.szPsk);
            break;
         }


      }
      break;

   case IDDLG_PROFILE_PAGETCPIP:
      {
      SETSELECTION( hwnd,  IDCBX_CONFIGTYPE,         ppdd->pd.tcd.ulCfgType);

      SETCHECKVALUE( hwnd, IDCHB_OPTIONDNS,          ppdd->pd.dhcpcfg.fOptionDNS);
      SETCHECKVALUE( hwnd, IDCHB_OPTIONHOSTNAME,     ppdd->pd.dhcpcfg.fOptionHostname);
      SETCHECKVALUE( hwnd, IDCHB_OPTIONSTATICROUTES, ppdd->pd.dhcpcfg.fOptionStaticRoutes);

      if ((!ppdd->pd.tcd.ulIpAddress) ||
          (ppdd->pd.tcd.ulIpAddress == -1))
         SETTEXTVALUE( hwnd, IDENT_TCPIPADDRESS, "");
      else
         {
         strcpy( szTmp, TcpCfgGetItemLabel( ppdd->pd.tcd.ulIpAddress));
         SETTEXTVALUE( hwnd, IDENT_TCPIPADDRESS, szTmp);
         }

      if ((!ppdd->pd.tcd.ulNetmask) ||
          (ppdd->pd.tcd.ulNetmask == -1))
         SETTEXTVALUE( hwnd, IDENT_NETMASK, "");
      else
         {
         strcpy( szTmp, TcpCfgGetItemLabel( ppdd->pd.tcd.ulNetmask));
         SETTEXTVALUE( hwnd, IDENT_NETMASK, szTmp);
         }
      }
      break;

   case IDDLG_PROFILE_PAGEAUTOSTART:
      {
      SETCHECKVALUE( hwnd, IDCHB_LAUNCHBROWSER,     ppdd->pd.cfgd.fLaunchWebBrowser);
      }

   }
return;
}


// --------------------------------------------------------------------------

ULONG LaunchProfileNotebook( HWND hwndOwner, PPROFILEDLGDATA ppdd, ULONG ulAction)
{
         ULONG          ulResult = MBID_ERROR;
         ULONG          i;
         CHAR           szTmp[ 256];
         BOOL           fProfileChanged = FALSE;

         ULONG          ulMajorStyle;
         PSZ            pszMinorTabText;
         PSZ            pszStatusText;

         NOTEBOOKINFO   ni;
         PROFILEDATA    pdTmp;
         PNAMEDATA      pnd;
         PNAMEDATA      pndTmp;

         CHAR           szHelpTitle[ 256];
         CHAR           szPageOfPages[ 256];

static   ULONG          aulPageId[] = { IDDLG_PROFILE_PAGECONNECTION,
                                        IDDLG_PROFILE_PAGECONNECTION2,
                                        IDDLG_PROFILE_PAGESECURITY,
                                        IDDLG_PROFILE_PAGETCPIP,
                                        IDDLG_PROFILE_PAGEAUTOSTART};
static   ULONG          aulHelpId[] = { IDPNL_PROFILEPROPERTIES_PAGECONNECTION,
                                        IDPNL_PROFILEPROPERTIES_PAGECONNECTION2,
                                        IDPNL_PROFILEPROPERTIES_PAGESECURITY,
                                        IDPNL_PROFILEPROPERTIES_PAGETCPIP,
                                        IDPNL_PROFILEPROPERTIES_PAGEAUTOSTART};

#define NOTEBOOK_PAGECOUNT (sizeof( aulPageId) / sizeof( ULONG))

         NOTEBOOKPAGEINFO anpi[ NOTEBOOK_PAGECOUNT];
         PSZ            apszStatusText[ NOTEBOOK_PAGECOUNT];

do
   {
   // check parm
   if (!ppdd)
      break;

   // create temporary copy of profile data
   memcpy( &pdTmp, &ppdd->pd, sizeof( PROFILEDATA));

   // load some strings
   LOADSTRING( ppdd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);
   LOADSTRING( ppdd->hmodResource, IDSTR_PAGEOFPAGES, szPageOfPages);

   // check debug setting
   fEnableNetworkSelection = TrcIsMsgTraceActive( TRCMSG_NETWORKSELECTION);

   // prepare notebook page info
   memset( anpi, 0, sizeof( anpi));
   for (i = 0; i < NOTEBOOK_PAGECOUNT; i++)
      {

      pszMinorTabText    = NULL;
      apszStatusText[ i] = NULL;


      switch (aulPageId[ i])
         {

         default:
            ulMajorStyle       = BKA_MAJOR;
            break;

         // ------------------------------

         case IDDLG_PROFILE_PAGECONNECTION:
            ulMajorStyle       = BKA_MAJOR | BKA_STATUSTEXTON;
            sprintf( szTmp, szPageOfPages, 1, 2);
            apszStatusText[ i] = strdup( szTmp);
            break;

         case IDDLG_PROFILE_PAGECONNECTION2:
            ulMajorStyle       = BKA_MINOR | BKA_STATUSTEXTON;
            sprintf( szTmp, szPageOfPages, 2, 2);
            apszStatusText[ i] = strdup( szTmp);
            break;

         }

      anpi[ i].cbFix              = sizeof( NOTEBOOKPAGEINFO);
      anpi[ i].ulDlgResId        = aulPageId[ i];
      anpi[ i].usPageStyle       = ulMajorStyle | BKA_AUTOPAGESIZE;
      anpi[ i].usPageOrder       = BKA_LAST;
      anpi[ i].pszTabText        = NULL;
      anpi[ i].pszMinorTabText   = pszMinorTabText;
      anpi[ i].pszStatusText     = apszStatusText[ i];
      anpi[ i].ulHelpPanel       = aulHelpId[ i];
      anpi[ i].ulFocusId         = IDPBS_UNDO;
      anpi[ i].ulUndoButtonId    = IDPBS_UNDO;
      anpi[ i].ulDefaultButtonId = IDPBS_DEFAULT;
      anpi[ i].ulHelpButtonId    = IDPBS_HELP;
      }

   // prepare notebook
   memset( &ni, 0, sizeof( ni));

   ni.cbFix             = sizeof( NOTEBOOKINFO);
   ni.hwndParent        = HWND_DESKTOP;
   ni.hwndOwner         = hwndOwner;
   ni.ulDlgResId        = IDDLG_PROFILE;
   ni.ulNotebookResId   = IDNBK_PROFILE;
   ni.ulSysIconId       = IDICO_XWLAN;
   ni.hmodResource      = ppdd->hmodResource;
   ni.pszHelpTitle      = szHelpTitle;
   ni.pvData            = ppdd;
   ni.ulNbPageCount     = NOTEBOOK_PAGECOUNT;
   ni.panpi             = anpi;
   ni.pfnwcmdInitialize = _initGuiControls;
   ni.pfnwcntControl    = _controlGuiValues;
   ni.pfnwcmdSave       = _saveGuiValues;
   ni.pfnwcmdRestore    = _restoreGuiValues;
   ni.pfnwcmdDefault    = _defaultGuiValues;
   ni.fUndoAllPages     = FALSE;
   ni.fDefaultAllPages  = FALSE;

   // do not create a help instance, this would destroy
   // the help instance of the calling dialog
   // ni.pszHelpLibrary    = ppdd->pszHelpLibrary;

   ulResult = WtkNotebookDlg( &ni);

   // now check data
   pnd    = &ppdd->pd.nd;
   pndTmp = &pdTmp.nd;
   fProfileChanged = memcmp( &ppdd->pd, &pdTmp, sizeof( PROFILEDATA));

   // if no profile name specified, use default
   if (!strlen( pnd->szProfileName))
      strcpy( pnd->szProfileName, ppdd->pszTitleUnnamed);


   switch (ulAction)
      {
      case PROFILE_ACTION_EDIT:
         {
         // did profile change ?
         if (fProfileChanged)
            {
            // if name has changed, check if name is already used
            if (strcmp( pnd->szProfileName, pndTmp->szProfileName))
               GetUniqueProfileName( &ppdd->pd);

            // store modified profile
            ppdd->fChanged = TRUE;
            }

         // did TCP/IP config change ?
         if (memcmp( &ppdd->pd.tcd, &pdTmp.tcd, sizeof( TCPCFGDATA)))
            ppdd->fTcpCfgChanged = TRUE;
         }
         break; // case PROFILE_ACTION_EDIT:

      case PROFILE_ACTION_COPY:
         {
         GetUniqueProfileName( &ppdd->pd);
         ppdd->fChanged = TRUE;
         }
         break; // case PROFILE_ACTION_COPY:

      } // switch (ulAction)

   // make name available to struct of caller
   strcpy( ppdd->szProfileName, pnd->szProfileName);

   // store profile
   if (ppdd->fChanged)
      SaveProfile( ppdd->szProfileName, &ppdd->pd);

   //  cleanup
   for (i = 0; i < NOTEBOOK_PAGECOUNT; i++)
      {
      if (apszStatusText[ i])
            free( apszStatusText[ i]);
      }

   } while (FALSE);

return ulResult;
}

