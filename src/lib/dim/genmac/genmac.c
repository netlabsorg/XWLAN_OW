/****************************** Module Header *******************************
*
* Module Name: genmac.c
*
* Wireless LAN driver genmac driver interface module
*
* Copyright (c) WLan Project 2003
*
* $Id: genmac.c,v 1.17 2005-09-20 20:57:11 cla Exp $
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


#define COMPILE_FAKEDRIVERNAME    1
#define COMPILE_FAKEDRIVERVERSION 1

#pragma strings(readonly)

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INCL_WTK
#include <wtk.h>

#include <dim.h>
#include <macros.h>

#include "ntndis.h"
#include "poid.hpp"
#include "ioctl.hpp"

// --------------------------------------------------

#define DEBUG_OIDCALLS 0


#if DEBUG_OIDCALLS
#define DPRINTF_OIDCALLS DPRINTF
#else
#define DPRINTF_OIDCALLS(p)
#endif

// --------------------------------------------------

static   PSZ            pszDriverDefaultName = "WRND32$";
static   PSZ            pszDriverNameMask    = "WRND32%u$";

#define MAX_WEPKEYDATALEN   13

#define NDIS_802_11_CONNECTED    0x4001000b
#define NDIS_802_11_DISCONNECTED 0x4001000c

// cache connection data here for radio reenable
static   CONNECTIONDATA cdCached;
static   ENCRYPTIONDATA edCached;
static   fConnectionDataCacheInitialized = FALSE;
static   BOOL           fRadioDisabled = FALSE;

static   HFILE          hfileDriverUsed = WLAN_NODRIVER;

// ##########################################################################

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
   DPRINTF_OIDCALLS(( "OIDGET : rc %u - 0x%08x - %d %d 0x%08x\n",
                      rc, aulParms[0], aulParms[1], aulParms[2], aulParms[3]));
   if (rc != NO_ERROR)
      break;

   // return error if no data returned
   if (!aulParms[ 2])
      rc = ERROR_INVALID_FUNCTION;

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
   DPRINTF_OIDCALLS(( "OIDSET : rc %u - 0x%08x - %d %d 0x%08x [0x%08x]\n",
                       rc, aulParms[0], aulParms[1], aulParms[2], aulParms[3], ulValue));
   if (rc != NO_ERROR)
      break;

   // return error if no data returned
   if (!aulParms[ 2])
      rc = ERROR_INVALID_FUNCTION;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static USHORT _getStatus( HFILE hfileDriver)
{
         ULONG          usResult = WLAN_STATUS_NOCARDDETECTED;
         APIRET         rc = NO_ERROR;

         ULONG          ulLinkStatus;
         ULONG          ulMode;

do
   {
   // get information
   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_LINKSTATUS, ulLinkStatus);
   if (rc != NO_ERROR)
      break;
   rc = OIDGET( hfileDriver, OID_802_11_INFRASTRUCTURE_MODE, ulMode);
   if (rc != NO_ERROR)
      break;

   // TODO: make use of the following OIDs ?
   // - OID_GEN_HARDWARE_STATUS
   // - OID_GEN_MEDIA_CONNECT_STATUS

   // traqnsform to link status
   // from WLAN_STATUS_NOCARDDETECTED to WLAN_STATUS_CONNECTEDWDS
   // ... TODO: get link stati of windows driver
   switch (ulLinkStatus)
      {
      case NDIS_802_11_CONNECTED:
         rc = OIDGET( hfileDriver, OID_802_11_INFRASTRUCTURE_MODE, ulMode);
         if (rc != NO_ERROR)
            break;
         switch (ulMode)
            {
            case Ndis802_11Infrastructure:
               usResult = WLAN_STATUS_CONNECTEDESS;
               break;

            case Ndis802_11IBSS:
               usResult = WLAN_STATUS_CONNECTEDIBBS;
               break;
            }
         break;

      default:
      case NDIS_802_11_DISCONNECTED:
         usResult = (fRadioDisabled) ?
                    WLAN_STATUS_DISABLED :
                    WLAN_STATUS_SEARCHING;
         break;
      }

   // save handle of currently used driver, so that
   // DimQueryDriverTitle can somewhat safely determine
   // which driver is used for a connection
   hfileDriverUsed = hfileDriver;

   } while (FALSE);

return usResult;
}

// ##########################################################################

APIRET _Export APIENTRY DimVerifyVersion( ULONG ulVersion)
{
return ( ulVersion == DIM_MODULEVERSION) ?
          NO_ERROR :
          ERROR_INVALID_FUNCTION;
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

   for (i = 1; i < 10; i++)
      {
      // assemble name
      sprintf( szDriverName,
               (i == 1) ?
                  pszDriverDefaultName : pszDriverNameMask,
               i);
      if (!strcmp( szDriverName, pszDriverName))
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
   // chec parms and initialize target vars
   if (!pulDriverCount)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   ulMaxDriver = *pulDriverCount;
   *pulDriverCount = 0;
   if (pdl)
      memset( pdl, 0, WLAN_DRIVERLIST_SIZE( ulMaxDriver));

   for (i = 1; i < 10; i++)
      {
      // assemble name
      sprintf( szDriverName,
               (i == 1) ?
                  pszDriverDefaultName : pszDriverNameMask,
               i);

      hfile = DimOpenDriver( szDriverName);
      if (hfile == WLAN_NODRIVER)
         break;

      if (pdl)
         {
         pdc = &pdl->adc[ pdl->ulDriverCount];
         strncpy( pdc->szDriverName, szDriverName, MIN( WLAN_DRVNAME_MAXLEN, strlen( szDriverName)));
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

do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

#if COMPILE_FAKEDRIVERNAME
   // TODO : query name of windows driver with OID_PRIVATE_WRAPPER_DRIVER_VERSION
   sprintf( szValue, "GenMac windows driver %s", pszDriverName);
#else

   // open the driver
   hfileDriver = DimOpenDriver( pszDriverName);
   if (hfileDriver == WLAN_NODRIVER)
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_DRIVER_NAME, szValue);
   if (rc != NO_ERROR)
      break;
#endif

   // check buffer
   if (strlen( szValue) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szValue);

   } while (FALSE);

// cleanup

#if !COMPILE_FAKEDRIVERNAME
// close the driver only if it is not the
// driver handling an open connection
if (hfileDriverUsed != hfileDriver)
   DimCloseDriver( hfileDriver);
#endif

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

   // check if this nic is wireless
   rc = OIDGET( hfile, OID_PRIVATE_WRAPPER_ISWIRELESS, ulNdisType);
   if (rc != NO_ERROR)
      break;
   if (ulNdisType == 0)
      {
      // not a wireless adapter
      DosClose( hfile);
      rc = ERROR_FILE_NOT_FOUND;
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
#if COMPILE_FAKEDRIVERVERSION
   pdrd->usMajorRev = 0;
   pdrd->usMinorRev = 99;
#else
   rc = OIDGET( hfileDriver, OID_PRIVATE_WRAPPER_DRIVER_VERSION, ulVersion);
   if (rc != NO_ERROR)
      break;
   pdrd->usMajorRev = SHORT1FROMMP( ulVersion);
   pdrd->usMinorRev = SHORT2FROMMP( ulVersion);
#endif

   // return data
   // .. TODO : CAP queries
   // -> OID_802_11_TX_POWER_LEVEL ge/set, returns NDIS_STATUS_NOT_SUPPORTED on error
   pdrd->ulCapabilities = WLAN_CAP_GET_SIGNAL    |
                          WLAN_CAP_ENCRYPTION    |
                          WLAN_CAP_INF_SIGNAL    |
                          WLAN_CAP_INF_CONFIG    |
                          WLAN_CAP_RADIO_CONTROL | /* implemented by this DIM ! */
                          WLAN_CAP_SET_CONFIG    |
                          WLAN_CAP_SCAN;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetSSIDInfo( HFILE hfileDriver, PSSIDDATA psd)
{
         APIRET         rc = NO_ERROR;
         NDIS_802_11_SSID ssid;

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
   psd->usStatus = _getStatus( hfileDriver);

   // get current SSID
   rc = OIDGET( hfileDriver, OID_802_11_SSID, ssid);
   if (rc != NO_ERROR)
      break;
   memset( psd->szSSID, 0, sizeof( psd->szSSID));
   strncpy( psd->szSSID, ssid.Ssid, MIN( ssid.SsidLength,  sizeof( psd->szSSID) - 1));

   // get current BSSID
   // ... TODO: is this required ?

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetSNRInfo( HFILE hfileDriver, PSIGNALDATA psd)
{
         APIRET         rc = NO_ERROR;
         LONG           lSignalLevel; // in dBm
         ULONG          ulLinkSpeed;

do
   {
   // check parms
   if (!psd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( psd, 0, sizeof( SIGNALDATA));

   // get currrent status
   psd->usStatus = _getStatus( hfileDriver);

   // ------------------------------------------------------

   // get signal level - typical values are -10 to -200
   // ...TODO: determine scale
   rc = OIDGET( hfileDriver, OID_802_11_RSSI, lSignalLevel);
   if (rc != NO_ERROR)
      break;

   // add 200 to have positive numbers
   // range in:  ------------------
   //            -200           -10
   // range out:                     ---------------------
   //                                0                 190
   lSignalLevel += 200;

   // scale to range between WLAN_QUAL_MINLEVEL and WLAN_QUAL_MAXLEVEL
   // range in:    0           95              190
   // range out:   0           30               60
   psd->usQuality = lSignalLevel * WLAN_QUAL_MAXLEVEL / 190;

   // get link speed
   rc = OIDGET( hfileDriver, OID_GEN_LINK_SPEED, ulLinkSpeed);
   if (rc != NO_ERROR)
      break;
   psd->usTxRate = (USHORT) (ulLinkSpeed / 10000);

   // not used in XWLan
   //   USHORT         usSignalLevel;
   //   USHORT         usNoiseLevel;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimSetupConnection( HFILE hfileDriver, PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         ULONG          ulMode;
         ULONG          ulPrivacyFilter;
         ULONG          ulAuthenticationMode;
         ULONG          ulEncryptionMode;
         ULONG          ulKeyLength;

         BYTE           bWEPData[ sizeof( NDIS_802_11_WEP) + MAX_WEPKEYDATALEN];
         PNDIS_802_11_WEP pwep = (PNDIS_802_11_WEP)bWEPData;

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
   // (data is cached below)
   if (fRadioDisabled)
      break;

   // set infrastructure mode

   // TODO: according to the docs it is required
   // to delete all keys set by OID_802_11_ADD_WEP
   // and OID_802_11_ADD_KEY when setting the mode !

   switch (WLAN_STATIONMODE_BSS)
      {
      default:
      case WLAN_STATIONMODE_BSS:
         ulMode = Ndis802_11Infrastructure;
         break;

      case WLAN_STATIONMODE_ADHOC:
         ulMode = Ndis802_11IBSS;
         break;
      }
   rc = OIDSET( hfileDriver, OID_802_11_INFRASTRUCTURE_MODE, ulMode);
   if (rc != NO_ERROR)
      break;

   // --------------------------------------------------

   if (ped)
      {

      // set privacy filter
      if (ped->usEncType == WLAN_ENC_DISABLED)
         ulPrivacyFilter = Ndis802_11PrivFilterAcceptAll;
      else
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
      rc = OIDSET( hfileDriver, OID_802_11_PRIVACY_FILTER, ulPrivacyFilter);
      if (rc != NO_ERROR)
         break;

      // ------------------------

      // set authentication mode
      switch (ped->usAuthType)
         {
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
      rc = OIDSET( hfileDriver, OID_802_11_AUTHENTICATION_MODE, ulAuthenticationMode);
      if (rc != NO_ERROR)
         break;

      // ------------------------

      // set/reset WEP keys
      if (ped->usEncType == WLAN_ENC_DISABLED)
         {
         // remove WEP keys
         for (i = 0; i < WLAN_KEY_COUNT; i++)
            {
            OIDSET( hfileDriver, OID_802_11_REMOVE_WEP, i);
            }

         // disable encryption
         ulEncryptionMode = Ndis802_11EncryptionDisabled;
         }
      else
         {
         // determine length of key data
         switch (ped->usEncType)
            {
            case WLAN_ENC_WEP64:
               ulKeyLength = 5;
               break;

            case WLAN_ENC_WEP128:
               ulKeyLength = 13;
               break;
            }

         // set WEP keys
         for (i = 0; i < WLAN_KEY_COUNT; i++)
            {
            memset( pwep, 0, sizeof( NDIS_802_11_WEP));
            pwep->Length    = sizeof( NDIS_802_11_WEP);
            pwep->KeyIndex  = i;
            pwep->KeyLength = ulKeyLength;
            memcpy( pwep->KeyMaterial, ped->auchKey[ i], ulKeyLength);

            // mark transmit key
            if ((ped->usTransmitKey  - 1) == i)
               pwep->KeyIndex |= 1 << 31;

            // set the key
            rc = OIDSET( hfileDriver, OID_802_11_ADD_WEP, bWEPData);
            }

         // enable WEP encryption
         ulEncryptionMode = Ndis802_11Encryption1Enabled;
         }

      // now set encryption mode
      rc = OIDSET( hfileDriver, OID_802_11_ENCRYPTION_STATUS, ulEncryptionMode);

      }

   // finally set SSID
   memset( &ssid, 0, sizeof( ssid));
   ssid.SsidLength = MIN( pcd->usNameLength, sizeof( ssid.Ssid));
   strncpy( ssid.Ssid, pcd->auchNetworkName, ssid.SsidLength);
   rc = OIDSET( hfileDriver, OID_802_11_SSID, ssid);
   if (rc != NO_ERROR)
      break;


   // TODO: Don't know how to handle pcd->usCreateNetwork
   // Win drivers seem to have to handle that automatically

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
   if ((fEnable) && (ulLinkStatus == NDIS_802_11_CONNECTED))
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
      // just disconnect (fDummy used to keep the macro satisfied)
      rc = OIDSET( hfileDriver, OID_802_11_DISASSOCIATE, fDummy);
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

