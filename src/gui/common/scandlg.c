/*****************Module Header *******************************
*
* Module Name: scandlg.c
*
* Wireless LAN Monitor GUI library scan dialog module
*
* Copyright (c) WLan Project 2003
*
* $Id: scandlg.c,v 1.26 2008-01-01 22:48:04 cla Exp $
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

#define __MODULE__ __APPNAME__ " Scan"    // macros
#include "macros.h"

// define max buf for MAC address literal
#define BUFLEN_MACADDRESS ((2 * WLAN_BSSID_MAXLEN) + 1)

// limit for list of profiles for one network
#define MAXLEN_PROFILELIST 128

// definitions and vars for special INI access
#define INI_APPNAME_NETWORKS "Wireless LAN Monitor:Networks"
static   PSZ            pszIniAppNameNetworks = INI_APPNAME_NETWORKS;

// #definitions for INI settings
#define INI_KEYNAME_SCANNETWORKFILTER  "ScanNetworkFilter"
#define INI_KEYNAME_SCANREFRESH        "ScanRefresh"

// #definitions for refresh timer
#define REFRESHTIMER_ID             0x400
#define REFRESHTIMER_DEFAULTTIMEOUT 1
#define START_REFRESHTIMER WinStartTimer( CURRENTHAB, hwnd, REFRESHTIMER_ID, ulRefreshPeriod * 1000)
#define STOP_REFRESHTIMER WinStopTimer( CURRENTHAB, hwnd, REFRESHTIMER_ID)

// definitions for the filter combobox
#define NETWORKFILTER_SHOWALL      0
#define NETWORKFILTER_SHOWPUBLIC   1
#define NETWORKFILTER_SHOWPRIVATE  2

typedef struct _SSIDRECORDCORE
   {
         RECORDCORE     rec;

         // pointer area
         HPOINTER       hptrType;
         PSZ            pszDisplaySSID;
         PSZ            pszProfileList;
         PSZ            pszProtected;
         PSZ            pszSignal;
         PSZ            pszChannel;
         PSZ            pszMacAddress;

         // data area
         CHAR           szDisplaySSID[ WLAN_SSID_MAXLEN + 32];
         CHAR           szProtected[ 64];
         CHAR           szSignal[ 16];
         CHAR           szChannel[ 16];
         CHAR           szMacAddress[ BUFLEN_MACADDRESS];
         CHAR           szProfileList[ MAXLEN_PROFILELIST];
         ULONG          ulProfileCount;

         // data area
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 6];
         BOOL           fProtected;
         BOOL           fCurrentNetwork;
         BOOL           fProfileAvailable;

   } SSIDRECORDCORE, *PSSIDRECORDCORE;

#define CNR_COLUMNS_COUNT 7

// container related vars
static   CHAR           aszDetailsTitle[ CNR_COLUMNS_COUNT][ 256];
static   CHAR           szItemHiddenNetwork[ 64];
static   CHAR           szItemPublicNetwork[ 64];
static   CHAR           szItemPrivateNetwork[ 64];

static   PSZ            apszNetworkTypes[] = { "11 MBit 5Ghz",     /* WLAN_NETWORKTYPE_80211A_11MBIT */
                                               "11 MBit 2.4Ghz",   /* WLAN_NETWORKTYPE_80211B_11MBIT */
                                               "54 MBit 5Ghz",     /* WLAN_NETWORKTYPE_80211A_54MBIT */
                                               "54 MBit 2.4Ghz ",  /* WLAN_NETWORKTYPE_80211G_54MBIT */
                                               "<unknown>"};

static   HPOINTER       hptr80211a_11mbit = NULLHANDLE;
static   HPOINTER       hptr80211b_11mbit = NULLHANDLE;
static   HPOINTER       hptr80211a_54mbit = NULLHANDLE;
static   HPOINTER       hptr80211g_54mbit = NULLHANDLE;

#define MAX_NETWORKTYPES (sizeof( apszNetworkTypes) / sizeof( PSZ))

// global var for timeout
static   ULONG          ulRefreshPeriod = REFRESHTIMER_DEFAULTTIMEOUT;

// --------------------------------------------------------------------------

static VOID _setupProfileListbox( HWND hwnd, ULONG ulListboxId, PSCANDLGDATA psdd)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PSCANPRFITEM   pspi;

do
   {
   if ((!psdd) ||
       (!psdd->paspi))
      break;

   // select profiles matching the SSID
   for (i = 0, pspi = psdd->paspi;
        i < psdd->ulProfileItemCount;
        i++, pspi++)
      {
      if ((!strcmp( psdd->szSSID, pspi->szSSID)) &&
          (psdd->fProtected == pspi->fProtected))
         INSERTITEM( hwnd, ulListboxId, pspi->szProfileName);
      }

   } while (FALSE);

// select top item
SETSELECTION( hwnd, ulListboxId, QUERYTOPITEM( hwnd, ulListboxId));
return;
}

// --------------------------------------------------------------------------

