/****************************** Module Header *******************************
*
* Module Name: drvaccess.c
*
* Wireless LAN driver API library driver access module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvaccess.c,v 1.18 2009-04-25 20:16:09 cla Exp $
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

#define COMPILE_ENABLEVERBOSEOUTPUT 0
#define COMIPLE_DISCARD_UNUSED_DIM 1

#pragma strings(readonly)

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <builtin.h>

#define INCL_WTK
#include <wtk.h>

#include <drvapi.h>
#include <drvapi.ih>

#define AB_LOG  0
#include "ab_log.h"

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DRIVERACCESS
#include <trcapi.h>

#include <dim.h>

// function pointer definitions
/* DimIsDriverSupported      */ typedef BOOL   APIENTRY (FNIDS)   (PSZ pszDriverName);
/* DimVerifyVersion          */ typedef APIRET APIENTRY (FNVV)    (ULONG ulVersion);
/* DimQueryModuleIdentifier  */ typedef ULONG  APIENTRY (FNQMI)   (VOID);
/* DimQueryAvailableDrivers  */ typedef HFILE  APIENTRY (FNQAD)   (PDRIVERLIST pdl, PULONG pulDriverCount);
/* DimQueryDriverTitle       */ typedef APIRET APIENTRY (FNQDT)   (PSZ pszDriverName, PSZ pszBuffer, ULONG ulBuflen);
/* DimOpenDriver             */ typedef HFILE  APIENTRY (FNOD)    (PSZ pszDriverName);
/* DimGetDriverInfo          */ typedef APIRET APIENTRY (FNGDI)   (HFILE hfileDriver, PDRIVERREVDATA pdrd);
/* DimGetSSIDInfo            */ typedef APIRET APIENTRY (FNGSSIDI)(HFILE hfileDriver, PSSIDDATA psd);
/* DimGetSNRInfo             */ typedef APIRET APIENTRY (FNGSNRI) (HFILE hfileDriver, PSIGNALDATA psd);
/* DimSetupConnection        */ typedef APIRET APIENTRY (FNSC)    (HFILE hfileDriver, PCONNECTIONDATA pcd, PENCRYPTIONDATA ped);
/* DimEnableRadio            */ typedef APIRET APIENTRY (FNER)    (HFILE hfileDriver, BOOL fEnable);
/* DimQueryIpInterface       */ typedef APIRET APIENTRY (FNQII)   (HFILE hfileDriver, PULONG pulInterface);
/* DimCloseDriver            */ typedef APIRET APIENTRY (FNCD)    (HFILE hfileDriver);
/* DimScan                   */ typedef APIRET APIENTRY (FNS)     (HFILE hfileDriver, PSCANINFOLIST psil, PULONG pulInfoCount);
/* WLanGetDriverMode         */ typedef APIRET APIENTRY (FNGDM)   (HFILE hfileDriver, ULONG ulMode, PULONG pulValue);
/* WLanSetDriverMode         */ typedef APIRET APIENTRY (FNSDM)   (HFILE hfileDriver, ULONG ulMode, ULONG ulValue);

typedef FNIDS     *PFNIDS;
typedef FNVV      *PFNVV;
typedef FNQMI     *PFNQMI;
typedef FNQAD     *PFNQAD;
typedef FNQDT     *PFNQDT;
typedef FNOD      *PFNOD;
typedef FNGDI     *PFNGDI;
typedef FNGSSIDI  *PFNGSSIDI;
typedef FNGSNRI   *PFNGSNRI;
typedef FNSC      *PFNSC;
typedef FNER      *PFNER;
typedef FNQII     *PFNQII;
typedef FNCD      *PFNCD;
typedef FNS       *PFNS;
typedef FNGDM     *PFNGDM;
typedef FNSDM     *PFNSDM;

typedef struct _DIM {
  HMODULE        hmod;
  ULONG          ulModuleId;
  CHAR           szModuleBaseName[ 32];
  ULONG          ulDriverCount;
  PFNIDS         pfnids;
  PFNVV          pfnvv;
  PFNQMI         pfnqmi;
  PFNQAD         pfnqad;
  PFNQDT         pfnqdt;
  PFNOD          pfnod;
  PFNGDI         pfngdi;
  PFNGSSIDI      pfngssidi;
  PFNGSNRI       pfngsnri;
  PFNSC          pfnsc;
  PFNER          pfner;
  PFNQII         pfnqii;
  PFNCD          pfncd;
  PFNS           pfns;
  PFNGDM         pfngdm;
  PFNSDM         pfnsdm;
} DIM, *PDIM;

