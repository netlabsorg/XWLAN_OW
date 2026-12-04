/****************************** Module Header *******************************
*
* Module Name: genmac.c
*
* Wireless LAN driver genmac driver interface module
*
* Copyright (c) WLan Project 2003
*
* $Id: genmac.c,v 1.73 2008-11-22 17:36:40 cla Exp $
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


#define COMPILE_ENABLEDEBUGOUTPUT         0
#define COMPILE_LOGLEVELDETAILS           0

#define COMPILE_FAKEDRIVERNAME            0
#define COMPILE_FAKEDRIVERVERSION         0

#pragma strings(readonly)

#define INCL_DOS
#define INCL_WIN
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INCL_WTK
#include <wtk.h>

#include <dim.h>
#include <dim.ih>
#include <drvbindings.h>

#include "ntndis.h"
#include "poid.hpp"
#include "ioctl.hpp"

#define __MODULE__ "XWLAN genmac"
#include <macros.h>

#include <wpacli.h>
#include "project.h"

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DRIVERACCESS
#include <trcapi.h>
#define AB_LOG  0
#include "ab_log.h"
#include "abtrace.h"

#if 0
#define DPRINTF_WPA(p)	  xPmPrintf(p)
#else
#define DPRINTF_WPA		//
#endif

// --------------------------------------------------

static   PSZ            apszDriverName[] = { "WRND32$",
                                             "WRND322$",
                                             "WRND323$",
                                             "WRND324$",
                                             "WRND325$",
                                             "WRND326$",
                                             "WRND327$",
                                             "WRND328$",
                                             "WRND329$"};

#define MAX_DRIVERNAMES (sizeof( apszDriverName) / sizeof( PSZ))

// --------------------------------------------------

// bit in link status indicating  connection
#define FLAG_NDIS_802_11_CONNECTED 0x0002


// cache connection data here for radio reenable
static   CONNECTIONDATA cdCached;
static   ENCRYPTIONDATA edCached;
static   BOOL           fConnectionDataCacheInitialized = FALSE;
static   BOOL           fRadioDisabled = FALSE;

// cache ssid here to implement "out of range"
static   CHAR           szSSIDCachedLastConnected[ WLAN_SSID_MAXLEN + 1];
static   BOOL           fOutOfRange = FALSE;

// cache handle of currently used driver so it does
// not accidentally closed by DimQueryDriverTitle
static   HFILE          hfileDriverUsed = WLAN_NODRIVER;

// control information for launch of WPA supplicant
static   WPASUPCTL      wsc;
static   BOOL           fWscInitialized = FALSE;

// ##########################################################################

static VOID _initializeWpaSupplicantControlData( VOID)
{

if (!fWscInitialized)
   {
   memset( &wsc, 0, sizeof( wsc));
   wsc.ulOutputLevel = WPACLI_SUPPLICANTDEBUGLEVEL_INFO;
   fWscInitialized = TRUE;
   }
return;
}

// --------------------------------------------------------------------------
static PSZ _stripQuotesAndBlanks( PSZ pszString)
{
         PSZ            p;


// was "if (p)": p has not been assigned yet at this point, so this tested stack
// garbage.  Depending on it, the function either did nothing (quotes never
// stripped) or ran on a NULL pszString and crashed.  The NULL guard is meant
// for the PARAMETER.
if (pszString)
   {
   p = pszString;
   while (*p) { if (*p == '"') *p = ' '; p++;}

   p = pszString;
   while ((*p) && (*p == ' ')) { strcpy( p, p + 1);}

   if (strlen( p))
      {
      p = pszString + strlen( p) - 1;
      while ((p > pszString) && (*p == ' ')) {*p = 0; p--;}
      }
   }
return pszString;
}

// --------------------------------------------------------------------------

#define OIDGET(h,i,d) _oidGet( h, i, &d, sizeof( d))
static APIRET _oidGet( HFILE hfileDriver, ULONG ulOid, PVOID pvData, ULONG ulDataLen)
{
         APIRET         rc = NO_ERROR;
         ULONG          aulParms[ 4];
         ULONG          ulParmLen;

do
   {
   // check parms
   if (!pvData)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pvData, 0, ulDataLen);

   // setup parameters
   memset( aulParms, 0, sizeof( aulParms));
   aulParms[ 0] = ulOid;
   aulParms[ 1] = ulDataLen;  // need to pass length of data also here !
   ulParmLen = sizeof( aulParms);

   // get data
   rc = DosDevIOCtl( hfileDriver, GENMAC_CATEGORY,GENMAC_WRAPPER_OID_GET,
                     aulParms, ulParmLen, &ulParmLen,
                     pvData, ulDataLen, &ulDataLen);
   if (rc != NO_ERROR)
      break;

   // check for OID error
   if (aulParms[ 3])
      rc = ERROR_INVALID_FUNCTION;

   if (rc != NO_ERROR)
      if ((rc != 1) &&
          (aulParms[0] != OID_802_11_BSSID) &&
          (aulParms[3] != 0xc0010011))
         {
         DPRINTF_WPA("XWLAN: OIDGET rc %u - OID: 0x%08x - len 0x%08x - parm2 0x%08x - OID rc 0x%08x", rc, aulParms[0], aulParms[1], aulParms[2], aulParms[3]);
         }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

#define OIDSET(h,i,d) _oidSet( h, i, &d, sizeof( d))
static APIRET _oidSet( HFILE hfileDriver, ULONG ulOid, PVOID pvData, ULONG ulDataLen)
{
         APIRET         rc = NO_ERROR;
         ULONG          aulParms[ 4];
         ULONG          ulParmLen;
         ULONG          ulValue;

do
   {
   // check parms
   if (!pvData)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // setup parameters
   memset( aulParms, 0, sizeof( aulParms));
   aulParms[ 0] = ulOid;
   aulParms[ 1] = ulDataLen;  // need to pass length of data also here !
   ulParmLen = sizeof( aulParms);

   if (pvData)
      ulValue = *((PULONG) pvData);

   // get data
   rc = DosDevIOCtl( hfileDriver, GENMAC_CATEGORY, GENMAC_WRAPPER_OID_SET,
                     aulParms, ulParmLen, &ulParmLen,
                     pvData, ulDataLen, &ulDataLen);
   if (rc != NO_ERROR)
      break;

   // check for OID error
   if (aulParms[ 3])
      rc = ERROR_INVALID_FUNCTION;

   if (rc != NO_ERROR)
      {
      DPRINTF_WPA("XWLAN: OIDSET rc %u - OID: 0x%08x - len 0x%08x - parm2 0x%08x - OID rc 0x%08x, returned data 0x%08x", rc, aulParms[ 0], aulParms[ 1], aulParms[ 2], aulParms[ 3], ulValue);
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

#define MAX_WEPKEYDATALEN   13

static APIRET _setWEPKeys( HFILE hfileDriver, PENCRYPTIONDATA ped)
{
         APIRET         rc;
         ULONG          i;
         ULONG          ulKeyLength;
         BYTE           bWEPData[ sizeof( NDIS_802_11_WEP) + MAX_WEPKEYDATALEN];
         PNDIS_802_11_WEP pwep = (PNDIS_802_11_WEP)bWEPData;

do
   {
   // check parms
   if (!ped)
      break;

   // determine length of key data
   switch (ped->usEncType)
      {
      case WLAN_ENC_WEP64:
         ulKeyLength = 5;
         break;

      case WLAN_ENC_WEP128:
         ulKeyLength = 13;
         break;

      default:
         ulKeyLength = 0;
         break;
      }
   if (!ulKeyLength)
      break;

   // loop all keys
   for (i = 0; i < WLAN_KEY_COUNT; i++)
      {
      memset( pwep, 0, sizeof( NDIS_802_11_WEP));
      pwep->Length    = sizeof( NDIS_802_11_WEP);
      pwep->KeyIndex  = i;
      pwep->KeyLength = ulKeyLength;
      memcpy( pwep->KeyMaterial, ped->keydata.wep.auchKey[ i], ulKeyLength);

      // mark transmit key
      if ((ped->keydata.wep.usTransmitKey  - 1) == i)
         pwep->KeyIndex |= 1 << 31;

      // set the key
      rc = OIDSET( hfileDriver, OID_802_11_ADD_WEP, bWEPData);
      if (rc != NO_ERROR)
         break;
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static VOID _resetWEPKeys( HFILE hfileDriver)
{
         ULONG          i;

for (i = 0; i < WLAN_KEY_COUNT; i++)
   {
   OIDSET( hfileDriver, OID_802_11_REMOVE_WEP, i);
   }

return;
}

// --------------------------------------------------------------------------

// TODO: make use of the following OIDs ?
// - OID_GEN_HARDWARE_STATUS
// - OID_GEN_MEDIA_CONNECT_STATUS

static APIRET _getStatus( HFILE hfileDriver, PSSIDDATA psd)
{
         APIRET         rc = NO_ERROR;

         NDIS_802_11_SSID ssid;
         ULONG          ulSSIDLength;

         ULONG          ulLinkStatus = 0;
         ULONG          ulMode = 0;
         ULONG          ulEncryptionStatus = 0;

static   ULONG          ulLastStatus = WLAN_STATUS_NOCARDDETECTED;

do
   {
   // check parms
   if (!psd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( psd, 0, sizeof( SSIDDATA));

   // get information
   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_LINKSTATUS, ulLinkStatus);
   if (rc != NO_ERROR)
      break;
   rc = OIDGET( hfileDriver, OID_802_11_INFRASTRUCTURE_MODE, ulMode);
   if (rc != NO_ERROR)
      break;
   rc = OIDGET( hfileDriver, OID_802_11_SSID, ssid);
   if (rc != NO_ERROR)
      break;
   rc = OIDGET( hfileDriver, OID_802_11_ENCRYPTION_STATUS, ulEncryptionStatus);
   if (rc != NO_ERROR)
      break;

   rc = OIDGET( hfileDriver, OID_802_11_BSSID, psd->achCurrentBSSID);
   if (rc != NO_ERROR)
      {
      memset( psd->achCurrentBSSID, 0, sizeof( psd->achCurrentBSSID));
      rc = NO_ERROR;
      }

   // adapt to link status from the genprism interface
   //   WLAN_STATUS_NOCARDDETECTED      0x00 / not needed without PCMCIA
   //   WLAN_STATUS_DISABLED            0x01 * implemented by genmac.dim
   //   WLAN_STATUS_SEARCHING           0x02 * connect bit not set
   //   WLAN_STATUS_CONNECTEDIBBS       0x03 * connect bit set, connected to Ndis802_11IBSS
   //   WLAN_STATUS_CONNECTEDESS        0x04 * connect bit set, connected to Ndis802_11Infrastructure
   //   WLAN_STATUS_OUTOFRANGE          0x05 * implemented by genmac.dim
   //   WLAN_STATUS_CONNECTEDWDS        0x06 / ignore - not existant in windows NDIS model
   if ((!fRadioDisabled) && (ulLinkStatus & FLAG_NDIS_802_11_CONNECTED))
      {
      // connected: check which type
      switch (ulMode)
         {
         case Ndis802_11Infrastructure:
            psd->usStatus = WLAN_STATUS_CONNECTEDESS;
            break;

         case Ndis802_11IBSS:
            psd->usStatus = WLAN_STATUS_CONNECTEDIBBS;
            break;
         } // switch (ulMode)

         // if encryption status is missing a key,
         // act if supplicant has not yet connected
         switch (ulEncryptionStatus)
            {
            case Ndis802_11Encryption2KeyAbsent:
            case Ndis802_11Encryption3KeyAbsent:
               psd->usStatus = WLAN_STATUS_SEARCHING;
               break;
            }

       }
   else
      {
      // not connected: check why
      if (fRadioDisabled)
         psd->usStatus = WLAN_STATUS_DISABLED;
      else if (fOutOfRange)
         psd->usStatus = WLAN_STATUS_OUTOFRANGE;
      else
         psd->usStatus = WLAN_STATUS_SEARCHING;
      }

#if COMPILE_ENABLEDEBUGOUTPUT
   // inn debug mode print status change
   if (ulLastStatus != psd->usStatus)
      {
      DPRINTF_WPA(( "%s: %s -> %s (encrypt %s)\n", __FUNCNAME__, DimHlpGetStatusLit( ulLastStatus), DimHlpGetStatusLit( psd->usStatus), DimHlpGetNdisEnctryptStatusLit( ulEncryptionStatus)));
      ulLastStatus = psd->usStatus;
      }
#endif


   // if key is still absent, genmac returns garbage as SSID
   // so eliminate that
   switch (ulEncryptionStatus)
      {
      case Ndis802_11Encryption2KeyAbsent:
      case Ndis802_11Encryption3KeyAbsent:
         memset( &ssid, 0, sizeof( ssid));
         break;
      }

   // hand over SSID
   ulSSIDLength = MIN( ssid.SsidLength,  sizeof( psd->szSSID) - 1);
   _strncpy_s( psd->szSSID, ssid.Ssid, ulSSIDLength);

   // cache handle of currently used driver, so that
   // DimQueryDriverTitle can somewhat safely determine
   // which driver is used for a connection
   hfileDriverUsed = hfileDriver;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

#define GENMAC_MAXLEVEL -35
#define GENMAC_MINLEVEL -95

static USHORT _getQualityFromLevel( LONG lSignalLevel)
{
         USHORT         usQuality;
         LONG           lQuality;


// Min/Max calculation with -95 dbm (minimum) to -35 dbm (maximum)
// s = -35 -> 100%      -35 + 95  = 60     60 * 60 / 60  = 60   XWLAN 100%
// s = -95 ->   0%      -95 + 95  =  0      0 * 60 / 65  =  0   XWLAN   0%

// adjust signal value to positive - make sure to keep lower/upper boundary
lQuality = lSignalLevel - GENMAC_MINLEVEL;
if (lQuality <  0)               lQuality = 0;
if (lQuality > -GENMAC_MINLEVEL) lQuality = -GENMAC_MINLEVEL;

// adjust to XWLAN signal value
usQuality = lQuality  * WLAN_QUAL_MAXLEVEL / (GENMAC_MAXLEVEL - GENMAC_MINLEVEL);

// make sure we don't exceed maximum value
usQuality = MIN( usQuality, WLAN_QUAL_MAXLEVEL);

return usQuality;
}

// ##########################################################################

APIRET _Export APIENTRY DimVerifyVersion( ULONG ulVersion)
{
return ( ulVersion == DIM_MODULEVERSION) ?
          NO_ERROR :
          ERROR_INVALID_FUNCTION;
}

// --------------------------------------------------------------------------

ULONG _Export DimQueryModuleIdentifier( VOID)
{
return DIM_MODULEID_GENMAC;
}

// --------------------------------------------------------------------------

BOOL _Export APIENTRY DimIsDriverSupported( PSZ pszDriverName)
{
         BOOL           fResult = FALSE;
         ULONG          i;
         CHAR           szDriverName[ 20];

do
   {
   // error if none found
   if ((!pszDriverName) ||
       (!*pszDriverName))
      break;

   for (i = 0; i < MAX_DRIVERNAMES; i++)
      {
      if (!strcmp( apszDriverName[ i], pszDriverName))
         {
         fResult = TRUE;
         break;
         }
      }

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimQueryAvailableDrivers( PDRIVERLIST pdl, PULONG pulDriverCount)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PSZ            p;
         PDRIVERCONFIG  pdc;
         ULONG          ulMaxDriver;
         CHAR           szDriverName[ 20];

         HFILE          hfile = WLAN_NODRIVER;

do
   {
   // check parms and initialize target vars
   if (!pulDriverCount)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // setup loop for querying all drivers
   ulMaxDriver = *pulDriverCount;
   *pulDriverCount = 0;
   if (pdl)
      memset( pdl, 0, WLAN_DRIVERLIST_SIZE( ulMaxDriver));

   for (i = 0; i < MAX_DRIVERNAMES; i++)
      {
      // get name
      _strncpy_s( szDriverName, apszDriverName[ i], sizeof(szDriverName) - 1 );

      // try to open driver
      hfile = DimOpenDriver( szDriverName);
      if (hfile == WLAN_NODRIVER)
         continue;

      // store information about the driver
      if (pdl)
         {
         pdc = &pdl->adc[ pdl->ulDriverCount];

         // important: initialize driver handle to -1,as zero
         // is a valid handle for PM processes
         pdc->hfileDriver = WLAN_NODRIVER;

         _strncpy_s( pdc->szDriverName, szDriverName, MIN( WLAN_DRVNAME_MAXLEN, MIN(strlen( szDriverName), sizeof(pdc->szDriverName) - 1) ) );
         DimQueryDriverTitle( szDriverName, pdc->szDriverTitle, sizeof( pdc->szDriverTitle));
         DimQueryIpInterface( hfile, &pdc->ulIpInterface);
         pdl->ulDriverCount++;
         }
      (*pulDriverCount)++;
      DimCloseDriver( hfile);

      // bail out if we reached maximum
      if (*pulDriverCount == ulMaxDriver)
         break;
      }

   // error if none found
   if (!(*pulDriverCount))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimQueryDriverTitle( PSZ pszDriverName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         CHAR           szValue[ 1024];
         HFILE          hfileDriver = WLAN_NODRIVER;

         CHAR           szNifName[ 32];
         CHAR           szNifFile[ _MAX_PATH];

         HINIT          hinit;
         CHAR           szSection[ 256];
         ULONG          ulValuelen;
         BOOL           fTitleFound = FALSE;

do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // open the driver
   hfileDriver = DimOpenDriver( pszDriverName);
   if (hfileDriver == WLAN_NODRIVER)
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // get title of windows driver
   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_WINDRIVER_NIFNAME, szNifName);
   if (rc != NO_ERROR)
      break;

   // get macs directory
   rc = WLanGetMPTSPathName( WLAN_MPTS_MACSDIR, szNifFile, sizeof( szNifFile) - 34);  // 20180205 AB - 34 - spare some space for below
   if (rc != NO_ERROR)
      break;
   strcat( szNifFile, "\\");
   strcat( szNifFile, szNifName);

   // open nif file
   rc = WtkOpenInitProfile( szNifFile, &hinit,
                            WTK_INIT_OPEN_READONLY | WTK_INIT_OPEN_ALLOWERRORS,
                            0, NULL);

   if (rc == NO_ERROR)
      {
      // determine section list
      ulValuelen = WtkQueryInitProfileString( hinit, NULL, NULL, NULL, szSection, sizeof( szSection));
      if (ulValuelen)
         {
         WtkQueryInitProfileString( hinit, szSection, "Title", "", szValue, sizeof( szValue));
         fTitleFound = TRUE;
         }

      // close file
      WtkCloseInitProfile( hinit, FALSE);

      }
   else
      break;

   // cut of double quotes
   _stripQuotesAndBlanks( szValue);

   // check buffer
   if (strlen( szValue) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   _strncpy_s( pszBuffer, szValue, ulBuflen - 1 );

   } while (FALSE);

// cleanup

// close the driver only if it is not the
// driver handling an open connection
if (hfileDriverUsed != hfileDriver)
   DimCloseDriver( hfileDriver);

return rc;
}
// --------------------------------------------------------------------------

HFILE _Export APIENTRY DimOpenDriver( PSZ pszDriverName)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         HFILE          hfile = WLAN_NODRIVER;
         ULONG          ulAction;
         ULONG          ulNdisType;

do
   {
   // check parms
   if ((!pszDriverName)  ||
       (!*pszDriverName))
      break;

   // open driver
   rc = DosOpen( pszDriverName, &hfile, &ulAction, 0, FILE_NORMAL,
                 OPEN_ACTION_OPEN_IF_EXISTS | OPEN_ACTION_FAIL_IF_NEW,
                 OPEN_SHARE_DENYNONE, NULL);
   if (rc != NO_ERROR)
      break;

   // check if this NIC is wireless
   rc = OIDGET( hfile, OID_PRIVATE_WRAPPER_ISWIRELESS, ulNdisType);
   if (rc != NO_ERROR)
      break;
   if (ulNdisType == 0)
      {
      // not a wireless adapter
      DosClose( hfile);
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   } while (FALSE);

if (rc != NO_ERROR)
   {
   // reset file handle to reserved value, as
   // zero may be a valid file handle in second
   // threads !
   hfile = WLAN_NODRIVER;
   }

return hfile;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetDriverInfo( HFILE hfileDriver, PDRIVERREVDATA pdrd)
{
         APIRET         rc = NO_ERROR;

         ULONG          ulVersion;
         ULONG          ulPowerMode;
         ULONG          aulNetworkTypeData[ 64];
         PNDIS_802_11_NETWORK_TYPE_LIST pntl;

do
   {
   // check parms
   if (!pdrd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pdrd, 0, sizeof( DRIVERREVDATA));

   // determine driver version
   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_GENMAC_VERSION, ulVersion);
   if (rc != NO_ERROR)
      break;
   pdrd->usMajorRev = SHORT2FROMMP( ulVersion);
   pdrd->usMinorRev = SHORT1FROMMP( ulVersion);

   // determine general driver capabilities of genmac type
   pdrd->ulCapabilities = WLAN_CAP_GET_SIGNAL    |
                          WLAN_CAP_WEP           |
                          WLAN_CAP_INF_SIGNAL    |
                          WLAN_CAP_INF_CONFIG    |
                          WLAN_CAP_SET_CONFIG    |
                          WLAN_CAP_SCAN          |
                          WLAN_CAP_AUTOCREATEIBBS;

   // for newer driver expect WPA capabilities
   if (ulVersion >= __WPA_GENMAC_MINVERSION__)
      pdrd->ulCapabilities |=  WLAN_CAP_WPA;

   // add flags for capabilities implemented by genmac.dim
   pdrd->ulCapabilities |= WLAN_CAP_RADIO_CONTROL;

   // add flag for capabilities that must be queried from the driver

   // - determine power management capability
   //   should return NDIS_STATUS_NOT_SUPPORTED when not supported
   rc = OIDGET( hfileDriver, OID_802_11_POWER_MODE, ulPowerMode);
   if (rc == NO_ERROR)
      pdrd->ulCapabilities |= WLAN_CAP_POWERMODE;

// // get information
// rc = OIDGET( hfileDriver, OID_802_11_NETWORK_TYPES_SUPPORTED, aulNetworkTypeData);
// if (rc != NO_ERROR)
//    break;
// // determine supported type of networks
// pntl = (PNDIS_802_11_NETWORK_TYPE_LIST)aulNetworkTypeData;
// if (pntl->NumberOfItems > 1)
//    pdrd->ulCapabilities |= WLAN_CAP_MULTNETWORKS;

   pdrd->ulCapabilities |= WLAN_CAP_MULTNETWORKS;

   // ignore OID errors
   rc = NO_ERROR;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetSSIDInfo( HFILE hfileDriver, PSSIDDATA psd)
{
         APIRET         rc = NO_ERROR;

do
   {
   // check parms
   if (!psd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( psd, 0, sizeof( SSIDDATA));

   // get currrent status
   rc = _getStatus( hfileDriver, psd);

   // genprism driver interface fields not used in XWLAN (so we don't fill them)
   // - SSIDDATA.achCurrentBSSID

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetSNRInfo( HFILE hfileDriver, PSIGNALDATA psd)
{
         APIRET         rc = NO_ERROR;
         LONG           lSignalLevel; // from Windows driver in dBm
         ULONG          ulLinkSpeed;

         SSIDDATA       sd;

do
   {
   // check parms
   if (!psd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( psd, 0, sizeof( SIGNALDATA));

   // ------------------------------------------------------

   // get signal level - typical values are -200 to -10
   rc = OIDGET( hfileDriver, OID_802_11_RSSI, lSignalLevel);
   if (rc != NO_ERROR)
      break;
   psd->usQuality = _getQualityFromLevel( lSignalLevel);

#if COMPILE_LOGLEVELDETAILS && defined( DEBUG)
{
xPmPrintf( "XWLAN.GENMAC current SSID: level %ld dBm +%d=%u (%u%%)\n",
        lSignalLevel,
        -GENMAC_MINLEVEL,
        (ULONG) psd->usQuality,
        (ULONG) psd->usQuality * 100 / WLAN_QUAL_MAXLEVEL);
}
#endif

   // get link speed
   rc = OIDGET( hfileDriver, OID_GEN_LINK_SPEED, ulLinkSpeed);
   if (rc != NO_ERROR)
      break;
   psd->usTxRate = (USHORT) (ulLinkSpeed / 10000);

   // get currrent status and SSID
   _getStatus( hfileDriver, &sd);
   psd->usStatus = sd.usStatus;

   // ------------------------------------------------------

   // implement "out of range" detecion
   if (psd->usQuality > 0)
      {
      // we have a signal: cache this connection
      _strncpy_s( szSSIDCachedLastConnected, sd.szSSID, sizeof(szSSIDCachedLastConnected) - 1 );
      fOutOfRange = FALSE;
      }
   else
      // we have no signal: detect "out of range" if SSID
      // did not change from last good signal reception
      fOutOfRange = (strcmp( szSSIDCachedLastConnected, sd.szSSID) == 0);

   // ------------------------------------------------------

   // genprism driver interface fields not used in XWLAN (so we don't fill them)
   //   - SIGNALDATA.usSignalLevel
   //   - SIGNALDATA.usNoiseLevel

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimSetupConnection( HFILE hfileDriver, PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         BOOL           fSkipSetupForWPA = FALSE;
         BOOL           fTerminateWPA = FALSE;
         BOOL           fEncryptionValid;

         ULONG          ulIpInterface;
         ULONG          ulMode;
         ULONG          ulPrivacyFilter;
         ULONG          ulAuthenticationMode;
         ULONG          ulEncryptionMode;
         BOOL           fIsTransmitKey;

         NDIS_802_11_SSID ssid;

do
   {
   // check parms
   if (!pcd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // if radio is disabled, don't setup connection
   // (NOTE: connection data is cached below)
   if (fRadioDisabled)
      break;

   // --------------------------------------------------

   // clear SSID cache used for "out of range detection"
   szSSIDCachedLastConnected[ 0] = 0;

   // --------------------------------------------------

   // determine infrastructure mode
   switch (pcd->usConnType)
      {
      default:
      case WLAN_STATIONMODE_BSS:
         ulMode = Ndis802_11Infrastructure;
         break;

      case WLAN_STATIONMODE_ADHOC:
         ulMode = Ndis802_11IBSS;
         break;
      }

   // determine settings when using WEP encrpytion
    fTerminateWPA = TRUE;
   if (ped)
      {
      // determine authentication mode
      switch (ped->usAuthType)
         {
         default:
         case WLAN_AUTHMODE_OPEN:
            ulAuthenticationMode = Ndis802_11AuthModeOpen;
            break;

         case WLAN_AUTHMODE_SHARED:
            ulAuthenticationMode = Ndis802_11AuthModeShared;
            break;

         case WLAN_AUTHMODE_ANY:
            ulAuthenticationMode = Ndis802_11AuthModeAutoSwitch;
            break;
         }

      // determine encryption standard and privacy filter
      switch (ped->usEncType)
         {
         default:
            fEncryptionValid = FALSE;
            break;

         case WLAN_ENC_DISABLED:
            fEncryptionValid = TRUE;
            ulEncryptionMode = Ndis802_11EncryptionDisabled;
            ulPrivacyFilter  = Ndis802_11PrivFilterAcceptAll;
            break;

         case WLAN_ENC_WEP64:
         case WLAN_ENC_WEP128:
            fEncryptionValid = TRUE;
            ulEncryptionMode = Ndis802_11Encryption1Enabled;

            switch (ped->usExcludeUnencrypted)
               {
               default:
               case WLAN_FILTER_EXCLUDENONE:
                  ulPrivacyFilter = Ndis802_11PrivFilterAcceptAll;
                  break;

               case WLAN_FILTER_EXCLUDEUNENC:
                  ulPrivacyFilter = Ndis802_11PrivFilter8021xWEP;
                  break;
               }
            break;

         case WLAN_ENC_WPA_PSK:
         case WLAN_ENC_WPA2_PSK:

            fEncryptionValid = TRUE;

            // skip all following code
            fSkipSetupForWPA = TRUE;

            // don't terminate running WPA supplicant
            fTerminateWPA = FALSE;

            // query ip interface
            rc = DimQueryIpInterface( hfileDriver, &ulIpInterface);
            DPRINTF_WPA(( "XWLAN.GENMAC: got from DimQueryIpInterface %u\n", ulIpInterface ));
            if (rc != NO_ERROR)
               break;

            if (!fRadioDisabled)
               {
               // start supplicant
               _initializeWpaSupplicantControlData();
               rc = WpaCliStartSupplicant( ulIpInterface, &wsc);
               if (rc != NO_ERROR)
                  {
                  DPRINTF_WPA(( "XWLAN.GENMAC: WpaCliStartSupplicant IF=%u, rc=%u\n", ulIpInterface, rc));
                  break;
                  }

               // let handle wpa_supplicant the WPA protocol
               rc = WpaCliConnect( pcd, ped);
               if (rc != NO_ERROR)
                  {
                  DPRINTF_WPA(( "XWLAN.GENMAC: WpaCliConnect rc=%u\n", rc));
                  break;
                  }
               }

            break;
         } // switch (ped->usEncType)

         if (!fEncryptionValid)
            {
            rc = ERROR_INVALID_FUNCTION;
            break;
            }
      }
   else
      {
      // determine settings when using no encrpytion
      ulAuthenticationMode = Ndis802_11AuthModeAutoSwitch;
      ulEncryptionMode     = Ndis802_11EncryptionDisabled;
      ulPrivacyFilter      = Ndis802_11PrivFilterAcceptAll;
      }

   // if WPA supplicant is to handle everything
   // else, we are done for now
   if (fSkipSetupForWPA)
      break;

   // for non-WPA modes, terminate supplicant
   // otherwise it will prvent from letting XWLAN
   // properly control the driver
   if (fTerminateWPA)
      WpaCliTerminate();

   // --------------------------------------------------

   {
   // reset to automatic authentication selection, (normally
   // "open" is set), otherwise WEP keys may not be reset
   // after WPA connection has been used
   // req. for:
   //   - GenMac Wrapper Atheros Wlan [168C:1014]
   ULONG ulDefaultAuthenticationMode = Ndis802_11AuthModeAutoSwitch;
   OIDSET( hfileDriver, OID_802_11_AUTHENTICATION_MODE, ulDefaultAuthenticationMode);
   }

   // remove WEP keys (according to NDIS docs all keys must
   // be deleted before setting the infrastructure mode )
   _resetWEPKeys( hfileDriver);

   // set infrastructure mode
   rc = OIDSET( hfileDriver, OID_802_11_INFRASTRUCTURE_MODE, ulMode);
   if (rc != NO_ERROR)
      break;

   // set WEP keys
   if (ulEncryptionMode == Ndis802_11Encryption1Enabled)
      {
      rc = _setWEPKeys( hfileDriver, ped);
      if (rc != NO_ERROR)
         {
         DPRINTF_WPA(( "XWLAN.GENMAC: _setWEPKeys rc=%u\n", rc));
         break;
         }
      }

   // activate new mode and security settings
   rc = OIDSET( hfileDriver, OID_802_11_AUTHENTICATION_MODE, ulAuthenticationMode);
   if (rc != NO_ERROR)
      {
      if (WLAN_AUTHMODE_ANY == ulAuthenticationMode)
         {
         ulAuthenticationMode = Ndis802_11AuthModeOpen;
         rc = OIDSET( hfileDriver, OID_802_11_AUTHENTICATION_MODE, ulAuthenticationMode);
         }
      if (rc != NO_ERROR)
         break;
      }

   rc = OIDSET( hfileDriver, OID_802_11_ENCRYPTION_STATUS, ulEncryptionMode);
   if (rc != NO_ERROR)
      break;
   rc = OIDSET( hfileDriver, OID_802_11_PRIVACY_FILTER, ulPrivacyFilter);
   if (rc != NO_ERROR)
      break;

   // finally set SSID
   memset( &ssid, 0, sizeof( ssid));
   ssid.SsidLength = MIN( pcd->usNameLength, sizeof( ssid.Ssid) - 1);
   _strncpy_s( ssid.Ssid, pcd->auchNetworkName, ssid.SsidLength);
   rc = OIDSET( hfileDriver, OID_802_11_SSID, ssid);
   if (rc != NO_ERROR)
      break;

   // --------------------------------------------------

   // genprism driver interface fields not used in genprism.dim:
   // - CONNECTIONDATA.usCreateNetwork

   // Win drivers seem to have to handle that automatically that is,
   // there seems to be no way of preventing a win driver from
   // creating a new IBBS if none found !

   } while (FALSE);


// save connection data to the cache to allow reenable radio
if (pcd)
   {
   memcpy( &cdCached, pcd, sizeof( CONNECTIONDATA));
   if (ped)
      memcpy( &edCached, ped, sizeof( ENCRYPTIONDATA));
   else
      memset( &edCached, 0, sizeof( ENCRYPTIONDATA));
   fConnectionDataCacheInitialized = TRUE;
   }

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimEnableRadio( HFILE hfileDriver, BOOL fEnable)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulLinkStatus;
         ULONG          ulMode;
         BOOL           fDummy;

do
   {
   // get link information
   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_LINKSTATUS, ulLinkStatus);
   if (rc != NO_ERROR)
      break;

   // don't take action if not necessary
   if ((fEnable) && (!fRadioDisabled) && (ulLinkStatus & FLAG_NDIS_802_11_CONNECTED))
      break;

   if (fEnable)
      {
      // for reenabling the radio we need the
      // cached data from previous connection setup
      if (!fConnectionDataCacheInitialized)
         {
         rc = ERROR_INVALID_FUNCTION;
         break;
         }

      // just reissue the connect
      fRadioDisabled = FALSE;  // this first !!!
      rc = DimSetupConnection( hfileDriver, &cdCached, &edCached);
      }
   else
      {
      // just disconnect (parm fDummy used to keep the macro satisfied)
      rc = OIDSET( hfileDriver, OID_802_11_DISASSOCIATE, fDummy);

      // terminate WPA supplicant, otherwise it will keep the
      // radio alive for Atheros & co.
      WpaCliTerminate();

      fRadioDisabled = TRUE;
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimQueryIpInterface( HFILE hfileDriver, PULONG pulInterface)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulIpInterface = WLAN_UNKNOWNIPINTERFACE;
do
   {
   // check parms
   if (!pulInterface)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get IP interface number
   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_LANNUMBER, ulIpInterface);
   if (rc != NO_ERROR)
      break;

// 20140927 AB this would be the place to override IF number for wpa_supplicant
   DPRINTF_WPA(( "XWLAN.GENMAC: reported IF=%u\n", ulIpInterface ));
//   ulIpInterface = 2;
//   DPRINTF_WPA(( "XWLAN.GENMAC: OVERRIDE IF to %u\n", ulIpInterface ));

   // hand over result
   *pulInterface = ulIpInterface;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimCloseDriver( HFILE hfileDriver)
{
return DosClose( hfileDriver);
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimScan( HFILE hfileDriver, PSCANINFOLIST psil, PULONG pulInfoCount)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulMaxInfos;
         BOOL           fDummy;

         # // 2012-09-04 SHL Rework to support maximum buffer size
#        define BLISTDATABYTES 32767    // Max that IOCtl supports
         // BYTE           bListData[ 4000]; // 2012-09-04 SHL
         BYTE            *pbListData = NULL;
         // PNDIS_802_11_BSSID_LIST_EX pble = (PNDIS_802_11_BSSID_LIST_EX) pbListData; // 2012-09-04 SHL
         PNDIS_802_11_BSSID_LIST_EX pble;
         PNDIS_WLAN_BSSID_EX        pbe;

         PSCANINFO      psi;
         ULONG          ulItemsCopied = 0;
         ULONG          ulSSIDLength;
         CONNECTIONDATA cd;

do
   {
   // check parms and initialize target vars
   if (!pulInfoCount)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   ulMaxInfos = *pulInfoCount;

   if (!psil)
      {
      // initiate scan  (parm fDummy used to keep the macro satisfied)
      rc = OIDSET( hfileDriver, OID_802_11_BSSID_LIST_SCAN, fDummy);
      // DPRINTF_WPA(( "XWLAN: initiating scan, rc=%u\n", rc));
      if (rc != NO_ERROR)
         break;

      // give up some time
      DosSleep( 200);
      }

   pbListData = malloc(BLISTDATABYTES); // 2012-09-04 SHL
   if (!pbListData)
         break;

   // now retrieve the list
   // rc = OIDGET( hfileDriver, OID_802_11_BSSID_LIST, bListData); // 2012-09-04 SHL
   rc = _oidGet(hfileDriver, OID_802_11_BSSID_LIST, pbListData, BLISTDATABYTES);

   // DPRINTF_WPA(( "XWLAN: reading scanlist, rc=%u returning %u items\n", rc, pble->NumberOfItems));
   if (rc != NO_ERROR)
      break;

   pble = (PNDIS_802_11_BSSID_LIST_EX)pbListData;

   // if nothing found, bail out
   if (!pble->NumberOfItems)
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // if only number requested, hand over value
   if (!psil)
      {
      *pulInfoCount = pble->NumberOfItems;
      break;
      }

   // now copy as many items as possible
   for (ulItemsCopied = 0, pbe = pble->Bssid, psi = psil->asi;
        ((ulItemsCopied < ulMaxInfos) && (ulItemsCopied < pble->NumberOfItems));
        pbe = (PNDIS_WLAN_BSSID_EX) ((PBYTE) pbe + pbe->Length), psi++)
      {
      // copy item
      ulSSIDLength = MIN( pbe->Ssid.SsidLength,  sizeof( psi->szSSID) - 1);
      _strncpy_s( psi->szSSID, pbe->Ssid.Ssid, ulSSIDLength);
      psi->szSSID[ ulSSIDLength] = 0;

      memcpy( psi->achBSSID, pbe->MacAddress, sizeof( psi->achBSSID));

      psi->ulStationType = pbe->InfrastructureMode;
      psi->ulNetworkType = pbe->NetworkTypeInUse;
      psi->ulChannel     = DimHlpGetChannel( pbe->Configuration.DSConfig);
      psi->fPrivacy      = pbe->Privacy;
      memcpy( psi->chMacAddress, pbe->MacAddress, sizeof( psi->chMacAddress));

      psi->ulQuality     = _getQualityFromLevel( pbe->Rssi);

#if COMPILE_LOGLEVELDETAILS && defined( DEBUG)
{
xPmPrintf( "XWLAN.GENMAC SSID: %s, level %ld dBm +%d=%u (%u%%)\n",
        psi->szSSID,
        pbe->Rssi,
        -GENMAC_MINLEVEL,
        (ULONG) psi->ulQuality,
        (ULONG) psi->ulQuality * 100 / WLAN_QUAL_MAXLEVEL);
}
#endif

      // count up
      ulItemsCopied++;
      }


   // hand over number of copied items
   psil->ulInfoCount = ulItemsCopied;
   *pulInfoCount = ulItemsCopied;

   // tell if we have more data
   if (ulItemsCopied < pble->NumberOfItems)
      rc = ERROR_MORE_DATA;

   } while (FALSE);

   if (pbListData)
       free(pbListData);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetDriverMode(  HFILE hfileDriver, ULONG ulMode, PULONG pulValue)
{
         APIRET         rc = NO_ERROR;
do
   {
   switch (ulMode)
      {
      case WLAN_DRVMODE_POWER:
         rc = OIDGET( hfileDriver, OID_802_11_POWER_MODE, *pulValue);
         if (rc == NO_ERROR)
            switch (*pulValue)
               {
               default:
                  *pulValue = -1;
                  break;

               case Ndis802_11PowerModeCAM:
                  *pulValue = WLAN_POWERMODE_CAM;
                  break;

               case Ndis802_11PowerModeMAX_PSP:
                  *pulValue = WLAN_POWERMODE_MAXPSP;
                  break;

               case Ndis802_11PowerModeFast_PSP:
                  *pulValue = WLAN_POWERMODE_FASTPSP;
                  break;
               }
            else
              *pulValue = -1;
         break;

      case WLAN_DRVMODE_NETWORKINUSE:
         rc = OIDGET( hfileDriver, OID_802_11_NETWORK_TYPE_IN_USE, *pulValue);
         if (rc == NO_ERROR)
            switch (*pulValue)
               {
               default:
               case Ndis802_11FH:
                  *pulValue = -1;
                  break;

               case Ndis802_11DS:
                  *pulValue = WLAN_SELNETWORK_80211B_11MBIT;
                  break;

               case Ndis802_11OFDM5:
                  *pulValue = WLAN_SELNETWORK_80211A_54MBIT;
                  break;

               case Ndis802_11OFDM24:
                  *pulValue = WLAN_SELNETWORK_80211G_54MBIT;
                  break;
               }
            else
              *pulValue = -1;
         break;

      case WLAN_DRVMODE_RTSTHRESHOLD:
         rc = OIDGET( hfileDriver, OID_802_11_RTS_THRESHOLD, *pulValue);
         break;

      case WLAN_DRVMODE_FRAGTHRESHOLD:
         rc = OIDGET( hfileDriver, OID_802_11_FRAGMENTATION_THRESHOLD, *pulValue);
         break;

      default:
         rc = ERROR_INVALID_FUNCTION;
         break;
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimSetDriverMode(  HFILE hfileDriver, ULONG ulMode, ULONG ulValue)
{
         APIRET         rc = NO_ERROR;
         BOOL           fDummy;
do
   {
   switch (ulMode)
      {
      case WLAN_DRVMODE_POWER:
         switch (ulValue)
            {
            case WLAN_POWERMODE_CAM:
               ulValue = Ndis802_11PowerModeCAM;
               break;

            case WLAN_POWERMODE_MAXPSP:
               ulValue = Ndis802_11PowerModeMAX_PSP;
               break;

            case WLAN_POWERMODE_FASTPSP:
               ulValue = Ndis802_11PowerModeFast_PSP;
               break;
            }
         if (ulValue != -1)
            rc = OIDSET( hfileDriver, OID_802_11_POWER_MODE, ulValue);
         break;

      case WLAN_DRVMODE_NETWORKINUSE:
         switch (ulValue)
            {
            case WLAN_SELNETWORK_80211B_11MBIT:
               ulValue = Ndis802_11DS;
               break;

            case WLAN_SELNETWORK_80211A_54MBIT:
               ulValue = Ndis802_11OFDM5;
               break;

            case WLAN_SELNETWORK_80211G_54MBIT:
               ulValue = Ndis802_11OFDM24;
               break;

            default:
               ulValue = -1;

//             // disconnect for a reset (parm fDummy used to keep the macro satisfied)
//             OIDSET( hfileDriver, OID_802_11_DISASSOCIATE, fDummy);

//             rc = OIDSET( hfileDriver, OID_802_11_RELOAD_DEFAULTS, fDummy);
//             xPmPrintf( "OID_802_11_RELOAD_DEFAULTS rc %u\n", rc);

               break;
            }

         if (ulValue != -1)
            {
            rc = OIDSET( hfileDriver, OID_802_11_NETWORK_TYPE_IN_USE, ulValue);
            xPmPrintf("set network in use %u\n", ulValue);
            }
         break;

      case WLAN_DRVMODE_RTSTHRESHOLD:
         rc = OIDSET( hfileDriver, OID_802_11_RTS_THRESHOLD, ulValue);
         break;

      case WLAN_DRVMODE_FRAGTHRESHOLD:
         rc = OIDSET( hfileDriver, OID_802_11_FRAGMENTATION_THRESHOLD, ulValue);
         break;

      case WLAN_DRVMODE_WPASUPCONTROL:
         _initializeWpaSupplicantControlData();
         if (ulValue)
            {
                     PWPASUPCTL     pwsc = (PWPASUPCTL) ulValue;

            if ((pwsc->cbSize    == sizeof( WPASUPCTL)) &&
                (pwsc->ulVersion == WPASUPCTL_VERSION))
               memcpy( &wsc, pwsc, sizeof( WPASUPCTL));
            }
         else
            rc = ERROR_INVALID_DATA;
         break;

      default:
         rc = ERROR_INVALID_FUNCTION;
         break;
      }

   } while (FALSE);

return rc;
}

