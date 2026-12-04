/*****************Module Header *******************************
*
* Module Name: client.c
*
* Wireless LAN Monitor GUI library client module
*
* Copyright (c) WLan Project 2003
*
* $Id: client.c,v 1.212 2009-08-13 21:14:55 cla Exp $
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

#define COMPILE_SETLAUNCHBROWSERONCOPYPRF   0
#define COMPILE_HOTSPOT_KEEP_CONNECTITEM    1
#define COMPILE_DRIVERFIXES                 1
#define COMPILE_DEBUG_ALLOWMONITORACCESS    0
#define COMPILE_DEBUG_PRINT_IPCHECKREQUIRED 1

#define INCL_ERRORS
#define INCL_DOS
#define INCL_WIN
#define INCL_WINDIALOGS
#define INCL_GPI
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <errno.h>

#define INCL_WTK
#include <wtk.h>

#define INI_APPNAME "Wireless LAN Monitor:Properties"

// headers of this dir
#include <common.h>

// headers of XWLAN libraries
#include <wpactrl.h>
#include <wpacli.h>
#include <trcapi.h>
#include "abtrace.h"

// 2026 worker thread: the worker must not paint or invalidate the client
// window itself; it posts the request to the PM thread of pcd->hwnd
#define REDRAW  WinPostMsg( pcd->hwnd, WM_USER_CLIENT_UPDATE, MPFROMLONG( CLIENT_UPDATE_REDRAW), 0);

#define EXENAME_HELPEREXEC "xwlprf.exe"

// --------------------------------------------------------------------------

#if 0
#define DPRINTF_ACTIVATION    xPmPrintf
#else
#define DPRINTF_ACTIVATION    //
#endif

#if 1
#define DPRINTF_IPCONFIG 			xPmPrintf
#else
#define DPRINTF_IPCONFIG 			//
#endif

#if 0
#define DPRINTF_SCRIPTACTION   xPmPrintf
#else
#define DPRINTF_SCRIPTACTION   //
#endif

#if 0
#define DPRINTF_STATUSCHECK    xPmPrintf
#else
#define DPRINTF_STATUSCHECK    //
#endif

// --------------------------------------------------------------------------

// error sound definitions
#define WLAN_SOUND_INRANGE  WinAlarm( HWND_DESKTOP, WA_NOTE)
#define WLAN_SOUND_OUTRANGE WinAlarm( HWND_DESKTOP, WA_ERROR)

// #definitions for INI settings
#define INI_KEYNAME_DEBUG_FORCEDATAACCESS  "DebugForceDataAccess"
#define INI_KEYNAMEMASK_IPLABEL            "LastDhcpIpLabel_%s"

static   PSZ            pszDefaultLanguage = "eng";
static   CHAR           szHelpFile[ _MAX_PATH];

// timer definitions
#define TIMERID_CHECKWLANSTRENGTH        1
#define TIMEOUT_CHECKWLANSTRENGTH      500

#define TIMERID_CHECKPROFILE             2
//      TIMEOUT_CHECKPROFILE determined by PROPERTIESDATA.ulScanIntervalSeconds

#define TIMERID_DISABLERADIO             3
//      TIMEOUT_DISABLERADIO determined by PROPERTIESDATA.ulDisableRadioOnDisconnectWait

#define TIMERID_SCAN                     4
#define TIMEOUT_SCAN                     5000

// global static data
static   PSZ            pszSemNameMask = "\\SEM32\\"__PROGSTEM__"\\Access\\%s";

static   CHAR           szIpConflict1[ 256];
static   CHAR           szIpConflict2[ 256];
static   CHAR           szEncNotSupported[ 256];
static   CHAR           szHotspotPrfName[ 32];

// WEP mode
static   PSZ            apszEncryptionMode[] = WLAN_ENC_TYPELIST;

// --------------------------------------------------------------------------

// 2026: worker thread.
//
// Up to here XWLAN did all of its work on the PM thread of the client window
// (the XCenter thread for the widget): status polling every 500 ms, the
// periodic scan, association (profile activation), DHCP client start/stop,
// wpa_supplicant control and the dialogs that scan or reconfigure.  A driver
// or TCP/IP call that blocks for seconds then stops the desktop.  All of that
// now runs on a second thread with its own message queue and an object
// window, which owns the timers.  The PM thread keeps painting, the context
// menu, tooltip/bubble help, drag and drop and the bitmap/size changes; it
// reads the status fields of CLIENTDATA that the worker writes (single
// ULONG/BOOL fields; the tooltip text is copied under hmtxTooltip).
//
// PM thread -> worker: WinPostMsg() to pcd->hwndWorker only (never send)
// worker -> PM thread: WM_USER_CLIENT_UPDATE posted to pcd->hwnd; modal
//                      dialogs on the worker keep pcd->hwnd as their owner

#define WORKER_CLASS              "XWLanWorker"
#define WORKER_STACKSIZE          (256 * 1024)
#define WORKER_START_TIMEOUT      10000

#define WM_USER_WORKER_INIT       (WM_USER + 0x1200)   // mp1: driver count
#define WM_USER_WORKER_MOUSE      (WM_USER + 0x1201)   // mp1: msg, mp2: kbd flags
#define WM_USER_WORKER_PROPERTIES (WM_USER + 0x1202)
#define WM_USER_WORKER_SHUTDOWN   (WM_USER + 0x1203)
//      WM_COMMAND                mp1: command id, mp2: malloc'ed PSZ or NULL

static APIRET _startWorker( PCLIENTDATA pcd);
static BOOL   _postWorker( PCLIENTDATA pcd, ULONG msg, MPARAM mp1, MPARAM mp2);

// --------------------------------------------------------------------------

typedef struct _ERRORDLGDATA {
  HPOINTER       hptrSysIcon;
  PSZ            pszProfileName;
  PSZ            pszEncryptionMode;
  PSZ            pszDriverTitle;
} ERRORDLGDATA, *PERRORDLGDATA;

MRESULT EXPENTRY _errorDlgProc(HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
switch (msg)
   {

   case WM_INITDLG:
      {
               PERRORDLGDATA  pedd = (PERRORDLGDATA) mp2;

      // center window
      WtkCenterWindow( hwnd, HWND_DESKTOP, WTK_CENTERWINDOW_BOTH);

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) pedd->hptrSysIcon, 0L);

      // set icon handle
      SETICONHANDLE( hwnd, IDICO_XWLAN,
                     WinQuerySysPointer( HWND_DESKTOP, SPTR_ICONERROR, FALSE));

      // set text values
      SETTEXTVALUE( hwnd, IDENT_CONPROFILE, pedd->pszProfileName);
      SETTEXTVALUE( hwnd, IDENT_ENCTYPE,    pedd->pszEncryptionMode);
      SETTEXTVALUE( hwnd, IDENT_DEVNAME,    pedd->pszDriverTitle);

      return (MRESULT) FALSE;
      }
      break; // case WM_INITDLG:

   } // switch(msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}

// --------------------------------------------------------------------------

// removing either menu entry "connect to hotspot" or
// "scan for hotspot", depending on the drivers capability
// NOTE: in widget mode, we must readd the other item
//       as the menu is not reloaded every time !

#define MAX_ITEMTEXT 256

static VOID _modifyHotspotMenu( HWND hwndMenu, BOOL fScanSupported)
{
         ULONG          ulMenuIdDelete;
         ULONG          ulMenuIdAdd;
         BOOL           fMenuItemAvailable;

         PSZ            pszMenuItemAdd;
         PSZ            pszMenuItemDelete;

         MENUITEM       mi;
         HWND           hwndSubmenu;
         ULONG          ulItem;

static   CHAR           szMenuItemConnect[ MAX_ITEMTEXT];
static   CHAR           szMenuItemScan[ MAX_ITEMTEXT];

         BOOL           fDeleteItem;

if (fScanSupported)
   {
   ulMenuIdDelete     = IDMEN_HOTSPOT_CONNECT;
   ulMenuIdAdd        = IDMEN_HOTSPOT_SCAN;
   pszMenuItemAdd     = szMenuItemConnect;
   pszMenuItemDelete  = szMenuItemScan;
   }
else
   {
   ulMenuIdDelete     = IDMEN_HOTSPOT_SCAN;
   ulMenuIdAdd        = IDMEN_HOTSPOT_CONNECT;
   pszMenuItemAdd     = szMenuItemScan;
   pszMenuItemDelete  = szMenuItemConnect;
   }

#if COMPILE_HOTSPOT_KEEP_CONNECTITEM
   fDeleteItem = (ulMenuIdDelete != IDMEN_HOTSPOT_CONNECT);
#else
   fDeleteItem = TRUE;
#endif

if (fDeleteItem)
   {
   // first, handle item of unsupported operation
   // save item text and delete it
   WinSendMsg( hwndMenu, MM_QUERYITEMTEXT,
               MPFROM2SHORT( ulMenuIdDelete, MAX_ITEMTEXT),
               MPFROMP( pszMenuItemDelete));
   DELETEMENUITEM( hwndMenu, ulMenuIdDelete);
   }

// if menu item for supported operation is not available
// (in widget mode !) we have to readdded
fMenuItemAvailable = (BOOL) WinSendMsg( hwndMenu, MM_QUERYITEM,
                                        MPFROM2SHORT( ulMenuIdAdd, TRUE),
                                        MPFROMP( &mi));
if ((!fMenuItemAvailable) &&
    (WinSendMsg( hwndMenu, MM_QUERYITEM, MPFROM2SHORT( IDMEN_HOTSPOT, TRUE), MPFROMP( &mi))))
   {
   hwndSubmenu = mi.hwndSubMenu;
   memset( &mi, 0, sizeof( mi));
   mi.iPosition  = 0;
   mi.afStyle    = MIS_TEXT;
   mi.id         = ulMenuIdAdd;
   ulItem = (ULONG) INSERTMENUITEM( hwndSubmenu, &mi, pszMenuItemAdd);
   }

return;
}

// --------------------------------------------------------------------------

#define BEEP_TYPE_ERROR_PROFILE 0
#define BEEP_TYPE_ERROR_CONFIG  1

#define BEEP_ERROR_PROFILE(pcd)  _errorBeep( pcd, BEEP_TYPE_ERROR_PROFILE)
#define BEEP_ERROR_CONFIG(pcd)   _errorBeep( pcd, BEEP_TYPE_ERROR_CONFIG)

static VOID _errorBeep( PCLIENTDATA pcd, ULONG ulStyle)
{
         BOOL           fBeep = FALSE;
do
   {
   // check parms
   if (!pcd)
      break;

   switch (ulStyle)
      {
      case BEEP_TYPE_ERROR_PROFILE:
         fBeep = pcd->pd.fEnableProfileErrorBeep;
         break;

      case BEEP_TYPE_ERROR_CONFIG:
         fBeep = pcd->pd.fEnableConfigErrorBeep;
         break;
      }

   if (!fBeep)
      break;

   // raise alarm
   WinAlarm( HWND_DESKTOP, WA_ERROR);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

// displays why IP config check is not required
// see ClientExecuteTimer
// - conditions checked here must match those for
//   determining the value for parameter fCheckRequired
#if COMPILE_DEBUG_PRINT_IPCHECKREQUIRED
static VOID _debugPrintIPCheckStatus( PCLIENTDATA pcd, BOOL fCheckRequired)
{
         CHAR           szCheckMessage[ _MAX_PATH];
         ULONG          ulCheckStatus;
static   ULONG          ulCheckOldStatus = 0;

do
   {
   // if check required, reset old status
   if (fCheckRequired)
      {
      ulCheckOldStatus = 0;
      DPRINTF("%s", "# WXLAN: IP check required");
      break;
      }

   // determine if status has changed
   ulCheckStatus = 0;
   szCheckMessage[ 0] = 0;
   if (CLIENT_SEARCHING( pcd))       { ulCheckStatus |=0x0001; strcat( szCheckMessage, " searching ");     }
   if (CLIENT_EXECUTINGSCRIPT( pcd)) { ulCheckStatus |=0x0002; strcat( szCheckMessage, " run_script");     }
   if (!CLIENT_CARDDETECTED( pcd))   { ulCheckStatus |=0x0004; strcat( szCheckMessage, " no_card");        }
   if (!CLIENT_RADIOISACTIVE( pcd))  { ulCheckStatus |=0x0008; strcat( szCheckMessage, " radio_off");      }
   if (!pcd->fIpConfigPending)       { ulCheckStatus |=0x0010; strcat( szCheckMessage, " no_cfg_pending"); }

   // display new check status if modified
   if (ulCheckStatus != ulCheckOldStatus)
      {
			DPRINTF("# WXLAN: no IP check required: %s", szCheckMessage );
      ulCheckOldStatus = ulCheckStatus;
      }

   } while (FALSE);
return;
}
#endif

// --------------------------------------------------------------------------

static VOID _loadStrings( HMODULE hmodResource)
{
LOADSTRING( hmodResource, IDSTR_IPCONFLICT, szIpConflict1);
LOADSTRING( hmodResource, IDSTR_IPCONFLICT2, szIpConflict2);
LOADSTRING( hmodResource, IDSTR_ENCNOTSUPPORTED, szEncNotSupported);
LOADSTRING( hmodResource, IDSTR_HOTSPOT_PRFNAME, szHotspotPrfName);
}

// --------------------------------------------------------------------------

static PSZ _getDriverTitleFromName( PDRIVERLIST pdl, PSZ pszDriver)
{
         PSZ            pszTitle = "";
         PDRIVERCONFIG  pdc;
         ULONG          i;

do
   {
   // check parms
   if ((!pdl)                ||
       (!pdl->ulDriverCount) ||
       (!pszDriver)          ||
       (!*pszDriver))
      break;

   // search in driver list
   for (i = 0, pdc = pdl->adc;
        i < pdl->ulDriverCount;
        i++, pdc++)
      {
      if (!strcmp( pszDriver, pdc->szDriverName))
         {
         pszTitle = pdc->szDriverTitle;
         break;
         }
      }

   } while (FALSE);

return pszTitle;
}

// --------------------------------------------------------------------------

#define DRIVERID_CWL350_00_91   0x1000

static ULONG _getDriverId( PSZ pszDriverName, USHORT usMajorRev, USHORT usMinorRev)
{
         ULONG          ulDriverId = -1;
         CHAR           szDriverNameRev[ 32];


do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      break;

   // build string
   sprintf( szDriverNameRev, "%s_%02u_%02u", pszDriverName, usMajorRev, usMinorRev);

   if (!strcmp( szDriverNameRev, "CWL350$_00_91")) ulDriverId = DRIVERID_CWL350_00_91;

   } while (FALSE);

return ulDriverId;
}

// --------------------------------------------------------------------------

static VOID _printfTimestamp( PSZ pszMessage)
{

#ifdef DEBUG
         PPIB           ppib;
         PTIB           ptib;
         DATETIME       dt;
static   PSZ            pszTimeStampMask = "(0x%08x:%u) %s %02u.%02u.%02u,%02u\n";

if (!pszMessage)
   pszMessage = "";

DosGetInfoBlocks( &ptib, &ppib);
DosGetDateTime( &dt);
xPmPrintf(pszTimeStampMask, ppib->pib_ulpid, ptib->tib_ordinal,
        pszMessage, dt.hours, dt.minutes, dt.seconds, dt.hundredths);
#endif
return;
}

// --------------------------------------------------------------------------

static VOID _changeDisplaySize( HWND hwnd, PCLIENTDATA pcd, ULONG ulNewStyle)
{
         WIDGETDIMENSIONS wd;
         HWND           hwndXCenter;

do
   {
   // check parms
   if (!pcd)
      break;

   // store new style
   pcd->pd.ulBitmapStyle = ulNewStyle;

   // determine new layout
   ClientDetermineWidgetDimensions( pcd, &wd);
   LoadSignalBitmaps( pcd->hmodResource, &pcd->pd.sbfl, wd.ulBitmapSize, pcd->pd.ulBitmapRotation, TRUE);

   if (pcd->hwndBubbleHelp)
      // resize standalone widget
      ClientSizeStandaloneWidget( hwnd, pcd);
   else
      {
      // resize XCenter widget widget
      hwndXCenter = WinQueryWindow( hwnd, QW_PARENT); // always parent, as XWLAN is not trayable
      WinPostMsg( hwndXCenter, XCM_SETWIDGETSIZE, MPFROMLONG( hwnd), MPFROMLONG( wd.ulWidgetSize));
      }

   REDRAW;
   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static VOID _changeDisplayBitmaps( HWND hwnd, PCLIENTDATA pcd, PSTATUSBITMAPFILELIST psbfl)
{
         WIDGETDIMENSIONS wd;
         ULONG          i;
         PSZ            pszSource;
         PSZ            pszTarget;

do
   {
   // check parms
   if (!pcd)
      break;

   // release old bitmaps
   ReleaseStatusResources();

   // transfer bitmaps
   if (psbfl)
      {
      if (psbfl != &pcd->pd.sbfl)
         memcpy( &pcd->pd.sbfl, (PSZ)psbfl, sizeof( STATUSBITMAPFILELIST));
      }
   // reset all bitmaps to default
   else
      memset( &pcd->pd.sbfl, 0, sizeof( STATUSBITMAPFILELIST));

   // reload bitmaps
   ClientDetermineWidgetDimensions( pcd, &wd);
   LoadSignalBitmaps( pcd->hmodResource, &pcd->pd.sbfl, wd.ulBitmapSize, pcd->pd.ulBitmapRotation, TRUE);

   REDRAW;
   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

#define TRIGGER_IN_SEPARATE_SESSION 0

static VOID _triggerWanConnection( VOID)
{
         APIRET         rc = NO_ERROR;
         CHAR           szExecutable[ _MAX_PATH];

do
   {

   // determine DIM executable path - we load utility from that
   rc = WtkGetModulePath( (PFN)__FUNCTION__, szExecutable, sizeof( szExecutable));
   if (rc != NO_ERROR)
      break;
#ifdef DEBUG
   strcat( szExecutable, "\\" EXENAME_HELPEREXEC);
#else
   strcat( szExecutable, "\\xwlan\\" EXENAME_HELPEREXEC);
#endif

#if TRIGGER_IN_SEPARATE_SESSION
{
         STARTDATA      stdata;
         ULONG          ulSession;
         PID            pid;

   // launch separate executable
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length      = sizeof( stdata);
   stdata.Related     = SSF_RELATED_CHILD;
   stdata.PgmName     = szExecutable;
   stdata.PgmInputs   = "/trigger";
   stdata.PgmControl  = SSF_CONTROL_INVISIBLE;
   rc = DosStartSession( &stdata, &ulSession, &pid);
   if (rc == ERROR_SMG_START_IN_BACKGROUND)
      rc = NO_ERROR;
   if (rc != NO_ERROR)
      break;
}
#else
{
         CHAR           szCommand[ _MAX_PATH + 30];

   sprintf( szCommand, "%s /trigger", szExecutable);
   if (system( szCommand) == EOS2ERR)
      rc = _doserrno;
}
#endif


   } while (FALSE);

// on error provide audible feedback
if (rc != NO_ERROR)
      WinAlarm( HWND_DESKTOP, WA_ERROR);
return;
}

// --------------------------------------------------------------------------

static VOID _pingGateway( PCLIENTDATA pcd)
{
         APIRET         rc = NO_ERROR;
         HWND           hwndFrame = WinQueryWindow( pcd->hwnd, QW_PARENT);

         STARTDATA      stdata;
         ULONG          ulSession;
         PID            pid;
         CHAR           szGatewayAddress[ 64];
         CHAR           szCommand[ 128];

do
   {
   // determine gateway address
   rc = TcpCfgQueryDefaultGateway( szGatewayAddress, sizeof( szGatewayAddress));
   if (rc != NO_ERROR)
      break;

   // disable region notification, otherwise the new window
   // may not get updated
   if (pcd->wd.fStayOnTop)
      WinSetVisibleRegionNotify( hwndFrame, FALSE);

   // launch ping
   sprintf( szCommand, "/c ping %s", szGatewayAddress);
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length      = sizeof( stdata);
   stdata.Related     = SSF_RELATED_CHILD;
   stdata.PgmTitle      = __PROGNAME__ " - Ping";
   stdata.PgmInputs   = szCommand;
   rc = DosStartSession( &stdata, &ulSession, &pid);
   if (rc == ERROR_SMG_START_IN_BACKGROUND)
      rc = NO_ERROR;
   if (rc != NO_ERROR)
      break;

   // reenable region notification and send notification
   if (pcd->wd.fStayOnTop)
      {
      WinSetVisibleRegionNotify( hwndFrame, TRUE);
      WinPostMsg( pcd->hwnd, WM_VRNENABLED, 0, 0);
      }

   // now select session
   DosSelectSession( ulSession);

   } while (FALSE);

// on error provide audible feedback
if (rc != NO_ERROR)
      WinAlarm( HWND_DESKTOP, WA_ERROR);
return;
}

// --------------------------------------------------------------------------

static BOOL _loadGatewayInBrowser( PCLIENTDATA pcd)
{
               BOOL           fResult = FALSE;
               APIRET         rc = NO_ERROR;
               CHAR           szDefaultGateway[ 32];
               CHAR           szUrl[ 32];
static         PSZ            pszUrlMask = "http://%s";


do
   {
   // determine URL of gateway
   if (pcd->pd.fTCPIPSetGatewayName)
      sprintf( szUrl, pszUrlMask, pcd->pd.szTCPIPGatewayName);
   else
      {
      rc = TcpCfgQueryDefaultGateway( szDefaultGateway, sizeof( szDefaultGateway));
      if (rc == NO_ERROR)
         sprintf( szUrl, pszUrlMask, szDefaultGateway);
      else
         szUrl[ 0] = 0;
      }

   // launch the web browser
   fResult = LaunchDefaultBrowser( szUrl);

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static APIRET _executeAction( PCLIENTDATA pcd, ULONG ulAction)
{

         APIRET         rc = NO_ERROR;

         PSZ            pszAction;
         PROFILEDATA    pdTmp;
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];

         PSZ            pszDriverTitle;
         PSZ            pszTcpCfgType;
         CHAR           szIpAddress[ 32];
         CHAR           szIpNetmask[ 32];
         CHAR           szVar[ 1024];

do
   {
   // check parms
   if (!pcd)
      break;

   // load the profile
   rc = LoadProfile( pcd->pd.szProfileName, &pdTmp);
   if (rc != NO_ERROR)
      break;

   // take some other action first
   switch (ulAction)
      {
      case SCRIPT_ACTION_CONNECT:
         pszAction = "CONNECT";

         // trigger WAN connection on connect
         if (pcd->pd.ulTCPIPTriggerWan)
            _triggerWanConnection();

         // launch Web Browser
         if (pdTmp.cfgd.fLaunchWebBrowser)
            _loadGatewayInBrowser( pcd);

         // write gateway name to hosts file
         if (pcd->pd.fTCPIPSetGatewayName)
            WLanSetGatewayName( pcd->pd.szTCPIPGatewayName);

         // save BSSID if connected to an access point
         ScanStoreNetworkInformation( pcd->hfileDriver);
         break;

      case SCRIPT_ACTION_DISCONNECT:
         pszAction = "DISCONNECT";

         // execute LAN setup on disconnect
         if (pcd->pd.fTCPIPExecuteSetup)
            TcpCfgExecuteSetup();

         // call disconnect script only if connect script has been run
         if (!pcd->fCallStopScriptOnDisconnect)
            {
            rc = ERROR_INVALID_FUNCTION;
            break;
            }

         break;

      default:
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc!= NO_ERROR)
      break;

   // if scipts are not enabled, bail out
   if (!pcd->pd.fEnableScripts)
      break;

   // script may aleady be running
   // exit with error, this will delay execution until later
   if (pcd->tidScript)
      {
			DPRINTF("_executeAction: script already running,  tid is %u", pcd->tidScript);
      rc = ERROR_ACCESS_DENIED;
      break;
      }


   switch (pdTmp.tcd.ulCfgType)
      {
      case WLAN_TCPCFG_NONE:     pszTcpCfgType = "NONE";     break;
      case WLAN_TCPCFG_DHCP:     pszTcpCfgType = "DHCP";     break;
      case WLAN_TCPCFG_MANUALLY: pszTcpCfgType = "MANUALLY"; break;
      }

   // used cached SSID from driver or the one from the profile
   if (pcd->szSSID[ 0])
      _strncpy_s( szSSID, pcd->szSSID, sizeof(szSSID) - 1 );
   else
      {
      int iTemp;

      memset( szSSID, 0, sizeof( szSSID));
      if (pdTmp.cd.usNameLength < sizeof(szSSID) - 1) iTemp = pdTmp.cd.usNameLength;
      else iTemp = sizeof(szSSID) - 1;
      _strncpy_s( szSSID, pdTmp.cd.auchNetworkName, iTemp);
      }

   WLanGetInterfaceIpLabel( pcd->pd.ulIpInterface, szIpAddress, sizeof( szIpAddress));
   WLanGetInterfaceIpNetmask( pcd->pd.ulIpInterface, szIpNetmask, sizeof( szIpNetmask));
   pszDriverTitle = _getDriverTitleFromName( pcd->pdl, pcd->pd.szDriverName);

   // assemble variables
   sprintf( szVar,
            "EVENT=%s\r"
            "PROFILENAME=%s\r"
            "SSID=%s\r"
            "IPCONFIG=%s\r"
            "IPINTERFACE=lan%u\r"
            "IPADDRESS=%s\r"
            "IPNETMASK=%s\r"
            "DRIVERNAME=%s\r"
            "DRIVERTITLE=%s\r"
            "SCRIPTDIR=%s\r",
            pszAction,
            pcd->pd.szProfileName,
            szSSID,
            pszTcpCfgType,
            pcd->pd.ulIpInterface,
            szIpAddress,
            szIpNetmask,
            pszDriverTitle,
            pcd->pd.szDriverName,
            pcd->pd.szScriptPath);

   // enter a value for TID to block everything else
   // (creating the thread may take a while)
   pcd->tidScript = -1;
   REDRAW;

   // DPRINTF(( "_executeAction: starting thread for %s\n", pszAction));

   // launch the script
   rc = ExecuteScript( pcd->pd.szScriptPath, &pcd->tidScript, ulAction, szVar);

   if (rc != NO_ERROR)
      pcd->tidScript = 0;

   // don't make the widget wait for the script
   // if scripts are to be executed asynchronously
   if (!pcd->pd.fWaitForScripts)
      pcd->tidScript = 0;

   // set flags
   switch (ulAction)
      {
      case SCRIPT_ACTION_CONNECT:
         pcd->fStartScriptPending = FALSE;
         pcd->fCallStopScriptOnDisconnect = TRUE;
         break;

      case SCRIPT_ACTION_DISCONNECT:
         pcd->fCallStopScriptOnDisconnect = FALSE;
         break;

      default:
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc!= NO_ERROR)
      break;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static BOOL _getNextProfile( PSZ pszProfileName, ULONG ulBuflen)
{
         BOOL           fNextProfileFound = FALSE;
         APIRET         rc = NO_ERROR;
         PSZ            pszList = NULL;
         PSZ            pszEntry;

do
   {
   // check parms
   if (!pszProfileName)
      break;

   // get memory
   pszList = ClientGetProfileList();
   if (!pszList)
      break;

   // if no profile is specified, return the first one
   if (!*pszProfileName)
      {
      pszEntry = pszList;
      fNextProfileFound = TRUE;
      break;
      }

   pszEntry = pszList;
   while (*pszEntry)
      {
      // item found ?
      if (!strcmp( pszProfileName, pszEntry))
         {
         // check next item
         pszEntry = NEXTSTR( pszEntry);
         if (!*pszEntry)
            pszEntry = pszList;
         fNextProfileFound = TRUE;
         break;
         }

      // check next item
      pszEntry = NEXTSTR( pszEntry);
      }

   } while (FALSE);

// hand over result
if (fNextProfileFound)
   {
   // check buffer len
   if (strlen( pszEntry) + 1 > ulBuflen)
      fNextProfileFound = FALSE;
   else
      _strncpy_s( pszProfileName, pszEntry, ulBuflen - 1);
   }

// cleanup
if (pszList) free( pszList);
return fNextProfileFound;
}

// --------------------------------------------------------------------------

static BOOL _fillProfileMenu( HWND hwnd, PSZ pszCurrentProfile)
{
         BOOL           fItemsAdded = FALSE;
         APIRET         rc;
         HWND           hwndSubMenu;
         ULONG          ulMenuId = IDMEN_SELECTPROFILE;
         ULONG          ulListSize;
         PSZ            pszList = NULL;
         PSZ            pszEntry;
         MENUITEM       mi;


do
   {
   // query handle of submenu
   if (! (BOOL)WinSendMsg( hwnd, MM_QUERYITEM, MPFROMLONG( ulMenuId), MPFROMP( &mi)))
      break;
   hwndSubMenu = mi.hwndSubMenu;

   // get profile list
   pszList = ClientGetProfileList();
   if (!pszList)
      break;

   // empty menu
   for (ulMenuId = IDMEN_RANGE_PROFILE_START;
        ulMenuId < IDMEN_RANGE_PROFILE_END;
        ulMenuId++)
      {
      if (!DELETEMENUITEM( hwnd, ulMenuId))
         break;
      }

   // add menu items
   ulMenuId = IDMEN_RANGE_PROFILE_START;
   pszEntry = pszList;
   while (*pszEntry)
      {
      fItemsAdded = TRUE;
      memset( &mi, 0, sizeof( mi));
      mi.iPosition  = MIT_END;
      mi.afStyle    = MIS_TEXT;
      mi.id         = ulMenuId;

      if ((pszCurrentProfile) && (!strcmp( pszCurrentProfile, pszEntry)))
         mi.afAttribute = MIA_CHECKED;

      INSERTMENUITEM( hwndSubMenu, &mi, pszEntry);
      pszEntry = NEXTSTR( pszEntry);
      ulMenuId++;
      }

   } while (FALSE);

// cleanup
if (pszList) free( pszList);
return fItemsAdded;
}

// --------------------------------------------------------------------------

static BOOL _fillDeviceMenu( HWND hwnd, PDRIVERLIST pdl, PSZ pszCurrentDriver)
{
         BOOL           fItemsAdded = FALSE;
         APIRET         rc;
         ULONG          i;
         HWND           hwndSubMenu;
         ULONG          ulMenuId = IDMEN_SELECTDEVICE;
         PDRIVERCONFIG  pdc;
         MENUITEM       mi;

do
   {
   // query handle of submenu
   if (! (BOOL)WinSendMsg( hwnd, MM_QUERYITEM, MPFROMLONG( ulMenuId), MPFROMP( &mi)))
      break;
   hwndSubMenu = mi.hwndSubMenu;

   // empty menu
   for (ulMenuId = IDMEN_RANGE_DEVICE_START;
        ulMenuId < IDMEN_RANGE_DEVICE_END;
        ulMenuId++)
      {
      if (!DELETEMENUITEM( hwnd, ulMenuId))
         break;
      }

   // add menu items
   for (i = 0, ulMenuId = IDMEN_RANGE_DEVICE_START, pdc = pdl->adc;
        i < pdl->ulDriverCount;
        i++, ulMenuId++, pdc++)
      {
      fItemsAdded = TRUE;
      memset( &mi, 0, sizeof( mi));
      mi.iPosition  = MIT_END;
      mi.afStyle    = MIS_TEXT;
      mi.id         = ulMenuId;

      if ((pszCurrentDriver) && (!strcmp( pszCurrentDriver, pdc->szDriverName)))
         mi.afAttribute = MIA_CHECKED;

      // misuse handle field to store a pointer to the driver name
      mi.hItem      = (ULONG) pdc->szDriverName;

      INSERTMENUITEM( hwndSubMenu, &mi, pdc->szDriverTitle);
      }

   } while (FALSE);

return fItemsAdded;
}

// --------------------------------------------------------------------------

#define _NLS_PATH_FILETYPE_RESDLL 0
#define _NLS_PATH_FILETYPE_INF    1
#define _NLS_PATH_FILETYPE_HLP    2

static APIRET _patchNlsFileMask( ULONG ulResType, ULONG ulProgType, PSZ pszForcedLanguage, PSZ pszBuffer)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PSZ            pszFileMask;
         PSZ            pszFilePathMask;
         PSZ            pszLanguageCode;
         CHAR           szTmp[ 3 * _MAX_PATH];

         PSZ            apszParm[ 32];
         va_list        vaParm;
#define MAX_LANGCODEPARMS (sizeof( apszParm) / sizeof( PSZ))

// VAC's va_list is a plain char *, so an array of arguments could simply be cast
// to it.  OpenWatcom's va_list is "char *[1]" - an array type that cannot be the
// target of a cast - so store the address of the argument area in element 0.
#ifdef __WATCOMC__
#define VA_FROM_ARRAY( va, arr)  ((va)[ 0] = (char *)(arr))
#else
#define VA_FROM_ARRAY( va, arr)  ((va) = (va_list)(arr))
#endif

do
   {
   // determine filemask
   switch (ulResType)
      {
      case _NLS_PATH_FILETYPE_RESDLL:
         switch (ulProgType) // defined in client.h for
            {                // ClientInitialize:ulProgType

            case XWLAN_CLIENTTYPE_WGT:
               pszFileMask = WLAN_DLLMASK_WGT;
               break;

            case XWLAN_CLIENTTYPE_EXE:
               pszFileMask = WLAN_DLLMASK_EXE;
               break;

            default:
               rc = ERROR_INVALID_PARAMETER;
               break;

            } // switch (ulProgType)

         break;

      case _NLS_PATH_FILETYPE_INF:
         pszFileMask = WLAN_INFMASK;
         break;

      case _NLS_PATH_FILETYPE_HLP:
         pszFileMask = WLAN_HLPMASK;

         break; // case _NLS_PATH_FILETYPE_HLP:

      default:
         rc = ERROR_INVALID_PARAMETER;
         break;

      } // switch (ulResType)
   if (rc != NO_ERROR)
      break;

   // assemble path mask
   for (i = 0; i < MAX_LANGCODEPARMS;i++) { apszParm[ i] = pszFileMask;}
#ifdef DEBUG
   pszFilePathMask = WLAN_FILEPATHMASK_DEBUG;
#else
   pszFilePathMask = WLAN_FILEPATHMASK;
#endif
   VA_FROM_ARRAY( vaParm, apszParm);
   vsprintf( szTmp, pszFilePathMask, vaParm);

   // select language code
   // - force to use default language (%d) if specific language is set
   // - otherwise use system language (%s)
   pszLanguageCode = ((pszForcedLanguage) && (*pszForcedLanguage)) ? "%d" : "%s";

   // slide in the language code - several times for safety
   // add file entry several times for safety
   for (i = 0; i < MAX_LANGCODEPARMS;i++) { apszParm[ i] = pszLanguageCode;}
   VA_FROM_ARRAY( vaParm, apszParm);
   vsprintf( pszBuffer, szTmp, vaParm);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static BOOL _isIpConfigurationRequired( PCLIENTDATA pcd, PTCPCFGDATA ptcd)
{
         BOOL           fResult = TRUE;

         APIRET         rc = NO_ERROR;
         CHAR           szIniKey[ 64];
         BOOL           fForceConfig = FALSE;

         CHAR           szLastIpLabel[ 32];
         CHAR           szCurrentIpLabel[ 32];

do
   {
   // check parms
   if ((!pcd) ||
       (!ptcd))
      break;

   switch (ptcd->ulCfgType)
      {
      case WLAN_TCPCFG_NONE:
         // never configure if
         // manual configuration selected
         fResult = FALSE;
         fForceConfig = TRUE;
         break;

      case WLAN_TCPCFG_MANUALLY:
         // compare current label with
         // the desired one
         _strncpy_s( szLastIpLabel, TcpCfgGetItemLabel( ptcd->ulIpAddress), sizeof(szLastIpLabel) - 1 );
         break;

      case WLAN_TCPCFG_DHCP:
         // always reconfigure, if no SSID set
         if (!strlen( pcd->szSSID))
            fForceConfig = TRUE;
         else
            {
            // compare with last DHCP label used
            sprintf( szIniKey, INI_KEYNAMEMASK_IPLABEL, pcd->szSSID);
            if (!READINITSTRING( szIniKey, szLastIpLabel))
               fForceConfig = TRUE;
            }

         break;
      }
   if (fForceConfig)
      break;

   // if currently not configured, also force configuration
   // (includes check for LLA address)
   if (!TcpCfgIsIpInterfaceConfigured( pcd->pd.ulIpInterface))
      break;

   // get current label
   rc = WLanGetInterfaceIpLabel( pcd->pd.ulIpInterface, szCurrentIpLabel, sizeof( szCurrentIpLabel));
   if (rc != NO_ERROR)
      break;

   // now compare: let configure only if label is not equal
   fResult = strcmp( szLastIpLabel, szCurrentIpLabel);

   // if we executed setup.cmd on last disconnect
   // the default route may be missing
   if (!fResult)
      fResult = !TcpCfgIsDefaultRouteSet( pcd->pd.ulIpInterface);

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static APIRET _storeIpLabel( PCLIENTDATA pcd)
{
         APIRET         rc = NO_ERROR;
         CHAR           szIniKey[ 64];
         PROFILEDATA    pdTmp;
         CHAR           szCurrentIpLabel[ 32];

do
   {
   // check parms
   if (!pcd)
      break;

   // don't store if no SSID given
   if (!strlen( pcd->szSSID))
      break;

   // load the profile
   rc = LoadProfile( pcd->pd.szProfileName, &pdTmp);
   if (rc != NO_ERROR)
      break;

   // don't store for manual configuration
   if (pdTmp.tcd.ulCfgType != WLAN_TCPCFG_DHCP)
      break;

   // get current label
   rc = WLanGetInterfaceIpLabel( pcd->pd.ulIpInterface, szCurrentIpLabel, sizeof( szCurrentIpLabel));
   if (rc != NO_ERROR)
      break;

   // store it
   sprintf( szIniKey, INI_KEYNAMEMASK_IPLABEL, pcd->szSSID);
   WRITEINITSTRING( szIniKey, szCurrentIpLabel);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static APIRET _unconfigureWifiInterface( PCLIENTDATA pcd, BOOL fDownOnly, BOOL fRadioOff)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA    pdTmp;
         BOOL           fIpInterfaceModified = FALSE;

do
   {
   // check if interface is configured at all
   if (!TcpCfgIsIpInterfaceConfigured( pcd->pd.ulIpInterface))
      break;

   // load the profile
   rc = LoadProfile( pcd->pd.szProfileName, &pdTmp);
   if (rc == NO_ERROR)
      {
      // unconfigure or take down interface
      // -- only downing the interface is problematic if
      //    the LAN setup is to be called (route add default may
      //    set the default route to the disabled interface!!!)
      if ((fDownOnly) && (!pcd->pd.fTCPIPExecuteSetup))
         {
         rc = WLanSuspendIpInterface( pcd->pd.ulIpInterface, &pdTmp.tcd, &fIpInterfaceModified);
         if (rc != NO_ERROR)
            {
            BEEP_ERROR_CONFIG( pcd);
						DPRINTF("_unconfigureWifiInterface: error suspending IP interface, rc=%u", rc);
            }
         }
      else
         {
         rc = WLanUnconfigureIpInterface( pcd->pd.ulIpInterface,
                                          &pdTmp.tcd,
                                          &fIpInterfaceModified,
                                          pcd->pd.fTCPIPSetLLAAddress);
         if (rc != NO_ERROR)
            {
            BEEP_ERROR_CONFIG( pcd);
						DPRINTF("_unconfigureWifiInterface: error unconfiguring IP interface, rc=%u", rc);
            }
         }

      // execute stop script
      DPRINTF_SCRIPTACTION(( "XWLAN: SCRIPT DISCONNECT in %s:%u\n", __FUNCTION__, __LINE__));
      _executeAction( pcd, SCRIPT_ACTION_DISCONNECT);

      // disable radio
      if (fRadioOff)
         WLanEnableRadio( pcd->hfileDriver, FALSE);

      pcd->fIpInterfaceConfigured = !fIpInterfaceModified;
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static ULONG _queryAvailableDrivers( PCLIENTDATA pcd)
{
         ULONG          ulDriverCount = 0;

         APIRET         rc = NO_ERROR;
         ULONG          i;

         ULONG          ulListSize;
         PDRIVERCONFIG  pdc;

do
   {

   // query amount of available drivers
   rc = WLanQueryAvailableDrivers( NULL, &ulDriverCount);
   if ((rc == NO_ERROR) && (ulDriverCount))
      {
      ulListSize = WLAN_DRIVERLIST_SIZE( ulDriverCount);
      pcd->pdl =  malloc( ulListSize);
      if (pcd->pdl)
         rc = WLanQueryAvailableDrivers( pcd->pdl, &ulDriverCount);
      }

   // get IP binding where not available from driver
   if (pcd->pdl)
      for (i = 0, pdc = pcd->pdl->adc; i < pcd->pdl->ulDriverCount; i++, pdc++)
         {
         // query bindings from OS2.INI
         if (pdc->ulIpInterface == WLAN_UNKNOWNIPINTERFACE)
            pdc->ulIpInterface = QueryBinding( pdc->szDriverName, pdc->hfileDriver);

         // not there, so determine them now
         if (pdc->ulIpInterface == WLAN_UNKNOWNIPINTERFACE)
            {
            // install the PM system DLL
            rc = InstallBindingsModule();
            if (rc != NO_ERROR)
               // if that fails, at least get the bindings
               DetermineBindings();

            // now redetermine the IP interface
            pdc->ulIpInterface = QueryBinding( pdc->szDriverName, pdc->hfileDriver);
            }
         }

   } while (FALSE);

return ulDriverCount;
}

// --------------------------------------------------------------------------

static VOID _forceInterfaceConfiguration( PCLIENTDATA pcd)
{

do
   {
   // check parms
   if (!pcd)
      break;

   // make sure we reconfigure when card is reinstered
   pcd->szConfiguredProfileName[ 0] = 0; // make sure that configuration takes place
   pcd->fIpConfigPending            = TRUE;
   pcd->fIpInterfaceConfigured      = FALSE;

   // make sure start script is called
   pcd->fStartScriptPending         = TRUE;

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static BOOL _isIpInterfaceUsable( PCLIENTDATA pcd)
{

         BOOL           fResult = FALSE;
do
   {
   // check parms
   if (!pcd)
      break;


   switch (pcd->ulStatus)
      {
      default:
         fResult = FALSE;
         break;

      case WLAN_STATUS_CONNECTEDIBBS:
      case WLAN_STATUS_CONNECTEDESS:
      case WLAN_STATUS_CONNECTEDWDS:
      case WLAN_STATUS_CONFIGURING:
      case WLAN_STATUS_IPDISABLED:
         fResult = TRUE;
         break;
      }

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static VOID _setWpaSuplicantVisible( PCLIENTDATA pcd, BOOL fToggle, BOOL fSaveSettings, BOOL fMaximize)

{
         APIRET         rc = NO_ERROR;
         BOOL           fIsSupplicantVisible = FALSE;
         ULONG          ulAction;

do
   {
   // do nothing if WPA not supported
   if (!pcd->fWpaSupported)
      break;

   // in toggle mode determine new visibility status
   if (fToggle)
      {
      rc = WpaCtlIsSupplicantVisible( &fIsSupplicantVisible);
      if (rc == NO_ERROR)
         pcd->pd.fWpaSupplicantVisible = !fIsSupplicantVisible;
      else
         pcd->pd.fWpaSupplicantVisible = !pcd->pd.fWpaSupplicantVisible;
      }

   // set current or toggled visibility status
   if (pcd->pd.fWpaSupplicantVisible)
      {
      if (fMaximize) ulAction = WPACLI_SUPPCTRL_SHOWWINDOW_MAX;
      else ulAction = WPACLI_SUPPCTRL_SHOWWINDOW;
      }
   else ulAction = WPACLI_SUPPCTRL_HIDEWINDOW;

   WpaCtlShowSupplicantWindow( ulAction );

   // store current setting
   if (fSaveSettings)
      WriteProperties( &pcd->pd);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static VOID _setWpaSuplicantDebugControlData( PCLIENTDATA pcd, BOOL fSaveSettings)

{
         APIRET         rc = NO_ERROR;
         PSZ            p;
         WPASUPCTL      wsc;
         CHAR           szLevelDesc[ 256];

do
   {
   // do nothing if WPA not supported
   if (!pcd->fWpaSupported)
      break;

   // load description of output level
   LOADSTRING( pcd->hmodResource,
               IDSTR_WPA_DEBUGLEVEL_MSGDUMP + pcd->pd.ulWpaSupplicantDebuglevel,
               szLevelDesc);
   // only pass value within round brackets to driver
   p = strchr( szLevelDesc, '(');
   if (p) _strncpy_s( szLevelDesc, p + 1, sizeof(szLevelDesc) - 1);
   p = strchr( szLevelDesc, ')');
   if (p) *p = 0;

   // setup  control data
   memset( &wsc, 0, sizeof( wsc));
   wsc.cbSize          = sizeof( wsc);
   wsc.ulVersion       = WPASUPCTL_VERSION;
   wsc.ulOutputLevel   = pcd->pd.ulWpaSupplicantDebuglevel;
//   wsc.ulOutputOptions = /*WPACLI_SUPPLICANT_STYLE_TIMESTAMPS | */WPACLI_SUPPLICANT_STYLE_KEYS;
   _strncpy_s( wsc.szOutputLevelDesc, szLevelDesc, sizeof(wsc.szOutputLevelDesc) - 1 );

   // set WPA supplicant control data
   WLanSetDriverMode( pcd->hfileDriver, WLAN_DRVMODE_WPASUPCONTROL, (ULONG) &wsc);

   // store current setting
   if (fSaveSettings)
      WriteProperties( &pcd->pd);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static BOOL _activateProfile( PCLIENTDATA pcd, PSZ pszNewProfileName, PSZ pszNewSSID)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          i;
         BOOL           fStopScriptExecuted = FALSE;

         BOOL           fNewProfileGiven;
         BOOL           fEncryptionSupported;
         ULONG          ulEncryptionResId;

         PROFILEDATA    pdTmp;