static APIRET _getAscMacAddressLiteral( PCHAR pchMacAddress, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         CHAR           szMacAddress[ BUFLEN_MACADDRESS];

do
   {
   // check parms
   if (!pszBuffer)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // determine mac addess
   sprintf( szMacAddress, "%02X%02X%02X%02X%02X%02X",
            *(pchMacAddress + 0),
            *(pchMacAddress + 1),
            *(pchMacAddress + 2),
            *(pchMacAddress + 3),
            *(pchMacAddress + 4),
            *(pchMacAddress + 5));

   // check buflen
   if (strlen( szMacAddress) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szMacAddress);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static BOOL _isSelectedNetworkConnectable( HWND hwnd, ULONG ulCnrId)
{
         BOOL           fResult = FALSE;
         PSSIDRECORDCORE psrec;
do
   {
   // query selected record and hand over SSID
   psrec = WinSendDlgItemMsg( hwnd, ulCnrId,
                              CM_QUERYRECORDEMPHASIS,
                              MPFROMLONG( CMA_FIRST),
                              MPFROMLONG( CRA_SELECTED));
   if (!psrec)
      break;

   // check protection
   if (psrec->fCurrentNetwork)
      break;

   // selectable only if a profile is available
   if (psrec->fProtected)
      fResult = psrec->fProfileAvailable;
   else
      fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static PSSIDRECORDCORE _getSelectedNetwork( HWND hwnd, ULONG ulCnrId, PULONG pulAction)
{
         PSSIDRECORDCORE psrec = NULL;

do
   {
   // initialize
   if (pulAction)
      *pulAction = SCAN_ACTION_CONNECT_NONE;

   // query selected record and hand over SSID
   psrec = WinSendDlgItemMsg( hwnd, ulCnrId,
                              CM_QUERYRECORDEMPHASIS,
                              MPFROMLONG( CMA_FIRST),
                              MPFROMLONG( CRA_SELECTED));
   if (!psrec)
      break;

   // check if a network or profile has to be selected
   if (pulAction)
      {
      if (psrec->fProfileAvailable)
         *pulAction = SCAN_ACTION_CONNECT_PROFILE;
      else
         *pulAction = SCAN_ACTION_CONNECT_HOTSPOT;
      }

   } while (FALSE);

return psrec;
}

// --------------------------------------------------------------------------

static BOOL APIENTRY _filterContainer( PSSIDRECORDCORE psrec, ULONG ulNetworkType)
{
         BOOL           fShowItem = FALSE;

switch (ulNetworkType)
   {
   default:
   case NETWORKFILTER_SHOWALL:
      fShowItem = TRUE;
      break;

   case NETWORKFILTER_SHOWPUBLIC:
      fShowItem = !psrec->fProtected;
      break;

   case NETWORKFILTER_SHOWPRIVATE:
      fShowItem = psrec->fProtected;
      break;

   }

return fShowItem;
}

// --------------------------------------------------------------------------

static VOID _deinitializeContainer( HWND hwnd, HMODULE hmodResource, ULONG ulCnrId)
{

         PSSIDRECORDCORE psrec;

// query first record
psrec = (PSSIDRECORDCORE) WinSendDlgItemMsg( hwnd, ulCnrId,
                                             CM_QUERYRECORD, 0,
                                             MPFROM2SHORT( CMA_FIRST, CMA_ITEMORDER));
// remove all records from the container
WinSendDlgItemMsg( hwnd, ulCnrId, CM_REMOVERECORD, 0, MPFROM2SHORT( 0, CMA_FREE));

// remove details field info
WinSendDlgItemMsg( hwnd, ulCnrId, CM_REMOVEDETAILFIELDINFO, 0, MPFROM2SHORT( 0, CMA_FREE));

return;
}

// --------------------------------------------------------------------------

static BOOL _refreshContainer( HWND hwnd, HFILE hfileDriver, ULONG ulCnrId)

{
         PSCANDLGDATA   psdd = WinQueryWindowPtr( hwnd, QWL_USER);

         BOOL           fResult = FALSE;
         APIRET         rc;
         HWND           hwndCnr = WinWindowFromID( hwnd, ulCnrId);
         ULONG          i,j;

         ULONG          ulItems;
         ULONG          ulBufferSize;

         ULONG          ulNetworkFilter;
         BOOL           fShowItem;

         CHAR           szMacAddressLastSelected[ BUFLEN_MACADDRESS];
         ULONG          ulAction;
         BOOL           fResetSelection = FALSE;
         PSSIDRECORDCORE psrecSelected = NULL;

         PSSIDRECORDCORE psrec;
         PRECORDCORE    prec;
         RECORDINSERT   recinsert;

         PSCANINFOLIST  psil = NULL;
         PSCANINFO      psi;
         ULONG          ulSignalPercent;
         PSZ            pszNetworkType;

         SSIDDATA       sid;
         CHAR           szMacAddress[ BUFLEN_MACADDRESS];

         PSCANPRFITEM   pspi;

         ULONG          ulProfileListLen;
				 
				 SHORT					ScrollPosition;
				 HWND						hwndVertScroll;

do
   {
   // check parms
   if (!hwndCnr)
      break;

   // determine last seleced network
   psrec = _getSelectedNetwork( hwnd, ulCnrId, NULL);
   if (psrec)
      {
      fResetSelection = TRUE;
      strcpy( szMacAddressLastSelected, psrec->szMacAddress);
      }

   // 20150919 AB ticket #28 get scroll position
	 hwndVertScroll = WinWindowFromID(hwndCnr,CID_VSCROLL); 
	 // save old vertical scroll position
	 ScrollPosition = SHORT1FROMMR(WinSendMsg(hwndVertScroll,SBM_QUERYPOS,MPVOID,MPVOID));

	 // remove all items
   WinSendDlgItemMsg( hwnd, ulCnrId, CM_REMOVERECORD, 0, MPFROM2SHORT( 0, CMA_FREE));

   // determine number of items
   rc = WLanScan( hfileDriver, NULL, &ulItems);
   if (rc != NO_ERROR)
      break;

   // get currently connected network
   rc = WLanGetSSIDInfo( hfileDriver, &sid );
   if (rc != NO_ERROR)
      break;
   _getAscMacAddressLiteral( sid.achCurrentBSSID, szMacAddress, sizeof( szMacAddress));

   // get memory
   ulBufferSize  = WLAN_INFOLIST_SIZE( ulItems);
   psil = malloc( ulBufferSize);
   if (!psil)
      break;
   memset( psil, 0, ulBufferSize);

   // get item list
   rc = WLanScan( hfileDriver, psil, &ulItems);
   if (rc != NO_ERROR)
      break;

   // get memory for container records
   prec = (PRECORDCORE) WinSendMsg( hwndCnr,
                                    CM_ALLOCRECORD,
                                    MPFROMLONG( RECORD_EXTRAMEMORY( SSIDRECORDCORE)),
                                    MPFROMLONG( ulItems));

   // determine current network filter
   ulNetworkFilter = QUERYSELECTION( hwnd, IDCBX_NETSELECT, LIT_FIRST);

   // setup record data
   for (i = 0, psrec = (PSSIDRECORDCORE) prec, psi = psil->asi;
        i < ulItems;
        i++, psrec = (PSSIDRECORDCORE) psrec->rec.preccNextRecord, psi++)
      {
      // everything readonly
      psrec->rec.flRecordAttr      = CRA_RECORDREADONLY;

      // calculate signal in percent
      ulSignalPercent = psi->ulQuality * 100 / WLAN_QUAL_MAXLEVEL;

      // provide the data
      switch ( psi->ulNetworkType)
         {
         case WLAN_NETWORKTYPE_80211A_11MBIT: psrec->hptrType = hptr80211a_11mbit; break;
         case WLAN_NETWORKTYPE_80211B_11MBIT: psrec->hptrType = hptr80211b_11mbit; break;
         case WLAN_NETWORKTYPE_80211A_54MBIT: psrec->hptrType = hptr80211a_54mbit; break;
         case WLAN_NETWORKTYPE_80211G_54MBIT: psrec->hptrType = hptr80211g_54mbit; break;
         }

      // fill display fields
      psrec->pszDisplaySSID  = psrec->szDisplaySSID; strcpy( psrec->szDisplaySSID, psi->szSSID);
      psrec->pszProtected    = psrec->szProtected;   strcpy( psrec->szProtected, (psi->fPrivacy) ?
                                                             szItemPrivateNetwork : szItemPublicNetwork);
      psrec->pszSignal       = psrec->szSignal;      sprintf( psrec->szSignal, "%u%%", ulSignalPercent);
      psrec->pszChannel      = psrec->szChannel;     sprintf( psrec->szChannel, "%u", psi->ulChannel);
      psrec->pszProfileList  = psrec->szProfileList;
      psrec->pszMacAddress   = psrec->szMacAddress;
      _getAscMacAddressLiteral( psi->achBSSID, psrec->szMacAddress, sizeof( psrec->szMacAddress));

      // get data fields
      strcpy( psrec->szSSID, psi->szSSID);
      psrec->fProtected = (psi->fPrivacy != 0);
      psrec->fCurrentNetwork = ((sid.szSSID[ 0]) && (!strcmp( psrec->szSSID, sid.szSSID)));

      // if none is given check if there is a cached network name
      if (!strlen( psrec->szSSID))
         {
         // let's check if we once had a connection to
         // this access point of this network

         // don't use READINITSTRING here, as we need to use
         // a different application name
         if (QueryInitDataSize( pszIniAppNameNetworks, psrec->szMacAddress))
            {
            // read cached SSID
            ReadInitString( pszIniAppNameNetworks, psrec->szMacAddress,
                            psrec->szSSID, sizeof( psrec->szSSID));
            }
         }

      // check if a profile is available for this network
      if (strlen( psrec->szSSID))
         {
         psrec->fProfileAvailable = FALSE;
         for (j = 0, pspi = psdd->paspi, psrec->ulProfileCount = 0;
              j < psdd->ulProfileItemCount;
              j++, pspi++)
            {
            if ((!strcmp( psrec->szSSID, pspi->szSSID)) &&
                (psrec->fProtected == pspi->fProtected))
               {
               psrec->fProfileAvailable = TRUE;
               ulProfileListLen = strlen( psrec->szProfileList);
               if (ulProfileListLen + strlen( pspi->szProfileName) + 3 <= sizeof( psrec->szProfileList))
                  {
                  sprintf( &psrec->szProfileList[ ulProfileListLen],
                           "\r\n%s", pspi->szProfileName);
                  }
               psrec->ulProfileCount++;
               }
            }

         // remove first CRLF
         if (psrec->szProfileList[ 0] < 0x32)
            strcpy( &psrec->szProfileList[ 0 ], &psrec->szProfileList[ 2]);
         else
            strcpy( psrec->szProfileList, "-");
         }

      // mark SSID if we are connected to it
      if (psrec->fCurrentNetwork)
         {
         if (!strcmp( psrec->pszMacAddress, szMacAddress))
            strcat( psrec->pszDisplaySSID, "  (*)");
         else
            strcat( psrec->pszDisplaySSID, "  <*>");
         }

      // use cached SSID if found
      if ((!strlen( psrec->szDisplaySSID)) && (strlen( psrec->szSSID)))
         sprintf( psrec->pszDisplaySSID, "(%s)", psrec->szSSID);

      // if everything fails, say it is hidden
      if (!strlen( psrec->pszDisplaySSID))
         strcpy( psrec->pszDisplaySSID, szItemHiddenNetwork);

      // check if item should be shown
      // if nbot, filter it right away
      if (!_filterContainer( psrec, ulNetworkFilter))
         psrec->rec.flRecordAttr |=  CRA_FILTERED;

      // check if this was the item last selected
      if (fResetSelection)
         {
         if (!strcmp( psrec->szMacAddress, szMacAddressLastSelected))
            psrecSelected = psrec;
         }

      } // for (i = 0, pbrec = (PBMPRECORDCORE) prec, pszBitmapFile = (PSZ)psbfl; ...

   // pass record to container
   recinsert.cb                 = sizeof( RECORDINSERT);
   recinsert.pRecordOrder       = (PVOID) CMA_END;
   recinsert.pRecordParent      = NULL;
   recinsert.fInvalidateRecord  = TRUE;
   recinsert.zOrder             = CMA_TOP;
   recinsert.cRecordsInsert     = ulItems;
   if (!WinSendMsg( hwndCnr,
                    CM_INSERTRECORD,
                    MPFROMP( prec),
                    MPFROMP( &recinsert)))
      break;

	 // 20150919 AB ticket #28 restore old vertical scroll position
	 WinSendDlgItemMsg( hwnd, ulCnrId,
                         CM_SCROLLWINDOW,
                         MPFROMSHORT( CMA_VERTICAL ),
                         MPFROMSHORT( ScrollPosition ));

   // select item selected before
   if ((fResetSelection) && (psrecSelected))
      WinSendDlgItemMsg( hwnd, ulCnrId,
                         CM_SETRECORDEMPHASIS,
                         MPFROMP( psrecSelected),
                         MPFROM2SHORT( TRUE, CRA_SELECTED));

	 } while (FALSE);

// cleanup
if (psil) free( psil);
return fResult;
}

// --------------------------------------------------------------------------

static BOOL _initializeContainer( HWND hwnd, HMODULE hmodResource, ULONG ulCnrId)
{
         BOOL           fResult = FALSE;
         APIRET         rc;
         HWND           hwndCnr = WinWindowFromID( hwnd, ulCnrId);
         HPS            hps     = NULLHANDLE;
         ULONG          i;


         PSZ            pszBitmapFile;
         PSZ            pszBitmapFileSource;

         PRECORDCORE    prec;
         PSSIDRECORDCORE psrec;

         RECORDINSERT   recinsert;
         PFIELDINFO     pfi, pfiFirst, pfiLast;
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
   _deinitializeContainer( hwnd, hmodResource, ulCnrId);

   // get presentation space
   hps = WinGetPS( hwnd);
   if (!hps)
      break;

   // load titles
   for (i = 0; i < CNR_COLUMNS_COUNT; i++)
      {
      LOADSTRING( hmodResource, IDSTR_TITLE_TYPE + i, aszDetailsTitle[ i]);
      }

   // load text for hidden networks
   LOADSTRING( hmodResource, IDSTR_ITEM_HIDDEN,  szItemHiddenNetwork);
   LOADSTRING( hmodResource, IDSTR_ITEM_PUBLIC,  szItemPublicNetwork);
   LOADSTRING( hmodResource, IDSTR_ITEM_PRIVATE, szItemPrivateNetwork);

   // load pointer
   hptr80211a_11mbit = WinLoadPointer( HWND_DESKTOP, hmodResource, IDPTR_80211A_11MBIT);
   hptr80211a_54mbit = WinLoadPointer( HWND_DESKTOP, hmodResource, IDPTR_80211A_54MBIT);
   hptr80211b_11mbit = WinLoadPointer( HWND_DESKTOP, hmodResource, IDPTR_80211B_11MBIT);
   hptr80211g_54mbit = WinLoadPointer( HWND_DESKTOP, hmodResource, IDPTR_80211G_54MBIT);

   // confiure details view
   // get memory
   if ((pfi = WinSendMsg( hwndCnr,
                          CM_ALLOCDETAILFIELDINFO,
                          MPFROMLONG( CNR_COLUMNS_COUNT),
                          0L)) == NULL)
      break;

   pfiFirst = pfi;  // keep pointer to first structure

   pfi->flData     = CFA_BITMAPORICON | CFA_CENTER | CFA_VCENTER | CFA_HORZSEPARATOR | CFA_SEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_BOTTOM | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 0];
   pfi->offStruct  = FIELDOFFSET( SSIDRECORDCORE, hptrType);
   pfi->cxWidth    = 0;

   // SSID
   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_STRING | CFA_CENTER | CFA_VCENTER | CFA_HORZSEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_BOTTOM | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 1];
   pfi->offStruct  = FIELDOFFSET( SSIDRECORDCORE, pszDisplaySSID);
   pfi->cxWidth    = 0;

   pfiLast         = pfi;

   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_STRING | CFA_CENTER | CFA_VCENTER | CFA_HORZSEPARATOR | CFA_SEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_BOTTOM | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 2];
   pfi->offStruct  = FIELDOFFSET( SSIDRECORDCORE, pszProfileList);
   pfi->cxWidth    = 0;

   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_STRING | CFA_CENTER | CFA_VCENTER | CFA_HORZSEPARATOR | CFA_SEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_BOTTOM | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 3];
   pfi->offStruct  = FIELDOFFSET( SSIDRECORDCORE, pszProtected);
   pfi->cxWidth    = 0;

   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_STRING | CFA_CENTER | CFA_VCENTER | CFA_HORZSEPARATOR | CFA_SEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_BOTTOM | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 4];
   pfi->offStruct  = FIELDOFFSET( SSIDRECORDCORE, pszSignal);
   pfi->cxWidth    = 0;

   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_STRING | CFA_CENTER | CFA_VCENTER | CFA_HORZSEPARATOR | CFA_SEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_BOTTOM | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 5];
   pfi->offStruct  = FIELDOFFSET( SSIDRECORDCORE, pszChannel);
   pfi->cxWidth    = 0;

   pfi             = pfi->pNextFieldInfo;
   pfi->flData     = CFA_STRING | CFA_CENTER | CFA_BOTTOM | CFA_HORZSEPARATOR;
   pfi->flTitle    = CFA_CENTER | CFA_BOTTOM | CFA_FITITLEREADONLY;
   pfi->pTitleData = aszDetailsTitle[ 6];
   pfi->offStruct  = FIELDOFFSET( SSIDRECORDCORE, pszMacAddress);
   pfi->cxWidth    = 0;


   // send info to container
   memset (&fii, 0, sizeof (FIELDINFOINSERT));
   fii.cb                   = sizeof (FIELDINFOINSERT);
   fii.pFieldInfoOrder      = (PFIELDINFO) CMA_END;
   fii.cFieldInfoInsert     = (SHORT) CNR_COLUMNS_COUNT;
   fii.fInvalidateFieldInfo = TRUE;

   if (WinSendMsg( hwndCnr,
                   CM_INSERTDETAILFIELDINFO,
                   MPFROMP (pfiFirst),
                   MPFROMP (&fii)) != (MRESULT) CNR_COLUMNS_COUNT)
      break;

   // get container info attributes
   if ((ULONG) WinSendMsg( hwndCnr,
                           CM_QUERYCNRINFO,
                           MPFROMP (&cnri),
                           MPFROMLONG (sizeof( CNRINFO))) != sizeof (CNRINFO))
      break;

   // set new container info attributes
   cnri.flWindowAttr      = CA_DETAILSVIEWTITLES | CV_DETAIL;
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

