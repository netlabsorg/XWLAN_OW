/****************************** Module Header *******************************
*
* Module Name: drvaccess.h
*
* Wireless LAN driver API library driver access module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvaccess.c,v 1.1 2004-06-21 20:39:48 warped Exp $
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
return DosDevIOCtl( hfileDriver, ulCategory, ulCommand, NULL, 0, NULL,
                    pvData, ulDataLen, &ulDataLen);
}

// --------------------------------------------------------------------------

APIRET WLanQueryAvailableDrivers( PDRIVERLIST pdl, PULONG pulDriverCount)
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

      hfile = WLanOpenDriver( *ppszDriver, NULL, 0);
      if (hfile != WLAN_NODRIVER)
         {
         if (pdl)
            {
            pdc = &pdl->adc[ pdl->ulDriverCount];
            strncpy( pdc->szDriverName, *ppszDriver, MIN( WLAN_DRVNAME_MAXLEN, strlen( *ppszDriver)));
            WLanQueryDriverTitle( *ppszDriver, pdc->szDriverTitle, sizeof( pdc->szDriverTitle));
            pdl->ulDriverCount++;
            }
         (*pulDriverCount)++;
         WLanCloseDriver( hfile);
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

HFILE WLanOpenDriver( PSZ pszDriverName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         HFILE          hfile = WLAN_NODRIVER;
         ULONG          ulAction;

         PSZ            apszDriver[] = DRIVERNAMELIST;
         PSZ           *ppszDriver;

#define  DRIVERCOUNT (sizeof( apszDriver) / sizeof( PSZ))

do
   {
   // check parms
   if (pszBuffer)
      {
      memset( pszBuffer, 0, ulBuflen);
      }

   // open driver with given name
   if ((pszDriverName) && (*pszDriverName))
      {
      rc = DosOpen( pszDriverName, &hfile, &ulAction, 0, FILE_NORMAL,
                    OPEN_ACTION_OPEN_IF_EXISTS | OPEN_ACTION_FAIL_IF_NEW, OPEN_SHARE_DENYNONE, NULL);
      break;
      }

   for (i = 0, ppszDriver = apszDriver; i < DRIVERCOUNT; i++, ppszDriver++)
      {
      if (!**ppszDriver)
         break;
      pszDriverName = *ppszDriver;

      rc = DosOpen ( pszDriverName, &hfile, &ulAction, 0, FILE_NORMAL,
                     OPEN_ACTION_OPEN_IF_EXISTS | OPEN_ACTION_FAIL_IF_NEW, OPEN_SHARE_DENYNONE, NULL);

      if (rc == NO_ERROR)
         break;
      }

   // return name of opened driver, if requested
   if ((rc == NO_ERROR) && (pszBuffer))
      {
      if (strlen( pszDriverName) + 1 > ulBuflen)
         {
         rc = ERROR_BUFFER_OVERFLOW;
         WLanCloseDriver( hfile);
         break;
         }

      strcpy( pszBuffer, pszDriverName);
      }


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

APIRET WLanGetDriverInfo( HFILE hfileDriver, PDRIVERREVDATA pdrd)
{
return _getDriverData( hfileDriver, pdrd, sizeof( DRIVERREVDATA), CAT_ORINOCO, FNC_GET_DRV_REV);
}

// --------------------------------------------------------------------------

APIRET WLanGetSSIDInfo( HFILE hfileDriver, PSSIDDATA psd)
{
return _getDriverData( hfileDriver, psd, sizeof( SSIDDATA), CAT_ORINOCO, FNC_GET_SSID);
}

// --------------------------------------------------------------------------

APIRET WLanGetSNRInfo( HFILE hfileDriver, PSIGNALDATA psd)
{
return _getDriverData( hfileDriver, psd, sizeof( SIGNALDATA), CAT_ORINOCO, FNC_GET_SIGNAL);
}


// --------------------------------------------------------------------------

APIRET WLanPutConnectionData( HFILE hfileDriver, PCONNECTIONDATA pcd)
{
return _putDriverData( hfileDriver, pcd, sizeof( CONNECTIONDATA), CAT_ORINOCO, FNC_WRITE_CONNDATA);
}

// --------------------------------------------------------------------------

APIRET WLanPutEncryptionData( HFILE hfileDriver, PENCRYPTIONDATA ped)
{
return _putDriverData( hfileDriver, ped, sizeof( ENCRYPTIONDATA), CAT_ORINOCO, FNC_WRITE_ENCDATA);
}

// --------------------------------------------------------------------------

APIRET WLanEnableRadio( HFILE hfileDriver, BOOL fEnable)
{
return _putDriverData( hfileDriver, NULL, 0, CAT_ORINOCO, (fEnable) ? FNC_RADIO_ON : FNC_RADIO_OFF);
}

// --------------------------------------------------------------------------

APIRET WLanQueryDriverTitle( PSZ pszDriverName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PSZ            p;

static   PSZ            pszExecutable = "MPTS.EXE";
         CHAR           szBasePath[ _MAX_PATH];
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

   // determine base path of LAPS code
   rc = DosSearchPath( SEARCH_IGNORENETERRS | SEARCH_ENVIRONMENT,
                       "PATH",
                       pszExecutable,
                       szBasePath,
                       sizeof( szBasePath));
   if (rc != NO_ERROR)
      break;
   p = strrchr( szBasePath, '\\');
   *p = 0;

   // loop though all nif files
   sprintf( szNifFileMask, "%s\\MACS\\*.nif", szBasePath);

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
   strcpy( pszBuffer, szValue);

   } while (FALSE);

// cleanup
return rc;
}