do
   {
   // check parm
   if (!pcd)
      break;

   // if no new profile given, just reload the current one
   // for this pszNewProfileName must be NULL!
   // emtpy string represents the built.in "hotspot" profile
   fNewProfileGiven  = (pszNewProfileName != NULL);
   if (!pszNewProfileName)
      pszNewProfileName = pcd->pd.szProfileName;

   // load the profile
   rc = LoadProfile( pszNewProfileName, &pdTmp);
   DPRINTF_ACTIVATION( "%s LoadProfile \"%s\" rc=%u\n", __FUNCTION__, pszNewProfileName,  rc);
   if (rc != NO_ERROR)
      break;

   // check if requested encryption is supported
   if (pdTmp.ed.usEncType)
      {
      switch (pdTmp.ed.usEncType)
         {
         case WLAN_ENC_WEP64:    ulEncryptionResId = IDSTR_WEPMODE_WEP64;    break;
         case WLAN_ENC_WEP128:   ulEncryptionResId = IDSTR_WEPMODE_WEP128;   break;
         case WLAN_ENC_WPA_PSK:  ulEncryptionResId = IDSTR_WEPMODE_WPA_PSK;  break;
         case WLAN_ENC_WPA2_PSK: ulEncryptionResId = IDSTR_WEPMODE_WPA2_PSK; break;
         }
      switch (pdTmp.ed.usEncType)
         {
         case WLAN_ENC_WEP64:
         case WLAN_ENC_WEP128:
            fEncryptionSupported = pcd->fWepSupported;
            break;

         case WLAN_ENC_WPA_PSK:
         case WLAN_ENC_WPA2_PSK:
            fEncryptionSupported = pcd->fWpaSupported;
            break;

         default:
            fEncryptionSupported = FALSE;
            break;
         }

      if (!fEncryptionSupported)
         {
                  CHAR           szEncryptionMode[ 64];
                  ERRORDLGDATA   edd;

         // determine encryption mode
         LOADSTRING( pcd->hmodResource, ulEncryptionResId, szEncryptionMode);

         memset( &edd, 0, sizeof( edd));
         edd.hptrSysIcon       = pcd->hptrSysIcon;
         edd.pszEncryptionMode = szEncryptionMode;
         edd.pszDriverTitle    = _getDriverTitleFromName( pcd->pdl, pcd->pd.szDriverName);
         edd.pszProfileName    = pszNewProfileName;

         WinDlgBox( HWND_DESKTOP, pcd->hwnd, _errorDlgProc,
                    pcd->hmodResource, IDDLG_ERROR_ENCNOTSUPPORTED, &edd);
         break;
         }

      } // if (pdTmp.ed.usEncType)

   // if a new profile is given, unconfigure the current IP interface first
   if (fNewProfileGiven)
      {
      _unconfigureWifiInterface( pcd, FALSE, FALSE);
      fStopScriptExecuted = TRUE;
      }

   // store flag - is any profile selected ?
   pcd->fProfileSelectedByUser = (pcd->pd.szProfileName[ 0] != 0);


   // patch in requested SSID, if given
   if (pszNewSSID)
      {
      // insert system service identifier
      pdTmp.cd.usNameLength = strlen( pszNewSSID);
      memcpy( pdTmp.cd.auchNetworkName, pszNewSSID, pdTmp.cd.usNameLength);
      }

   // stop pending scripts
   pcd->fStartScriptPending = FALSE;
   pcd->fIpConfigPending = FALSE;

   // restrict to specific network type
   if (pcd->fMultipleNetworks)
      {
      // check debug settings
      if (TrcIsMsgTraceActive( TRCMSG_NETWORKSELECTION))
         rc = WLanSetDriverMode( pcd->hfileDriver, WLAN_DRVMODE_NETWORKINUSE,
                                 pdTmp.cd2.ulNetworkType);
      }

   // pass WPA debuglevel to driver
   _setWpaSuplicantDebugControlData( pcd, FALSE);

   // write connection data to card
   rc = WLanSetupConnection( pcd->hfileDriver, &pdTmp.cd,
                             ((pdTmp.ed.usEncType != WLAN_ENC_DISABLED) &&
                             (pcd->fWepSupported) || (pcd->fWpaSupported))
                                ? &pdTmp.ed : NULL);
   DPRINTF_ACTIVATION( "%s WLanSetupConnection rc=%u", __FUNCTION__, rc);
   if (rc != NO_ERROR)
      break;

   // show WPA supplicant if necessary
   _setWpaSuplicantVisible( pcd, FALSE, FALSE, FALSE);


   // store current encryption settings in client data
   if (pcd->fWepSupported)
      {
      pcd->usEncType     = pdTmp.ed.usEncType;
      pcd->usTransmitKey = pdTmp.ed.keydata.wep.usTransmitKey;
      }
   else if (pcd->fWpaSupported)
      {
      pcd->usEncType     = pdTmp.ed.usEncType;
      }
   else
      {
      pcd->usEncType     = WLAN_ENC_DISABLED;
      pcd->usTransmitKey = 1;
      }

   // for new profiles if not done before, execute stop script
   if ((fNewProfileGiven) && (!fStopScriptExecuted))
      {
      DPRINTF_SCRIPTACTION(( "XWLAN: SCRIPT DISCONNECT in %s:%u\n", __FUNCTION__, __LINE__));
      _executeAction( pcd, SCRIPT_ACTION_DISCONNECT);
      }

   // save new profile name
   _strncpy_s( pcd->pd.szProfileName, pszNewProfileName, sizeof(pcd->pd.szProfileName) - 1 );
   fResult = WriteProperties( &pcd->pd);

   // configure TCP/IP interface when signal is ok
   _forceInterfaceConfiguration( pcd);

   } while (FALSE);