// internal macro
#define LOADFUNCPTR(p)                                     \
rc = DosQueryProcAddr( *phmod, 0, __FUNCTION__, (PFN*)&p); \
if (rc != NO_ERROR)                                        \
   break;                                                  \

// ##########################################################################

#define MAX_MODULES 64
#define MAX_DRIVERS 64

// global data
static   ULONG          ulUsedCount          = 0;
static   PDIM           padim                = NULL;
static   ULONG          ulModuleCount        = 0;
static   PDRIVERLIST    pdlGlobal            = NULL;
static   ULONG          ulGlobalCapabilities = 0;

// ##########################################################################

static VOID _decodeAndSetWepKey( PSZ pszBuffer, ULONG ulBuflen,
                                 PBYTE pbKey, USHORT usEncType, USHORT usKeyType)
{
memset( pszBuffer, 0, ulBuflen);
WLanDecodeWepKey( pszBuffer, ulBuflen, pbKey, usEncType, usKeyType);
}

// -----------------------------------

static VOID _dumpConnectionData( APIRET rc, PSZ pszDriver,
                                 PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         ULONG          i;
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         CHAR           szKey[WLAN_KEY_COUNT][ WLAN_KEYSTRING_MAXLEN + 1];

if (pcd)
   {
   int iTemp;

   TraceAB("_dumpConnectionData\n");
   memset( szSSID, 0, sizeof( szSSID));
   if (pcd->usNameLength > sizeof( szSSID) - 1) iTemp = sizeof( szSSID) - 1;
   else iTemp = pcd->usNameLength;
   _strncpy_s( szSSID, pcd->auchNetworkName, iTemp);

   TrcMsgLine( TRC_MSGTYPE, "Connection Data");
   TrcModifyIndent( 1);
   TrcMsgLine( TRC_MSGTYPE, "rc: %u",                rc);
   TrcMsgLine( TRC_MSGTYPE, "driver: %s",            (pszDriver) ? pszDriver : "");
   TrcMsgLine( TRC_MSGTYPE, "cd.usConnType %u",      pcd->usConnType);
   TrcMsgLine( TRC_MSGTYPE, "cd.usCreateNetwork %u", pcd->usCreateNetwork);
   TrcMsgLine( TRC_MSGTYPE, "cd.auchNetworkName %s", szSSID);
   TrcMsgLine( TRC_MSGTYPE, "cd.usNameLength %u",    pcd->usNameLength);
   TrcModifyIndent( -1);

   if (ped)
      {

      TrcMsgLine( TRC_MSGTYPE, "Encryption Data");
      TrcModifyIndent( 1);

      TrcMsgLine( TRC_MSGTYPE, "ed.usEncType %u",            ped->usEncType);
      TrcMsgLine( TRC_MSGTYPE, "ed.usExcludeUnencrypted %u", ped->usExcludeUnencrypted);
      TrcMsgLine( TRC_MSGTYPE, "ed.usAuthType %u",           ped->usAuthType);

      switch (ped->usEncType)
         {
         case WLAN_ENC_WEP64:
         case WLAN_ENC_WEP128:
            // decode keys to readable format
            for (i = 0; i < WLAN_KEY_COUNT; i++)
               {
               if (ped->usEncType)
                  _decodeAndSetWepKey( szKey[ i], sizeof( szKey[ i]),
                                       ped->keydata.wep.auchKey[ i],
                                       ped->usEncType,
                                       ped->keydata.wep.auchKeyType[ i]);
               else
                  _strncpy_s(  szKey[ i], "<not set>", sizeof(szKey[ i]) - 1 );

               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.usTransmitKey %u",  ped->keydata.wep.usTransmitKey);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKey 0 %s",      szKey[ 0]);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKey 1 %s",      szKey[ 1]);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKey 2 %s",      szKey[ 2]);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKey 3 %s",      szKey[ 3]);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKeyType 0 %u",  ped->keydata.wep.auchKeyType [0]);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKeyType 1 %u",  ped->keydata.wep.auchKeyType [1]);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKeyType 2 %u",  ped->keydata.wep.auchKeyType [2]);
               TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wep.auchKeyType 3 %u",  ped->keydata.wep.auchKeyType [3]);
               }
            break;

         case WLAN_ENC_WPA_PSK:
         case WLAN_ENC_WPA2_PSK:
            TrcMsgLine( TRC_MSGTYPE, "ed.keydata.wpa.szPsk **************");
            break;

         } // switch (ped->usEncType)

      TrcModifyIndent( -1);

      } // if (ped)

   }