static BOOL _initializeComboBox( HWND hwnd, HMODULE hmodResource, ULONG ulBoxId,
                                 ULONG ulBaseItemId, ULONG ulItemCount)
{
         BOOL           fResult = FALSE;
         ULONG          i;
         CHAR           szItem[ 256];

         ULONG          ulNetworkFilter;
do
   {
   // add filter items
   for (i = 0; i < ulItemCount; i++)
      {
      LOADSTRING( hmodResource, ulBaseItemId + i, szItem);
      INSERTITEM( hwnd, ulBoxId, szItem);
      }

   // determine last filter used and activate it
   if (!READINITVALUE( INI_KEYNAME_SCANNETWORKFILTER, ulNetworkFilter))
      ulNetworkFilter = NETWORKFILTER_SHOWPUBLIC;
   SETSELECTION( hwnd, ulBoxId, ulNetworkFilter);

   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _SelectProfileDlgPageProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         BOOL           fResult;
         APIRET         rc;

         PSCANDLGDATA   psdd = WinQueryWindowPtr( hwnd, QWL_USER);

switch (msg)
   {

   case WM_INITDLG:
      {
               PSZ            pszName;
               CHAR           szHelpTitle[ 64];
               CHAR           szTextTitle[ 256];

      // save window data ptr
      psdd = (PSCANDLGDATA) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, psdd);

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) psdd->hptrSysIcon, 0L);

      // create help instance
      if (psdd->pszHelpLibrary)
         {
         LOADSTRING( psdd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);
         WtkCreateHelpInstance( hwnd, szHelpTitle, psdd->pszHelpLibrary);
         }

      // add SSID to text over listbox
      QUERYTEXTVALUE( hwnd, IDTXT_SELPROFILE, szTextTitle);
      sprintf( EOS( szTextTitle), " %s", psdd->szSSID);
      SETTEXTVALUE( hwnd, IDTXT_SELPROFILE, szTextTitle);

      // fill listbox
      _setupProfileListbox( hwnd, IDLBX_SELPROFILE, psdd);

      return (MRESULT) FALSE;
      }
      break; // case WM_INITDLG:


   // -------------------------------

   case WM_COMMAND:
      if (!psdd)
         break;

      switch (LONGFROMMP( mp1))
         {
         case IDPBS_OK:
            {
                     ULONG          ulItem;

            ulItem = QUERYSELECTION( hwnd, IDLBX_SELPROFILE, LIT_FIRST);
            QUERYITEMTEXT( hwnd, IDLBX_SELPROFILE, ulItem, psdd->szProfileName);
            WinDismissDlg( hwnd, DID_OK);
            }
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
      if ((SHORT1FROMMP( mp1) == IDLBX_SELPROFILE) &&
          (SHORT2FROMMP( mp1) == LN_ENTER))
        WinPostMsg( hwnd, WM_COMMAND, MPFROMLONG( IDPBS_OK), 0L);
      break; // case WM_CONTROL:

   // -------------------------------

   case WM_HELP:
      WtkDisplayHelpPanel( hwnd, IDPNL_HOSTPOT_SELPROFILE);
      return (MRESULT) 0;
      break;

   } //switch (msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}