// audio error notification
if (!fResult)
   {
   BEEP_ERROR_PROFILE( pcd);
	 DPRINTF("_activateProfile: error loading profile %s, rc=%u", pszNewProfileName, rc);
   }

return fResult;
}

// --------------------------------------------------------------------------

static BOOL _connectToHotspot( PCLIENTDATA pcd, PSZ pszNewSSID)
{
         BOOL           fResult = FALSE;
do
   {
   // check parms
   if (!pcd)
      break;

   // disable all flags
   _forceInterfaceConfiguration( pcd);

   // load default profile
   _activateProfile( pcd, "", pszNewSSID);

   // set flag that the user selected a profile
   pcd->fProfileSelectedByUser = TRUE;

   // we're done
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static ULONG _getProfileItemList( PSCANPRFITEM *ppaspi)
{
         ULONG          ulItemCount = 0;
         PSCANPRFITEM   paspi = NULL;

         APIRET         rc = NO_ERROR;
         ULONG          i;

         PSZ            pszProfileList = NULL;
         PSZ            pszEntry;
         ULONG          ulListLen;
         PSCANPRFITEM   pspi;
         PROFILEDATA    pdTmp;

do
   {
   // check parms
   if (!ppaspi)
      break;

   // get list of profile
   pszProfileList = ClientGetProfileList();
   if (!pszProfileList)
      break;

   // get count of profiles
   pszEntry = pszProfileList;
   while (*pszEntry)
      {
      ulItemCount++;
      pszEntry = NEXTSTR( pszEntry);
      }

   // get memory for items
   ulListLen = ulItemCount * sizeof( SCANPRFITEM);
   paspi = malloc( ulListLen);
   if (!paspi)
      break;
   memset( paspi, 0, ulListLen);

   // fill all entries
   for (i = 0, pszEntry = pszProfileList, pspi = paspi;
        i < ulItemCount;
        i++, pszEntry = NEXTSTR( pszEntry), pspi++)
      {
      // load the profile
      rc = LoadProfile( pszEntry, &pdTmp);
      if (rc == NO_ERROR)
         {
         int iTemp;

         _strncpy_s( pspi->szProfileName, pszEntry, sizeof(pspi->szProfileName) - 1 );
         memset( pspi->szSSID, 0, sizeof( pspi->szSSID));
         if (pdTmp.cd.usNameLength > sizeof(pspi->szSSID) - 1) iTemp = sizeof(pspi->szSSID) - 1;
         else iTemp = pdTmp.cd.usNameLength;
         _strncpy_s( pspi->szSSID, pdTmp.cd.auchNetworkName, iTemp );
         pspi->fProtected = (pdTmp.ed.usEncType != WLAN_ENC_DISABLED);
         }
      }

   // hand over result
   *ppaspi = paspi;

   } while (FALSE);

// cleanup
if (pszProfileList) free( pszProfileList);

return ulItemCount;
}

// --------------------------------------------------------------------------

static BOOL _activateNextProfile( PCLIENTDATA pcd, BOOL fAutomaticSelection)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

         PSZ            pszList = NULL;

         BOOL           fNewIdFound = FALSE;
         BOOL           fOneInAutoScan = FALSE;

         PROFILEDATA    pdTmp;
         CHAR           szStartingProfileName[  PROFILE_NAME_MAXLEN + 1];
         CHAR           szNewProfileName[ PROFILE_NAME_MAXLEN + 1];

do
   {
   // check parm
   if (!pcd)
      break;

   // check with which profile to start
   if (strlen( pcd->pd.szProfileName))
      // start after current profile
      _strncpy_s( szStartingProfileName, pcd->pd.szProfileName, sizeof(szStartingProfileName) - 1 );
   else
      {
      // get the list of all profiles
      pszList = ClientGetProfileList();
      if (!pszList)
         break;

      // just start after the first existing profile
      _strncpy_s( szStartingProfileName, pszList, sizeof(szStartingProfileName) - 1 );

      // also set the first profile of the scan
      // because also this is empty
      _strncpy_s( pcd->szFirstProfileName, pszList, sizeof(pcd->szFirstProfileName) - 1 );
      }
   _strncpy_s( szNewProfileName, szStartingProfileName, sizeof(szNewProfileName) - 1 );

   // now loop through all profile
   // and check if they are included in the scan
   while (!fNewIdFound)
      {
      // select next profile
      _getNextProfile( szNewProfileName, sizeof( szNewProfileName));

      // check if profile is available
      rc = LoadProfile( szNewProfileName, &pdTmp);
      if (rc != NO_ERROR)
         continue;

      if (pdTmp.cfgd.fIncludeInAutoScan)
         fOneInAutoScan  = TRUE;

      // bail out, if we reached the current ID again
      if (!strcmp( szStartingProfileName, szNewProfileName))
         {
         if (fAutomaticSelection)
            {
            if (!fOneInAutoScan)
               {
               ClientStopProfilesScan( pcd);
               break;
               }
            }
         else
            break;
         }

      // if this is an automatic selection by startup scan
      // check if this profile is included in the scan
      if (fAutomaticSelection)
         {
         // check for retries - if all done, exit scan
         if (!strcmp( szNewProfileName, pcd->szFirstProfileName))
            {
            if (pcd->ulScanRetriesLeft)
               {
               pcd->ulScanRetriesLeft--;
               }

            if (!pcd->ulScanRetriesLeft)
               {
               ClientStopProfilesScan( pcd);
               break;
               }
            }

         if (!pdTmp.cfgd.fIncludeInAutoScan)
            continue;
         }

      // we have found a profile
      fNewIdFound = TRUE;

      // use this profile as old one, if none was given
      if (!pcd->pd.szProfileName[ 0])
         _strncpy_s( pcd->pd.szProfileName, szNewProfileName, sizeof(pcd->pd.szProfileName) - 1 );
      }

   // bail out, if no other profile is included for scan
   if (!fNewIdFound)
      {
      if (fAutomaticSelection)
         ClientStopProfilesScan( pcd);
      break;
      }

   // update profile
   fResult = _activateProfile( pcd, szNewProfileName, NULL);

   } while (FALSE);

// audio error notification
if (!fResult)
   {
   BEEP_ERROR_PROFILE( pcd);
	 DPRINTF("_activateNextProfile: error loading profile, rc=%u", rc);
   }

return fResult;
}

// --------------------------------------------------------------------------

static VOID _getDriverInfo( PCLIENTDATA pcd)
{
         DRIVERREVDATA  drd;

if (pcd)
   {
   WLanGetDriverInfo( pcd->hfileDriver, &drd );
   pcd->fRadioControlable    = ((drd.ulCapabilities & WLAN_CAP_RADIO_CONTROL) != 0);
   pcd->fWepSupported        = ((drd.ulCapabilities & WLAN_CAP_WEP) != 0);
   pcd->fWpaSupported        = ((drd.ulCapabilities & WLAN_CAP_WPA) != 0);
   pcd->fScanSupported       = ((drd.ulCapabilities & WLAN_CAP_SCAN) != 0);
   pcd->fMultipleNetworks    = ((drd.ulCapabilities & WLAN_CAP_MULTNETWORKS) != 0);
   pcd->ulDriverId           = _getDriverId( pcd->pd.szDriverName, drd.usMajorRev, drd.usMinorRev);
   }
return;
}

// --------------------------------------------------------------------------

static APIRET _accessDriver( PSZ pszDriverName, PCLIENTDATA pcd)
{
         APIRET         rc = NO_ERROR;
         HFILE          hfileNewDriver = NULLHANDLE;
         HEV            hevNewDriverAccess = NULLHANDLE;
         BOOL           fIpInterfaceDisabled;


         PROFILEDATA    pdTmp;
         BOOL           fReconfigureIpInterface;
         BOOL           fIpInterfaceModified;

do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName)||
       (!pcd))
      break;

   // try to get exclusive driver access to keep that driver open
   hevNewDriverAccess = ClientGetExclusiveDriverAccess( pszDriverName);
   if (hevNewDriverAccess)
      {
      // open new driver
      hfileNewDriver = WLanOpenDriver( pszDriverName);
      if (hfileNewDriver == WLAN_NODRIVER)
         {
         // make sure to release access here
         ClientReleaseExclusiveAccess( hevNewDriverAccess);
         hevNewDriverAccess = NULLHANDLE;
         rc = ERROR_FILE_NOT_FOUND;
         break;
         }
      else
         {
         // unconfigure interface of previous driver
         _unconfigureWifiInterface( pcd, FALSE, TRUE);

         // load current profile, if interface is configured
         fIpInterfaceDisabled = TcpCfgIsIpInterfaceConfigured( pcd->pd.ulIpInterface);
         fReconfigureIpInterface = (fIpInterfaceDisabled) ?
                             FALSE :
                             (LoadProfile( pcd->pd.szProfileName, &pdTmp) == NO_ERROR);
         if (fReconfigureIpInterface)
            _unconfigureWifiInterface( pcd, FALSE, TRUE);

         // give up old driver
         WLanCloseDriver( pcd->hfileDriver);
         ClientReleaseExclusiveAccess( pcd->hevDriverAccess);

         // switch status to new driver here
         pcd->hfileDriver = hfileNewDriver;
         pcd->hevDriverAccess = hevNewDriverAccess;

         // store new driver name as current property
         _strncpy_s( pcd->pd.szDriverName, pszDriverName, sizeof(pcd->pd.szDriverName) - 1 );
         WriteProperties( &pcd->pd);

         // check capabilities of this driver
         _getDriverInfo( pcd);

         // keep radio status
         if (pcd->fRadioControlable)
            WLanEnableRadio( pcd->hfileDriver, pcd->pd.fEnableRadio);

         // retrieve IP interface for new driver, if already stored
         pcd->pd.ulIpInterface = ClientGetIpInferfaceForDriver( pcd->pd.szDriverName,
                                                                pcd->hfileDriver,
                                                                NULL);

         // activate current profile (may be different to last time this driver was in access)
         pcd->szConfiguredProfileName[ 0] = 0;
         _activateProfile( pcd, NULL, NULL);
         }
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static BOOL _isConnected( ULONG ulSignal)
{
         BOOL           fConnected = FALSE;

switch (ulSignal)
   {
   case WLAN_SIGNAL_CONN20:
   case WLAN_SIGNAL_CONN40:
   case WLAN_SIGNAL_CONN60:
   case WLAN_SIGNAL_CONN80:
   case WLAN_SIGNAL_CONN100:
      fConnected = TRUE;
      break;
   }

return fConnected;
}

// --------------------------------------------------------------------------

static BOOL _checkWLanStatus( PCLIENTDATA pcd)
{
         BOOL           fUpdateRequired = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          ulOldSignal;
         BOOL           fIpInterfaceDisabled;

         SSIDDATA       sid;
         SIGNALDATA     sd;

do
   {
   // check parm
   if (!pcd)
      break;

   // bail out, if no exclusive access
   if (!pcd->hevProfilesAccess)
      {
      pcd->ulStatus = WLAN_STATUS_NODATAACCESS;
      pcd->ulSignal = WLAN_SIGNAL_NODATAACCESS;
      break;
      }

   // bail out, if no driver found
   if (!pcd->fDriverInstalled)
      {
      pcd->ulStatus = WLAN_STATUS_NOTINSTALLED;
      pcd->ulSignal = WLAN_SIGNAL_NODRIVER;
      break;
      }

   // bail out, if script is active
   if (pcd->tidScript)
      {
      ulOldSignal = pcd->ulSignal;
      pcd->ulStatus = WLAN_STATUS_SCRIPT;
      pcd->ulSignal = WLAN_SIGNAL_SCRIPT;
      if (ulOldSignal != pcd->ulSignal)
         REDRAW;
      break;
      }

   // ------------------------------------------------

   // first get signal strength

   // store old value for below check
   ulOldSignal  = pcd->ulSignal;

   // determine signal strength from hardware
   WLanGetSNRInfo( pcd->hfileDriver, &sd);
   pcd->ulTxRate = sd.usTxRate;

   // we have seven bitmaps available (0-5)
   // so calculate the maximum level
   pcd->ulSignalPercent = sd.usQuality * 100 / WLAN_QUAL_MAXLEVEL;
   if (pcd->ulSignalPercent > 100)
      pcd->ulSignalPercent = 100;
   pcd->ulSignal = sd.usQuality / 10;
   if (pcd->ulSignal>= (WLAN_QUAL_MAXLEVEL/10))
      pcd->ulSignal = WLAN_SIGNAL_CONN100;

   // ------------------------------------------------

   // get status
   WLanGetSSIDInfo( pcd->hfileDriver, &sid );
   _strncpy_s( pcd->szSSID, sid.szSSID, sizeof(pcd->szSSID) - 1 );

   DPRINTF_STATUSCHECK( "SSID: %s, BSSID %s status 0x%02x sig quality %u", sid.szSSID, sid.achCurrentBSSID, sid.usStatus, sd.usQuality);

#if COMPILE_DRIVERFIXES
   // correct signal and status for drivers with no WEP enctyption
   if (pcd->ulDriverId == DRIVERID_CWL350_00_91)
      {
      // CISCO350 reports "Out of range" even if an AP
      // is not reachable (wrong SSID) or WEP secured
      if (sid.usStatus == WLAN_STATUS_OUTOFRANGE)
         {
         sid.usStatus  = WLAN_STATUS_SEARCHING;
         pcd->ulSignal = WLAN_SIGNAL_SEARCHING;
         pcd->szSSID[ 0] = 0;
         }
      }
#endif

   // ------------------------------------------------

   // check if we should disable radio after loosing the connection
   if ((sid.usStatus == WLAN_STATUS_SEARCHING) &&
       (pcd->pd.fDisableRadioOnDisconnect)     &&
       (!pcd->fDisableTimerActive))
      {
      // start timer to disable radio (timout is stored in minutes)
      if (WinStartTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_DISABLERADIO,
                         pcd->pd.ulDisableRadioOnDisconnectWait * 60 * 1000))
         pcd->fDisableTimerActive = TRUE;
      }

   // 20150220 AB when connection drops for short time it needs to send 'wpa_cli reassociate' for wpa_supplicant
   else if ((sid.usStatus == WLAN_STATUS_SEARCHING) &&
            (!pcd->pd.fDisableRadioOnDisconnect))
      {
      pcd->iCount++;
      if (pcd->iCount > 16)   // 20150220 AB every 8 seconds, ToDo: hack, repair to use WinStartTimer
        {
				DPRINTF("#######################   we do wpa_cli reassociate now!" );
        pcd->iCount = 0;
        WpaCliReassociate();
        }

      }
   else if ((sid.usStatus != WLAN_STATUS_SEARCHING) &&
            (pcd->fDisableTimerActive))
      {
      WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_DISABLERADIO);
      pcd->fDisableTimerActive = FALSE;
      }

   // ------------------------------------------------

   if (pcd->ulStatus != (ULONG) sid.usStatus)
      {

      DPRINTF_STATUSCHECK( "-- old status %u new status from card: %u", pcd->ulStatus, (ULONG) sid.usStatus);
      // reset counter
      pcd->iCount = 0;

      // give out of range sounds
      if (pcd->pd.fEnableRangeBeep)
         {
         if (sid.usStatus == WLAN_STATUS_OUTOFRANGE)
            WLAN_SOUND_INRANGE;
         else if (pcd->ulStatus == WLAN_STATUS_OUTOFRANGE)
            WLAN_SOUND_OUTRANGE;
         }

      // make sure window is repainted to indicate status change
      fUpdateRequired = TRUE;
      pcd->ulStatus = (ULONG) sid.usStatus;
      }

   // if no card inserted, store this status, so
   // that profile can be scanned after card was reinserted
   if (pcd->ulStatus == WLAN_STATUS_NOCARDDETECTED)
      pcd->fScanOnCardInserted = TRUE;

   // check radio enablement separately
   pcd->fRadioIsActive = ((pcd->ulStatus > WLAN_STATUS_DISABLED) &&
                          (pcd->ulStatus < WLAN_STATUS_INTERNALERROR));

   // diable radio if property is set like that
   if ((pcd->fRadioIsActive) && (!pcd->pd.fEnableRadio))
      WLanEnableRadio( pcd->hfileDriver, FALSE);

   // check status of IP interface
   fIpInterfaceDisabled = !TcpCfgIsIpInterfaceUp( pcd->pd.ulIpInterface);

   // check for update of IP interface, if not explicitely disabled
   if ((!pcd->fIpInterfaceConfigured) && (!fIpInterfaceDisabled))
      {
      if (TcpCfgIsIpInterfaceConfigured( pcd->pd.ulIpInterface))
         {

         // now check for an IP range conflict
         rc = WLanCheckRangeConflict( pcd->pd.ulIpInterface, &pcd->ulConflictingInterface);

         // store for next check
         if (!pcd->fIpConfigPending)
            _storeIpLabel( pcd);

         // make sure that widget gets an update
         fUpdateRequired = TRUE;
         pcd->fIpInterfaceConfigured = TRUE;
         }
      }

   // ------------------------------------------------

   // check if interface is disabled
   if ((pcd->fIpInterfaceConfigured) && (!fIpInterfaceDisabled))
      {
      // check if inteface is up (and available)
      if (!TcpCfgIsIpInterfaceUp( pcd->pd.ulIpInterface))
         pcd->fIpInterfaceConfigured = FALSE;
      }

   // ------------------------------------------------

   // now check for special signal values
   if ((pcd->fProfileScanActive) && (CLIENT_SEARCHING( pcd)))
      pcd->ulSignal = WLAN_SIGNAL_SCANNING;
   else if (!CLIENT_CARDDETECTED( pcd))     // <= WLAN_STATUS_NOCARDDETECTED
      pcd->ulSignal = WLAN_SIGNAL_NOCARD;        // <= 0
   else if (!CLIENT_RADIOISACTIVE( pcd))    // <= WLAN_STATUS_DISABLED || >= WLAN_STATUS_INTERNALERROR
      pcd->ulSignal = WLAN_SIGNAL_DISABLED;      // <= 1                    || >= 7
   else if (CLIENT_SEARCHING( pcd))         // == WLAN_STATUS_SEARCHING
      pcd->ulSignal = WLAN_SIGNAL_SEARCHING;     // == 2
   else if ((fIpInterfaceDisabled) &&
            (CLIENT_RADIOISACTIVE( pcd)))
      {
      pcd->ulSignal = WLAN_SIGNAL_IPDISABLED;
      pcd->ulStatus = WLAN_STATUS_IPDISABLED;
      }
   else if ((!pcd->fIpInterfaceConfigured) &&
            (CLIENT_RADIOISACTIVE( pcd)))
      {
      pcd->ulSignal = WLAN_SIGNAL_CONFIGURING;
      pcd->ulStatus = WLAN_STATUS_CONFIGURING;
      }

   // ------------------------------------------------

   // make sure window is repainted to indicate status change
   fUpdateRequired = (pcd->ulSignal != ulOldSignal);

   // check if card was just pulled or radio disabled
   // then disable IP interface
   if ((pcd->fIpInterfaceConfigured) &&
       ((!CLIENT_CARDDETECTED( pcd)) || (!CLIENT_RADIOISACTIVE( pcd))))
      {
               BOOL           fConnectedBefore = _isConnected( ulOldSignal);
               BOOL           fConnectedNow = _isConnected( pcd->ulSignal);

      if ((fConnectedBefore) && (!fConnectedNow))
         {
         // take down ip interface (this will also call disconnect script)
         // don't completely delete interface though
         _unconfigureWifiInterface( pcd, TRUE, TRUE);

         // make sure we reconfigure when card is reinstered
         _forceInterfaceConfiguration( pcd);

         // restart timer for periodic scan
         WinStartTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_SCAN, TIMEOUT_SCAN);
         }
      }

   // call connect script when connected after TCP/IP config (DHCP)
   if ((!pcd->fIpConfigPending) && (pcd->fStartScriptPending))
      {
               BOOL           fConnectedBefore = _isConnected( ulOldSignal);
               BOOL           fConnectedNow = _isConnected( pcd->ulSignal);

      if ((!fConnectedBefore) && (fConnectedNow) && (CLIENT_RADIOISACTIVE( pcd)))
         {
         DPRINTF_SCRIPTACTION(( "XWLAN: SCRIPT CONNECT in %s:%u", __FUNCTION__, __LINE__));
         _executeAction( pcd, SCRIPT_ACTION_CONNECT);
         }
      }

   }  while (FALSE);