return;
}

// ##########################################################################

static BOOL _isApiInterfaceInitialized( VOID)
{
         BOOL           fIsInitialized = FALSE;

DosEnterCritSec();
fIsInitialized = ((ulUsedCount > 0)    &&
                  (padim)              &&
                  (ulModuleCount > 0) &&
                  (pdlGlobal));
DosExitCritSec();
return fIsInitialized;
}

// --------------------------------------------------------------------------

static PDIM _getModuleFromDriverName( PSZ pszDriverName)
{
         PDIM           pdimResult = NULL;
         ULONG          i;
         PDIM           pdim;

do
   {
   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   for (i = 0, pdim = padim; i < ulModuleCount; i++, pdim++)
      {
      if (pdim->pfnids( pszDriverName))
         {
         pdimResult = pdim;
         break;
         }
      }

   } while (FALSE);

return pdimResult;
}

// --------------------------------------------------------------------------

static PDRIVERCONFIG _getConfigFromDriverHandle( HFILE hfileDriver)
{
         PDRIVERCONFIG  pdcResult = NULL;
         PDRIVERCONFIG  pdc;
         ULONG          i;

do
   {
   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   // first, check for module handle
   for (i = 0, pdc = pdlGlobal->adc; i < pdlGlobal->ulDriverCount; i++, pdc++)
      {
      if (pdc->hfileDriver == hfileDriver)
         {
         pdcResult = pdc;
         break;
         }
      }

   } while (FALSE);

return pdcResult;
}

// --------------------------------------------------------------------------

static PDIM _getModuleFromDriverHandle( HFILE hfileDriver)
{
         PDIM           pdimResult = NULL;

         ULONG          i;
         PDRIVERCONFIG  pdc;
         PDIM           pdim;

do
   {
   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   // first, check for module handle
   pdc = _getConfigFromDriverHandle( hfileDriver);
   if (!pdc)
      break;


   // now check for DIM entry
   for (i = 0, pdim = padim; i < ulModuleCount; i++, pdim++)
      {
      if (pdim->hmod == pdc->hmod)
         {
         pdimResult = pdim;
         break;
         }
      }

   } while (FALSE);

return pdimResult;
}

// --------------------------------------------------------------------------

static BOOL _storeDriverHandle( HFILE hfileDriver, PSZ pszDriverName)
{
         BOOL           fResult = FALSE;

         ULONG          i;
         PDRIVERCONFIG  pdc;
         HMODULE        hmod = NULLHANDLE;

do
   {
   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      break;

   // search driver config entry and store handle
   for (i = 0, pdc = pdlGlobal->adc; i < pdlGlobal->ulDriverCount; i++, pdc++)
      {
      if (!strcmp( pdc->szDriverName, pszDriverName))
         {
         pdc->hfileDriver = hfileDriver;
         fResult = TRUE;
         break;
         }
      }

   } while (FALSE);

return fResult;
}

// ##########################################################################

