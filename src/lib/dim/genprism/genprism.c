/****************************** Module Header *******************************
*
* Module Name: genprism.c
*
* Wireless LAN driver genprism driver interface module
*
* Copyright (c) WLan Project 2003
*
* $Id: genprism.c,v 1.15 2006-09-27 20:05:30 cla Exp $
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

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DRIVERACCESS
#include <trcapi.h>
#define AB_LOG  0
#include "ab_log.h"


#include <dim.h>
#include <drvbindings.h>
#include <macros.h>

// static driver list
#define DRIVERNAMELIST {             \
                         "AMBPLX$",  \
                         "ARWLAN$",  \
                         "CWL350$",  \
                         "IBMWFL$",  \
                         "PRISMC$",  \
                         "PRISMP$",  \
                         "PWLPLX$",  \
                         ""}


// definitions for driver access
#define CAT_ORINOCO             0x80
#define FNC_GET_DRV_REV         0x60
#define FNC_GET_FIRMWARE        0x61
#define FNC_GET_TALLIES         0x62
#define FNC_GET_SIGNAL          0x63
#define FNC_GET_SSID            0x64
#define FNC_GET_ENCDATA         0x65
#define FNC_WRITE_ENCDATA       0x66
#define FNC_WRITE_RID           0x6A
#define FNC_READ_RID            0x6B
#define FNC_WRITE_CONNDATA      0x6C

#define FNC_RADIO_ON            0x40
#define FNC_RADIO_OFF           0x41

// --------------------------------------------------------------------------

static APIRET _getDriverData( HFILE hfileDriver, PVOID pvData, ULONG ulDataLen, ULONG ulCategory, ULONG ulCommand)
{

         APIRET         rc = NO_ERROR;
         ULONG          ulDatalen;

do
   {
   // check parms
   if (!pvData)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pvData, 0, ulDataLen);

   // get data
   rc = DosDevIOCtl( hfileDriver, ulCategory, ulCommand, NULL, 0, NULL,
                     pvData, ulDataLen, &ulDataLen);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _putDriverData( HFILE hfileDriver, PVOID pvData, ULONG ulDataLen, ULONG ulCategory, ULONG ulCommand)
{
         APIRET         rc = NO_ERROR;

rc = DosDevIOCtl( hfileDriver, ulCategory, ulCommand, NULL, 0, NULL,
                  pvData, ulDataLen, &ulDataLen);

// ignore specific error
if (rc == 65282)
   rc = NO_ERROR;

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimVerifyVersion( ULONG ulVersion)
{
return ( ulVersion == DIM_MODULEVERSION) ?
          NO_ERROR :
          ERROR_INVALID_FUNCTION;
}

// --------------------------------------------------------------------------

ULONG _Export DimQueryModuleIdentifier( VOID)
{
return DIM_MODULEID_GENPRISM;
}

// --------------------------------------------------------------------------

BOOL _Export APIENTRY DimIsDriverSupported( PSZ pszDriverName)
{
         BOOL           fResult = FALSE;
         ULONG          i;
         PSZ            apszDriver[] = DRIVERNAMELIST;
         PSZ           *ppszDriver;
#define  DRIVERCOUNT (sizeof( apszDriver) / sizeof( PSZ))

do
   {
   // error if none found
   if ((!pszDriverName) ||
       (!*pszDriverName))
      break;

   // scan driver list
   for (i = 0, ppszDriver = apszDriver; i < DRIVERCOUNT; i++, ppszDriver++)
      {
      // break on end mark
      if (!**ppszDriver)
         break;

      if (!strcmp( pszDriverName, *ppszDriver))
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
         PSZ            apszDriver[] = DRIVERNAMELIST;
         PSZ           *ppszDriver;
#define  DRIVERCOUNT (sizeof( apszDriver) / sizeof( PSZ))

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

   // scan driver list
   for (i = 0, ppszDriver = apszDriver; i < DRIVERCOUNT; i++, ppszDriver++)
      {
      // break on end mark
      if (!**ppszDriver)
         break;

      hfile = DimOpenDriver( *ppszDriver);
      if (hfile != WLAN_NODRIVER)
         {
         if (pdl)
            {
            pdc = &pdl->adc[ pdl->ulDriverCount];

            // important: initialize driver handle to -1,as zero
            // is a valid handle for PM processes
            pdc->hfileDriver = WLAN_NODRIVER;

            _strncpy_s( pdc->szDriverName, *ppszDriver, MIN( WLAN_DRVNAME_MAXLEN, sizeof(pdc->szDriverName) - 1) );
            DimQueryDriverTitle( *ppszDriver, pdc->szDriverTitle, sizeof( pdc->szDriverTitle));

            // with this driver the IP interface cannot be queried
            pdc->ulIpInterface = WLAN_UNKNOWNIPINTERFACE;

            pdl->ulDriverCount++;
            }
         (*pulDriverCount)++;
         DimCloseDriver( hfile);
         }

      // if we write to memory, bail out if maximum count reached
      if (pdl)
         {
         if (*pulDriverCount == ulMaxDriver)
            break;
         }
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

         CHAR           szNifFileMask[ _MAX_PATH];
         CHAR           szNifFile[ _MAX_PATH];
         HDIR           hdir = NULLHANDLE;
         HINIT          hinit;

         CHAR           szSection[ 256];
         ULONG          ulValuelen;
         CHAR           szValue[ 1024];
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

   // get macs directory and prepare filemask
   rc = WLanGetMPTSPathName( WLAN_MPTS_MACSDIR, szNifFileMask, sizeof( szNifFileMask));
   if (rc != NO_ERROR)
      break;
   strcat( szNifFileMask, "\\*.nif");

   // loop though all nif files
   do
      {
      // get first/next file
      rc = WtkGetNextFile( szNifFileMask,  &hdir, szNifFile, sizeof( szNifFile));

      // break, if no more files
      if (rc == ERROR_NO_MORE_FILES)
         {
         // everything ok
         rc = NO_ERROR;
         break;
         }

      // break also on real error
      if (rc != NO_ERROR)
         break;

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
            ulValuelen = WtkQueryInitProfileString( hinit, szSection, "Drivername", "", szValue, sizeof( szValue));
            if ((ulValuelen) && (!strcmp( szValue, pszDriverName)))
               {
               WtkQueryInitProfileString( hinit, szSection, "Title", "", szValue, sizeof( szValue));
               fTitleFound = TRUE;
               }
            }

         // close file
         WtkCloseInitProfile( hinit, FALSE);

         // break out if found
         if (fTitleFound)
            break;
         }
      else
         rc = NO_ERROR;

      } while (TRUE);

   // bail out, if not found
   if (rc != NO_ERROR)
      break;
   if ((!fTitleFound) || (!strlen( szValue)))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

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
return rc;
}

// --------------------------------------------------------------------------

HFILE _Export APIENTRY DimOpenDriver( PSZ pszDriverName)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         HFILE          hfile = WLAN_NODRIVER;
         ULONG          ulAction;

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

   } while (FALSE);

if (rc != NO_ERROR)
   {
   // reset file handle to reserved value, as
   // zero may be a valid file handle in second
   // threads !
   hfile = WLAN_NODRIVER;

// DPRINTF(( __FUNCNAME__": error opening driver, rc=%u\n", rc));
   }
return hfile;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetDriverInfo( HFILE hfileDriver, PDRIVERREVDATA pdrd)
{
return _getDriverData( hfileDriver, pdrd, sizeof( DRIVERREVDATA), CAT_ORINOCO, FNC_GET_DRV_REV);
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetSSIDInfo( HFILE hfileDriver, PSSIDDATA psd)
{
return _getDriverData( hfileDriver, psd, sizeof( SSIDDATA), CAT_ORINOCO, FNC_GET_SSID);
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetSNRInfo( HFILE hfileDriver, PSIGNALDATA psd)
{
return _getDriverData( hfileDriver, psd, sizeof( SIGNALDATA), CAT_ORINOCO, FNC_GET_SIGNAL);
}


// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimSetupConnection( HFILE hfileDriver, PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         APIRET         rc = NO_ERROR;
         BOOL           fEncryptionSupported;
do
   {
   // setup connection data
   rc = _putDriverData( hfileDriver, pcd, sizeof( CONNECTIONDATA), CAT_ORINOCO, FNC_WRITE_CONNDATA);
   if (rc != NO_ERROR)
      break;


   // encrpytion requested ?
   if (ped)
      {
      switch (ped->usEncType)
         {
         case WLAN_ENC_WEP64:
         case WLAN_ENC_WEP128: fEncryptionSupported = TRUE;  break;
         default:              fEncryptionSupported = FALSE; break;
         }
      if (!fEncryptionSupported)
         {
         rc = ERROR_INVALID_FUNCTION;
         break;
         }

      // overwrite some required values
      ped->usAuthType           = 2;
      ped->usExcludeUnencrypted = 1;

      // give up some time, otherwise driver may fail to set encrpytion data
      DosSleep( 50);

      // setup encrpytion data, if requested
      rc = _putDriverData( hfileDriver, ped, sizeof( ENCRYPTIONDATA), CAT_ORINOCO, FNC_WRITE_ENCDATA);
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimEnableRadio( HFILE hfileDriver, BOOL fEnable)
{
return _putDriverData( hfileDriver, NULL, 0, CAT_ORINOCO, (fEnable) ? FNC_RADIO_ON : FNC_RADIO_OFF);
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimQueryIpInterface( HFILE hfileDriver, PULONG pulInterface)
{
return ERROR_INVALID_FUNCTION;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimCloseDriver( HFILE hfileDriver)
{
return DosClose( hfileDriver);
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimScan( HFILE hfileDriver, PSCANINFOLIST psil, PULONG pulInfoCount)
{
return ERROR_INVALID_FUNCTION;
}

// --------------------------------------------------------------------------

APIRET _Export APIENTRY DimGetDriverMode(  HFILE hfileDriver, ULONG ulMode, PULONG pulValue)
{
         APIRET         rc = NO_ERROR;
do
   {
   switch (ulMode)
      {
      case WLAN_DRVMODE_NETWORKINUSE:
         *pulValue = WLAN_SELNETWORK_80211B_11MBIT;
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
return ERROR_INVALID_FUNCTION;
}