return fUpdateRequired;
}

// --------------------------------------------------------------------------

// 2026: second half of the former ClientInitialize(), on the worker thread

static VOID _workerInitialize( PCLIENTDATA pcd, ULONG ulDriverCount)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         ULONG          ulItems;
         PDRIVERCONFIG  pdc;
         BOOL           fRadioOnStartup;

do
   {
   // get exclusive access to profiles
   // do that before exiting on "no driver" error
   // so that also here the user is aware of having
   // multiple instances running
   pcd->hevProfilesAccess = ClientGetExclusiveProfilesAccess();

   // don't initialize further, if no exclusive access
   if (!pcd->hevProfilesAccess)
      {
      pcd->ulStatus = WLAN_STATUS_NODATAACCESS;
      pcd->ulSignal = WLAN_SIGNAL_NODATAACCESS;
      break;
      }

   // no driver found: exit
   if (!ulDriverCount)
      {
      pcd->fDriverInstalled = FALSE;
      break;
      }

   // if we start for the first time, just use the
   // first driver of the list as default
   if (!strlen( pcd->pd.szDriverName))
      _strncpy_s( pcd->pd.szDriverName, pcd->pdl->adc[ 0].szDriverName, sizeof(pcd->pd.szDriverName) - 1 );

   // try to open last used/first driver
   pcd->hfileDriver = WLanOpenDriver( pcd->pd.szDriverName);
   pcd->fDriverInstalled = (pcd->hfileDriver != WLAN_NODRIVER);
   if (pcd->fDriverInstalled)
      pcd->hevDriverAccess   = ClientGetExclusiveDriverAccess( pcd->pd.szDriverName);

   if ((!pcd->fDriverInstalled) || (!pcd->hevDriverAccess))
      {
      // close exclusive driver access
      if (pcd->hevDriverAccess)
         ClientReleaseExclusiveAccess( pcd->hevDriverAccess);

      // close driver, if opened
      if (pcd->fDriverInstalled)
         {
         WLanCloseDriver( pcd->hfileDriver);
         pcd->hfileDriver = WLAN_NODRIVER;
         pcd->fDriverInstalled = FALSE;
         }

      // now loop through all drivers, skipping the previous one
      for (i = 0, pdc = pcd->pdl->adc;
           i < pcd->pdl->ulDriverCount;
           i++, pdc++)
         {
         // skip the driver previously tried
         if (!strcmp( pdc->szDriverName, pcd->pd.szDriverName))
            continue;

         // open other driver
         pcd->hfileDriver = WLanOpenDriver( pdc->szDriverName);
         if (pcd->hfileDriver == WLAN_NODRIVER)
            continue;

         // try exclusive access
         pcd->hevDriverAccess = ClientGetExclusiveDriverAccess( pdc->szDriverName);
         if (!pcd->hevDriverAccess)
            {
            WLanCloseDriver( pcd->hfileDriver);
            pcd->hfileDriver = WLAN_NODRIVER;
            }

         // we have gained exclusive access, store name and status
         _strncpy_s( pcd->pd.szDriverName, pdc->szDriverName, sizeof(pcd->pd.szDriverName) - 1 );
         pcd->fDriverInstalled = TRUE;
         break;

         } // for (...)

      } // if ((!pcd->fDriverInstalled) || (!pcd->hevDriverAccess))

   // if no driver installed, stop init
   if (!pcd->fDriverInstalled)
      {
      ClientReleaseExclusiveAccess( pcd->hevDriverAccess);
      ClientReleaseExclusiveAccess( pcd->hevProfilesAccess);
      break;
      }

// xPmPrintf( "WLanOpenDriver %s 0x%08x, rc=%u\n", pcd->pd.szDriverName, pcd->hfileDriver, rc);

   // make sure to determine IP interface from driver
   pcd->pd.ulIpInterface = ClientGetIpInferfaceForDriver( pcd->pd.szDriverName,
                                                          pcd->hfileDriver,
                                                          NULL);

   // 20141024 AB override interface for dhclient if enabled
	 DPRINTF_IPCONFIG("%s:%u interface number=%lu", __FUNCTION__, __LINE__, pcd->pd.ulIpInterface);
   if (pcd->pd.fEnableConfigure && pcd->pd.fDhIfOverride)
     {
     pcd->pd.ulIpInterface = pcd->pd.ulDhIfOverrideNr;
		 DPRINTF_IPCONFIG("%s:%u interface number override to=%lu", __FUNCTION__, __LINE__, pcd->pd.ulIpInterface);
	 }

   // check capabilities
   _getDriverInfo( pcd);

   // initiale a first scan
   WLanScan( pcd->hfileDriver, NULL, &ulItems);

   // update for the first time
   WinPostMsg( pcd->hwndWorker, WM_TIMER, MPFROMLONG( TIMERID_CHECKWLANSTRENGTH), 0);


   // initially start timer to update periodically
   WinStartTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKWLANSTRENGTH,  TIMEOUT_CHECKWLANSTRENGTH);

   // initially start timer to scan periodically
   WinStartTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_SCAN,  TIMEOUT_SCAN);

   // start scan for profiles, which can establish a connection
   if (pcd->pd.fScanProfilesOnStartup)
      ClientStartProfilesScan( pcd, 0);

   // en/disable radio
   if (pcd->fRadioControlable)
      {
      switch (pcd->pd.ulEnableRadioOnStartup)
         {
         default:
         case RADIO_USESAVEDVALUE:
            // don't modify !
            fRadioOnStartup = pcd->pd.fEnableRadio;
            break;

         case RADIO_ENABLEONSTARTUP:
            fRadioOnStartup = TRUE;
            break;

         case RADIO_DISABLEONSTARTUP:
            {
                     PROFILEDATA    pdTmp;

            fRadioOnStartup = FALSE;

            // unconfigure interface, if configured
            rc = LoadProfile( pcd->pd.szProfileName, &pdTmp);
            if ((rc == NO_ERROR) &&
                (TcpCfgIsIpInterfaceConfigured( pcd->pd.ulIpInterface)) &&
                (TcpCfgIsIpInterfaceUp( pcd->pd.ulIpInterface)))
               _unconfigureWifiInterface( pcd, FALSE, FALSE);
            }
            break;
         }

      // if the setting was changed, act here
      if (fRadioOnStartup != pcd->pd.fEnableRadio)
         {
         // en/disable radio
         pcd->pd.fEnableRadio = fRadioOnStartup;
         WriteProperties( &pcd->pd);

         // do not reconfigure IP
         pcd->fIpConfigPending = FALSE;
         }
      }

   // set radio state
   WLanEnableRadio( pcd->hfileDriver, pcd->pd.fEnableRadio);

   // activate current profile
   _activateProfile( pcd, NULL, NULL);

   // set default value for IP range conflict detection
   pcd->ulConflictingInterface = -1;

   } while (FALSE);

// always check signal status at least once
// to obtain correct bitmap
_checkWLanStatus( pcd);

return;
}

// --------------------------------------------------------------------------

VOID ClientInitialize( HWND hwnd, PCLIENTDATA pcd, ULONG ulProgType)
{
         APIRET         rc = NO_ERROR;
         PSZ            pszTmpDir = getenv( "TMP");

         ULONG          ulDriverCount;

         HMODULE        hmodNls = NULLHANDLE;

         CHAR           szForcedLanguage[ 4];
         CHAR           szResMask[ _MAX_PATH];
         CHAR           szHlpMask[ _MAX_PATH];
         CHAR           szInfMask[ _MAX_PATH];
         WIDGETDIMENSIONS wd;

// _printfTimestamp( __FUNCTION__ " >>>");
do
   {
   // check parms
   if (!pcd)
      break;

   // store some basic data
   pcd->hwnd         = hwnd;

   // read forced language
   memset( szForcedLanguage, 0, sizeof( szForcedLanguage));
   if (PrfQueryProfileString( HINI_USER, INI_APPNAME, "ForceLanguage", NULL, szForcedLanguage, sizeof( szForcedLanguage)))
      pszDefaultLanguage = szForcedLanguage;

   // check for help file
   _patchNlsFileMask( _NLS_PATH_FILETYPE_HLP, ulProgType, szForcedLanguage, szHlpMask);
   memset( pcd->szHelpLibrary, 0, sizeof( pcd->szHelpLibrary));
   rc = WtkGetNlsPackageFilename( (PFN)__FUNCTION__, pszDefaultLanguage, NULL,
                                  szHlpMask, pcd->szHelpLibrary, sizeof( pcd->szHelpLibrary));

   // check for inf file
   _patchNlsFileMask( _NLS_PATH_FILETYPE_INF, ulProgType, szForcedLanguage, szHlpMask);
   memset( pcd->szInfLibrary, 0, sizeof( pcd->szInfLibrary));
   rc = WtkGetNlsPackageFilename( (PFN)__FUNCTION__, pszDefaultLanguage, NULL,
                                  szHlpMask, pcd->szInfLibrary, sizeof( pcd->szInfLibrary));

   // check for other language resource dll
   _patchNlsFileMask( _NLS_PATH_FILETYPE_RESDLL, ulProgType, szForcedLanguage, szResMask);
   rc = WtkLoadNlsResourceModule( (PFN)__FUNCTION__, &hmodNls,
                                  pszDefaultLanguage, NULL, szResMask);
   if (rc == NO_ERROR)
      {
      if (pcd->hmodResource == hmodNls)
         {
         // decrease load count, if it is the DLL we are already running
         DosFreeModule(  hmodNls);
         }
      else
         {
         // keep other DLL loaded
         pcd->hmodResource          = hmodNls;
         pcd->fSeparateResourceFile = TRUE;
         }
      }

   // load icon
   pcd->hptrSysIcon  = WinLoadPointer( HWND_DESKTOP, pcd->hmodResource, IDICO_XWLAN);

   // load some NLS strings
   _loadStrings( pcd->hmodResource);

   // determine script path
   if (pszTmpDir)
      _strncpy_s( pcd->pd.szScriptPath, pszTmpDir, sizeof(pcd->pd.szScriptPath) - 1 );

   // retrieve current settings
   ReadProperties( &pcd->pd);

   // load bitmaps and strings
   ClientDetermineWidgetDimensions( pcd, &wd);
   LoadSignalBitmaps( pcd->hmodResource, &pcd->pd.sbfl, wd.ulBitmapSize, pcd->pd.ulBitmapRotation, FALSE);
   LoadStatusStrings( pcd->hmodResource, IDSTR_STATUS_NOCARDDETECTED);

   // query available drivers
   // this will use the XWLBIND module for
   // determining IP Bindings when at least one
   // driver coes not provide the binding information
   ulDriverCount = _queryAvailableDrivers( pcd);

   // query capability bits of all available drivers
   // so that we know if at least one driver supports
   // WEP or WPA encryption
   WLanQueryGlobalCapabilities( &pcd->ulGlobalCapabilities);

   // 2026: everything from here on (exclusive access, opening the driver,
   // first scan, radio state, profile activation including association,
   // first status check) runs on the worker thread, see _workerInitialize()
   if (_startWorker( pcd) != NO_ERROR)
      {
      pcd->fDriverInstalled = FALSE;
      pcd->ulStatus = WLAN_STATUS_INTERNALERROR;
      pcd->ulSignal = WLAN_SIGNAL_NODRIVER;
      break;
      }
   WinPostMsg( pcd->hwndWorker, WM_USER_WORKER_INIT, MPFROMLONG( ulDriverCount), 0);

   } while (FALSE);

// _printfTimestamp( __FUNCTION__ " <<<");
return;
}

