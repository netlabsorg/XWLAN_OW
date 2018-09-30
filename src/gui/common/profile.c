/****************************** Module Header *******************************
*
* Module Name: profile.c
*
* Wireless LAN Monitor GUI library profile module
*
* Copyright (c) WLan Project 2003
*
* $Id: profile.c,v 1.28 2009-08-13 21:14:55 cla Exp $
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
#define INCL_WIN
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define INCL_WTK
#include <wtk.h>

// headers of drvapi lib
#include <drvapi.h>

// define INI application used by this module
#define INI_APPNAME "Wireless LAN Monitor:StreamProfiles"

// headers of GUI lib
#include <common.h>
#include <profile1000.h>

#define __MODULE__ __APPNAME__ " Profile"            // macros
#include "macros.h"

typedef struct _COPYPRFDLG {
   HPOINTER       hptrSysIcon;
   HMODULE        hmodResource;
   PSZ            pszHelpLibrary;
   CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
} COPYPRFDLG, *PCOPYPRFDLG;


/* stream profile definitions */
#define SIG_STREAMPROFILE   0x4E414C57

typedef struct _VALUE {
   ULONG          ulValueId;
   ULONG          ulValueLen;
   ULONG          ulValue;   /* this member can also be start of string, binary data etc */
} VALUE, *PVALUE;

typedef struct _STREAMPROFILE {
   ULONG          ulSize;
   ULONG          ulSig;
   ULONG          ulValueCount;
   VALUE          av[1];
} STREAMPROFILE, *PSTREAMPROFILE;

#define VALUESIZE(pv)   ((ULONG)(FIELDOFFSET( VALUE, ulValue) + pv->ulValueLen))
#define PNEXTVALUE(pv)  ((PVALUE) ((PBYTE)pv + VALUESIZE(pv)))

/* stream profile value identifiers */
#define SPID_GLOBAL_CRC1000PROFILE                    0x01000

#define SPID_NAMEDATA_PROFILENAME                     0x01100

#define SPID_CONNECTIONDATA_CONNECTIONTYPE            0x01201
#define SPID_CONNECTIONDATA_CREATENETWORK             0x01202
#define SPID_CONNECTIONDATA_SSID                      0x01203
#define SPID_CONNECTIONDATA_NETWORKTYE                0x01204

#define SPID_ENCRYPTIONDATA_ENCRYPTIONTYPE            0x01300
#define SPID_ENCRYPTIONDATA_EXCLUDEUNENCRYPTED        0x01301
#define SPID_ENCRYPTIONDATA_AUTHENTIATIONTYPE         0x01302
#define SPID_ENCRYPTIONDATA_WEP_TRANSMITKEY           0x01303
#define SPID_ENCRYPTIONDATA_WEP_KEYDATA               0x01304
#define SPID_ENCRYPTIONDATA_WEP_KEYTYPE               0x01305
#define SPID_ENCRYPTIONDATA_WPA_PRESHAREDKEY          0x01306

#define SPID_CONFIGDATA_AUTOSCAN                      0x01400
#define SPID_CONFIGDATA_KEYGENERATOR                  0x01401
#define SPID_CONFIGDATA_LAUNCHBROWSER                 0x01402

#define SPID_TCPCFGDATA_CFGTYPE                       0x01500
#define SPID_TCPCFGDATA_IPADDRESS                     0x01501
#define SPID_TCPCFGDATA_NETMASK                       0x01502
#define SPID_TCPCFGDATA_USEGATEWAY                    0x01503
#define SPID_TCPCFGDATA_GATEWAYADDRESS                0x01504
#define SPID_TCPCFGDATA_USE_NAMESERVER                0x01505
#define SPID_TCPCFGDATA_NAMESERVERADDRESS             0x01506
#define SPID_TCPCFGDATA_DOMAIN                        0x01507
#define SPID_TCPCFGDATA_MTUTYPE                       0x01508
#define SPID_TCPCFGDATA_MTUSIZE                       0x01509

#define SPID_DHCPCFGDATA_ENABLECONFIGURE              0x01600
#define SPID_DHCPCFGDATA_RESETLOG                     0x01601
#define SPID_DHCPCFGDATA_RESETCLIENTDB                0x01602
#define SPID_DHCPCFGDATA_ENABLELOG                    0x01603
#define SPID_DHCPCFGDATA_ENABLEBEEP                   0x01604
#define SPID_DHCPCFGDATA_LOGFILE                      0x01605
#define SPID_DHCPCFGDATA_NUMLOGFILES                  0x01606
#define SPID_DHCPCFGDATA_LOGFILESIZEKB                0x01607
#define SPID_DHCPCFGDATA_OPTION_DNS                   0x01608
#define SPID_DHCPCFGDATA_OPTION_HOSTNAME              0x01609
#define SPID_DHCPCFGDATA_OPTION_STATICROUTES          0x01610
#define SPID_DHCPCFGDATA_EXECDNSAUPDATE               0x01611
#define SPID_DHCPCFGDATA_DNSAUPDATECMD                0x01612
#define SPID_DHCPCFGDATA_REJECTOTHEROPTIONS           0x01613
#define SPID_DHCPCFGDATA_IFOVERRIDE                   0x01614
#define SPID_DHCPCFGDATA_IFOVERRIDENR                 0x01615

#define IDT_IDSTR_DAMAGED_PROFILE           "<-- damaged"      // 20130601 AB hack, ToDo FIXME, currently not NLS aware