APIRET WLanDriverAccessInitialize( VOID)
{
         APIRET         rc = NO_ERROR;
         ULONG          i,j;

         CHAR           szError[ 32];
         CHAR           szModule[ _MAX_PATH];
         HMODULE        ahmod[ MAX_MODULES];
         PHMODULE       phmod;

         PSZ            pszUnloadReason;

         ULONG          ulDimTableSize;
         ULONG          ulDriverTableSize;
         ULONG          ulDriverCount = 0;

         PDIM           pdim;
         PDIM           pdimCheckId;
         PDRIVERLIST    pdl = NULL;

         PDRIVERCONFIG  pdcGlobal;
         PDRIVERCONFIG  pdc;

         DRIVERREVDATA  drd;
         HFILE          hfileDriver;

TRC_FUNCENTER;

DosEnterCritSec();

do
   {

   if (ulUsedCount)
      {
      // already in use, just increase count
      ulUsedCount++;
      break;
      }

   // load modules
   TraceAB("wlanDriverAccessInitialize\n");
   ulModuleCount = MAX_MODULES;
   rc = WtkLoadModules( (PFN)__FUNCTION__, ahmod, &ulModuleCount, "*.dim;xwlan\\*.dim");
   TrcMsgLine( TRC_MSGTYPE, "%u: Loading Driver Modules, count %u", rc, ulModuleCount);
   if (rc != NO_ERROR)
      break;

   TraceAB("WtkLoadModules done\n");
   // ---------------------------------

   // get memory for global dim table
   ulDimTableSize = ulModuleCount * sizeof( DIM);
   TraceAB("ulDimTableSize=%d\n", ulDimTableSize);
   //_interrupt(3);
   padim = malloc( ulDimTableSize);
   if (!padim)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( padim, 0, ulDimTableSize);
/*  20171230 AB the strcpy below produces a trap 13 (0DH) when running on 14.104 debug kernel
      see ticket #46 */
/*   TraceAB("padim=0x%08X\n", padim);
   if (padim->szModuleBaseName) TraceAB("padim->szModuleBaseName=0x%08X, '%s'\n", padim->szModuleBaseName, padim->szModuleBaseName);


		{ APIRET rc; ULONG ulMemSize = 20, ulMemFlags;
		rc = DosQueryMem(padim->szModuleBaseName, &ulMemSize, &ulMemFlags);
		if ( rc != NO_ERROR || !(ulMemFlags & PAG_READ) )
			{ // invalid mem
			TraceAB("\n ***** ERROR DosQueryMem\n");
			// TriggerTrap and let exceptq handle the problem ;-)
				{ char bBuf[10]; char *pP; int i;
				for (i = 0; i < 200000; i++) { *(char*)0 = i; bBuf[i] = i; } }
				_interrupt(3);  // just in case ...
				}
			}
   {
   char sTemp[]="TestStringAB_TEST";
   memcpy( padim->szModuleBaseName, sTemp, strlen(sTemp) );
   TraceAB("padim=0x%08X\n", padim);
   }
*/
   // ---------------------------------

   // load function pointers
   TrcModifyIndent( 1);
   for (i = 0, phmod = ahmod, pdim = padim; i < ulModuleCount; i++, phmod++, pdim++)
      {
      PSZ p, p2;
      int iLen;

      // init values
      pszUnloadReason = "unknown";

      // store available data
      pdim->hmod = *phmod;

      // get dll name
			// 2017xxxx AB string handling below heavily changed cause trap with debug kernel
			// 		old version
			/*    DosQueryModuleName( pdim->hmod, sizeof( szModule), szModule);
						strcpy( pdim->szModuleBaseName, WtkFilespec( szModule, WTK_FILESPEC_NAME));
						strcpy( strchr( pdim->szModuleBaseName, '.'), "");
						strlwr( pdim->szModuleBaseName);
			*/
			// 		new version with boundary checks below.
      DosQueryModuleName( pdim->hmod, sizeof( szModule), szModule);
      if (szModule) TraceAB("DosQueryModuleName done %s\n", szModule);
      p = WtkFilespec( szModule, WTK_FILESPEC_NAME);
      if (strlen(p) > sizeof(pdim->szModuleBaseName) - 1 )
        { // too less space, make string shorter
        *(p + sizeof(pdim->szModuleBaseName) - 1) = '\0';
        }
      iLen = strlen(p);
      memcpy( pdim->szModuleBaseName, p, iLen + 1);
      p2 = strchr( pdim->szModuleBaseName, '.');
      if (p2) *p2 = '\0';
      strlwr( pdim->szModuleBaseName);
      if (pdim->szModuleBaseName) TraceAB("pdim->szModuleBaseName=%s\n", pdim->szModuleBaseName);

      TrcMsgLine( TRC_MSGTYPE, "Querying entry points for module: %s", pdim->szModuleBaseName);

      // load function pointers
      rc = NO_ERROR;
      rc += DosQueryProcAddr( *phmod, 0, "DimIsDriverSupported",      (PFN*)&pdim->pfnids);
      rc += DosQueryProcAddr( *phmod, 0, "DimVerifyVersion",          (PFN*)&pdim->pfnvv);
      rc += DosQueryProcAddr( *phmod, 0, "DimQueryModuleIdentifier",  (PFN*)&pdim->pfnqmi);
      rc += DosQueryProcAddr( *phmod, 0, "DimQueryAvailableDrivers",  (PFN*)&pdim->pfnqad);
      rc += DosQueryProcAddr( *phmod, 0, "DimQueryDriverTitle",       (PFN*)&pdim->pfnqdt);
      rc += DosQueryProcAddr( *phmod, 0, "DimOpenDriver",             (PFN*)&pdim->pfnod);
      rc += DosQueryProcAddr( *phmod, 0, "DimGetDriverInfo",          (PFN*)&pdim->pfngdi);
      rc += DosQueryProcAddr( *phmod, 0, "DimGetSSIDInfo",            (PFN*)&pdim->pfngssidi);
      rc += DosQueryProcAddr( *phmod, 0, "DimGetSNRInfo",             (PFN*)&pdim->pfngsnri);
      rc += DosQueryProcAddr( *phmod, 0, "DimSetupConnection",        (PFN*)&pdim->pfnsc);
      rc += DosQueryProcAddr( *phmod, 0, "DimEnableRadio",            (PFN*)&pdim->pfner);
      rc += DosQueryProcAddr( *phmod, 0, "DimQueryIpInterface",       (PFN*)&pdim->pfnqii);
      rc += DosQueryProcAddr( *phmod, 0, "DimCloseDriver",            (PFN*)&pdim->pfncd);
      rc += DosQueryProcAddr( *phmod, 0, "DimScan",                   (PFN*)&pdim->pfns);
      rc += DosQueryProcAddr( *phmod, 0, "DimGetDriverMode",          (PFN*)&pdim->pfngdm);
      rc += DosQueryProcAddr( *phmod, 0, "DimSetDriverMode",          (PFN*)&pdim->pfnsdm);

      if (rc)
         pszUnloadReason = "one or more entry points not found";

      // verify version number
      if ((!rc) && (pdim->pfnvv))
         {
         rc += pdim->pfnvv( DIM_MODULEVERSION);
         if (rc)
            pszUnloadReason = "one or more entry points not found";
         }

      // get number of available drivers
      if (pdim->pfnqad)
#if COMIPLE_DISCARD_UNUSED_DIM
         {
         rc += pdim->pfnqad( NULL, &pdim->ulDriverCount);
         if (!pdim->ulDriverCount)
            pszUnloadReason = "no drivers available";
         }
#else
         pdim->pfnqad( NULL, &pdim->ulDriverCount);
#endif

      // check module identifier - prevent from
      // loading same module twice
      if (pdim->pfnqmi)
         {
         pdim->ulModuleId = pdim->pfnqmi();
         for (pdimCheckId = padim; pdimCheckId < pdim; pdimCheckId++)
            {
            if (pdim->ulModuleId == pdimCheckId->ulModuleId)
               {
               pszUnloadReason = "duplicate module";
               rc = ERROR_DUPLICATE_NAME;
               break;
               }
            }
         } // if (pdim->pfnqmi)

      // handle errors - remove module entry
      if (rc != NO_ERROR)
         {

         TrcMsgLine( TRC_MSGTYPE, "Unloading module: %s, reason: %s",
                     pdim->szModuleBaseName, pszUnloadReason);

         // free module
         DosFreeModule( pdim->hmod);

         // reset dim struct
         memset( pdim, 0, sizeof( DIM));

         // discount all by one
         pdim--;
         ulModuleCount--;
         i--;

         // skip rest of loop processing
         continue;
         }

      // sum up total count of drivers
      ulDriverCount += pdim->ulDriverCount;

      } // for (i = 0, phmod = ahmod, pdim = padim; i < ulModuleCount; i++, phmod++, pdim++)

   TrcModifyIndent( -1);

#if COMIPLE_DISCARD_UNUSED_DIM
   // if no driver found, exit
   if (!ulDriverCount)
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }
#endif

   // ---------------------------------

   // --- don't use ahmod from here, it may include obsolete entries ---

   // get memory for driver list
   ulDriverTableSize = WLAN_DRIVERLIST_SIZE( ulDriverCount);
   pdlGlobal = malloc( ulDriverTableSize);
   if (!pdlGlobal)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( pdlGlobal, 0, ulDriverTableSize);

   // ---------------------------------

   // determine driver info from all DIMs
   TrcModifyIndent( 1);
   pdlGlobal->ulDriverCount = ulDriverCount;
   for (i = 0, pdim = padim, pdcGlobal = pdlGlobal->adc; i < ulModuleCount; i++, pdim++)
      {
      TrcMsgLine( TRC_MSGTYPE, "Determine available drivers for module %s", pdim->szModuleBaseName);

      // allocate memory for the driver list of this DIM
      if (pdl) free( pdl);
      ulDriverTableSize = WLAN_DRIVERLIST_SIZE( pdim->ulDriverCount);
      pdl = malloc( ulDriverTableSize);
      if (!pdl)
         {
         rc = ERROR_NOT_ENOUGH_MEMORY;
         break;
         }
      memset( pdl, 0, ulDriverTableSize);

      // query available drivers for this DIM
      rc = pdim->pfnqad( pdl, &pdim->ulDriverCount);
      if (rc != NO_ERROR)
         {
         rc = NO_ERROR;
         continue;
         }

      // copy module handle to all config entries
      TrcModifyIndent( 1);
      for (j = 0, pdc = pdl->adc; j < pdl->ulDriverCount; j++, pdc++)
         {
         TrcMsgLine( TRC_MSGTYPE, "%s - %s", pdc->szDriverName, pdc->szDriverTitle);

         // save handle
         pdc->hmod = pdim->hmod;

         // determine encryption capabilities of this driver
         hfileDriver = pdim->pfnod( pdc->szDriverName);
         if (hfileDriver != WLAN_NODRIVER)
            {
            if (pdim->pfngdi( hfileDriver, &drd) == NO_ERROR)
               ulGlobalCapabilities |= drd.ulCapabilities;
            pdim->pfncd( hfileDriver);
            }

         } // for (j = 0, pdc = pdl->adc; j < pdl->ulDriverCount; j++, pdc++)

      TrcModifyIndent( -1);

      // copy over data to the global list
      memcpy( pdcGlobal, pdl->adc, pdl->ulDriverCount * sizeof( DRIVERCONFIG));
      pdcGlobal += pdim->ulDriverCount;

      } // for (i = 0, pdim = padim, pdcGlobal = pdlGlobal->adc; i < ulModuleCount; i++, pdim++)

   TrcModifyIndent( -1);

   if (rc != NO_ERROR)
      break;

   // we're done
   ulUsedCount++;

   } while (FALSE);