// --------------------------------------------------------------------------

HEV ClientGetExclusiveProfilesAccess( VOID)
{
         HEV            hev = NULLHANDLE;
         APIRET         rc = NO_ERROR;
         CHAR           szSemName[ _MAX_PATH];

do
   {
   // assemble sem name and try to create it
   sprintf( szSemName, pszSemNameMask, "WLAN_MONITOR_DATA");
   rc = DosCreateEventSem( szSemName, &hev, DC_SEM_SHARED, 0);
   if (rc != NO_ERROR)
      hev = NULLHANDLE;

// xPmPrintf( "ClientGetExclusiveProfilesAccess %s, 0x%08x, rc=%u\n", pszDriverName, hev, rc);

   } while (FALSE);

return hev;
}

// --------------------------------------------------------------------------

HEV ClientGetExclusiveDriverAccess( PSZ pszDriverName)
{
         HEV            hev = NULLHANDLE;
         APIRET         rc = NO_ERROR;
         CHAR           szSemName[ _MAX_PATH];

do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      break;

   // assemble sem name and try to create it
   sprintf( szSemName, pszSemNameMask, pszDriverName);
   rc = DosCreateEventSem( szSemName, &hev, DC_SEM_SHARED, 0);
   if (rc != NO_ERROR)
      hev = NULLHANDLE;

   // xPmPrintf( "ClientGetExclusiveDriverAccess %s, 0x%08x, rc=%u\n", pszDriverName, hev, rc);

   } while (FALSE);

return hev;
}

// --------------------------------------------------------------------------

VOID ClientReleaseExclusiveAccess( HEV hev)
{
         APIRET         rc = NO_ERROR;

if (hev)
   rc = DosCloseEventSem( hev);

// xPmPrintf( "ClientReleaseExclusiveAccess 0x%08x, rc=%u\n", hev, rc);
}

// --------------------------------------------------------------------------

