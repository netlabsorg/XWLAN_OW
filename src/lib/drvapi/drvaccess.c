/****************************** Module Header *******************************
*
* Module Name: drvaccess.h
*
* Wireless LAN driver API library driver access module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvaccess.c,v 1.15 2006-10-01 00:25:31 cla Exp $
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

#include <drvapi.h>
#include <dim.h>

#define __MODULE__    "XWLAN.DRVAPI"
#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#define COMIPLE_DISCARD_UNUSED_DIM 1
#define COMIPLE_PRINTF_DIMCALLS    1

#if defined(  COMIPLE_PRINTF_DIMCALLS) && defined( DEBUG)
#define DIMENTER        printf( __FUNCNAME__".%s: ->\n", pdim->szModuleBaseName)
#define DIMENTERPARM(v) printf( __FUNCNAME__".%s: %u ->\n", pdim->szModuleBaseName, v)
#define DIMEXIT         printf( __FUNCNAME__".%s: <-\n", pdim->szModuleBaseName)
#define DIMEXITRC       printf( __FUNCNAME__".%s: <- rc=%u/0x%p\n", pdim->szModuleBaseName, rc, rc)
#else
#define DIMENTER
#define DIMENTERPARM(v)
#define DIMEXIT
#define DIMEXITRC
#endif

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

static VOID _dumpConnectionData( PSZ pszFunction, APIRET rc, PSZ pszDriver,
                                 PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         ULONG          i;
         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         CHAR           szKey[WLAN_KEY_COUNT][ WLAN_KEYSTRING_MAXLEN + 1];

if (pcd)
   {

   memset( szSSID, 0, sizeof( szSSID));
   strncpy( szSSID, pcd->auchNetworkName, pcd->usNameLength);

   printf( "XWLAN:  ================= \n"
           "XWLAN:  >>> %s rc %u\n"
           "XWLAN:  driver: %s\n"
           "XWLAN:  cd.usConnType %u \n"
           "XWLAN:  cd.usCreateNetwork %u \n"
           "XWLAN:  cd.auchNetworkName %s \n"
           "XWLAN:  cd.usNameLength %u   \n",
           (pszFunction) ? pszFunction : "",
           rc,
           (pszDriver) ? pszDriver : "",
           pcd->usConnType,
           pcd->usCreateNetwork,
           szSSID,
           pcd->usNameLength);


   if (ped)
      {
      printf( "XWLAN:  ----------------- \n"
              "XWLAN:  ed.usEncType %u          \n"
              "XWLAN:  ed.usExcludeUnencrypted %u \n"
              "XWLAN:  ed.usAuthType %u \n",
              ped->usEncType,
              ped->usExcludeUnencrypted,
              ped->usAuthType);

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
                  strcpy(  szKey[ i], "<not set>");

            printf( "XWLAN:  ed.keydata.wep.usTransmitKey %u\n"
                    "XWLAN:  ed.keydata.wep.auchKey 0 %s \n"
                    "XWLAN:  ed.keydata.wep.auchKey 1 %s \n"
                    "XWLAN:  ed.keydata.wep.auchKey 2 %s \n"
                    "XWLAN:  ed.keydata.wep.auchKey 3 %s \n"
                    "XWLAN:  ed.keydata.wep.auchKeyType 0 %u \n"
                    "XWLAN:  ed.keydata.wep.auchKeyType 1 %u \n"
                    "XWLAN:  ed.keydata.wep.auchKeyType 2 %u \n"
                    "XWLAN:  ed.keydata.wep.auchKeyType 3 %u \n",
                    ped->keydata.wep.usTransmitKey,
                    szKey[ 0],
                    szKey[ 1],
                    szKey[ 2],
                    szKey[ 3],
                    ped->keydata.wep.auchKeyType [0],
                    ped->keydata.wep.auchKeyType [1],
                    ped->keydata.wep.auchKeyType [2],
                    ped->keydata.wep.auchKeyType [3]);
               }
            break;

         case WLAN_ENC_WPA_PSK:
         case WLAN_ENC_WPA2_PSK:
            printf( "XWLAN:  ed.keydata.wpa.szPsk %s\n",
                    ped->keydata.wpa.szPsk);
            break;

         } // switch (ped->usEncType)

      } // if (ped)

   printf( "XWLAN:  <<< %s rc %u\n"
           "XWLAN:  ================= \n",
           (pszFunction) ? pszFunction : "",
           rc);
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
   ulModuleCount = MAX_MODULES;
   rc = WtkLoadModules( (PFN)__FUNCTION__, ahmod, &ulModuleCount, "*.dim;xwlan\\*.dim");
   if (rc != NO_ERROR)
      break;

   // ---------------------------------

   // get memory for global dim table
   ulDimTableSize = ulModuleCount * sizeof( DIM);
   padim = malloc( ulDimTableSize);
   if (!padim)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( padim, 0, ulDimTableSize);

   // ---------------------------------

   // load function pointers
   for (i = 0, phmod = ahmod, pdim = padim; i < ulModuleCount; i++, phmod++, pdim++)
      {
      // store available data
      pdim->hmod = *phmod;

      // get dll name
      DosQueryModuleName( pdim->hmod, sizeof( szModule), szModule);
      strcpy( pdim->szModuleBaseName, WtkFilespec( szModule, WTK_FILESPEC_NAME));
      strcpy( strchr( pdim->szModuleBaseName, '.'), "");
      strlwr( pdim->szModuleBaseName);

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

      // verify version number
      if (pdim->pfnvv)
         rc += pdim->pfnvv( DIM_MODULEVERSION);

      // get number of available drivers
      if (pdim->pfnqad)
#if COMIPLE_DISCARD_UNUSED_DIM
         rc += pdim->pfnqad( NULL, &pdim->ulDriverCount);
#else
         pdim->pfnqad( NULL, &pdim->ulDriverCount);
#endif

      // check module identifier - prevent from 
      // loading same module twice
      pdim->ulModuleId = pdim->pfnqmi();
      for (pdimCheckId = padim; pdimCheckId < pdim; pdimCheckId++)
         {
         if (pdim->ulModuleId == pdimCheckId->ulModuleId)
            {
            rc = ERROR_DUPLICATE_NAME;
            break;
            }
         }

      // handle errors - remove module entry
      if (rc != NO_ERROR)
         {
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
   pdlGlobal->ulDriverCount = ulDriverCount;
   for (i = 0, pdim = padim, pdcGlobal = pdlGlobal->adc; i < ulModuleCount; i++, pdim++)
      {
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
      for (j = 0, pdc = pdl->adc; j < pdl->ulDriverCount; j++, pdc++)
         {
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

      // copy over data to the global list
      memcpy( pdcGlobal, pdl->adc, pdl->ulDriverCount * sizeof( DRIVERCONFIG));
      pdcGlobal += pdim->ulDriverCount;

      } // for (i = 0, pdim = padim, pdcGlobal = pdlGlobal->adc; i < ulModuleCount; i++, pdim++)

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
      }
   if (padim)
      free( padim);
   }

if (pdl) free( pdl);

DosExitCritSec();
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanDriverAccessTerminate( VOID)

{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         PDIM           pdim;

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

// cleanup
DosExitCritSec();
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryGlobalCapabilities( PULONG pulGlobalCapabilities)
{
         APIRET         rc = NO_ERROR;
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

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryAvailableDrivers( PDRIVERLIST pdl, PULONG pulDriverCount)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulDriverTableSize;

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

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanQueryDriverTitle( PSZ pszDriverName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;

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
   DIMENTER;
   rc = pdim->pfnqdt( pszDriverName, pszBuffer, ulBuflen);
   DIMEXITRC;

   } while (FALSE);

// cleanup
return rc;
}

// --------------------------------------------------------------------------

HFILE WLanOpenDriver( PSZ pszDriverName)
{
         APIRET         rc = NO_ERROR;
         HFILE          hfile = WLAN_NODRIVER;

         ULONG          i;
         PDIM           pdim;
         PDRIVERCONFIG  pdc;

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
   DIMENTER;
   hfile = pdim->pfnod( pszDriverName);
   DIMEXITRC;

   // store driver handle
   if (hfile != WLAN_NODRIVER)
      {
      if (!_storeDriverHandle( hfile, pszDriverName))
         {
         WLanCloseDriver( hfile);
         rc = ERROR_INVALID_FUNCTION;
         break;
         }
      }

   } while (FALSE);

return hfile;
}

// --------------------------------------------------------------------------

APIRET WLanGetDriverInfo( HFILE hfileDriver, PDRIVERREVDATA pdrd)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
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
   DIMENTER;
   rc = pdim->pfngdi( hfileDriver, pdrd);
   DIMEXITRC;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetSSIDInfo( HFILE hfileDriver, PSSIDDATA psd)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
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
   // DIMENTER;
   rc = pdim->pfngssidi( hfileDriver, psd);
   // DIMEXITRC;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanGetSNRInfo( HFILE hfileDriver, PSIGNALDATA psd)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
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
   // DIMENTER;
   rc = pdim->pfngsnri( hfileDriver, psd);
   // DIMEXITRC;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSetupConnection( HFILE hfileDriver, PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
         BOOL           fDebug = FALSE;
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
   DIMENTER;
   rc = pdim->pfnsc( hfileDriver, pcd, ped);
   DIMEXITRC;

   // check if we need debug output
   READINITVALUE( "Debug_ConnectionData", fDebug); 
   if (fDebug)
      _dumpConnectionData( __FUNCTION__, rc, pdim->szModuleBaseName, pcd, ped);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WLanEnableRadio( HFILE hfileDriver, BOOL fEnable)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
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
   DIMENTERPARM( fEnable);
   rc = pdim->pfner( hfileDriver, fEnable);
   DIMEXITRC;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanQueryIpInterface( HFILE hfileDriver, PULONG pulInterface)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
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
   DIMENTER;
   rc = pdim->pfnqii( hfileDriver, pulInterface);
   DIMEXITRC;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanCloseDriver( HFILE hfileDriver)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
         PDRIVERCONFIG  pdc;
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
   DIMENTER;
   rc = pdim->pfncd( hfileDriver);
   DIMEXITRC;

   // get config to delete stored handle
   pdc = _getConfigFromDriverHandle( hfileDriver);
   if (!pdc)
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }
   pdc->hfileDriver = WLAN_NODRIVER;


   } while (FALSE);

// cleanup
return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanScan(HFILE hfileDriver, PSCANINFOLIST psil, PULONG pulInfoCount)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
         PDRIVERCONFIG  pdc;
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
   DIMENTER;
   rc = pdim->pfns( hfileDriver, psil, pulInfoCount);
   DIMEXITRC;

   } while (FALSE);

// cleanup
return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanGetDriverMode(  HFILE hfileDriver, ULONG ulMode, PULONG pulValue)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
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
   // DIMENTER;
   rc = pdim->pfngdm( hfileDriver, ulMode, pulValue);
   // DIMEXITRC;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET APIENTRY WLanSetDriverMode(  HFILE hfileDriver, ULONG ulMode, ULONG ulValue)
{
         APIRET         rc = NO_ERROR;
         PDIM           pdim;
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
   DIMENTER;
   rc = pdim->pfnsdm( hfileDriver, ulMode, ulValue);
   DIMEXITRC;

   } while (FALSE);

return rc;
}