// cleanup on error
if (rc != NO_ERROR)
   {
   if (ulModuleCount)
      {
      // deallocate module handling
      WtkFreeModules( ahmod, ulModuleCount);
      ulModuleCount = 0;
      ulDriverCount = 0;
      }
   if (padim)
      free( padim);
   }

DosExitCritSec();

// cleanup
if (pdl) free( pdl);

TrcMsgLine( TRC_MSGTYPE, "Loaded %u Driver Modules, handling %u driver",
            ulModuleCount, ulDriverCount);
TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanDriverAccessTerminate( VOID)

{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PDIM           pdim;

TRC_FUNCENTER;

DosEnterCritSec();

do
   {
   if (!ulUsedCount)
      break;

   if (ulUsedCount > 1)
      {
      // in use more than once, just decrease used count
      ulUsedCount--;
      break;
      }

   // deallocate resources for DIM module handling
   if (padim)
      {
      for (i = 0, pdim = padim; i < ulModuleCount; i++, pdim++)
         {
         DosFreeModule( pdim->hmod);
         }
      free( padim);
      padim = NULL;
      }
   if (pdlGlobal)
      {
      free( pdlGlobal);
      pdlGlobal = NULL;
      }
   ulModuleCount = 0;

   // discount
   ulUsedCount = 0;

   } while (FALSE);

DosExitCritSec();

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryGlobalCapabilities( PULONG pulGlobalCapabilities)
{
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;

do
   {
   if (!pulGlobalCapabilities)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // report capabilities
   *pulGlobalCapabilities = ulGlobalCapabilities;
   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryAvailableDrivers( PDRIVERLIST pdl, PULONG pulDriverCount)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulDriverTableSize;

TRC_FUNCENTER;

do
   {
   if (!pulDriverCount)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   if (pdl)
      memset( pdl, 0, WLAN_DRIVERLIST_SIZE( *pulDriverCount));

   // check if API is linked already
   if (!_isApiInterfaceInitialized())
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // only driver count requested ?
   if (!pdl)
      {
      *pulDriverCount = pdlGlobal->ulDriverCount;
      break;
      }

   // does buffer fit ?
   if (pdlGlobal->ulDriverCount > *pulDriverCount)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // copy existing list and counter
   ulDriverTableSize = sizeof( DRIVERLIST) + (sizeof( DRIVERCONFIG) * (pdlGlobal->ulDriverCount - 1));
   memcpy( pdl, pdlGlobal, ulDriverTableSize);
   *pulDriverCount = pdlGlobal->ulDriverCount;

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryDriverTitle( PSZ pszDriverName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

TRC_FUNCENTER;

do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get module info
   pdim = _getModuleFromDriverName( pszDriverName);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfnqdt( pszDriverName, pszBuffer, ulBuflen);

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

HFILE WLanOpenDriver( PSZ pszDriverName)
{
         APIRET         rc = NO_ERROR;
         HFILE          hResult = WLAN_NODRIVER;

         ULONG          i;
         PDIM           pdim;
         PDRIVERCONFIG  pdc;

TRC_FUNCENTER;

do
   {
   // check parms
   if ((!pszDriverName) ||
       (!*pszDriverName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // get module info
   pdim = _getModuleFromDriverName( pszDriverName);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   hResult = pdim->pfnod( pszDriverName);

   // store driver handle
   if (hResult != WLAN_NODRIVER)
      {
      if (!_storeDriverHandle( hResult, pszDriverName))
         {
         WLanCloseDriver( hResult);
         rc = ERROR_INVALID_FUNCTION;
         break;
         }
      }

   } while (FALSE);

TRC_FUNCEXITHNDL;
return hResult;
}

// --------------------------------------------------------------------------

APIRET WLanGetDriverInfo( HFILE hfileDriver, PDRIVERREVDATA pdrd)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

TRC_FUNCENTER;

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfngdi( hfileDriver, pdrd);

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetSSIDInfo( HFILE hfileDriver, PSSIDDATA psd)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfngssidi( hfileDriver, psd);

   } while (FALSE);

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITRC;
#endif
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetSNRInfo( HFILE hfileDriver, PSIGNALDATA psd)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfngsnri( hfileDriver, psd);

   } while (FALSE);

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITRC;
#endif
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSetupConnection( HFILE hfileDriver, PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

TRC_FUNCENTER;

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfnsc( hfileDriver, pcd, ped);

   // check if we need debug output
   if (TrcIsMsgTraceActive( TRC_MSGTYPE))
      _dumpConnectionData( rc, pdim->szModuleBaseName, pcd, ped);

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanEnableRadio( HFILE hfileDriver, BOOL fEnable)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

TRC_FUNCENTER;

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfner( hfileDriver, fEnable);

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanQueryIpInterface( HFILE hfileDriver, PULONG pulInterface)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

TRC_FUNCENTER;

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfnqii( hfileDriver, pulInterface);

   } while (FALSE);

// 20140927 AB this would be one place to override IF number for dhclient
// TrcMsgLine( TRC_MSGTYPE, "WLanQueryIpInterface=%u", *pulInterface);
// *pulInterface = 2;
// TrcMsgLine( TRC_MSGTYPE, "WLanIpInterface OVERRIDE to=%u", *pulInterface);
TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanCloseDriver( HFILE hfileDriver)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
         PDRIVERCONFIG  pdc;

TRC_FUNCENTER;

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfncd( hfileDriver);

   // get config to delete stored handle
   pdc = _getConfigFromDriverHandle( hfileDriver);
   if (!pdc)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }
   pdc->hfileDriver = WLAN_NODRIVER;


   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanScan(HFILE hfileDriver, PSCANINFOLIST psil, PULONG pulInfoCount)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
         PDRIVERCONFIG  pdc;

TRC_FUNCENTER;

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfns( hfileDriver, psil, pulInfoCount);

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanGetDriverMode(  HFILE hfileDriver, ULONG ulMode, PULONG pulValue)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfngdm( hfileDriver, ulMode, pulValue);

   } while (FALSE);

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITRC;
#endif

return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanSetDriverMode(  HFILE hfileDriver, ULONG ulMode, ULONG ulValue)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

TRC_FUNCENTER;

do
   {
   // get module info
   pdim = _getModuleFromDriverHandle( hfileDriver);
   if (!pdim)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // execute call from module
   rc = pdim->pfnsdm( hfileDriver, ulMode, ulValue);

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