APIRET ClientDetermineWidgetDimensions( PCLIENTDATA pcd, PWIDGETDIMENSIONS pwd)
{

         APIRET         rc = NO_ERROR;
         ULONG          ulBitmapStyle;
         ULONG          ulBitmapSize;

do
   {
   if (!pwd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pwd, 0, sizeof( WIDGETDIMENSIONS));

   // if no client data provided, use system width
   if (pcd)
      ulBitmapStyle = pcd->pd.ulBitmapStyle;
   else
      ulBitmapStyle = BITMAPSTYLE_WIDTH_SYSTEM;

   // determine default bitmap size from system, if not given
   switch (ulBitmapStyle)
      {
      default:
      case BITMAPSTYLE_WIDTH_SYSTEM:
         ulBitmapSize = WinQuerySysValue( HWND_DESKTOP, SV_CXICON) / 2;
         break;

      case BITMAPSTYLE_WIDTH_16: ulBitmapSize = 16; break;
      case BITMAPSTYLE_WIDTH_20: ulBitmapSize = 20; break;
      }

   // now determine values
   pwd->ulBitmapMargin = WIDGET_BITMAPMARGIN;
   pwd->ulBorderWidth  = 1;
   pwd->ulBitmapSize   = ulBitmapSize;
   pwd->ulWidgetSize   = pwd->ulBitmapSize + (2 * pwd->ulBitmapMargin);
   pwd->ulFrameSize    = pwd->ulWidgetSize + (2 * pwd->ulBorderWidth);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

VOID ClientSizeStandaloneWidget( HWND hwnd, PCLIENTDATA pcd)
{

         WIDGETDIMENSIONS wd;
         ULONG          ulAdditionalWidth;

do
   {
   // determine current widget size
   ClientDetermineWidgetDimensions( pcd, &wd);

   // take care for valid scale factor
   if (!pcd->wd.ulWindowScale)
      pcd->wd.ulWindowScale = 1;

   // determine extra width due to scaling
   ulAdditionalWidth  = (pcd->wd.ulWindowScale - 1) * wd.ulBitmapSize;
   wd.ulFrameSize    += ulAdditionalWidth;
   wd.ulWidgetSize   += ulAdditionalWidth;

   // determine widget size
   pcd->wd.swp.hwnd = HWNDFRAME;
   pcd->wd.swp.cx   = wd.ulFrameSize;
   pcd->wd.swp.cy   = wd.ulFrameSize;
   pcd->wd.swp.fl   = SWP_MOVE | SWP_SIZE | SWP_ACTIVATE | SWP_SHOW;
   WinSetMultWindowPos( CURRENTHAB, &pcd->wd.swp, 1);

   // size and position client window
   WinSetWindowPos( hwnd, HWNDFRAME,
                    wd.ulBorderWidth, wd.ulBorderWidth,
                    wd.ulWidgetSize, wd.ulWidgetSize,
                    SWP_MOVE | SWP_SIZE);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

// 2026: runs on the worker thread (the notebook can switch drivers, and its
// results reconfigure TCP/IP); ClientLaunchPropertiesNotebook() posts here

static VOID _launchPropertiesNotebook( HWND hwnd, PCLIENTDATA pcd)
{
         ULONG          ulUpdate = 0;
         APIRET         rc = NO_ERROR;
         ULONG          ulResult;
         PROPERTIESDLGDATA pdd;
         PPROPERTIESDLGDATA ppdd = &pdd;

         ULONG          ulBitmapStyleTmp;
         ULONG          ulBitmapRotationTmp;

         CHAR           szIniKey[ 64];
         CHAR           szIniValue[ 10];


do
   {
   // check parms
   if ((!hwnd) || (!pcd))
      break;

   // save old status bitmap value
   ulBitmapStyleTmp    = pcd->pd.ulBitmapStyle;
   ulBitmapRotationTmp = pcd->pd.ulBitmapRotation;

   // load settings notebook
   memset( &pdd, 0, sizeof( pdd));
   pdd.hmodResource      = pcd->hmodResource;
   memcpy( &pdd.pd, &pcd->pd, sizeof( PROPERTIESDATA));
   memcpy( &pdd.sbflOrg, &pcd->pd.sbfl, sizeof( STATUSBITMAPFILELIST));
   pdd.pszHelpLibrary    = pcd->szHelpLibrary;
   pdd.pszInfLibrary     = pcd->szInfLibrary;
   pdd.fWpaSupported     = pcd->fWpaSupported;
   pdd.pdl               = pcd->pdl;
   pdd.pcd               = pcd;

   // one modal dialog at a time on the worker thread
   if (pcd->ulWorkerDialogs)
      {
      WinAlarm( HWND_DESKTOP, WA_WARNING);
      break;
      }
   pcd->ulWorkerDialogs++;
   ulResult = LaunchPropertiesNotebook( hwnd, &pdd);
   pcd->ulWorkerDialogs--;
   if (pcd->fWorkerShutdown)
      break;

   // copy back result
   memcpy( &pcd->pd, &pdd.pd, sizeof( PROPERTIESDATA));

   // has driver changed ?
   if ((pdd.fDriverChanged) && (pdd.szNewDriverName[ 0]))
      _accessDriver( pdd.szNewDriverName, pcd);

   // write back current properties
   WriteProperties( &pcd->pd);

   // if TCP/IP related config changed, we need a reconfiguration
   if (pdd.fTcpCfgChanged)
      {
      _unconfigureWifiInterface( pcd, FALSE, FALSE);
      _forceInterfaceConfiguration( pcd);
      }

   // restart scanning with new values, if already running
   if (pcd->fProfileScanActive)
      ClientStartProfilesScan( pcd, CLIENT_PROFILESCAN_STARTATONCE);

   // if bitmap size setting has changed, reload bitmaps
   // 2026: bitmaps and window size belong to the PM thread; pcd->pd
   //       already holds the new values (copied back above)
   if ((ulBitmapStyleTmp    != pcd->pd.ulBitmapStyle) ||
       (ulBitmapRotationTmp != pcd->pd.ulBitmapRotation))
      ulUpdate |= CLIENT_UPDATE_SIZE;

   // if bitmaps have changed, update !
   if (pdd.fBitmapsChanged)
      ulUpdate |= CLIENT_UPDATE_BITMAPS;

   if (ulUpdate)
      WinPostMsg( pcd->hwnd, WM_USER_CLIENT_UPDATE, MPFROMLONG( ulUpdate), 0);

   // make WPA supplicant visible
   _setWpaSuplicantVisible( pcd, FALSE, TRUE, FALSE);

   // set drivermode regarding the WPA debug level
   _setWpaSuplicantDebugControlData( pcd, TRUE);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

// called on the PM thread (menu, XCenter widget settings): the notebook is
// opened by the worker thread, this returns at once

VOID ClientLaunchPropertiesNotebook( HWND hwnd, PCLIENTDATA pcd)
{
if ((hwnd) && (pcd))
   {
   if (!_postWorker( pcd, WM_USER_WORKER_PROPERTIES, 0, 0))
      WinAlarm( HWND_DESKTOP, WA_ERROR);
   }
return;
}

// --------------------------------------------------------------------------

// caller must free returned memory

PSZ ClientGetProfileList( VOID)
{
         APIRET         rc;
         PSZ            pszList = NULL;
         ULONG          ulListSize;

do
   {
   // query size
   rc = GetProfileList( NULL, &ulListSize);
   if (rc != NO_ERROR)
      break;

   // get memory
   pszList = malloc( ulListSize);
   if (!pszList)
      break;

   // read the list
   rc = GetProfileList( pszList, &ulListSize);
   if (rc != NO_ERROR)
      break;

   } while (FALSE);

return pszList;
}

// --------------------------------------------------------------------------

VOID  ClientStartProfilesScan( PCLIENTDATA pcd, ULONG ulOptions)
{

         BOOL           fStartScan = FALSE;

do
   {
   // check parms
   if (!pcd)
      break;

   // don't scan if no profile available
   if (!IsProfileAvailable( ANYPROFILE))
         break;

   if (ulOptions & CLIENT_PROFILESCAN_ONREINSERTONLY)
      {
      // do nothing if radio is disabled
      if (!CLIENT_RADIOISACTIVE( pcd))
         break;

      // enable profile scan, if card was reinserted
      fStartScan = pcd->fScanOnCardInserted;
      pcd->fScanOnCardInserted = FALSE;
      }
   else
      fStartScan = TRUE;

   if (fStartScan)
      {
      // set retry value and index of current profile
      pcd->ulScanIntervalSeconds = pcd->pd.ulScanIntervalSeconds;
      pcd->ulScanRetriesLeft     = pcd->pd.ulScanRetries;
      _strncpy_s( pcd->szFirstProfileName, pcd->pd.szProfileName, sizeof(pcd->szFirstProfileName) - 1 );

      // first scan at once
      if (ulOptions & CLIENT_PROFILESCAN_STARTATONCE)
         WinPostMsg( pcd->hwndWorker, WM_TIMER, MPFROMP( TIMERID_CHECKPROFILE), 0);

      // make sure we have no zero interval
      if (!pcd->pd.ulScanIntervalSeconds)
         pcd->pd.ulScanIntervalSeconds = 1;

      // start delayed scan
      WinStartTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKPROFILE, pcd->pd.ulScanIntervalSeconds * 1000);

      pcd->fProfileScanActive = TRUE;
      REDRAW;
      }

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

VOID  ClientStopProfilesScan( PCLIENTDATA pcd)
{
do
   {
   // check parms
   if (!pcd)
      break;

   WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKPROFILE);
   pcd->fProfileScanActive = FALSE;
   REDRAW;

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

VOID ClientPaint( HWND hwnd, PCLIENTDATA pcd)
{
         HPS            hps = WinBeginPaint( hwnd, NULLHANDLE, NULL);
         HBITMAP hBmp = NULLHANDLE;
         ULONG          ulBgColor = CLR_PALEGRAY;

         ULONG          ulBitmapSize;
         RECTL          rclWin;
         RECTL          rectlPos;
         ULONG          ulSignal;

         SWP            swp;
         BITMAPINFOHEADER2 bih2;


if (hps)
   {

   DPRINTF_STATUSCHECK( "-- status: %u, signal %u", pcd->ulStatus, pcd->ulSignal);

   if (!pcd)
      ulBgColor = CLR_BLUE; // visual error code for "no private data available"
   else
      {
      hBmp = GetSignalBitmap( pcd->ulSignal);
      if (!hBmp)
         ulBgColor = CLR_RED;  // visual error code for "no bitmap"
      }

   // take care for valid scale factor
   if (!pcd->wd.ulWindowScale)
      pcd->wd.ulWindowScale = 1;

   // center bitmap in widget
   // - determine size of client area and bitmap
   memset( &bih2, 0, sizeof( bih2));
   bih2.cbFix = sizeof( bih2);
   GpiQueryBitmapInfoHeader( hBmp, &bih2);
   WinQueryWindowPos( hwnd, &swp);

   // force bitmap size to bitmap style
   switch (pcd->pd.ulBitmapStyle)
      {
      case BITMAPSTYLE_WIDTH_SYSTEM:
      default:
         ulBitmapSize = WinQuerySysValue( HWND_DESKTOP, SV_CXICON) / 2;
         bih2.cx = ulBitmapSize * pcd->wd.ulWindowScale;
         bih2.cy = ulBitmapSize * pcd->wd.ulWindowScale;
         break;

      case BITMAPSTYLE_WIDTH_16:
         bih2.cx = 16 * pcd->wd.ulWindowScale;
         bih2.cy = 16 * pcd->wd.ulWindowScale;
         break;

      case BITMAPSTYLE_WIDTH_20:
         bih2.cx = 20 * pcd->wd.ulWindowScale;
         bih2.cy = 20 * pcd->wd.ulWindowScale;
         break;
      }

   // fill background
   WinQueryWindowRect( hwnd, &rclWin);
   WinFillRect( hps, &rclWin, ulBgColor);

   // draw bitmap (with stretch factor, if required)
   rectlPos.xLeft   = ((swp.cx - bih2.cx) / 2);
   rectlPos.yBottom = ((swp.cy - bih2.cy) / 2);
   rectlPos.xRight  = rectlPos.xLeft   + bih2.cx;
   rectlPos.yTop    = rectlPos.yBottom + bih2.cy;

   // draw and rotate window in screen
   WinDrawBitmap( hps, hBmp, NULL, (PPOINTL)&rectlPos, 0, 0, DBM_NORMAL | DBM_STRETCH);

   WinEndPaint(hps);
   }

return;
}

// --------------------------------------------------------------------------

BOOL ClientMaintainContextMenu( PCLIENTDATA pcd, HWND hwndMenu)
{
         BOOL           fResult;
         APIRET         rc = NO_ERROR;
         INT            i;
         ULONG          ulMenuItem;
         BOOL           fEnableItem;
         BOOL           fSetItemCheckmark;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         BOOL           fIsSupplicantVisible = FALSE;


#if COMPILE_DEBUG_ALLOWMONITORACCESS
         // in debug mode give access to monitor data if
         // - exclusive address to monitor data is granted
         BOOL           fAccessMonitorData = pcd->hevProfilesAccess;
#else
         // in release mode give access to monitor data if
         // - exclusive address to monitor data is granted
         // - driver is installed and can be accessed exclusively
         BOOL           fAccessMonitorData = ((pcd->fDriverInstalled) &&
                                              (pcd->hevDriverAccess) &&
                                              (pcd->hevProfilesAccess));
#endif

         BOOL           fProfileAvailable = FALSE;
         BOOL           fSearching        = CLIENT_SEARCHING(pcd);
         BOOL           fRadioSwitchable  = ((pcd->fDriverInstalled) &&
                                             (pcd->fRadioControlable) &&
                                             CLIENT_CARDDETECTED( pcd));
         BOOL           fIpInterfaceUsable;
         BOOL           fHotspotModeActive = (pcd->pd.szProfileName[ 0] == 0);
         BOOL           fHotspotConnected = ((fHotspotModeActive) && (_isConnected( pcd->ulSignal)));

// in debug mode, read force flag for enablement of menus from os2.ini
#ifdef DEBUG
if (!fAccessMonitorData)
   READINITDATA( INI_KEYNAME_DEBUG_FORCEDATAACCESS,  fAccessMonitorData);
#endif

// fill the submenu for profiles
fProfileAvailable = _fillProfileMenu( hwndMenu, (fAccessMonitorData) ? pcd->pd.szProfileName : NULL);

// fill the submenu for WLAN device drivers or delete it
if ((pcd->pdl) && (pcd->pdl->ulDriverCount > 1))
   {
   _fillDeviceMenu( hwndMenu, pcd->pdl, pcd->pd.szDriverName);
   ENABLEMENUITEM( hwndMenu, IDMEN_SELECTDEVICE, fAccessMonitorData);
   }
else
   DELETEMENUITEM( hwndMenu, IDMEN_SELECTDEVICE);

// maintain WPA supplicant menu
if (pcd->fWpaSupported)
   {
   rc = WpaCtlIsSupplicantVisible( &fIsSupplicantVisible);
   if (rc != NO_ERROR)
      fIsSupplicantVisible = pcd->pd.fWpaSupplicantVisible;
   SETMENUCHECKVALUE( hwndMenu, IDMEN_WPASUPP_SHOW, fIsSupplicantVisible);
   ENABLEMENUITEM( hwndMenu,  IDMEN_WPASUPP_RECFG, (rc == NO_ERROR));

   // check the menuid for the current message level
   SETMENUCHECKVALUE( pcd->hwndMenu,
                      IDMEN_WPASUPP_DLEVEL_MSGDUMP + pcd->pd.ulWpaSupplicantDebuglevel,
                      TRUE);

   // don't dismiss menu for all menu items of suplicant submenu
   NODISMISSMENUITEM( hwndMenu, IDMEN_WPASUPP_SHOW);
   NODISMISSMENUITEM( hwndMenu, IDMEN_WPASUPP_RECFG);
   NODISMISSMENUITEM( hwndMenu, IDMEN_WPASUPP_DLEVEL_MSGDUMP);
   NODISMISSMENUITEM( hwndMenu, IDMEN_WPASUPP_DLEVEL_DEBUG);
   NODISMISSMENUITEM( hwndMenu, IDMEN_WPASUPP_DLEVEL_INFO);
   NODISMISSMENUITEM( hwndMenu, IDMEN_WPASUPP_DLEVEL_WARNING);
   NODISMISSMENUITEM( hwndMenu, IDMEN_WPASUPP_DLEVEL_ERROR);
   }
else
   // remove submenu for WPA supplicant if WPA not supported
   DELETEMENUITEM( hwndMenu, IDMEN_WPASUPP);

// setup radio enable menu item
ENABLEMENUITEM( hwndMenu, ID_CRMI_PROPERTIES, pcd->hevProfilesAccess);
ENABLEMENUITEM( hwndMenu, IDMEN_PROPERTIES, pcd->hevProfilesAccess);

ENABLEMENUITEM( hwndMenu, IDMEN_SCANCONNECTION, ((fAccessMonitorData) && (fSearching) && (fProfileAvailable)));
SETMENUCHECKVALUE( hwndMenu, IDMEN_SCANCONNECTION, ((fAccessMonitorData) && (pcd->fProfileScanActive) && (fSearching)));

ENABLEMENUITEM( hwndMenu, IDMEN_ENABLERADIO, fRadioSwitchable);
SETMENUCHECKVALUE( hwndMenu, IDMEN_ENABLERADIO, (CLIENT_RADIOISACTIVE( pcd)));

ENABLEMENUITEM( hwndMenu, IDMEN_HOTSPOT, ((fAccessMonitorData) && (CLIENT_RADIOISACTIVE( pcd))));
ENABLEMENUITEM( hwndMenu, IDMEN_EDITPROFILE, fAccessMonitorData);
ENABLEMENUITEM( hwndMenu, IDMEN_SELECTPROFILE, ((fAccessMonitorData) && (fProfileAvailable)));

ENABLEMENUITEM( hwndMenu, IDMEN_HOTSPOT_BROWSER, fHotspotConnected);
ENABLEMENUITEM( hwndMenu, IDMEN_HOTSPOT_COPYPRF, fHotspotConnected);

// update hotspot menu
if (fAccessMonitorData)
   {
   // add/remove connect/scan menu items
   _modifyHotspotMenu( hwndMenu, pcd->fScanSupported);

   // set checkmark either oh profile or hotspot menu
   // indicating which kind of connection is active
   SETMENUCHECKVALUE( hwndMenu, IDMEN_HOTSPOT,         fHotspotModeActive);
   SETMENUCHECKVALUE( hwndMenu, IDMEN_HOTSPOT_CONNECT, fHotspotModeActive);
   SETMENUCHECKVALUE( hwndMenu, IDMEN_SELECTPROFILE,   !fHotspotModeActive);
   }

// check if browser is available
ENABLEMENUITEM( hwndMenu, IDMEN_HOTSPOT_LAUNCHBROWSER, IsDefaultBrowserConfigured());

// allow access to TCP/IP interface menu items
fIpInterfaceUsable = _isIpInterfaceUsable( pcd);
if (fIpInterfaceUsable)
   fIpInterfaceUsable = fAccessMonitorData;

// turn on/off items of menu for TCP/IP interface
if (fIpInterfaceUsable)
   {
   ENABLEMENUITEM( hwndMenu, IDMEN_IPCFG, TRUE);
   ENABLEMENUITEM( hwndMenu, IDMEN_IPCFG_UNCONFIG, pcd->fIpInterfaceConfigured);
   ENABLEMENUITEM( hwndMenu, IDMEN_IPCFG_PING,     pcd->fIpInterfaceConfigured);
   }
else
   ENABLEMENUITEM( hwndMenu, IDMEN_IPCFG, FALSE);


// check items in display submenu
SETMENUCHECKVALUE( hwndMenu, IDMEN_SIZEDEF, (pcd->pd.ulBitmapStyle == BITMAPSTYLE_WIDTH_SYSTEM));
SETMENUCHECKVALUE( hwndMenu, IDMEN_SIZE16,  (pcd->pd.ulBitmapStyle == BITMAPSTYLE_WIDTH_16));
SETMENUCHECKVALUE( hwndMenu, IDMEN_SIZE20,  (pcd->pd.ulBitmapStyle == BITMAPSTYLE_WIDTH_20));

SETMENUCHECKVALUE( hwndMenu, IDMEN_ROTATE0,   (pcd->pd.ulBitmapRotation == BITMAPSTYLE_ROTATION_0));
SETMENUCHECKVALUE( hwndMenu, IDMEN_ROTATE90,  (pcd->pd.ulBitmapRotation == BITMAPSTYLE_ROTATION_90));
SETMENUCHECKVALUE( hwndMenu, IDMEN_ROTATE180, (pcd->pd.ulBitmapRotation == BITMAPSTYLE_ROTATION_180));
SETMENUCHECKVALUE( hwndMenu, IDMEN_ROTATE270, (pcd->pd.ulBitmapRotation == BITMAPSTYLE_ROTATION_270));


return TRUE;
}

// --------------------------------------------------------------------------

// 2026: menu command on the worker thread.  The PM-thread part is
// ClientExecuteCommands(), which reads anything it needs from the menu
// (the menu may be gone by the time this runs) and passes it in pszParm:
// the profile name or the driver name for the two menu ranges.

static BOOL _workerCommand( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId, PSZ pszParm)
{

// check range for menu items related to profiles
if ((ulCommandId >= IDMEN_RANGE_PROFILE_START) &&
    (ulCommandId <  IDMEN_RANGE_PROFILE_END))
   {
   if (!pszParm)
      return TRUE;

   // load the selected profile and write it to the card
   _activateProfile( pcd, pszParm, NULL);

   // set flag that the user selected a profile
   pcd->fProfileSelectedByUser = TRUE;

   return TRUE;
   }

// check range for menu items related to devices
if ((ulCommandId >= IDMEN_RANGE_DEVICE_START) &&
    (ulCommandId <  IDMEN_RANGE_DEVICE_END))
   {
   if (!pszParm)
      return TRUE;

   // load the selected profile and write it to the card
   _accessDriver( pszParm, pcd);

   return TRUE;
   }

switch (ulCommandId)
   {

   case IDMEN_ENABLERADIO:
      {
               APIRET         rc = NO_ERROR;
               PROFILEDATA    pdTmp;

      // enable/disable radio
      pcd->pd.fEnableRadio = (!CLIENT_RADIOISACTIVE( pcd));
      WLanEnableRadio( pcd->hfileDriver, pcd->pd.fEnableRadio);
      WriteProperties( &pcd->pd);

      // make WPA supplicant visible, 20150222 AB this is the place to maximize wpa_supplicant window
      _setWpaSuplicantVisible( pcd, FALSE, FALSE, TRUE);

      // load the profile
      rc = LoadProfile( pcd->pd.szProfileName, &pdTmp);
      if (rc != NO_ERROR)
         break;

      if (pcd->pd.fEnableRadio)
         {
                  BOOL           fIpInterfaceModified = FALSE;


         // if radio reenabled and IP interface configuration
         // per DHCP is not completed, reinitiate request
//       if (!TcpCfgIsIpInterfaceConfigured( pcd->pd.ulIpInterface))
         if (_isIpConfigurationRequired( pcd, &pdTmp.tcd))
            {

         // this code disabled for V3.01
         // - prevent from duplicate dhcpstrt call being executed before WPA supplicant
         //   has completely established the connection
         //
         // if ((rc == NO_ERROR) && (pdTmp.tcd.ulCfgType == WLAN_TCPCFG_DHCP))
         //    {
         //    DPRINTF_IPCONFIG(( "XWLAN: WLanConfigureIpInterface in %s:%u\n", __FUNCTION__, __LINE__));
         //    // note for 3.11: add code to setup dhcpcfg before reactivating code
         //    rc = WLanConfigureIpInterface( pcd->pd.ulIpInterface, &pdTmp.tcd, &pdTmp.dhcpcfg, &fIpInterfaceModified);
         //    if (rc != NO_ERROR)
         //       {
         //       BEEP_ERROR_CONFIG( pcd);
         //       DPRINTF(( "ClientExecuteCommands: error configuring IP interface, rc=%u\n", rc));
         //       }
         //    pcd->fIpInterfaceConfigured = !fIpInterfaceModified;
         //    }
         //
            // make sure to take care for delayed configuration
            _forceInterfaceConfiguration( pcd);
            }

         // make sure to execute start script
         pcd->fScriptOnRadioEnablePending = TRUE;
         }
      else
         // terminate DHCPD client, if WLAN interface is DHCP configured
         if (pdTmp.tcd.ulCfgType == WLAN_TCPCFG_DHCP)
            {
            TcpCfgTerminateDHCPClient();

            // unconfigure interface for setting LLA address
            // else only down it
            _unconfigureWifiInterface( pcd, (!pcd->pd.fTCPIPSetLLAAddress), FALSE);
            }
      }
      break;

   // ------------------------------------------------

   case IDMEN_SCANCONNECTION:
      if (pcd->fProfileScanActive)
         ClientStopProfilesScan( pcd);
      else
         ClientStartProfilesScan( pcd, CLIENT_PROFILESCAN_STARTATONCE);
      break;

   // ------------------------------------------------

   case IDMEN_EDITPROFILE:
      {

               SELECTDLGDATA  sdd;

      memset( &sdd, 0, sizeof( sdd));
      _strncpy_s( sdd.szProfileName, pcd->pd.szProfileName, sizeof(sdd.szProfileName) - 1 );
      sdd.hmodResource         = pcd->hmodResource;
      sdd.fMultipleNetworks    = pcd->fMultipleNetworks;
      sdd.pszHelpLibrary       = pcd->szHelpLibrary;
      sdd.hptrSysIcon          = pcd->hptrSysIcon;
      sdd.ulGlobalCapabilities = pcd->ulGlobalCapabilities;
      _strncpy_s( sdd.szProfilePath, pcd->pd.szProfilePath, sizeof(sdd.szProfilePath) - 1 );
      sdd.fDHCPClientCfgActive = pcd->pd.fEnableConfigure;

      // one modal dialog at a time on the worker thread
      if (pcd->ulWorkerDialogs)
         {
         WinAlarm( HWND_DESKTOP, WA_WARNING);
         break;
         }
      pcd->ulWorkerDialogs++;
      LaunchSelectDialog( hwnd, &sdd);
      pcd->ulWorkerDialogs--;
      if (pcd->fWorkerShutdown)
         break;

      _strncpy_s( pcd->pd.szProfilePath, sdd.szProfilePath, sizeof(pcd->pd.szProfilePath) - 1 );

      // if current profile has changed, update
      if (sdd.fCurrentProfileChanged)
         {

         // make sure that TCP/IP config gets repeated
         if (sdd.fTcpCfgChanged)
            {
            _unconfigureWifiInterface( pcd, FALSE, FALSE);
            _forceInterfaceConfiguration( pcd);
            }

         // now reload current profile
         _strncpy_s( pcd->pd.szProfileName, sdd.szProfileName, sizeof(pcd->pd.szProfileName) - 1 );
         _activateProfile( pcd, NULL, NULL);
         }

      }
      break;

   // ------------------------------------------------

   case IDMEN_HOTSPOT_SCAN:

      {

               SCANDLGDATA    sdd;
               PROFILEDATA    pdTmp;

      memset( &sdd, 0, sizeof( sdd));
      _strncpy_s( sdd.szSSID, pcd->szSSID, sizeof(sdd.szSSID) - 1 );
      sdd.hmodResource       = pcd->hmodResource;
      sdd.pszHelpLibrary     = pcd->szHelpLibrary;
      sdd.hptrSysIcon        = pcd->hptrSysIcon;
      sdd.hfileDriver        = pcd->hfileDriver;
      sdd.ppd                = &pcd->pd;

      // one modal dialog at a time on the worker thread
      // (checked before the profile list is allocated)
      if (pcd->ulWorkerDialogs)
         {
         WinAlarm( HWND_DESKTOP, WA_WARNING);
         break;
         }
      sdd.ulProfileItemCount = _getProfileItemList( &sdd.paspi);

      pcd->ulWorkerDialogs++;
      LaunchScanDialog( hwnd, &sdd);
      pcd->ulWorkerDialogs--;
      if (pcd->fWorkerShutdown)
         break;

      // if requested, connect to selected hotspot
      switch (sdd.ulAction)
         {
         case SCAN_ACTION_CONNECT_PROFILE:
            _activateProfile( pcd, sdd.szProfileName, NULL);
            break;

         case SCAN_ACTION_CONNECT_HOTSPOT:
            _connectToHotspot( pcd, sdd.szSSID);
            break;
         }

      }
      break;

   // ------------------------------------------------

   case IDMEN_HOTSPOT_CONNECT:
      _connectToHotspot( pcd, NULL);
      break;

   // ------------------------------------------------

   case IDMEN_HOTSPOT_COPYPRF:
      {
               APIRET         rc = NO_ERROR;
               PROFILEDATA    pdTmp;
               CHAR           szNewProfileName[  PROFILE_NAME_MAXLEN + 1];

               ULONG          ulDlgResult;

      // one modal dialog at a time on the worker thread
      if (pcd->ulWorkerDialogs)
         {
         WinAlarm( HWND_DESKTOP, WA_WARNING);
         break;
         }
      pcd->ulWorkerDialogs++;
      ulDlgResult = CopyProfileDialog( HWND_DESKTOP, hwnd, pcd->hmodResource, pcd->szHelpLibrary,
                                       pcd->hptrSysIcon, szNewProfileName, sizeof( szNewProfileName));
      pcd->ulWorkerDialogs--;
      if (pcd->fWorkerShutdown)
         break;

      if (ulDlgResult == DID_OK)
         {
         // create copy of hotspot profile
         rc = LoadProfile( "", &pdTmp);
         if (rc != NO_ERROR)
            break;

         // insert profile name into data
         _strncpy_s( pdTmp.nd.szProfileName, szNewProfileName, sizeof(pdTmp.nd.szProfileName) - 1 );

         // insert system service identifier
         memset( pdTmp.cd.auchNetworkName, 0, sizeof( pdTmp.cd.auchNetworkName));
         pdTmp.cd.usNameLength = strlen( pcd->szSSID);
         memcpy( pdTmp.cd.auchNetworkName, pcd->szSSID, pdTmp.cd.usNameLength);

#if COMPILE_SETLAUNCHBROWSERONCOPYPRF
         // for hotspot profiles, let browser automatically launch
         pdTmp.cfgd.fLaunchWebBrowser = TRUE;
#endif

         // save the profile
         rc = SaveProfile( szNewProfileName, &pdTmp);
         if (rc != NO_ERROR)
            break;

         // activate it
         _activateProfile( pcd, szNewProfileName, NULL);
         }
      }
      break;

   // ------------------------------------------------

   case IDMEN_HOTSPOT_LAUNCHBROWSER:
      _loadGatewayInBrowser( pcd);
      break;

   // ------------------------------------------------

   case IDMEN_WPASUPP_SHOW:
      // act as requested
      _setWpaSuplicantVisible( pcd, TRUE, TRUE, FALSE);

      // adjust checkmark on men item (menu is not dismissed)
      SETMENUCHECKVALUE( pcd->hwndMenu, IDMEN_WPASUPP_SHOW,  pcd->pd.fWpaSupplicantVisible);

      break;

   // ------------------------------------------------

   case IDMEN_WPASUPP_RECFG:
       // to force reconfiguration, just turn radio off and on again
       WLanEnableRadio( pcd->hfileDriver, FALSE);
       WLanEnableRadio( pcd->hfileDriver, TRUE);

       // show WPA supplicant if necessary
       _setWpaSuplicantVisible( pcd, FALSE, FALSE, FALSE);
      break;

   // ------------------------------------------------

   case IDMEN_WPASUPP_DLEVEL_MSGDUMP:
   case IDMEN_WPASUPP_DLEVEL_DEBUG:
   case IDMEN_WPASUPP_DLEVEL_INFO:
   case IDMEN_WPASUPP_DLEVEL_WARNING:
   case IDMEN_WPASUPP_DLEVEL_ERROR:

      // menu check marks and the new level were set by
      // ClientExecuteCommands() on the PM thread

      // set drivermode regarding the WPA debug level
      _setWpaSuplicantDebugControlData( pcd, TRUE);
      break;

   // ------------------------------------------------

   case IDMEN_IPCFG_CONFIG:
      {
      // first unconfigure interface
      _unconfigureWifiInterface( pcd, FALSE, FALSE);

      pcd->szConfiguredProfileName[ 0] = 0;
      pcd->fIpInterfaceConfigured = FALSE;

      // make sure to reconfigure TCP/IP interface when signal is ok
      _forceInterfaceConfiguration( pcd);
      }
      break;

   // ------------------------------------------------

   case IDMEN_IPCFG_UNCONFIG:
      _unconfigureWifiInterface( pcd, FALSE, FALSE);
      break;

   // ------------------------------------------------

   case IDMEN_IPCFG_PING:
      _pingGateway( pcd);
      break;

   // ------------------------------------------------

   // IDMEN_SIZE* and IDMEN_ROTATE* are handled by ClientExecuteCommands()
   // on the PM thread

   }

return TRUE;
}

// --------------------------------------------------------------------------

// PM thread: WM_COMMAND of the client window.  Window-only commands are
// done here, everything else is posted to the worker thread.

BOOL ClientExecuteCommands( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId)
{
         MENUITEM       mi;
         CHAR           szNewProfileName[ PROFILE_NAME_MAXLEN + 1];
         PSZ            pszParm = NULL;

if (!pcd)
   return FALSE;

// check range for menu items related to profiles
if ((ulCommandId >= IDMEN_RANGE_PROFILE_START) &&
    (ulCommandId <  IDMEN_RANGE_PROFILE_END))
   {
   // query menu item attributes
   WinSendMsg( pcd->hwndMenu, MM_QUERYITEM, MPFROM2SHORT( ulCommandId, TRUE), MPFROMP( &mi));

   // do not reload the same profile here
   if (mi.afAttribute & MIA_CHECKED)
      return TRUE;

   // read name of new profile from menu
   QUERYMENUITEMTEXT( pcd->hwndMenu, ulCommandId, szNewProfileName);
   pszParm = strdup( szNewProfileName);
   if (!pszParm)
      return TRUE;
   }

// check range for menu items related to devices
else if ((ulCommandId >= IDMEN_RANGE_DEVICE_START) &&
         (ulCommandId <  IDMEN_RANGE_DEVICE_END))
   {
   // query menu item attributes
   WinSendMsg( pcd->hwndMenu, MM_QUERYITEM, MPFROM2SHORT( ulCommandId, TRUE), MPFROMP( &mi));

   // do not activate current device again
   if (mi.afAttribute & MIA_CHECKED)
      return TRUE;

   // read the driver name from the misused handle field
   if (!mi.hItem)
      return TRUE;
   pszParm = strdup( (PSZ) mi.hItem);
   if (!pszParm)
      return TRUE;
   }

else
   {
   switch (ulCommandId)
      {
      // window-only commands: done here
      case IDMEN_SIZEDEF:
         _changeDisplaySize( hwnd, pcd, BITMAPSTYLE_WIDTH_SYSTEM);
         return TRUE;

      case IDMEN_SIZE16:
         _changeDisplaySize( hwnd, pcd, BITMAPSTYLE_WIDTH_16);
         return TRUE;

      case IDMEN_SIZE20:
         _changeDisplaySize( hwnd, pcd, BITMAPSTYLE_WIDTH_20);
         return TRUE;

      case IDMEN_ROTATE0:
         pcd->pd.ulBitmapRotation = BITMAPSTYLE_ROTATION_0;
         _changeDisplayBitmaps( hwnd, pcd, &pcd->pd.sbfl);
         return TRUE;

      case IDMEN_ROTATE90:
         pcd->pd.ulBitmapRotation = BITMAPSTYLE_ROTATION_90;
         _changeDisplayBitmaps( hwnd, pcd, &pcd->pd.sbfl);
         return TRUE;

      case IDMEN_ROTATE180:
         pcd->pd.ulBitmapRotation = BITMAPSTYLE_ROTATION_180;
         _changeDisplayBitmaps( hwnd, pcd, &pcd->pd.sbfl);
         return TRUE;

      case IDMEN_ROTATE270:
         pcd->pd.ulBitmapRotation = BITMAPSTYLE_ROTATION_270;
         _changeDisplayBitmaps( hwnd, pcd, &pcd->pd.sbfl);
         return TRUE;

      // menu part here, driver part on the worker
      case IDMEN_WPASUPP_DLEVEL_MSGDUMP:
      case IDMEN_WPASUPP_DLEVEL_DEBUG:
      case IDMEN_WPASUPP_DLEVEL_INFO:
      case IDMEN_WPASUPP_DLEVEL_WARNING:
      case IDMEN_WPASUPP_DLEVEL_ERROR:

         // uncheck the current selected menuid
         SETMENUCHECKVALUE( pcd->hwndMenu,
                            IDMEN_WPASUPP_DLEVEL_MSGDUMP + pcd->pd.ulWpaSupplicantDebuglevel,
                            FALSE);

         // determine new debug level
         pcd->pd.ulWpaSupplicantDebuglevel = ulCommandId - IDMEN_WPASUPP_DLEVEL_MSGDUMP;

         // check the new menu item
         SETMENUCHECKVALUE( pcd->hwndMenu,
                            IDMEN_WPASUPP_DLEVEL_MSGDUMP + pcd->pd.ulWpaSupplicantDebuglevel,
                            TRUE);
         break;
      }
   }

// everything else (including unknown ids, which the worker ignores)
if (!_postWorker( pcd, WM_COMMAND, MPFROMLONG( ulCommandId), MPFROMP( pszParm)))
   {
   if (pszParm)
      free( pszParm);
   }

return TRUE;
}

// --------------------------------------------------------------------------

BOOL ClientExecuteTimer( HWND hwnd, PCLIENTDATA pcd, ULONG ulTimerId)
{

switch (ulTimerId)
   {

   case TIMERID_CHECKWLANSTRENGTH:
      {
               APIRET       rc = NO_ERROR;
               BOOL         fUpdateRequired = FALSE;
               BOOL         fCallScriptNow = FALSE;
               BOOL         fCheckConfigRequired = FALSE;
               ULONG       ulTempAddress = 0;

      fUpdateRequired |= _checkWLanStatus( pcd);

      // disable scan if signal there
      if (!CLIENT_SEARCHING( pcd) && (pcd->fProfileScanActive))
         pcd->fProfileScanActive = FALSE;

      // start profile scan, if card was reinsterted
      if (pcd->pd.fScanProfilesOnReinsertion)
         ClientStartProfilesScan( pcd, CLIENT_PROFILESCAN_ONREINSERTONLY);
      else
         pcd->fScanOnCardInserted = FALSE;

      // ------------------------------------------------

      // determine if IP config needs to be checked
      fCheckConfigRequired = ((!CLIENT_SEARCHING( pcd)) &&
                       (!CLIENT_EXECUTINGSCRIPT( pcd)) &&
                       (CLIENT_CARDDETECTED( pcd)) &&
                       (CLIENT_RADIOISACTIVE( pcd)) &&
                       (pcd->fIpConfigPending));

#if COMPILE_DEBUG_PRINT_IPCHECKREQUIRED
       _debugPrintIPCheckStatus( pcd, fCheckConfigRequired);
#endif

      // ------------------------------------------------

      // configure IP interface if required
      if (fCheckConfigRequired)
         {
                  PROFILEDATA    pdTmp;
                  BOOL           fIpInterfaceModified = FALSE;
                  BOOL           fRadioEnabled = FALSE;
                  BOOL           fReenableRadio = FALSE;
                  BOOL           fWPAUsed = FALSE;

          // only configure it if  no profile name is given (hotspot mode)
          // - this profile was not the last one configured
          if ((!pcd->pd.szProfileName[ 0]) || (strcmp( pcd->pd.szProfileName, pcd->szConfiguredProfileName)))
            {
            // load the profile
            rc = LoadProfile( pcd->pd.szProfileName, &pdTmp);
            if (rc == NO_ERROR)
               {
               // configure only if the IP interface is not setup already
               if (_isIpConfigurationRequired( pcd, &pdTmp.tcd))
                  {
                  // check if WPA is used
                  switch (pdTmp.ed.usEncType)
                     {
                     case WLAN_ENC_WPA_PSK:
                     case WLAN_ENC_WPA2_PSK:
                        fWPAUsed = TRUE;
                        break;
                     default:
                        fWPAUsed = FALSE;
                        break;
                     }

                  // disable radio temporarily
                  // but not if WPA is used !
                  fRadioEnabled = CLIENT_RADIOISACTIVE( pcd);
                  if ((fRadioEnabled) && (!fWPAUsed))
                     {
                     // DPRINTF_IPCONFIG(( "XWLAN: disable radio temporarily\n"));
                     WLanEnableRadio( pcd->hfileDriver, FALSE);
                     fReenableRadio = TRUE;
                     }

                  // configure TCP/IP interface
									DPRINTF_IPCONFIG("XWLAN: WLanConfigureIpInterface in %s:%u", __FUNCTION__, __LINE__);
                  ClientMergeDhcpProperties( &pdTmp, &pcd->pd);
                  rc = WLanConfigureIpInterface( pcd->pd.ulIpInterface,
                                                 &pdTmp.tcd,
                                                 &pdTmp.dhcpcfg,
                                                 &fIpInterfaceModified,
                                                 pcd->pd.fTCPIPSetLLAAddress);
                  if (rc != NO_ERROR)
                     {
                     BEEP_ERROR_CONFIG( pcd);
                     DPRINTF("ClientExecuteTimer: error configuring IP interface, rc=%u", rc);
                     }

                  if (fReenableRadio)
                     {
                     DPRINTF_IPCONFIG("XWLAN: reenable radio");
                     WLanEnableRadio( pcd->hfileDriver, TRUE);
                     }

                  // don't configure same profile again
                  _strncpy_s( pcd->szConfiguredProfileName, pcd->pd.szProfileName, sizeof(pcd->szConfiguredProfileName) - 1 );

                  // use different bitmap until interface is configured
                  pcd->fIpInterfaceConfigured = !fIpInterfaceModified;
                  fUpdateRequired = TRUE;

                  } // if _isIpConfigurationRequired( pcd)
               else
                  {
                  if (!TcpCfgIsIpInterfaceUp( pcd->pd.ulIpInterface))
                     {
                     // for DHCP, if interface still has the correct label
                     // resume interface operation
                     if (pdTmp.tcd.ulCfgType == WLAN_TCPCFG_DHCP)
                        WLanResumeIpInterface( pcd->pd.ulIpInterface, &pdTmp.tcd, &fIpInterfaceModified);
                     else
                        WLanResumeStaticIpInterface( pcd->pd.ulIpInterface);
                     fCallScriptNow = TRUE;
                     }

                  // if configuration is not required make sure that
                  // - disconnect script will be called
                  pcd->fCallStopScriptOnDisconnect = TRUE;

                  // connect script will be called only
                  // once the user selected any profile
                  if (!pcd->fProfileSelectedByUser)
                     {
                     pcd->fStartScriptPending = FALSE;
                     fCallScriptNow = FALSE;
                     }
                  }

               } // if (rc == NO_ERROR)

            } // if (strcmp( pcd->pd.szProfileName, pcd->szConfiguredProfileName))

         // don't configure again
         pcd->fIpConfigPending = FALSE;

         // this code disabled for V3.01
         // - prevent from duplicate CONNECT script call
      // // run start script here if not DHCP (else it is called later)
      // if ((pcd->fStartScriptPending) &&
      //     ((pdTmp.tcd.ulCfgType != WLAN_TCPCFG_DHCP) || (fCallScriptNow)))
      //    {
      //    DPRINTF_SCRIPTACTION(( "XWLAN: SCRIPT CONNECT in %s:%u\n", __FUNCTION__, __LINE__));
      //    _executeAction( pcd, SCRIPT_ACTION_CONNECT);
      //    }
         }

      if (fUpdateRequired)
         {
         // update main widget
         REDRAW;
         }

      // if we did not detect a conficting interface, check for one now
      if (pcd->ulConflictingInterface == -1)
         WLanCheckRangeConflict( pcd->pd.ulIpInterface, &pcd->ulConflictingInterface);

      // if we have a conflict, launch popup
      if (pcd->ulConflictingInterface != -1)
         {
                  PROFILEDATA    pdTmp;
                  BOOL           fIpInterfaceModified = FALSE;

                  CHAR           szMessage[ 512];
                  ULONG          ulConflictingInterface = pcd->ulConflictingInterface;
                  ULONG          ulResult;

                  ULONG          ulOutdatedInterface;
                  ULONG          ulRouteCount   = 0;
                  ULONG          ulRouteDataLen = 0;
                  PBYTE          pbRouteData    = NULL;

         // stop timer for now
         WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKWLANSTRENGTH);

         // reset value before launching dialog
         pcd->ulConflictingInterface = -1;

// obsolete code
//       LoadProfile( pcd->pd.szProfileName, &pdTmp);

         switch (pcd->pd.ulTCPIPConflictResolve)
            {
            case TCPIP_CONFLICTRESOLVE_PROMPT:
               // assemble message and prompt
               sprintf( szMessage,
                        szIpConflict1,
                        ulConflictingInterface,
                        ulConflictingInterface);
               sprintf( &szMessage[ strlen(szMessage)],
                        szIpConflict2,
                        ulConflictingInterface,
                        ulConflictingInterface);
               ulResult = WinMessageBox( HWND_DESKTOP, hwnd, szMessage,
                                         __APPNAME__, -1,
                                         MB_YESNO | MB_ERROR | MB_MOVEABLE);
               ulOutdatedInterface = (ulResult == MBID_YES) ?
                                     ulConflictingInterface :
                                     pcd->pd.ulIpInterface;
               break;

            case TCPIP_CONFLICTRESOLVE_KEEPWLAN:
               ulResult            = MBID_YES;
               ulOutdatedInterface = ulConflictingInterface;
               break;

            case TCPIP_CONFLICTRESOLVE_KEEPOTHER:
               ulResult            = MBID_NO;
               ulOutdatedInterface = pcd->pd.ulIpInterface;
               break;

            case TCPIP_CONFLICTRESOLVE_AUTO:
               // determine if radio is active
               if (CLIENT_RADIOISACTIVE( pcd))
                  {
                  ulResult            = MBID_YES;
                  ulOutdatedInterface = ulConflictingInterface;
                  }
               else
                  {
                  ulResult            = MBID_NO;
                  ulOutdatedInterface = pcd->pd.ulIpInterface;
                  }
               break;
            }

         DPRINTF_IPCONFIG("%s(%d) query routes for lan%d", __FILE__, __LINE__, ulOutdatedInterface);
         // before unconfiguring the outdated interface, backup and then
         // remove all routes for it
         // - first, determine how many routes match the conflicting interface
         rc = TcpCfgQueryInterfaceRoutes( ulOutdatedInterface, FALSE, NULL, &ulRouteDataLen, &ulRouteCount);

         if ((rc == NO_ERROR) && (ulRouteCount))
            {
            // 20130914 AB hack, increase buffer as overflow in TcpCfgQueryInterfaceRoutes were observed
            ulRouteDataLen += 2048;
            pbRouteData = malloc( ulRouteDataLen);
            if (pbRouteData)
               {
               //  retrieve route data and delete matching routes
               DPRINTF_IPCONFIG("%s(%d) delete matching routes for lan%d", __FILE__, __LINE__, ulOutdatedInterface);

               // 20130921 AB store current address
               ulTempAddress = TcpCfgGetInterfaceConfigItem( ulOutdatedInterface, TCPCFG_IF_ITEM_ADDRESS);
               rc = TcpCfgSetInterfaceConfigItem( ulOutdatedInterface, TCPCFG_IF_ITEM_ADDRESS , 0); // set nil address to old interface
               DPRINTF_IPCONFIG("%s(%d) set interface %d NIL address (was %lu), rc=%d", __FILE__, __LINE__, pcd->pd.ulIpInterface, ulTempAddress, rc);

               rc = TcpCfgQueryInterfaceRoutes( ulOutdatedInterface, TRUE, pbRouteData, &ulRouteDataLen, &ulRouteCount);
               if (rc != NO_ERROR)
                  {
                  free( pbRouteData);
                  pbRouteData = NULL;
                  }
               }
            }

         // unconfigure interface
         switch (ulResult)
            {
            case MBID_YES:
               WLanUnconfigureStaticIpInterface( ulConflictingInterface, FALSE, pcd->pd.fTCPIPSetLLAAddress);
               break;

            case MBID_NO:
               rc = TcpCfgSetInterfaceConfigItem( ulOutdatedInterface, TCPCFG_IF_ITEM_ADDRESS, ulTempAddress);  // 20130921 set address back again
               _unconfigureWifiInterface( pcd, FALSE, TRUE);
               break;
            }

         // restore the routes previously stored
         if (pbRouteData)
            {
            TcpCfgSetInterfaceRoutes( pbRouteData, ulRouteCount);
            free( pbRouteData);
            pbRouteData = NULL;
            rc = TcpCfgEnableInterface( ulOutdatedInterface, TRUE);     // 20130921 AB reenable interface in case alias addresses are set
            //DPRINTF_IPCONFIG(( "rc=%d for reenabling inteface %lu\n", rc, ulOutdatedInterface));
            }

         // give a beep to show that the desired interface is avalable
         if (pcd->pd.ulTCPIPConflictResolve == TCPIP_CONFLICTRESOLVE_AUTO)
            {
            if (pcd->pd.fDhclientBeepEnable) DosBeep( 2000, 300);
            }
         }

      // start timer again
      WinStartTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKWLANSTRENGTH,  TIMEOUT_CHECKWLANSTRENGTH);

      }
      break; // case TIMERID_CHECKWLANSTRENGTH:

   // ------------------------------------

   case TIMERID_CHECKPROFILE:

      if (!CLIENT_SEARCHING( pcd))
         {
         ClientStopProfilesScan( pcd);
         break;
         }

      // select next profile
      if (!_activateNextProfile( pcd, TRUE))
         WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKPROFILE);

      break; // case TIMERID_CHECKPROFILE:

   // ------------------------------------

   case TIMERID_DISABLERADIO:

      // stop timer
      WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_DISABLERADIO);
      pcd->fDisableTimerActive = FALSE;

      // disable radio
      WLanEnableRadio( pcd->hfileDriver, FALSE);

      break; // case TIMERID_DISABLERADIO:

   // ------------------------------------

   case TIMERID_SCAN:
      {

               ULONG          ulItems;

      if (((CLIENT_RADIOISACTIVE( pcd))) &&
           (_isConnected( pcd->ulSignal)))
         // connected, no periodic scan required
         WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_SCAN);
      else
         {
         // do a scan
         WLanScan( pcd->hfileDriver, NULL, &ulItems);
         }

      }
      break; // case TIMERID_SCAN:

   } // switch (LONGFROMMP( mp1))

return TRUE;
}

// --------------------------------------------------------------------------

// 2026: on the worker thread; ClientExecuteMouseAction() posts here.  The
// WM_COMMAND messages this used to send/post to the client window are
// worker commands now and are called directly.

static BOOL _workerMouseAction( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId, USHORT usKbdFlags)
{
         BOOL           fExit = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          ulPostMsg;
         BOOL           fIsSupplicantVisible;
         ULONG          ulAction;

do
   {
   // handle double-click event only
   if (ulCommandId != WM_BUTTON1DBLCLK)
      break;

   // ------------------------------------------

   // hoard coded action for WPA-Supplicant

   // handle double-Click with Ctrl-Alt-Shift keys pressed
   if (usKbdFlags == (KC_CTRL | KC_SHIFT | KC_ALT))
      {
      _setWpaSuplicantVisible( pcd, TRUE, TRUE, FALSE);
      break;
      }

   // ------------------------------------------

   // determine which action to take
   switch (usKbdFlags)
     {
     default:
     case KC_NONE:  ulAction = pcd->pd.ulActionMB1DBL;  break;
     case KC_SHIFT: ulAction = pcd->pd.ulActionSMB1DBL; break;
     case KC_CTRL:  ulAction = pcd->pd.ulActionCMB1DBL; break;
     case KC_ALT:   ulAction = pcd->pd.ulActionAMB1DBL; break;
     }

   // ------------------------------------------

   // handle double-click action

   // for certain actions, check for radio and available profiles first
   switch (ulAction)
      {
      case MOUSE_MB1DBL_NEXTPRFSCAN:
      case MOUSE_MB1DBL_NEXTPRF:
         if ((!CLIENT_RADIOISACTIVE( pcd)) || (!IsProfileAvailable( ANYPROFILE)))
            {
            WinAlarm( HWND_DESKTOP, WA_ERROR);
            fExit = TRUE;
            }
         break;
      }
   if (fExit)
      break;

   switch (ulAction)
      {

      case MOUSE_MB1DBL_NEXTPRFSCAN:
         // emulate "scan now menu item"
         if (CLIENT_SEARCHING(pcd))
            _workerCommand( hwnd, pcd, IDMEN_SCANCONNECTION, NULL);
         else
            _activateNextProfile( pcd, FALSE);
         break;

      case MOUSE_MB1DBL_NEXTPRF:
         if (CLIENT_SCANNING(pcd))
            ClientStopProfilesScan( pcd);
         _activateNextProfile( pcd, FALSE);
         break;

      case MOUSE_MB1DBL_ENABLERADIO:
         _workerCommand( hwnd, pcd, IDMEN_ENABLERADIO, NULL);
         break;

      case MOUSE_MB1DBL_DISABLETCPIP:
         if (!_isIpInterfaceUsable( pcd))
            {
            WinAlarm( HWND_DESKTOP, WA_ERROR);
            break;
            }
         if (pcd->fIpInterfaceConfigured)
            ulPostMsg = IDMEN_IPCFG_UNCONFIG;
         else
            ulPostMsg = IDMEN_IPCFG_CONFIG;
         _workerCommand( hwnd, pcd, ulPostMsg, NULL);
         break;

      case MOUSE_MB1DBL_DLGPROPERTIES:
         _launchPropertiesNotebook( hwnd, pcd);
         break;

      case MOUSE_MB1DBL_DLGHOTSPOTSCAN:
         if (pcd->fScanSupported)
            _workerCommand( hwnd, pcd, IDMEN_HOTSPOT_SCAN, NULL);
         break;

      case MOUSE_MB1DBL_DLGEDITPROFILE:
         _workerCommand( hwnd, pcd, IDMEN_EDITPROFILE, NULL);
         break;

      } // switch (ulAction)

   } while (FALSE);

return TRUE;
}

// --------------------------------------------------------------------------

// PM thread: mouse action of the client window, done by the worker thread

BOOL ClientExecuteMouseAction( HWND hwnd, PCLIENTDATA pcd, ULONG ulCommandId, USHORT usKbdFlags)
{
if ((pcd) && (ulCommandId == WM_BUTTON1DBLCLK))
   _postWorker( pcd, WM_USER_WORKER_MOUSE, MPFROMLONG( ulCommandId),
                MPFROMSHORT( usKbdFlags));
return TRUE;
}

// --------------------------------------------------------------------------

// 2026: worker part of the former ClientDestroyResources()

static VOID _workerShutdown( PCLIENTDATA pcd)
{
         APIRET       rc = NO_ERROR;

// write settings
WriteProperties( &pcd->pd);

// stop timers
WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKPROFILE);
WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_CHECKWLANSTRENGTH);
WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_DISABLERADIO);
WinStopTimer( pcd->habWorker, pcd->hwndWorker, TIMERID_SCAN);

// disable radio
if (pcd->pd.fDisableRadioOnShutdown)
   WLanEnableRadio( pcd->hfileDriver, FALSE);

// close driver
rc = WLanCloseDriver( pcd->hfileDriver);
pcd->hfileDriver = WLAN_NODRIVER;

// release exclusive access
ClientReleaseExclusiveAccess( pcd->hevDriverAccess);
ClientReleaseExclusiveAccess( pcd->hevProfilesAccess);
pcd->hevDriverAccess   = NULLHANDLE;
pcd->hevProfilesAccess = NULLHANDLE;

return;
}