static APIRET _writeProfileData( HINI hini, PSZ pszProfileName, PPROFILEDATA ppd, BOOL fMergeNewValues);
//  // --------------------------------------------------------------------------
//
//  static VOID _decodeAndSetWepKey( PSZ pszBuffer, ULONG ulBuflen,
//                                   PBYTE pbKey, USHORT usEncType, USHORT usKeyType)
//  {
//  memset( pszBuffer, 0, ulBuflen);
//  WLanDecodeWepKey( pszBuffer, ulBuflen, pbKey, usEncType, usKeyType);
//  }
//
//  // -----------------------------------
//
//  static VOID _dumpBinProfile( PSZ pszTitle, ULONG ulCrc, PPROFILEDATA_1000 ppd1000)
//  {
//           ULONG          i;
//           CHAR           szKey[WLAN_KEY_COUNT][ WLAN_KEYSTRING_MAXLEN + 1];
//
//  if (ppd1000)
//     {
//
//     // determine
//     for (i = 0; i < WLAN_KEY_COUNT; i++)
//        {
//        if (ppd1000->ed1000.usEncType)
//           _decodeAndSetWepKey( szKey[ i], sizeof( szKey[ i]),
//                                ppd1000->ed1000.auchKey[ i],
//                                ppd1000->ed1000.usEncType,
//                                ppd1000->ed1000.auchKeyType[ i]);
//        else
//           strcpy(  szKey[ i], "<not set>");
//        }
//
//     xPmPrintf( "=========================================================== \n"
//             "%s \n"
//             "crc: 0x%08x \n"
//             "ulVersion 0x%08x \n"
//             "nd1000.usProfileNo %u \n"
//             "nd1000.szProfileName %s \n"
//             "cd1000.usConnType %u \n"
//             "cd1000.usCreateNetwork %u \n"
//             "cd1000.auchNetworkName %s \n"
//             "cd1000.usNameLength %u   \n"
//             "ed1000.usEncType %u          \n"
//             "ed1000.usExcludeUnencrypted %u \n"
//             "ed1000.usAuthType %u \n"
//             "ed1000.usTransmitKey %u      \n"
//             "ed1000.auchKey 0 %s \n"
//             "ed1000.auchKey 2 %s \n"
//             "ed1000.auchKey 3 %s \n"
//             "ed1000.auchKey 4 %s \n"
//             "ed1000.auchKeyType 0 %u \n"
//             "ed1000.auchKeyType 1 %u \n"
//             "ed1000.auchKeyType 2 %u \n"
//             "ed1000.auchKeyType 3 %u \n"
//             "cfgd1000.fIncludeInAutoScan %u \n"
//             "cfgd1000.ulKeyGenerator %u \n"
//             "tcd1000.ulCfgType %u \n"
//             "tcd1000.ulIpAddress 0x%08x \n"
//             "tcd1000.ulNetmask 0x%08x \n"
//             "tcd1000.fCfgGateway %u \n"
//             "tcd1000.ulGatewayAddress 0x%08x \n"
//             "tcd1000.fCfgNameserver %u  \n"
//             "tcd1000.ulNameserverAddress 0x%08x \n"
//             "tcd1000.szDomainName %s \n",
//             pszTitle,
//             ulCrc,
//             ppd1000->ulVersion,
//             ppd1000->nd1000.usProfileNo,
//             ppd1000->nd1000.szProfileName,
//             ppd1000->cd1000.usConnType,
//             ppd1000->cd1000.usCreateNetwork,
//             ppd1000->cd1000.auchNetworkName,
//             ppd1000->cd1000.usNameLength,
//             ppd1000->ed1000.usEncType,
//             ppd1000->ed1000.usExcludeUnencrypted,
//             ppd1000->ed1000.usAuthType,
//             ppd1000->ed1000.usTransmitKey,
//             szKey[ 0],
//             szKey[ 1],
//             szKey[ 2],
//             szKey[ 3],
//             ppd1000->ed1000.auchKeyType [0],
//             ppd1000->ed1000.auchKeyType [1],
//             ppd1000->ed1000.auchKeyType [2],
//             ppd1000->ed1000.auchKeyType [3],
//             ppd1000->cfgd1000.fIncludeInAutoScan,
//             ppd1000->cfgd1000.ulKeyGenerator,
//             ppd1000->tcd1000.ulCfgType,
//             ppd1000->tcd1000.ulIpAddress,
//             ppd1000->tcd1000.ulNetmask,
//             ppd1000->tcd1000.fCfgGateway,
//             ppd1000->tcd1000.ulGatewayAddress,
//             ppd1000->tcd1000.fCfgNameserver,
//             ppd1000->tcd1000.ulNameserverAddress,
//             ppd1000->tcd1000.szDomainName);
//     }
//
//  return;
//  }
//

// --------------------------------------------------------------------------

#define PEEKSTR(pv,v) _peekValue( pv, &v, sizeof( v), FALSE)
#define PEEKVAL(pv,v) _peekValue( pv, &v, sizeof( v), TRUE)
#define PEEKBIN(pv,v) _peekValue( pv, &v, sizeof( v), TRUE)