// --------------------------------------------------------------------------

MRESULT EXPENTRY ScanDlgProc(HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         PSCANDLGDATA   psdd = WinQueryWindowPtr( hwnd, QWL_USER);
         PSSIDRECORDCORE psrec;

static   HACCEL         haccel = NULLHANDLE;
static   ULONG          ulDlgMargin;
static   ULONG          ulButtonXGap;
static   ULONG          ulButtonRowHeight = 0;
static   SIZEL          sizelOrgDialog = {0, 0};
static   SIZEL          sizelMidDialog = {0, 0};
static   SIZEL          sizelMinDialog = {0, 0};
static   SWP            swpDialogCurrent;
static   SWP            swpDialog;
static   SWP            swpSelectText;
static   SWP            swpSelectBox;
static   SWP            swpContainer;
static   SWP            swpRefreshButton;
static   SWP            swpConnectButton;
static   SWP            swpCancelButton;
static   SWP            swpHelpButton;

switch (msg)
   {

   case WM_INITDLG:
      {
               BOOL           fResult;
               HAB            hab = WinQueryAnchorBlock( hwnd);
               PSZ            pszName;
               CHAR           szHelpTitle[ 64];
               ULONG          ulRefreshPeriod;
               ULONG          ulMinDialogWidth1ButtonRow;
               ULONG          ulMinDialogWidth2ButtonRow;


      // save window data ptr
      psdd = (PSCANDLGDATA) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, psdd);

      // load acceltable
      haccel = WinLoadAccelTable( hab, psdd->hmodResource, IDDLG_SCANHOTSPOT);
      if (haccel)
         WinSetAccelTable( hab, haccel, hwnd);

      // determine minimum dialog dimensions
      WinQueryWindowPos( hwnd, &swpDialog);
      WinQueryWindowPos( WinWindowFromID( hwnd, IDTXT_NETSELECT), &swpSelectText);
      WinQueryWindowPos( WinWindowFromID( hwnd, IDCBX_NETSELECT), &swpSelectBox);
      WinQueryWindowPos( WinWindowFromID( hwnd, IDCNR_SCANLIST),  &swpContainer);
      WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_REFRESH),   &swpRefreshButton);
      WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_CONNECT),   &swpConnectButton);
      WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_CANCEL),    &swpCancelButton);
      WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_HELP),      &swpHelpButton);

      // determine some values - static
      ulDlgMargin       = swpRefreshButton.x;
      ulButtonXGap      = swpConnectButton.x - swpRefreshButton.x - swpRefreshButton.cx;
      ulButtonRowHeight = swpHelpButton.y + swpHelpButton.cy;

      // original size
      sizelOrgDialog.cx = swpDialog.cx;
      sizelOrgDialog.cy = swpDialog.cy;

      // medium width - one button row
      sizelMidDialog.cx = swpHelpButton.x + swpHelpButton.cx + ulDlgMargin;
      sizelMidDialog.cy = (sizelMidDialog.cx * swpContainer.cy / swpContainer.cx) +
                          (1.5 * ulButtonRowHeight);

      // min width - two button row
      // determine some values - temporary
      ulMinDialogWidth1ButtonRow = swpConnectButton.x + swpConnectButton.cx + ulDlgMargin;
      ulMinDialogWidth2ButtonRow = ulDlgMargin + swpCancelButton.cx +
                                   ulButtonXGap + swpHelpButton.cx + ulDlgMargin;
      sizelMinDialog.cx = MAX( ulMinDialogWidth1ButtonRow, ulMinDialogWidth2ButtonRow);
      sizelMinDialog.cy = sizelMidDialog.cy;

      // if we have a stored window position ...
      if ((psdd->ppd) && (psdd->ppd->swpScanDlg.hwnd))
         {
         // ... restore to it and save it as current ...
         psdd->ppd->swpScanDlg.hwnd              = hwnd;
         psdd->ppd->swpScanDlg.hwndInsertBehind  = HWND_TOP;
         psdd->ppd->swpScanDlg.fl               |= SWP_MOVE | SWP_SIZE | SWP_ZORDER;
         WinSetMultWindowPos( CURRENTHAB, &psdd->ppd->swpScanDlg, 1);
         memcpy( &swpDialogCurrent, &psdd->ppd->swpScanDlg, sizeof( SWP));

         // recalculate pos and size of our controls
         WinSendMsg( hwnd, WM_ADJUSTWINDOWPOS, MPFROMLONG( &swpDialogCurrent), 0);
         }
      else
         // ... else just store the newly created one
         WinQueryWindowPos( hwnd, &swpDialogCurrent);

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) psdd->hptrSysIcon, 0L);

      // create help instance
      if (psdd->pszHelpLibrary)
         {
         LOADSTRING( psdd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);
         WtkCreateHelpInstance( hwnd, szHelpTitle, psdd->pszHelpLibrary);
         }

      // disable connect button
      ENABLEWINDOW( hwnd, IDPBS_CONNECT, FALSE);

      // initialize filter combobox
      _initializeComboBox( hwnd, psdd->hmodResource, IDCBX_NETSELECT,
                           IDSTR_FILTER_NETTYPE__BASE, IDSTR_FILTER_NETTYPE__MAX);

      // initialize container
      _initializeContainer( hwnd, psdd->hmodResource, IDCNR_SCANLIST);

      // now load networks into container
      WinPostMsg( hwnd, WM_COMMAND, MPFROMLONG( IDPBS_REFRESH), 0);

      // determine last filter used and activate it
      if (!READINITVALUE( INI_KEYNAME_SCANREFRESH, ulRefreshPeriod))
         ulRefreshPeriod = REFRESHTIMER_DEFAULTTIMEOUT;
      START_REFRESHTIMER;

      return (MRESULT) FALSE;
      }
      break; // case WM_INITDLG:

   // -------------------------

   case WM_WINDOWPOSCHANGED:
      {
               SWP            swp;
               PSWP           pswp = &swp;

      // Store new pos and size here, but only if not minimized/maximized
      // otherwise these pos and size values get lost if the dialog
      // is closed in minimized/maximized/hidden state
      // NOTE:
      // - The current status flag (possibly holding
      //   a minimized/maximized/hidden bit) is stored 
      //   on WM_DESTROY instead
      // - we don't use the pointer to SWP[] in mp1, as the 
      //   fl field of the first SWP item does not contain
      //   all flags on every message

      WinQueryWindowPos( hwnd, &swp);
      if (!(swp.fl & (SWP_MINIMIZE | SWP_MAXIMIZE | SWP_HIDE)))
         memcpy( &swpDialogCurrent, &swp, sizeof( SWP));

      // resize controls if dialog size changes
      if (pswp->fl & (SWP_MINIMIZE | SWP_MAXIMIZE | SWP_HIDE | SWP_SIZE))
         {
                  BOOL           fResult = FALSE;
                  SWP            swpDialogCurrrent;
                  SWP            aswp[ 7];
                  BOOL           fMediumSize = FALSE;
                  SIZEL          sizelDiff;
   
         // don't act on zero height or width
         if ((!pswp->cx) || (!pswp->cy))
            break;
   
         // determine positions of controls to be adjusted
         WinQueryWindowPos( hwnd, &swpDialogCurrrent);
         WinQueryWindowPos( WinWindowFromID( hwnd, IDTXT_NETSELECT), &aswp[ 0]);
         WinQueryWindowPos( WinWindowFromID( hwnd, IDCBX_NETSELECT), &aswp[ 1]);
         WinQueryWindowPos( WinWindowFromID( hwnd, IDCNR_SCANLIST),  &aswp[ 2]);
         WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_REFRESH),   &aswp[ 3]);
         WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_CONNECT),   &aswp[ 4]);
         WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_CANCEL),    &aswp[ 5]);
         WinQueryWindowPos( WinWindowFromID( hwnd, IDPBS_HELP),      &aswp[ 6]);
   
         // if medium size is requested, use two button rows
         fMediumSize = (pswp->cx < sizelMidDialog.cx);
   
         // determine size difference of dialog
         sizelDiff.cx = swpDialog.cx - swpDialogCurrrent.cx;
         sizelDiff.cy = swpDialog.cy - swpDialogCurrrent.cy;
   
         // text window: move vertically and size horizontally
         aswp[ 0].x  = swpSelectText.x;
         aswp[ 0].y  = swpSelectText.y  - sizelDiff.cy;
         aswp[ 0].cx = swpSelectText.cx - sizelDiff.cx;
         aswp[ 0].cy = swpSelectText.cy;
         aswp[ 0].fl = SWP_MOVE | SWP_SIZE;
   
         // combobox: move vertically and size horizontally
         aswp[ 1].x  = swpSelectBox.x;
         aswp[ 1].y  = swpSelectBox.y  - sizelDiff.cy;
         aswp[ 1].cx = swpSelectBox.cx - sizelDiff.cx;
         aswp[ 1].cy = swpSelectBox.cy;
         aswp[ 1].fl = SWP_MOVE | SWP_SIZE;
   
         // container: size vertically and horizontally
         aswp[ 2].x  = swpContainer.x;
         aswp[ 2].y  = swpContainer.y;
         aswp[ 2].cx = swpContainer.cx  - sizelDiff.cx;
         aswp[ 2].cy = swpContainer.cy  - sizelDiff.cy;
         aswp[ 2].fl = SWP_SIZE | SWP_MOVE;
         if (fMediumSize)
            {
            aswp[ 2].y  += ulButtonRowHeight;
            aswp[ 2].cy -= ulButtonRowHeight;
            }
   
         // refresh pushbutton: move
         aswp[ 3].x  = swpRefreshButton.x;
         aswp[ 3].y  = swpRefreshButton.y;
         aswp[ 3].cx = swpRefreshButton.cx;
         aswp[ 3].cy = swpRefreshButton.cy;
         aswp[ 3].fl = SWP_MOVE;
         if (fMediumSize)
            {
            aswp[ 3].x = swpRefreshButton.x;
            aswp[ 3].y = swpRefreshButton.y + ulButtonRowHeight;
            }
   
         // connect pushbutton: move
         aswp[ 4].x  = swpConnectButton.x;
         aswp[ 4].y  = swpConnectButton.y;
         aswp[ 4].cx = swpConnectButton.cx;
         aswp[ 4].cy = swpConnectButton.cy;
         aswp[ 4].fl = SWP_MOVE;
         if (fMediumSize)
            {
            aswp[ 4].x = swpRefreshButton.x + swpRefreshButton.cx + ulButtonXGap;
            aswp[ 4].y = swpConnectButton.y + ulButtonRowHeight;
            }
   
         // cancel pushbutton: move
         aswp[ 5].x  = swpCancelButton.x;
         aswp[ 5].y  = swpCancelButton.y;
         aswp[ 5].cx = swpCancelButton.cx;
         aswp[ 5].cy = swpCancelButton.cy;
         aswp[ 5].fl = SWP_MOVE;
         if (fMediumSize)
            {
            aswp[ 5].x = swpRefreshButton.x;
            aswp[ 5].y = swpRefreshButton.y;
            }
   
         // help pushbutton: move
         aswp[ 6].x  = swpHelpButton.x;
         aswp[ 6].y  = swpHelpButton.y;
         aswp[ 6].cx = swpHelpButton.cx;
         aswp[ 6].cy = swpHelpButton.cy;
         aswp[ 6].fl = SWP_MOVE;
         if (fMediumSize)
            {
            aswp[ 6].x = swpRefreshButton.x + swpCancelButton.cx + ulButtonXGap;
            aswp[ 6].y = swpRefreshButton.y;
            }
   
         // modify control positions and size
         fResult = WinSetMultWindowPos( CURRENTHAB, aswp, sizeof( aswp) / sizeof( SWP));
         }
      }
      break;

   // -------------------------

   case WM_ADJUSTWINDOWPOS:
      {
               BOOL           fResult = FALSE;
               PSWP           pswp = PVOIDFROMMP( mp1);
               BOOL           fDontSize = FALSE;

      // make sure the window size does not shrink below the minimum
      // - disable also MOVE flag, otherwise window can be moved when
      //   sizing the window with the left or bottom size border or one of
      //   their corners
      if ((pswp) && (pswp->fl & SWP_SIZE))
         {
         if (pswp->cx < sizelMinDialog.cx) fDontSize = TRUE;
         if (pswp->cy < sizelMinDialog.cy) fDontSize = TRUE;
         if (fDontSize)
            pswp->fl &= ~(SWP_SIZE | SWP_MOVE);  
         }
      }
      break;

   // -------------------------

   case WM_CONTROL:

      switch( SHORT1FROMMP( mp1))
         {

         case IDCNR_SCANLIST:
            {
            switch (SHORT2FROMMP( mp1))
               {
               case CN_ENTER:
                  // connect to a public network, if doubleclicked
                  if (_isSelectedNetworkConnectable( hwnd, SHORT1FROMMP( mp1)))
                     WinPostMsg( hwnd, WM_COMMAND, MPFROMLONG( IDPBS_CONNECT), 0);
                  else
                     WinAlarm( HWND_DESKTOP, WA_ERROR);
                  break;

               case CN_EMPHASIS:
                  // maintain active state of connect button
                  // activate if network is public
                  ENABLEWINDOW( hwnd, IDPBS_CONNECT,
                                _isSelectedNetworkConnectable( hwnd,
                                                               SHORT1FROMMP( mp1)));
                  break;
               }
            }
            break; // case IDCNR_SCANLIST:

         // ----------------------------

         case IDCBX_NETSELECT:
            {
            switch (SHORT2FROMMP( mp1))
               {
               case LN_SELECT:
                  {
                           ULONG          ulNetworkFilter;

                  // get selection
                  ulNetworkFilter = QUERYSELECTION( hwnd, SHORT1FROMMP( mp1), LIT_FIRST);

                  // activate filtering
                  WinSendDlgItemMsg( hwnd, IDCNR_SCANLIST, CM_FILTER,
                                     MPFROMP( _filterContainer), MPFROMLONG( ulNetworkFilter));

                  // store for next launch of dialog
                  WRITEINITVALUE( INI_KEYNAME_SCANNETWORKFILTER, ulNetworkFilter);
                  }
               }
            }
            break; // case IDCBX_NETSELECT:
         }
      break; // case WM_CONTROL:

   // -------------------------

	 case WM_TIMER:
      switch (LONGFROMMP( mp1))
         {
         case REFRESHTIMER_ID:
            WinPostMsg( hwnd, WM_COMMAND, MPFROMLONG( IDPBS_REFRESH), 0);
            break;
         }
      break; // case WM_TIMER:

   // -------------------------

   case WM_COMMAND:
      {
      switch (LONGFROMMP( mp1))
         {

         case IDPBS_CANCEL:
            {
            psdd->ulAction = SCAN_ACTION_CONNECT_NONE;
            WinDismissDlg( hwnd, LONGFROMMP( mp1));
            }
            break;

         case IDPBS_CONNECT:
            {
                     PSSIDRECORDCORE psrec;
                     ULONG          i;
                     BOOL           fConnect = FALSE;
                     BOOL           fError   = FALSE;
                     PSCANPRFITEM   pspi;


            // stop timer for refreshing the network list
            STOP_REFRESHTIMER;

            // request SSID of selected entry
            psdd->ulAction = SCAN_ACTION_CONNECT_NONE;

            do
               {
               // determine selected item
               psrec = _getSelectedNetwork( hwnd, IDCNR_SCANLIST, &psdd->ulAction);
               if (!psrec)
                  {
                  fError = TRUE;
                  break;
                  }
               strcpy( psdd->szSSID, psrec->szSSID);

               switch (psdd->ulAction)
                  {
                  default:
                  case SCAN_ACTION_CONNECT_NONE:
                     fError = TRUE;
                     break;

                  case SCAN_ACTION_CONNECT_PROFILE:
                     if (psrec->ulProfileCount <= 1)
                        {
                        strcpy( psdd->szProfileName, psrec->szProfileList);
                        fConnect = TRUE;
                        }
                     else
                        {
                        // let user select
                        psdd->fProtected = psrec->fProtected;
                        fConnect = (WinDlgBox( HWND_DESKTOP, hwnd, _SelectProfileDlgPageProc,
                                               psdd->hmodResource, IDDLG_SELECTHOTSPOTPROFILE, psdd) == MBID_OK);
                        }
                     break;

                  case SCAN_ACTION_CONNECT_HOTSPOT:

                     // SSID is sufficient for this case

                     fConnect = TRUE;
                     break;
                  }

               } while (FALSE);

            // handle errors
            if (fError)
               WinAlarm( HWND_DESKTOP, WA_ERROR);

            // let's connect
            if (fConnect)
               WinDismissDlg( hwnd, LONGFROMMP( mp1));

            // restart timer for refreshing the network list
            START_REFRESHTIMER;
            }
            break;

         case IDPBS_REFRESH:
            // refresh contents
            _refreshContainer( hwnd, psdd->hfileDriver, IDCNR_SCANLIST);
            break;

         case IDPBS_HELP:
            WinPostMsg( hwnd, WM_HELP, 0, 0);
            break;

         } // switch (LONGFROMMP( mp1))

      return (MRESULT)0;
      }
      break; // case WM_COMMAND:

   // -------------------------------

   case WM_HELP:
      WtkDisplayHelpPanel( hwnd, IDPNL_HOTSPOT_SCAN);
      return (MRESULT) 0;
      break;

   // -------------------------------

   case WM_DESTROY:
      // store window position
      if (psdd->ppd)
         {
         // swpDialogCurrent holds pos and size of restore state
         // overwrite flag with current one to store
         // current minimized/maximized status
         WinQueryWindowPos( hwnd, &swpDialog);
         swpDialogCurrent.fl = swpDialog.fl;
         memcpy( &psdd->ppd->swpScanDlg, &swpDialogCurrent, sizeof( SWP));
         }

      // destroy resources
      if (psdd->pszHelpLibrary)
         WtkDestroyHelpInstance( hwnd);
      if (haccel)
         WinDestroyAccelTable( haccel);
      _deinitializeContainer( hwnd, psdd->hmodResource, IDCNR_SCANLIST);
      break;

   } // switch(msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}