// --------------------------------------------------------------------------

#define WORKER_SHUTDOWN_TIMEOUT 20000   // ms; an association can take seconds

BOOL ClientDestroyResources( HWND hwnd, PCLIENTDATA pcd)
{
         BOOL         fResult = TRUE;
         APIRET       rc;
         TID          tid;

if (pcd)
   {
   // let the worker do its part and end
   if (pcd->hwndWorker)
      {
      if (!_postWorker( pcd, WM_USER_WORKER_SHUTDOWN, 0, 0))
         {
         DPRINTF( "XWLAN: cannot post shutdown to the worker thread");
         return FALSE;
         }
      pcd->fWorkerShutdown = TRUE;

      // WinWaitEventSem: the worker may still send messages to windows of
      // this thread (dialog owner, menu), which are processed while waiting
      rc = WinWaitEventSem( pcd->hevWorkerDone, WORKER_SHUTDOWN_TIMEOUT);
      if (rc != NO_ERROR)
         {
         // the worker is still busy (in a driver call or a dialog):
         // nothing it may still touch can be released
         DPRINTF( "XWLAN: worker thread did not end, rc=%u", rc);
         return FALSE;
         }

      // it has posted its last action; let it return before the caller
      // frees memory or the widget DLL is unloaded
      tid = pcd->tidWorker;
      DosWaitThread( &tid, DCWW_WAIT);
      }
   else
      {
      // worker never started: no driver was opened, so nothing to close
      WriteProperties( &pcd->pd);
      }

   // release resoure DLL
   if (pcd->fSeparateResourceFile)
      DosFreeModule( pcd->hmodResource);

   // destroy bitmap resources
   ReleaseStatusResources();

   // worker semaphores
   if (pcd->hevWorkerReady) DosCloseEventSem( pcd->hevWorkerReady);
   if (pcd->hevWorkerDone)  DosCloseEventSem( pcd->hevWorkerDone);
   if (pcd->hmtxTooltip)    DosCloseMutexSem( pcd->hmtxTooltip);
   pcd->hevWorkerReady = NULLHANDLE;
   pcd->hevWorkerDone  = NULLHANDLE;
   pcd->hmtxTooltip    = NULLHANDLE;
   }

return fResult;
}

// --------------------------------------------------------------------------

// 2026: built by the worker thread after each status check (it queries
// TCP/IP and, in DEBUG builds, the driver); ClientDetermineTooltipText()
// on the PM thread returns the last result