static BOOL _peekValue( PVALUE pv, PVOID pvValue, ULONG ulValueMaxLen, BOOL fForceLen)
{
         BOOL           fResult = FALSE;
         BOOL           fValueLenValid;
do
   {
   // check parms
   if ((!pv)  ||
       (!pvValue) ||
       (!ulValueMaxLen))
      break;

   // check size
   fValueLenValid = (fForceLen) ?
                       (ulValueMaxLen == pv->ulValueLen) :
                       (ulValueMaxLen >= pv->ulValueLen);
   if (!fValueLenValid)
      break;

   // hand over value
   if (!fForceLen)
      memset( pvValue, 0, ulValueMaxLen);
   memcpy( pvValue, &pv->ulValue, pv->ulValueLen);

   // done
   fResult = TRUE;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

#define ADDSTR(pv,c,i,v) _addValue( pv, &c, i, &v, strlen( v) + 1)
#define ADDVAL(pv,c,i,v) _addValue( pv, &c, i, &v, sizeof( v))
#define ADDBIN(pv,c,i,v) _addValue( pv, &c, i, &v, sizeof( v))

static PVALUE _addValue( PVALUE pv, PULONG pulValueCount, ULONG ulValueId, PVOID pvValue, ULONG ulValueLen)
{
         PVALUE         pvResult = pv;

do
   {
   // check parms
   if ((!pv)  ||
       (!pvValue))
      break;

   // add value and increase counter
   pv->ulValueId = ulValueId;
   pv->ulValueLen = ulValueLen;
   memcpy( &pv->ulValue, pvValue, pv->ulValueLen);
   if (pulValueCount)
       (*pulValueCount)++;

   // return pointer to next value item
   pvResult = PNEXTVALUE( pv);

   } while (FALSE);

return pvResult;
}

// --------------------------------------------------------------------------

static APIRET _readBinaryData( HINI hini, PSZ pszProfileName, PSTREAMPROFILE *ppsp)
{
         APIRET         rc = NO_ERROR;
         PSTREAMPROFILE psp = NULL;
         ULONG          ulSize = 0;

do
   {
   // check parm
   if ((!pszProfileName) ||
       (!*pszProfileName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get size of list
   ulSize = QueryExtInitDataSize( hini, INI_APPNAME, pszProfileName);
   if (!ulSize)
      {
      rc = LASTERROR;
      break;
      }

   // get memory
   psp = malloc( ulSize);
   if (!psp)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // read data
   if (!ReadExtInitData( hini, INI_APPNAME, pszProfileName, psp, ulSize, FALSE))
      {
      rc = LASTERROR;
      break;
      }

   // check size
   if (psp->ulSize != ulSize)
      {
      rc = ERROR_INVALID_DATA;
      break;
      }

   // check signature
   if (psp->ulSig != SIG_STREAMPROFILE)
      {
      rc = ERROR_INVALID_DATA;
      break;
      }

   // hand over pointer
   *ppsp = psp;

   } while (FALSE);

if (rc != NO_ERROR)
   {
   free( psp);
   psp = NULL;
   }
return rc;
}

// --------------------------------------------------------------------------

static VOID _convertToBinProfile( PPROFILEDATA_1000 ppd1000, PPROFILEDATA ppd)
{

do
   {
   if ((!ppd1000) ||
       (!ppd))
      break;

   // prepare binary block profile
   memset( ppd1000, 0, sizeof( PROFILEDATA_1000));

   // handle NAMEDATA
   strcpy( ppd1000->nd1000.szProfileName, ppd->nd.szProfileName);

   // handle CONNECTIONDATA - will not change, so copy blockwise
   memcpy( &ppd1000->cd1000, &ppd->cd, sizeof( ppd1000->cd1000));

   // handle ENCRYPTIONDATA - will not change, so copy blockwise
   memcpy( &ppd1000->ed1000, &ppd->ed, sizeof( ppd1000->ed1000));

   // handle CONFIGDATA
   ppd1000->cfgd1000.fIncludeInAutoScan  = ppd->cfgd.fIncludeInAutoScan;
   ppd1000->cfgd1000.ulKeyGenerator      = ppd->cfgd.ulKeyGenerator;

   // handle TCPCFGDATA
   ppd1000->tcd1000.ulCfgType            = ppd->tcd.ulCfgType;
   ppd1000->tcd1000.ulIpAddress          = ppd->tcd.ulIpAddress;
   ppd1000->tcd1000.ulNetmask            = ppd->tcd.ulNetmask;
   ppd1000->tcd1000.fCfgGateway          = ppd->tcd.fCfgGateway;
   ppd1000->tcd1000.ulGatewayAddress     = ppd->tcd.ulGatewayAddress;
   ppd1000->tcd1000.fCfgNameserver       = ppd->tcd.fCfgNameserver;
   ppd1000->tcd1000.ulNameserverAddress  = ppd->tcd.ulNameserverAddress;
   strcpy( ppd1000->tcd1000.szDomainName, ppd->tcd.szDomainName);

   } while (FALSE);

return;
}

// --------------------------------------------------------------------------

static APIRET _readProfileData( HINI hini, PSZ pszProfileName,
                                PPROFILEDATA ppd, PSTREAMPROFILE *ppspNewValues)
{
         APIRET         rc = NO_ERROR;
         ULONG          i, ulMemSize, ulMemFlags;
         BOOL           fProfileAvailable = FALSE;
         int            iProfileDamaged = FALSE;         // 20130601 AB damage in stream profile is marked
                                                         //             lower 2 bytes - number of first damaged value
                                                         //             upper 2 bytes - bit field position indicating sort of damage
         PROFILEDATA    pdTmp;

         PROFILEDATA_1000 pd1000;
         ULONG          ulOldProfileCrc = -1;
         ULONG          ulOldProfileCrcCheck = -1;

         PSTREAMPROFILE psp = NULL;

         PVALUE         pv;
         PVALUE         pvExit;
         BOOL           fValueValid;
         CHAR           szSSID[ WLAN_NETNAME_MAXLEN + 1];
         PVALUE         pvNewValue;

do
   {
   // if no profile data struct given, use temporary one
   if (!ppd)
      ppd = &pdTmp;

   // init all vars to defaults
   memset( ppd, 0, sizeof( PROFILEDATA));

   ppd->cd.usConnType                  = WLAN_STATIONMODE_BSS;
   ppd->ed.usEncType                   = WLAN_ENC_DISABLED;
   ppd->ed.usExcludeUnencrypted        = WLAN_FILTER_EXCLUDEUNENC;
   ppd->ed.usAuthType                  = WLAN_AUTHMODE_ANY;

   ppd->tcd.ulCfgType                  = DEFAULT_TCPCFG;
   ppd->tcd.ulMTUSize                  = DEFAULT_MTUSIZE;
   ppd->tcd.ulMTUType                  = DEFAULT_MTUTYPE;

   ppd->dhcpcfg.fEnableConfigure       = DEFAULT_DHCPCFG_ENABLECONFIGURE;
   ppd->dhcpcfg.fResetClientDb         = DEFAULT_DHCPCFG_RESETCLIENTDB;
   ppd->dhcpcfg.fEnableLog             = DEFAULT_DHCPCFG_ENABLELOG;
   ppd->dhcpcfg.fDhclientBeepEnable    = DEFAULT_DHCPCFG_DHCLIENTBEEP;
   ppd->dhcpcfg.fDhIfOverride    			 = DEFAULT_DHCPCFG_DHIFOVERRIDE;
   ppd->dhcpcfg.ulDhIfOverrideNr    	 = DEFAULT_DHCPCFG_DHIFOVERRIDENR;
   GetDefaultDHCPLogFile( ppd->dhcpcfg.szLogfile, sizeof( ppd->dhcpcfg.szLogfile));
   ppd->dhcpcfg.ulNumLogfiles          = DEFAULT_DHCPCFG_NUMLOGFILES;
   ppd->dhcpcfg.ulLogfileSizeKb        = DEFAULT_DHCPCFG_LOGFILESIZEKB;
   ppd->dhcpcfg.fResetLog              = DEFAULT_DHCPCFG_RESETLOG;
   ppd->dhcpcfg.fOptionDNS             = DEFAULT_DHCPCFG_OPTION_DNS;
   ppd->dhcpcfg.fOptionHostname        = DEFAULT_DHCPCFG_OPTIONS_HOSTNAME;
   ppd->dhcpcfg.fOptionStaticRoutes    = DEFAULT_DHCPCFG_STATICROUTES;
   ppd->dhcpcfg.fOptionClassOptions    = DEFAULT_DHCPCFG_CLASSOPTIONS;
   ppd->dhcpcfg.fExecDnsaUpdate        = DEFAULT_DHCPCFG_EXECDNSAUPDATE;
   strcpy( ppd->dhcpcfg.szDnsaUpdateCmd, DEFAULT_DHCPCFG_DNSAUPDATECMD);
   ppd->dhcpcfg.fRejectOtherOptions    = DEFAULT_DHCPCFG_REJECTOTHEROPTIONS;


   // if no profilename given, return "built-in" profile
   // to detect a hospot with DHCP
   if ((!pszProfileName) ||
       (!*pszProfileName))
      {
      fProfileAvailable  = TRUE;
      break;
      }

   // --------------------

   // first read
   rc = _readBinaryData( hini, pszProfileName, &psp);
   if (rc == NO_ERROR)
      {
      // get memory for unsupported values and initialize
      if (ppspNewValues)
         {
         *ppspNewValues = malloc( psp->ulSize);
         if (!*ppspNewValues)
            {
            rc = ERROR_NOT_ENOUGH_MEMORY;
            break;
            }
         memset( *ppspNewValues, 0, psp->ulSize);
         (*ppspNewValues)->ulSig = SIG_STREAMPROFILE;
         (*ppspNewValues)->ulSize = sizeof( STREAMPROFILE) - sizeof( VALUE);
         pvNewValue = (*ppspNewValues)->av;
         }

      // loop all vars
      for (i = 0, pv = psp->av; i < psp->ulValueCount; i++, pv = PNEXTVALUE( pv))
         {

         ulMemSize = sizeof(pv->ulValueId) + sizeof(pv->ulValueLen) + sizeof(pv->ulValue);  // length of header
         rc = DosQueryMem(pv, &ulMemSize, &ulMemFlags);
         if ( rc != NO_ERROR || !(ulMemFlags & PAG_READ) )
            { // invalid mem
            if (!iProfileDamaged) iProfileDamaged = i;
            iProfileDamaged |= 0x0001 << 16;
            break;
            }
         ulMemSize = pv->ulValueLen;
         rc = DosQueryMem( &(pv->ulValue), &ulMemSize, &ulMemFlags);
         if ( rc != NO_ERROR || !(ulMemFlags & PAG_READ) )
            { // invalid mem
            if (!iProfileDamaged) iProfileDamaged = i;
            iProfileDamaged |= 0x0002 << 16;
            break;
            }

         fValueValid = TRUE;

         switch (pv->ulValueId)
            {
            /* ==== global values ==== */

            case SPID_GLOBAL_CRC1000PROFILE:
               fValueValid  = PEEKVAL( pv, ulOldProfileCrcCheck);
               break;

            /* ==== NAMEDATA values ==== */

            case SPID_NAMEDATA_PROFILENAME:
               fValueValid  = PEEKSTR( pv, ppd->nd.szProfileName);
               break;

            /* ==== CONNECTIONDATA values ==== */

            case SPID_CONNECTIONDATA_CONNECTIONTYPE:
               fValueValid  = PEEKVAL( pv, ppd->cd.usConnType);
               break;

            case SPID_CONNECTIONDATA_CREATENETWORK:
               fValueValid  = PEEKVAL( pv, ppd->cd.usCreateNetwork);
               break;

            case SPID_CONNECTIONDATA_SSID:
               fValueValid = PEEKSTR( pv, szSSID);
               memset( ppd->cd.auchNetworkName, 0, sizeof( ppd->cd.auchNetworkName));
               ppd->cd.usNameLength = strlen( szSSID);
               memcpy( ppd->cd.auchNetworkName, szSSID, ppd->cd.usNameLength);
               break;

            case SPID_CONNECTIONDATA_NETWORKTYE:
               fValueValid  = PEEKVAL( pv, ppd->cd2.ulNetworkType);
               break;

            /* ==== ENCRYPTIONDATA values ==== */

            case SPID_ENCRYPTIONDATA_ENCRYPTIONTYPE:
               fValueValid  = PEEKVAL( pv, ppd->ed.usEncType);
               switch (ppd->ed.usEncType)
                  {
                  case WLAN_ENC_WEP64:
                  case WLAN_ENC_WEP128:
                     ppd->ed.keydata.wep.usTransmitKey = 1;
                     break;
                  }
               break;

            case SPID_ENCRYPTIONDATA_EXCLUDEUNENCRYPTED:
               fValueValid  = PEEKVAL( pv, ppd->ed.usExcludeUnencrypted);
               break;

            case SPID_ENCRYPTIONDATA_AUTHENTIATIONTYPE:
               fValueValid  = PEEKVAL( pv, ppd->ed.usAuthType);
               break;

            /* ==== ENCRYPTIONDATA values : WEP ==== */

            case SPID_ENCRYPTIONDATA_WEP_TRANSMITKEY:
               fValueValid  = PEEKVAL( pv, ppd->ed.keydata.wep.usTransmitKey);
               break;

            case SPID_ENCRYPTIONDATA_WEP_KEYDATA:
               fValueValid  = PEEKVAL( pv, ppd->ed.keydata.wep.auchKey);
               break;

            case SPID_ENCRYPTIONDATA_WEP_KEYTYPE:
               fValueValid  = PEEKVAL( pv, ppd->ed.keydata.wep.auchKeyType);
               break;

            /* ==== ENCRYPTIONDATA values : WPA ==== */

            case SPID_ENCRYPTIONDATA_WPA_PRESHAREDKEY:
               fValueValid  = PEEKSTR( pv, ppd->ed.keydata.wpa.szPsk);
               break;

            /* ==== CONFIGDATA values ==== */

            case SPID_CONFIGDATA_AUTOSCAN:
               fValueValid  = PEEKVAL( pv, ppd->cfgd.fIncludeInAutoScan);
               break;

            case SPID_CONFIGDATA_KEYGENERATOR:
               fValueValid  = PEEKVAL( pv, ppd->cfgd.ulKeyGenerator);
               break;

            case SPID_CONFIGDATA_LAUNCHBROWSER:
               fValueValid  = PEEKVAL( pv, ppd->cfgd.fLaunchWebBrowser);
               break;


            /* ==== TCPCFGDATA values ==== */

            case SPID_TCPCFGDATA_CFGTYPE:
               fValueValid  = PEEKVAL( pv, ppd->tcd.ulCfgType);
               break;

            case SPID_TCPCFGDATA_IPADDRESS:
               fValueValid  = PEEKVAL( pv, ppd->tcd.ulIpAddress);
               break;

            case SPID_TCPCFGDATA_NETMASK:
               fValueValid  = PEEKVAL( pv, ppd->tcd.ulNetmask);
               break;

            case SPID_TCPCFGDATA_USEGATEWAY:
               fValueValid  = PEEKVAL( pv, ppd->tcd.fCfgGateway);
               break;

            case SPID_TCPCFGDATA_GATEWAYADDRESS:
               fValueValid  = PEEKVAL( pv, ppd->tcd.ulGatewayAddress);
               break;

            case SPID_TCPCFGDATA_USE_NAMESERVER:
               fValueValid  = PEEKVAL( pv, ppd->tcd.fCfgNameserver);
               break;

            case SPID_TCPCFGDATA_NAMESERVERADDRESS:
               fValueValid  = PEEKVAL( pv, ppd->tcd.ulNameserverAddress);
               break;

            case SPID_TCPCFGDATA_DOMAIN:
               fValueValid  = PEEKSTR( pv, ppd->tcd.szDomainName);
               break;

            case SPID_TCPCFGDATA_MTUTYPE:
               fValueValid  = PEEKSTR( pv, ppd->tcd.ulMTUType);
               break;

            case SPID_TCPCFGDATA_MTUSIZE:
               fValueValid  = PEEKSTR( pv, ppd->tcd.ulMTUSize);
               break;

            /* ==== DHCPCFGDATA values ==== */

            case SPID_DHCPCFGDATA_ENABLECONFIGURE:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fEnableConfigure);
               break;

            case SPID_DHCPCFGDATA_RESETCLIENTDB:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fResetClientDb);
               break;

            case SPID_DHCPCFGDATA_ENABLELOG:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fEnableLog);
               break;

            case SPID_DHCPCFGDATA_ENABLEBEEP:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fDhclientBeepEnable);
               break;

            case SPID_DHCPCFGDATA_IFOVERRIDE:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fDhIfOverride);
               break;

            case SPID_DHCPCFGDATA_IFOVERRIDENR:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.ulDhIfOverrideNr);
               break;

            case SPID_DHCPCFGDATA_LOGFILE:
               fValueValid  = PEEKSTR( pv, ppd->dhcpcfg.szLogfile);
               break;

            case SPID_DHCPCFGDATA_NUMLOGFILES:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.ulNumLogfiles);
               break;

            case SPID_DHCPCFGDATA_LOGFILESIZEKB:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.ulLogfileSizeKb);
               break;

            case SPID_DHCPCFGDATA_RESETLOG:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fResetLog);
               break;

            case SPID_DHCPCFGDATA_OPTION_DNS:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fOptionDNS);
               break;

            case SPID_DHCPCFGDATA_OPTION_HOSTNAME:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fOptionHostname);
               break;

            case SPID_DHCPCFGDATA_OPTION_STATICROUTES:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fOptionStaticRoutes);
               break;

            case SPID_DHCPCFGDATA_EXECDNSAUPDATE:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fExecDnsaUpdate);
               break;

            case SPID_DHCPCFGDATA_DNSAUPDATECMD:
               fValueValid  = PEEKSTR( pv, ppd->dhcpcfg.szDnsaUpdateCmd);
               break;

            case SPID_DHCPCFGDATA_REJECTOTHEROPTIONS:
               fValueValid  = PEEKVAL( pv, ppd->dhcpcfg.fRejectOtherOptions);
               break;

            /* ==== unknown values ==== */

            default:
               // unsupported ID, may be of future version
               // store it if requested
               if ((ppspNewValues) && (pvNewValue))
                  {
                  // check if memory is accessable (is not in case of corrupted profile data)
                  ulMemSize = sizeof(pv->ulValueId) + sizeof(pv->ulValueLen) + sizeof(pv->ulValue); // length of header
                  rc = DosQueryMem(pv, &ulMemSize, &ulMemFlags);
                  if ( rc != NO_ERROR || !(ulMemFlags & PAG_READ) )
                     { // invalid mem
                     if (!iProfileDamaged) iProfileDamaged = i;
                     iProfileDamaged |= 0x0004 << 16;
                     break;
                     }
                  ulMemSize = pv->ulValueLen;
                  rc = DosQueryMem( pv, &ulMemSize, &ulMemFlags);
                  if ( rc != NO_ERROR || !(ulMemFlags & PAG_READ) || ulMemSize > 0xFFFF)
                     { // invalid mem
                     if (!iProfileDamaged) iProfileDamaged = i;
                     iProfileDamaged |= 0x0008 << 16;
                     break;
                     }
                  rc = DosQueryMem( pvNewValue, &ulMemSize, &ulMemFlags);
                  if ( rc != NO_ERROR || !(ulMemFlags & PAG_WRITE) )
                     { // invalid mem
                     if (!iProfileDamaged) iProfileDamaged = i;
                     iProfileDamaged |= 0x0010 << 16;
                     break;
                     }
                  memcpy( pvNewValue, pv, VALUESIZE( pv));
                  (*ppspNewValues)->ulSize += VALUESIZE( pv);
                  (*ppspNewValues)->ulValueCount++;
                  }
               break;

            } // switch (pv->ulValueId)

         } // for (i = 0, pv = psp->av; ...

      // stream profile read
      if (iProfileDamaged)
         {
         fProfileAvailable = FALSE;    // 20130531 AB set profile to not available when data points to invalid memory
         }
      else fProfileAvailable = TRUE;

      } // if (rc == NO_ERROR)

   // --------------------

   // load profile in binary block format
   rc = LoadProfile1000( pszProfileName, &pd1000);
   if (rc == NO_ERROR)
      {
      // calculate CRC
      rc = WtkCalcMemCRC32( &pd1000, sizeof( PROFILEDATA_1000), &ulOldProfileCrc);
      if (rc != NO_ERROR)
         {
         rc = NO_ERROR;
         break;
         }

// _dumpBinProfile( "loaded bin profile", ulOldProfileCrc, &pd1000);

      // don't use binary block profile if
      if (fProfileAvailable)
         {
         // - if checksum was not included in stream profile
         if (ulOldProfileCrcCheck == -1)
            break;
         // - checksum is equal
         if (ulOldProfileCrc == ulOldProfileCrcCheck)
            break;
         }

      // handle NAMEDATA
      strcpy( ppd->nd.szProfileName, pd1000.nd1000.szProfileName);

      // handle CONNECTIONDATA - will not change, so copy blockwise
      memcpy( &ppd->cd, &pd1000.cd1000, sizeof( pd1000.cd1000));

      // handle ENCRYPTIONDATA - will not change, so copy blockwise
      memcpy( &ppd->ed, &pd1000.ed1000, sizeof( pd1000.ed1000));

      // handle CONFIGDATA
      ppd->cfgd.fIncludeInAutoScan  = pd1000.cfgd1000.fIncludeInAutoScan;
      ppd->cfgd.ulKeyGenerator      = pd1000.cfgd1000.ulKeyGenerator;

      // handle TCPCFGDATA
      ppd->tcd.ulCfgType            = pd1000.tcd1000.ulCfgType;
      ppd->tcd.ulIpAddress          = pd1000.tcd1000.ulIpAddress;
      ppd->tcd.ulNetmask            = pd1000.tcd1000.ulNetmask;
      ppd->tcd.fCfgGateway          = pd1000.tcd1000.fCfgGateway;
      ppd->tcd.ulGatewayAddress     = pd1000.tcd1000.ulGatewayAddress;
      ppd->tcd.fCfgNameserver       = pd1000.tcd1000.fCfgNameserver;
      ppd->tcd.ulNameserverAddress  = pd1000.tcd1000.ulNameserverAddress;
      strcpy( ppd->tcd.szDomainName, pd1000.tcd1000.szDomainName);

      if (iProfileDamaged)                                              // 20130531 AB stream profile damaged, mark it into profile name
         {
         CHAR szTempBuf[PROFILE_NAME_MAXLEN + 1];

         fProfileAvailable = FALSE;                                     // set profile to not available when damaged
         while (strlen(ppd->nd.szProfileName) < sizeof(pd1000.nd1000.szProfileName) - 1)
            {  // fill profile name with blanks
            strcat(ppd->nd.szProfileName, " ");
            }
         sprintf(szTempBuf, " %.14s 0x%08X", IDT_IDSTR_DAMAGED_PROFILE, iProfileDamaged);                         // shorten NLS text for damaged profile if necessary and add failure code
         strcpy(&ppd->nd.szProfileName[sizeof(pd1000.nd1000.szProfileName) - 1 - strlen(szTempBuf)], szTempBuf);  // build new profile name

         DeleteProfile( pszProfileName );                               // delete damaged profile and create new one with
         strcpy(pszProfileName, ppd->nd.szProfileName);
         rc = _writeProfileData( hini, ppd->nd.szProfileName, ppd, FALSE);     // write new profile data
         if (rc != NO_ERROR)
            break;
         }
      else fProfileAvailable = TRUE;

      } // if (rc == NO_ERROR)

   } while (FALSE);