// --------------------------------------------------------------------------

APIRET ScanStoreNetworkInformation( HFILE hfileDriver)
{
         APIRET         rc = NO_ERROR;
         SSIDDATA       sid;
         CHAR           szMacAddress[ BUFLEN_MACADDRESS];

do
   {
   // give up some timeslices, so that
   /// the driver can build up the connection
   DosSleep( 300);

   // get connection info
   rc = WLanGetSSIDInfo( hfileDriver, &sid);
   if (rc != NO_ERROR)
      break;
   if (!strlen( sid.szSSID))
      break;

   // a connection must be established
   if (sid.usStatus != WLAN_STATUS_CONNECTEDESS)
      break;

   // determine literal of MAC address
   rc = _getAscMacAddressLiteral( sid.achCurrentBSSID, szMacAddress, sizeof( szMacAddress));
   if (rc != NO_ERROR)
      break;

    // don't use WRITEINITSTRING here, as we need to use
    // a different application name
    WriteInitString( pszIniAppNameNetworks, szMacAddress, sid.szSSID);

   } while (FALSE);

return rc;
}
   
// --------------------------------------------------------------------------

ULONG LaunchScanDialog( HWND hwndOwner, PSCANDLGDATA psdd)
{
         ULONG          ulResult = DID_CANCEL;

do
   {
   if (!psdd)
      break;

   ulResult = WinDlgBox( HWND_DESKTOP, hwndOwner, ScanDlgProc, 
                         psdd->hmodResource, IDDLG_SCANHOTSPOT, psdd);

   } while (FALSE);

return ulResult;
}