static APIRET _buildTooltipText( PCLIENTDATA pcd, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PSZ            p;

         CHAR           szText[ 256];
         PSZ            pszStatus;
         CHAR           szProfileName[ 128];
         CHAR           szIpLabel[ 24];
         CHAR           szSSIDInfo[ 2 * WLAN_SSID_MAXLEN];
         CHAR           szEncryption[ 24];
         CHAR           szIpInterface[ 12];
         CHAR           szIpInterfaceInfo[ 32];

         ULONG          ulNetworkInUse;
         PSZ            pszNetworkInUse;

do
   {
   // check parms
   if (!pcd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // init vars
   memset( szText, 0, sizeof( szText));

   // load profile name
   if (pcd->pd.szProfileName[ 0])
      _strncpy_s( szProfileName, pcd->pd.szProfileName, sizeof(szProfileName) - 1 );
   else
      _strncpy_s( szProfileName, szHotspotPrfName, sizeof(szProfileName) - 1 );

   // determine SSID info
   memset( szSSIDInfo, 0, sizeof( szSSIDInfo));
   if ( pcd->szSSID[ 0])
      sprintf( szSSIDInfo, "%s - %u MBit\r", pcd->szSSID, pcd->ulTxRate);

   // determine interface
   if (pcd->pd.ulIpInterface == -1)
      szIpInterface[ 0] = 0;
   else
      sprintf( szIpInterface, "lan%u", pcd->pd.ulIpInterface);

   // determine WEP encryption level
   szEncryption[ 0] = 0;
   if (pcd->fDriverInstalled)
      {
      switch (pcd->usEncType)
         {
         case WLAN_ENC_WEP64:
         case WLAN_ENC_WEP128:
            sprintf( szEncryption,
                     "%s - %u\r",
                     apszEncryptionMode[ pcd->usEncType],
                     pcd->usTransmitKey);
            break;

         default:
            sprintf( szEncryption,
                     "%s\r",
                     apszEncryptionMode[ pcd->usEncType]);

         case WLAN_ENC_DISABLED:
            break;

         } // switch (ppd->ed.usEncType)

      } // if (pcd->fDriverInstalled)

#ifdef DEBUG
   // determine network in use
   ulNetworkInUse = 0;
   WLanGetDriverMode(  pcd->hfileDriver, WLAN_DRVMODE_NETWORKINUSE, &ulNetworkInUse);
   switch (ulNetworkInUse)
      {
      case WLAN_SELNETWORK_80211B_11MBIT: pszNetworkInUse = "802.11b - 11MBit - 2.4Ghz"; break;
      case WLAN_SELNETWORK_80211G_54MBIT: pszNetworkInUse = "802.11g - 54MBit - 2.4Ghz"; break;
      case WLAN_SELNETWORK_80211A_54MBIT: pszNetworkInUse = "802.11a - 54MBit - 5 Ghz";  break;
      default:                            pszNetworkInUse = "unknown network";           break;
      }
// xPmPrintf( "network: %s\n", pszNetworkInUse);
#endif

   // assemble string
   pszStatus = GetStatusString( pcd->ulStatus);
   switch (pcd->ulStatus)
      {
      case WLAN_STATUS_INTERNALERROR:
      case WLAN_STATUS_NOTINSTALLED:
      case WLAN_STATUS_NODATAACCESS:
         _strncpy_s( szText, pszStatus, sizeof(szText) - 1 );
         break;

      case WLAN_STATUS_NOCARDDETECTED:
         sprintf( szText,
                  "%s\r"
                  "%s\r"
                  "%s",
                  szProfileName,
                  pszStatus,
                  _getDriverTitleFromName( pcd->pdl, pcd->pd.szDriverName));
         break;

      case WLAN_STATUS_DISABLED:
         sprintf( szText,
                  "%s\r"
                  "%s",
                  szProfileName,
                  pszStatus);
         break;

      case WLAN_STATUS_CONFIGURING:
      case WLAN_STATUS_IPDISABLED:
         sprintf( szText,
                  "%s - %u%%\r"
                  "%s: %s\r"
                  "%s"
                  "%s",
                  szProfileName, pcd->ulSignalPercent,
                  pszStatus, szIpInterface,
                  szSSIDInfo,
                  szEncryption);
         break;

      case WLAN_STATUS_SEARCHING:
         if (pcd->fProfileScanActive)
            sprintf( szText,
                     "%s\r"
                     "%s"
                     "%s"
                     "%s (%u/%u)",
                     szProfileName,
                     szSSIDInfo,
                     szEncryption,
                     pszStatus,
                     pcd->ulScanRetriesLeft,
                     pcd->ulScanIntervalSeconds);
         else
            {
            sprintf( szText,
                     "%s\r"
                     "%s\r"
                     "%s"
                     "%s",
                     szProfileName,
                     pszStatus,
                     szSSIDInfo,
                     szEncryption);
            }
         break;

      default:
         // out of range: dont display signal percentage
         if (!pcd->ulSignalPercent)
            sprintf( szText,
                     "%s\r"
                     "%s"
                     "%s"
                     "%s",
                     szProfileName,
                     szSSIDInfo,
                     szEncryption,
                     pszStatus);

         else
            {
            // display everything including the IP label
            memset( szIpLabel, 0, sizeof( szIpLabel));
            WLanGetInterfaceIpLabel( pcd->pd.ulIpInterface, szIpLabel, sizeof( szIpLabel));
            szIpInterfaceInfo[ 0] = 0;
            if (szIpLabel[ 0])
               sprintf( szIpInterfaceInfo, "%s: %s",
                        szIpInterface, szIpLabel);

            sprintf( szText,
                     "%s - %u%%\r"
                     "%s\r"
                     "%s"
                     "%s"
                     "%s",
                     szProfileName, pcd->ulSignalPercent,
                     pszStatus,
                     szSSIDInfo,
                     szEncryption,
                     szIpInterfaceInfo);
            }
         break;
      }

#ifdef DEBUG_DRIVER
   // append some debug data
   sprintf( &szText[ strlen( szText)],
            "\rdebug: %s\r",
            pcd->pd.szDriverName);
#endif

   // remove last CR if lst line empty
   p = &szText[ strlen( szText) - 1];
   if (*p == '\r')
      *p = 0;

   // check buffer
   if (strlen( szText) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   _strncpy_s( pszBuffer, szText, ulBuflen - 1 );

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

// worker thread: rebuild the cached tooltip text

static VOID _updateTooltipCache( PCLIENTDATA pcd)
{
         CHAR           szText[ sizeof( pcd->szTooltip)];

if (_buildTooltipText( pcd, szText, sizeof( szText)) != NO_ERROR)
   return;
if (DosRequestMutexSem( pcd->hmtxTooltip, SEM_INDEFINITE_WAIT) == NO_ERROR)
   {
   _strncpy_s( pcd->szTooltip, szText, sizeof( pcd->szTooltip) - 1);
   DosReleaseMutexSem( pcd->hmtxTooltip);
   }
return;
}

// --------------------------------------------------------------------------

// 2026: give a tooltip / bubble help window the system default font.  The text
// is built by XWLAN, but the window that shows it is not ours (XCenter's tooltip,
// the toolkit bubble help of wlanstat), and nothing set its font.  The default font
// is stored by PM in OS2.INI (application PM_SystemFonts, key DefaultFont).

#define SYSFONT_APPNAME   "PM_SystemFonts"
#define SYSFONT_KEYNAME   "DefaultFont"
#define SYSFONT_FALLBACK  "9.WarpSans"

VOID ClientSetDefaultFont( HWND hwnd)
{
         CHAR           szFont[ 80];

if (!hwnd)
   return;
memset( szFont, 0, sizeof( szFont));
if (!PrfQueryProfileString( HINI_USER, SYSFONT_APPNAME, SYSFONT_KEYNAME, NULL, szFont, sizeof( szFont) - 1))
   strcpy( szFont, SYSFONT_FALLBACK);
if (!szFont[ 0])
   strcpy( szFont, SYSFONT_FALLBACK);
WinSetPresParam( hwnd, PP_FONTNAMESIZE, strlen( szFont) + 1, szFont);
return;
}

// --------------------------------------------------------------------------

// PM thread: copy of the text last built by the worker thread

APIRET ClientDetermineTooltipText( PCLIENTDATA pcd, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;

do
   {
   if ((!pcd) || (!pszBuffer) || (!ulBuflen))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   *pszBuffer = 0;
   if (!pcd->hmtxTooltip)
      break;

   // never blocks for long: the worker holds it only for a copy
   rc = DosRequestMutexSem( pcd->hmtxTooltip, 1000);
   if (rc != NO_ERROR)
      break;
   if (strlen( pcd->szTooltip) + 1 > ulBuflen)
      rc = ERROR_BUFFER_OVERFLOW;
   else
      _strncpy_s( pszBuffer, pcd->szTooltip, ulBuflen - 1);
   DosReleaseMutexSem( pcd->hmtxTooltip);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET ClientLoadInfFile( PSZ pszInfFile, PSZ pszTopic)
{
         APIRET         rc = NO_ERROR;
         STARTDATA      stdata;
         CHAR           szParms[2 *  _MAX_PATH];
         ULONG          ulSession;
         PID            pid;

do
   {
   // check parms
   if ((!pszInfFile) ||
       (!*pszInfFile))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // use defualt topic if none specified
   if ((!pszTopic) || (!*pszTopic))
      pszTopic = WLAN_INFTOPIC;

   // launch INF viewer - ignore error
   _strncpy_s( szParms, pszInfFile, sizeof(szParms) - 1 );
   sprintf( &szParms[ strlen( szParms)], " \"%s\"", pszTopic);
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length    = sizeof( stdata);
   stdata.PgmName   = "VIEW.EXE";
   stdata.PgmInputs = szParms;

   rc = DosStartSession( &stdata, &ulSession, &pid);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

ULONG ClientGetIpInferfaceForDriver( PSZ pszDriverName, HFILE hfileDriver,
                                     PBOOL pfFromDriver)
{
         ULONG          ulIpInterface = 7;
         APIRET         rc = NO_ERROR;
         CHAR           szIniKey[ 64];
         CHAR           szIniValue[ 10];
do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      break;

   // we get bindings from os2.ini since V2.0
   // so always pretend we got the binding from the driver
   //    see also _queryAvailableDrivers()
   if (pfFromDriver)
      *pfFromDriver = TRUE;

   // query binding from that repository
   ulIpInterface = QueryBinding( pszDriverName, hfileDriver);

   } while (FALSE);



DPRINTF_IPCONFIG("%s(%d) ulIpInterface from os2.ini=%lu", __FILE__, __LINE__, ulIpInterface);
return ulIpInterface;
}

// --------------------------------------------------------------------------

MRESULT ClientProcessManipulationRequest( PCLIENTDATA pcd, MPARAM mp, BOOL fDrop)
{
         PDRAGINFO      pdi = PVOIDFROMMP( mp);
         ULONG          i;
         PDRAGITEM      pdt = NULL;
         USHORT         usOperation = DOR_NEVERDROP;
         CHAR           szSourceName[ _MAX_PATH];

do
   {

   // access shared info data
   if (!DrgAccessDraginfo( pdi))
      break;

   // we only accept a single item
   if (pdi->cditem != 1)
      break;

   // we only accept a default operation
   // no copy, create shadow, move, create etc
   // (any key combinations pressed...)
   switch (pdi->usOperation)
      {
      case DO_DEFAULT:
         usOperation = DOR_DROP;
         break;

      case DO_COPY:
         usOperation = DOR_DROP;
         break;

      default:
         usOperation = DOR_NEVERDROP;
         break;
      }
   if (usOperation == DOR_NEVERDROP)
      break;

   // access shared item data
   pdt = DrgQueryDragitemPtr( pdi, 0);
   if (!pdt)
      break;

   // ask for data source
   memset( szSourceName, 0, sizeof( szSourceName));
   if (!DrgQueryStrName( pdt->hstrContainerName, sizeof( szSourceName), szSourceName))
      break;
   if (!DrgQueryStrName( pdt->hstrSourceName,
                         sizeof( szSourceName) - strlen( szSourceName),
                         &szSourceName[ strlen( szSourceName)]))
      break;

   // accept only directories
   if (!WtkIsDirectory( szSourceName))
      {
      usOperation = DOR_NEVERDROP;
      break;
      }

   // perform drop action
   if (fDrop)
      WinPostMsg( pcd->hwnd, WM_USER_PERFORMDOPACTION, MPFROMP( strdup( szSourceName)), 0);

   } while (FALSE);


// cleanup
DrgFreeDraginfo( pdi);
if (fDrop)
   return (MRESULT) 0;
else
   return (MRESULT) (MPFROM2SHORT( usOperation, DO_COPY));
}

// --------------------------------------------------------------------------

BOOL ClientDetermineNewBitmapSet( PCLIENTDATA pcd, PSZ pszSource,
                                  PSTATUSBITMAPFILELIST psbflCurrent,
                                  PSTATUSBITMAPFILELIST psbflNew)
{
         BOOL           fResult = FALSE;
         ULONG          ulResult = DID_CANCEL;
         ULONG          i;

         PSZ           *ppszFile;

do
   {
   if ((!pcd)       ||
       (!pszSource) ||
       (!*pszSource)||
       (!psbflNew))
      break;

   // check for bitmaps
   if (!IsStatusBitmapInFolder( pszSource))
      {
               CHAR           szString[ 256];
               CHAR           szPrompt[ 256 + _MAX_PATH];

      LOADSTRING( pcd->hmodResource, IDSTR_PROMPTNOSTATUSBITMAPS, szString);
      sprintf( szPrompt, szString, pszSource);
      WinMessageBox( HWND_DESKTOP, pcd->hwnd, szPrompt, __PROGNAME__,
                     IDPNL_MAIN, MB_ERROR | MB_MOVEABLE | MB_CANCEL);
      break;
      }

   // launch dialog
   ulResult = LaunchStatusBitmapsDialog( pcd->hwnd, pcd->hmodResource,
                                         pcd->hptrSysIcon, pcd->szHelpLibrary,
                                         psbflCurrent, pszSource, psbflNew);

   // done
   fResult = TRUE;
   } while (FALSE);

return fResult;
}


// --------------------------------------------------------------------------

BOOL ClientPerformManipulationAction( PCLIENTDATA pcd, PSZ pszSource)
{
         BOOL           fResult = FALSE;
         STATUSBITMAPFILELIST sbflNew;

do
   {
   if (!pcd)
      break;

   // determine new set by user interaction
   if (!ClientDetermineNewBitmapSet( pcd, pszSource, &pcd->pd.sbfl, &sbflNew))
      break;

   // update status bitmaps
   _changeDisplayBitmaps( pcd->hwnd, pcd, &sbflNew);

   // done
   fResult = TRUE;

   } while (FALSE);

xPmPrintf( "%s <-\n", __FUNCTION__);
return fResult;
}

// --------------------------------------------------------------------------

VOID ClientMergeDhcpProperties( PPROFILEDATA pprf, PPROPERTIESDATA pprop)
{
do
   {
   // check parms
   if ((!pprf) || (!pprop))
      break;

   // copy DHCP related properties values to profile
   pprf->dhcpcfg.fEnableConfigure     = pprop->fEnableConfigure;
   pprf->dhcpcfg.fResetClientDb       = pprop->fResetClientDb;
   pprf->dhcpcfg.fEnableLog           = pprop->fEnableLog;
   pprf->dhcpcfg.fDhclientBeepEnable  = pprop->fDhclientBeepEnable;
   pprf->dhcpcfg.fDhIfOverride        = pprop->fDhIfOverride;
   pprf->dhcpcfg.ulDhIfOverrideNr     = pprop->ulDhIfOverrideNr;
   pprf->dhcpcfg.ulNumLogfiles        = pprop->ulNumLogfiles;
   pprf->dhcpcfg.ulLogfileSizeKb      = pprop->ulLogfileSizeKb;
   pprf->dhcpcfg.fResetLog            = pprop->fResetLog;
   _strncpy_s( pprf->dhcpcfg.szLogfile,       pprop->szLogfile, sizeof(pprf->dhcpcfg.szLogfile) - 1 );

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

// 2026: worker thread implementation (see the comment at the top)

static BOOL _postWorker( PCLIENTDATA pcd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
if ((!pcd) || (!pcd->hwndWorker) || (pcd->fWorkerShutdown))
   return FALSE;
return WinPostMsg( pcd->hwndWorker, msg, mp1, mp2);
}

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _workerWndProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         PCLIENTDATA    pcd = (PCLIENTDATA) WinQueryWindowPtr( hwnd, QWL_USER);

if (msg == WM_CREATE)
   {
   WinSetWindowPtr( hwnd, QWL_USER, PVOIDFROMMP( mp1));
   return (MRESULT) FALSE;
   }
if (!pcd)
   return WinDefWindowProc( hwnd, msg, mp1, mp2);

switch (msg)
   {

   case WM_USER_WORKER_INIT:
      if (!pcd->fWorkerShutdown)
         _workerInitialize( pcd, LONGFROMMP( mp1));
      break;

   case WM_TIMER:
      switch (LONGFROMMP( mp1))
         {
         case TIMERID_CHECKWLANSTRENGTH:
         case TIMERID_CHECKPROFILE:
         case TIMERID_DISABLERADIO:
         case TIMERID_SCAN:
            if (pcd->fWorkerShutdown)
               return (MRESULT) 0;
            ClientExecuteTimer( pcd->hwnd, pcd, LONGFROMMP( mp1));
            break;

         default:
            return WinDefWindowProc( hwnd, msg, mp1, mp2);
         }
      break;

   case WM_COMMAND:
      if (!pcd->fWorkerShutdown)
         _workerCommand( pcd->hwnd, pcd, LONGFROMMP( mp1), (PSZ) PVOIDFROMMP( mp2));
      if (mp2)
         free( PVOIDFROMMP( mp2));
      break;

   case WM_USER_WORKER_MOUSE:
      if (!pcd->fWorkerShutdown)
         _workerMouseAction( pcd->hwnd, pcd, LONGFROMMP( mp1), SHORT1FROMMP( mp2));
      break;

   case WM_USER_WORKER_PROPERTIES:
      if (!pcd->fWorkerShutdown)
         _launchPropertiesNotebook( pcd->hwnd, pcd);
      break;

   case WM_USER_WORKER_SHUTDOWN:
      pcd->fWorkerShutdown = TRUE;
      _workerShutdown( pcd);
      // ends the message loop of _workerThread(); inside a modal dialog
      // loop it first ends that dialog
      WinPostMsg( hwnd, WM_QUIT, 0, 0);
      return (MRESULT) 0;

   default:
      return WinDefWindowProc( hwnd, msg, mp1, mp2);
   }

// whatever was done may have changed what the tooltip shows
if (!pcd->fWorkerShutdown)
   {
   _updateTooltipCache( pcd);
   WinPostMsg( pcd->hwnd, WM_USER_CLIENT_UPDATE, MPFROMLONG( CLIENT_UPDATE_TOOLTIP), 0);
   }
return (MRESULT) 0;
}

// --------------------------------------------------------------------------

static VOID _Optlink _workerThread( PVOID pvParm)
{
         PCLIENTDATA    pcd = (PCLIENTDATA) pvParm;
         HAB            hab;
         HMQ            hmq = NULLHANDLE;
         HWND           hwnd = NULLHANDLE;
         QMSG           qmsg;

hab = WinInitialize( 0);
if (hab)
   hmq = WinCreateMsgQueue( hab, 0);
if (hmq)
   {
   // no WM_QUIT on system shutdown: the client window ends this thread
   WinCancelShutdown( hmq, TRUE);
   if (WinRegisterClass( hab, WORKER_CLASS, _workerWndProc, 0, sizeof( PVOID)))
      hwnd = WinCreateWindow( HWND_OBJECT, WORKER_CLASS, NULL, 0,
                              0, 0, 0, 0, NULLHANDLE, HWND_TOP, 0, pcd, NULL);
   }

pcd->habWorker  = hab;
pcd->hmqWorker  = hmq;
pcd->hwndWorker = hwnd;
DosPostEventSem( pcd->hevWorkerReady);

if (hwnd)
   {
   while (WinGetMsg( hab, &qmsg, NULLHANDLE, 0, 0))
      WinDispatchMsg( hab, &qmsg);
   pcd->hwndWorker = NULLHANDLE;
   WinDestroyWindow( hwnd);
   }

if (hmq)
   WinDestroyMsgQueue( hmq);
if (hab)
   WinTerminate( hab);
pcd->hmqWorker = NULLHANDLE;
pcd->habWorker = NULLHANDLE;

DosPostEventSem( pcd->hevWorkerDone);
return;
}

// --------------------------------------------------------------------------

static APIRET _startWorker( PCLIENTDATA pcd)
{
         APIRET         rc = NO_ERROR;
         int            tid;

do
   {
   rc = DosCreateEventSem( NULL, &pcd->hevWorkerReady, 0, FALSE);
   if (rc != NO_ERROR)
      break;
   rc = DosCreateEventSem( NULL, &pcd->hevWorkerDone, 0, FALSE);
   if (rc != NO_ERROR)
      break;
   rc = DosCreateMutexSem( NULL, &pcd->hmtxTooltip, 0, FALSE);
   if (rc != NO_ERROR)
      break;

   // _beginthread, not DosCreateThread: the thread uses the C runtime
   // (see printf.c)
   tid = _beginthread( &_workerThread, NULL, WORKER_STACKSIZE, pcd);
   if (tid == -1)
      {
      rc = ERROR_MAX_THRDS_REACHED;
      break;
      }
   pcd->tidWorker = (TID) tid;

   // the worker only creates its queue and object window before posting
   rc = DosWaitEventSem( pcd->hevWorkerReady, WORKER_START_TIMEOUT);
   if (rc != NO_ERROR)
      break;
   if (!pcd->hwndWorker)
      rc = ERROR_INVALID_HANDLE;

   } while (FALSE);

if (rc != NO_ERROR)
   DPRINTF( "XWLAN: worker thread not started, rc=%u", rc);
return rc;
}

// --------------------------------------------------------------------------

// PM thread: WM_USER_CLIENT_UPDATE of the client window

VOID ClientProcessUpdate( HWND hwnd, PCLIENTDATA pcd, ULONG ulFlags)
{
if (!pcd)
   return;

// order as in the former ClientLaunchPropertiesNotebook(): size, then set
if (ulFlags & CLIENT_UPDATE_SIZE)
   _changeDisplaySize( hwnd, pcd, pcd->pd.ulBitmapStyle);
if (ulFlags & CLIENT_UPDATE_BITMAPS)
   _changeDisplayBitmaps( hwnd, pcd, &pcd->pd.sbfl);
if (ulFlags & CLIENT_UPDATE_REDRAW)
   WinInvalidateRect( hwnd, NULL, TRUE);
return;
}