// if profile is available, clear rc
if (fProfileAvailable)
   rc = NO_ERROR;

// cleanup
if (psp) free( psp);
if (rc != NO_ERROR)
   {
   if ((ppspNewValues) && (*ppspNewValues))
      {
      free( *ppspNewValues);
      ppspNewValues = NULL;
      }
   }

return rc;
}

// --------------------------------------------------------------------------

static APIRET _writeProfileData( HINI hini, PSZ pszProfileName,
                                 PPROFILEDATA ppd, BOOL fMergeNewValues)
{
         APIRET         rc = NO_ERROR;

         PROFILEDATA_1000 pd1000;
         ULONG          ulOldProfileCrc = -1;

         PSTREAMPROFILE psp = NULL;
         PSTREAMPROFILE pspNewValues = NULL;
         ULONG          ulNewValueSize = 0;

         ULONG          ulMaxProfileSize;
         PVALUE         pv;

         CHAR           szSSID[ WLAN_NETNAME_MAXLEN + 1];

do
   {
   // check parms
   if ((!pszProfileName)  ||
       (!*pszProfileName) ||
       (!ppd))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get items of current stream profile
   // being written by newer versions,
   // providing upwards compatibility
   if (fMergeNewValues)
      {
      // read current
      rc = _readProfileData( hini, pszProfileName, NULL, &pspNewValues);
      if ((rc != NO_ERROR) && (rc != ERROR_FILE_NOT_FOUND))
         break;
      if ((pspNewValues) && (pspNewValues->ulValueCount))
         ulNewValueSize = pspNewValues->ulValueCount * sizeof( VALUE);
      }

   // get memory for stream profile - just overdo the size for safety
   ulMaxProfileSize = (4 * sizeof( PROFILEDATA)) + ulNewValueSize;
   psp = malloc( ulMaxProfileSize);
   if (!psp)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( psp, 0, ulMaxProfileSize);

   // -------------------- write binary block profile

   // write data
   _convertToBinProfile( &pd1000, ppd);
   rc = SaveProfile1000( pszProfileName, &pd1000);

   // calculate CRC - after saving it (version nmber gets set!)
   WtkCalcMemCRC32( &pd1000, sizeof( PROFILEDATA_1000), &ulOldProfileCrc);

// _dumpBinProfile( "saved bin profile", ulOldProfileCrc, &pd1000);

   // -------------------- write stream profile

   // prepare some data
   memset( szSSID, 0, sizeof( szSSID));
   memcpy( szSSID, ppd->cd.auchNetworkName, ppd->cd.usNameLength);

   // start at root and add all values
   pv = psp->av;

   pv = ADDVAL( pv, psp->ulValueCount, SPID_GLOBAL_CRC1000PROFILE,             ulOldProfileCrc);

   pv = ADDSTR( pv, psp->ulValueCount, SPID_NAMEDATA_PROFILENAME,              ppd->nd.szProfileName);

   pv = ADDVAL( pv, psp->ulValueCount, SPID_CONNECTIONDATA_CONNECTIONTYPE,     ppd->cd.usConnType);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_CONNECTIONDATA_CREATENETWORK,      ppd->cd.usCreateNetwork);
   pv = ADDSTR( pv, psp->ulValueCount, SPID_CONNECTIONDATA_SSID,               szSSID);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_CONNECTIONDATA_NETWORKTYE,         ppd->cd2.ulNetworkType);

   pv = ADDVAL( pv, psp->ulValueCount, SPID_ENCRYPTIONDATA_ENCRYPTIONTYPE,     ppd->ed.usEncType);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_ENCRYPTIONDATA_EXCLUDEUNENCRYPTED, ppd->ed.usExcludeUnencrypted);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_ENCRYPTIONDATA_AUTHENTIATIONTYPE,  ppd->ed.usAuthType);

   switch (ppd->ed.usEncType)
      {
      case WLAN_ENC_WEP64:
      case WLAN_ENC_WEP128:
         pv = ADDVAL( pv, psp->ulValueCount, SPID_ENCRYPTIONDATA_WEP_TRANSMITKEY,    ppd->ed.keydata.wep.usTransmitKey);
         pv = ADDVAL( pv, psp->ulValueCount, SPID_ENCRYPTIONDATA_WEP_KEYDATA,        ppd->ed.keydata.wep.auchKey);
         pv = ADDVAL( pv, psp->ulValueCount, SPID_ENCRYPTIONDATA_WEP_KEYTYPE,        ppd->ed.keydata.wep.auchKeyType);
         break;

      case WLAN_ENC_WPA_PSK:
      case WLAN_ENC_WPA2_PSK:
         pv = ADDSTR( pv, psp->ulValueCount, SPID_ENCRYPTIONDATA_WPA_PRESHAREDKEY,   ppd->ed.keydata.wpa.szPsk);
         break;
      }

   pv = ADDVAL( pv, psp->ulValueCount, SPID_CONFIGDATA_AUTOSCAN,               ppd->cfgd.fIncludeInAutoScan);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_CONFIGDATA_KEYGENERATOR,           ppd->cfgd.ulKeyGenerator);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_CONFIGDATA_LAUNCHBROWSER,          ppd->cfgd.fLaunchWebBrowser);

   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_CFGTYPE,                ppd->tcd.ulCfgType);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_IPADDRESS,              ppd->tcd.ulIpAddress);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_NETMASK,                ppd->tcd.ulNetmask);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_USEGATEWAY,             ppd->tcd.fCfgGateway);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_GATEWAYADDRESS,         ppd->tcd.ulGatewayAddress);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_USE_NAMESERVER,         ppd->tcd.fCfgNameserver);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_NAMESERVERADDRESS,      ppd->tcd.ulNameserverAddress);
   pv = ADDSTR( pv, psp->ulValueCount, SPID_TCPCFGDATA_DOMAIN,                 ppd->tcd.szDomainName);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_MTUTYPE,                ppd->tcd.ulMTUType);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_TCPCFGDATA_MTUSIZE,                ppd->tcd.ulMTUSize);

   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_ENABLECONFIGURE,       ppd->dhcpcfg.fEnableConfigure);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_RESETCLIENTDB,         ppd->dhcpcfg.fResetClientDb);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_ENABLELOG,             ppd->dhcpcfg.fEnableLog);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_ENABLEBEEP,            ppd->dhcpcfg.fDhclientBeepEnable);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_IFOVERRIDE,            ppd->dhcpcfg.fDhIfOverride);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_IFOVERRIDENR,          ppd->dhcpcfg.ulDhIfOverrideNr);
   pv = ADDSTR( pv, psp->ulValueCount, SPID_DHCPCFGDATA_LOGFILE,               ppd->dhcpcfg.szLogfile);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_NUMLOGFILES,           ppd->dhcpcfg.ulNumLogfiles);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_LOGFILESIZEKB,         ppd->dhcpcfg.ulLogfileSizeKb);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_RESETLOG,              ppd->dhcpcfg.fResetLog);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_OPTION_DNS,            ppd->dhcpcfg.fOptionDNS);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_OPTION_HOSTNAME,       ppd->dhcpcfg.fOptionHostname);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_OPTION_STATICROUTES,   ppd->dhcpcfg.fOptionStaticRoutes);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_EXECDNSAUPDATE,        ppd->dhcpcfg.fExecDnsaUpdate);
   pv = ADDSTR( pv, psp->ulValueCount, SPID_DHCPCFGDATA_DNSAUPDATECMD,         ppd->dhcpcfg.szDnsaUpdateCmd);
   pv = ADDVAL( pv, psp->ulValueCount, SPID_DHCPCFGDATA_REJECTOTHEROPTIONS,    ppd->dhcpcfg.fRejectOtherOptions);

   // add newer values
   if ((fMergeNewValues) &&
       (pspNewValues)   &&
       (pspNewValues->ulValueCount))
      {
      memcpy( pv, pspNewValues->av, ulNewValueSize);
      psp->ulValueCount += pspNewValues->ulValueCount;
      pv = (PVALUE)(PBYTE)pv + ulNewValueSize;
      }

   // write stream profile
   psp->ulSize = (PBYTE) pv - (PBYTE) psp;
   psp->ulSig  = SIG_STREAMPROFILE;

   // save data
   if (!WriteExtInitData( hini, INI_APPNAME, pszProfileName, psp, psp->ulSize))
      {
      rc = LASTERROR;
      break;
      }

   } while (FALSE);

// cleanup
if (psp)          free( psp);
if (pspNewValues) free( pspNewValues);
return rc;
}

// ==========================================================================

APIRET LoadProfile( PSZ pszProfileName, PPROFILEDATA ppd)
{
return _readProfileData( HINI_USERPROFILE, pszProfileName, ppd, NULL);
}

// --------------------------------------------------------------------------

APIRET SaveProfile( PSZ pszProfileName, PPROFILEDATA ppd)
{
return _writeProfileData( HINI_USERPROFILE, pszProfileName, ppd, TRUE);
}

// --------------------------------------------------------------------------

APIRET DeleteProfile(  PSZ pszProfileName)
{
         APIRET         rc = NO_ERROR;

do
   {
   // exit if no profile active
   if ((!pszProfileName)  ||
       (!*pszProfileName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // delete old profile
   DeleteProfile1000(  pszProfileName);

   // delete profile
   DELETEINITDATA( pszProfileName, NULL);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

BOOL IsProfileAvailable( PSZ pszProfileName)
{
         BOOL           fResult = FALSE;
         ULONG          ulSize;
         ULONG          ulSize1000;

// get size of list
ulSize     = INITDATASIZE( pszProfileName);
ulSize1000 = QueryInitDataSize( INI_APPNAME_1000, pszProfileName);
return ((ulSize > 0) || (ulSize1000 > 0));
}

// --------------------------------------------------------------------------

static int _Optlink _comparevalues ( const void *pvalueKey, const void *pvalueElement)
{
return stricmp( (PSZ)pvalueKey, (PSZ)pvalueElement);
}

APIRET GetProfileList( PSZ pszBuffer, PULONG pulBuflen)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         ULONG          ulSize;
         ULONG          ulSize1000;
         PSZ            pszBuffer1000;

         PSZ            pszItem;
         PSZ            pszSortItem;
         PSZ            pszNextItem;

         ULONG          ulItemCount = 0;
         ULONG          ulItemMaxSize = 0;
         ULONG          ulListSize;
         PVOID          pvList = NULL;

do
   {
   // check parms
   if (!pulBuflen)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get size of list
   ulSize     = INITDATASIZE( NULL);
   ulSize1000 = QueryInitDataSize( INI_APPNAME_1000, NULL);

   // we are done if only size requested
   if (!pszBuffer)
      {
      *pulBuflen = ulSize + ulSize1000;
      break;
      }

   // check buffer size
   if (ulSize + ulSize1000 > *pulBuflen)
      {
      rc = ERROR_MORE_DATA;
      break;
      }

   // read the data
   if (ulSize)
      rc += (!READINITDATAP( NULL, pszBuffer, ulSize));
   if (ulSize1000)
      {
      pszBuffer1000 = (ulSize) ? pszBuffer + ulSize - 1 : pszBuffer;
      rc += (!ReadInitData( INI_APPNAME_1000, NULL, pszBuffer1000, ulSize1000));
      }

   if (rc != NO_ERROR)
      {
      rc = LASTERROR;
      break;
      }

   // count list items
   pszItem = pszBuffer;
   ulItemCount = 0;
   while (*pszItem)
      {
      ulItemCount++;
      ulItemMaxSize = MAX( ulItemMaxSize, strlen( pszItem) + 1);
      pszItem = NEXTSTR( pszItem);
      }

   // now create a sort list
   ulListSize = ulItemMaxSize * ulItemCount;
   pvList = malloc( ulListSize);
   if (!pvList)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // copy items to sort list
   pszSortItem = pvList;
   pszItem = pszBuffer;
   for (i = 0; i < ulItemCount; i++)
      {
      strcpy( pszSortItem, pszItem);
      pszSortItem += ulItemMaxSize;
      pszItem = NEXTSTR( pszItem);
      }

   // sort list
   qsort( (PSZ) pvList, (UINT) ulItemCount, (UINT) ulItemMaxSize, _comparevalues);

   // copy items back to buffer
   memset( pszBuffer, 0, *pulBuflen);
   pszSortItem = pvList;
   pszItem = pszBuffer;
   for (i = 0; i < ulItemCount; i++)
      {
      strcpy( pszItem, pszSortItem);
      pszSortItem += ulItemMaxSize;

      // skip to next item, if not equal to next sort item
      if (strcmp( pszItem, pszSortItem))
         pszItem = NEXTSTR( pszItem);
      }

   } while (FALSE);

// cleanup
if (pvList) free( pvList);
return rc;
}


// --------------------------------------------------------------------------

APIRET ExportProfile( PSZ pszProfileName, PSZ pszFilename)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA    pd;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];

do
   {
   // check parms
   if ((!pszProfileName)  ||
       (!*pszProfileName) ||
       (!pszFilename))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // export binary format first
   rc = ExportProfile1000( pszProfileName, pszFilename);

   // open specified file
   strcpy( szTempName, pszFilename);
   hini = PrfOpenProfile( CURRENTHAB, szTempName);
   if (!hini)
      {
      rc = LASTERROR;
      break;
      }

   // make sure to delete all previously exported profiles within this file
   WRITEEXTINITDATA( hini, NULL, pd);

   // load profile
   rc = LoadProfile( pszProfileName, &pd);
   if (rc != NO_ERROR)
      break;

   // write profile data
   rc = _writeProfileData( hini, pszProfileName, &pd, FALSE);
   if (rc != NO_ERROR)
      break;

   } while (FALSE);

// cleanup
if (hini)
   {
   PrfCloseProfile( hini);
   DosMove( pszFilename, pszFilename); // preserve case of filename
   }
return rc;
}

// --------------------------------------------------------------------------

APIRET ImportProfile( PSZ pszFilename, PSZ pszBuffer, ULONG ulBufLen)
{
         APIRET         rc = NO_ERROR;
         PROFILEDATA    pd;
         HINI           hini = NULLHANDLE;
         CHAR           szTempName[ _MAX_PATH];
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 2];
         ULONG          ulVersionNumber;

do
   {
   // check parms
   if ((!pszFilename) ||
       (!*pszFilename))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // open specified file
   strcpy( szTempName, pszFilename);
   hini = PrfOpenProfile( CURRENTHAB, szTempName);
   if (!hini)
      {
      rc = LASTERROR;
      break;
      }

   // read profile name
   if (!READEXTINITDATAP( hini, NULL, szProfileName, sizeof( szProfileName)))
      {
      rc = ERROR_INVALID_DATA;
      break;
      }

   // read profile
   if (_readProfileData( hini, szProfileName, &pd, NULL) != NO_ERROR)
      {
      rc = LASTERROR;
      break;
      }

   // check for unique profile name
   GetUniqueProfileName( &pd);

   // check buffer
   if (strlen( pd.nd.szProfileName) + 1 > ulBufLen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   strcpy( pszBuffer, pd.nd.szProfileName);

   // write new profile
   rc = SaveProfile( pd.nd.szProfileName, &pd);

   } while (FALSE);

// cleanup
if (hini)
   {
   PrfCloseProfile( hini);
   DosMove( pszFilename, pszFilename); // preserve case of filename
   }
return rc;
}

// --------------------------------------------------------------------------

APIRET GetUniqueProfileName( PPROFILEDATA ppd)
{
         APIRET         rc = NO_ERROR;
         ULONG          i = 0;
         BOOL           f;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];

do
   {
   // check parms
   if (!ppd)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // if profile does not exist, everything is fine
   if (!IsProfileAvailable( ppd->nd.szProfileName))
      break;

   // generate new name
   i = 0;
   while (TRUE)
      {
      i++;
      sprintf( szProfileName, "%s:%u", ppd->nd.szProfileName, i);
      if (!IsProfileAvailable( szProfileName))
         break;
      }

   // hand over new name
   strcpy( ppd->nd.szProfileName, szProfileName);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static MRESULT EXPENTRY _NewProfileNameDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2)
{
         BOOL           fResult;
         APIRET         rc;

         CHAR           szHelpTitle[ 64];
         PCOPYPRFDLG    pcpd = WinQueryWindowPtr( hwnd, QWL_USER);

switch (msg)
   {

   case WM_INITDLG:
      {
      // save window data ptr
      pcpd = (PCOPYPRFDLG) mp2;
      WinSetWindowPtr( hwnd, QWL_USER, pcpd);
      if (!pcpd)
         {
         WinPostMsg( hwnd, WM_QUIT, 0, 0);
         break;
         }

      // set sysmenu icon
      WinSendMsg( hwnd, WM_SETICON, (MPARAM) pcpd->hptrSysIcon, 0L);

      // create help instance
      if (pcpd->pszHelpLibrary)
         {
         LOADSTRING( pcpd->hmodResource, IDSTR_HELPTITLE, szHelpTitle);
         WtkCreateHelpInstance( hwnd, szHelpTitle, pcpd->pszHelpLibrary);
         }

      SETTEXTLIMIT( hwnd, IDENT_NEWPRFNAME, pcpd->szProfileName);
      SETFOCUS( hwnd, IDENT_NEWPRFNAME);

      return (MRESULT) TRUE;
      }
      break; // case WM_INITDLG:

   // -------------------------------

   case WM_COMMAND:
      if (!pcpd)
         break;

      switch (LONGFROMMP( mp1))
         {
         case IDPBS_OK:
            QUERYTEXTVALUE( hwnd, IDENT_NEWPRFNAME, pcpd->szProfileName);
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

   case WM_HELP:
      WtkDisplayHelpPanel( hwnd, IDPNL_HOTSPOT_NEWPROFILE);
      return (MRESULT) 0;
      break;

   // -------------------------------

   case WM_DESTROY:
      // destroy help instance
      if (pcpd->pszHelpLibrary)
         WtkDestroyHelpInstance( hwnd);
      break;

   } //switch (msg)

return WinDefDlgProc(hwnd,msg,mp1,mp2);
}

// --------------------------------------------------------------------------

ULONG CopyProfileDialog( HWND hwndOwner, HWND hwndParent, HMODULE hmodResource,
                         PSZ pszHelpLibrary, HPOINTER hptrSysIcon,
                         PSZ pszBuffer, ULONG ulBuflen)
{
         ULONG          ulResult = DID_ERROR;
         COPYPRFDLG     cpd;

do
   {
   // check parms
   if ((!pszBuffer) ||
       (!ulBuflen))
      break;

   // launch dialog
   memset( &cpd, 0, sizeof( COPYPRFDLG));
   cpd.hptrSysIcon    = hptrSysIcon;
   cpd.hmodResource   = hmodResource;
   cpd.pszHelpLibrary = pszHelpLibrary;
   ulResult = WinDlgBox( hwndOwner, hwndParent, _NewProfileNameDlgProc, hmodResource, IDDLG_NEWPROFILE, &cpd);
   if (ulResult != DID_OK)
      break;

   // check buffer
   if (strlen( cpd.szProfileName) + 1 > ulBuflen)
      {
      ulResult = DID_ERROR;
      break;
      }

   // hand over result
   strcpy( pszBuffer, cpd.szProfileName);

   } while (FALSE);

return ulResult;
}

