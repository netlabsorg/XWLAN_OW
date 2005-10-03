/****************************** Module Header *******************************
*
* Module Name: init.c
*
* Wireless LAN Monitor GUI library initialization data module
*
* Copyright (c) WLan Project 2003
*
* $Id: init.c,v 1.7 2005-10-03 12:33:35 cla Exp $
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
#include <ctype.h>

#include <common.h>

#define __MODULE__ __APPNAME__ " Init"   // macros

// --------------------------------------------------------------------------

BOOL ReadInitData( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
memset( pvData, 0, ulBuflen);
return ReadExtInitData( HINI_USERPROFILE, pszApp, pszKey, pvData, ulBuflen, TRUE);
}

// --------------------------------------------------------------------------

BOOL ReadInitDataV( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
memset( pvData, 0, ulBuflen);
return ReadExtInitData( HINI_USERPROFILE, pszApp, pszKey, pvData, ulBuflen, FALSE);
}

// --------------------------------------------------------------------------

BOOL ReadInitValue( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
memset( pvData, 0, ulBuflen);
return ReadExtInitValue( HINI_USERPROFILE, pszApp, pszKey, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL ReadInitString( PSZ pszApp, PSZ pszKey, PSZ pszString, ULONG ulBuflen)
{
memset( pszString, 0, ulBuflen);
return PrfQueryProfileString( HINI_USERPROFILE, pszApp, pszKey, NULL, pszString, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL ReadIndexedInitData( PSZ pszApp, PSZ pszKey, ULONG ulIndex, PVOID pvData, ULONG ulBuflen)
{
         CHAR           szTmp[ 128];

if (!pszKey)
   return FALSE;

sprintf( szTmp, "%s_%i", pszKey, ulIndex);
return ReadInitData( pszApp, szTmp, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL WriteInitData( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
return PrfWriteProfileData( HINI_USERPROFILE, pszApp, pszKey, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL WriteInitValue( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
return WriteExtInitValue( HINI_USERPROFILE, pszApp, pszKey, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL WriteInitString( PSZ pszApp, PSZ pszKey, PSZ pszString)
{
return PrfWriteProfileString( HINI_USERPROFILE, pszApp, pszKey, pszString);
}

// --------------------------------------------------------------------------

BOOL DeleteInitData( PSZ pszApp, PSZ pszKey)
{
if (!pszKey)
   return FALSE;

return WriteInitData( pszApp, pszKey, NULL, 0);
}

// --------------------------------------------------------------------------

BOOL DeleteInitApp( PSZ pszApp)
{
return WriteInitData( pszApp, NULL, NULL, 0);
}

// --------------------------------------------------------------------------

ULONG QueryInitDataSize( PSZ pszApp, PSZ pszKey)
{
return QueryExtInitDataSize( HINI_USERPROFILE, pszApp, pszKey);
}

// --------------------------------------------------------------------------

BOOL WriteIndexedInitData( PSZ pszApp, PSZ pszKey, ULONG ulIndex, PVOID pvData, ULONG ulBuflen)
{
         CHAR           szTmp[ 128];

if (!pszKey)
   return FALSE;

sprintf( szTmp, "%s_%i", pszKey, ulIndex);
return WriteInitData( pszApp, szTmp, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL DeleteIndexedInitData( PSZ pszApp, PSZ pszKey, ULONG ulIndex)
{
         CHAR           szTmp[ 128];

if (!pszKey)
   return FALSE;

sprintf( szTmp, "%s_%i", pszKey, ulIndex);
return WriteInitData( pszApp, szTmp, NULL, 0);
}

// --------------------------------------------------------------------------

BOOL ReadExtInitData( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen, BOOL fCheckSize)
{
         BOOL           fResult = FALSE;
         ULONG          ulValueLen = ulBuflen;
do
   {
   // get the data
   fResult = PrfQueryProfileData( hini, pszApp, pszKey, pvData, &ulValueLen);
   if (!fResult)
      break;

   if (fCheckSize)
      {
      // if a key is given, check for exact size
      if (pszKey)
         fResult = (ulValueLen == ulBuflen);
      else
         fResult = ((ulValueLen + 1) == ulBuflen);
      }
   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL ReadExtInitValue( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
         BOOL           fResult = FALSE;
         ULONG          ulValue;
         CHAR           szValue[ 17];
         PSZ            p;
do
   {
   // get the data - take care for strings not having a zero byte at the end
   memset( szValue, 0, sizeof( szValue) - 1);
   fResult = PrfQueryProfileString( HINI_USERPROFILE, pszApp, pszKey, NULL, szValue, sizeof( szValue) - 1);
   if (!fResult)
      break;

   // check if it is all numeric
   p = szValue;
   while (*p)
      {
      if (!isdigit( *p))
         {
         fResult = FALSE;
         break;
         }
      p++;
      }
   if (!fResult)
      break;

   // transfer data
   ulValue = atol( szValue);
   switch (ulBuflen)
      {
      case sizeof( BYTE):
         if (ulValue < (BYTE) -1)
            *(PBYTE)pvData = (BYTE) ulValue;
         else
            fResult = FALSE;
         break;
   
      case sizeof( USHORT):
         if (ulValue < (USHORT) -1)
            *(PUSHORT)pvData = (USHORT) ulValue;
         else
            fResult = FALSE;
         break;
   
      case sizeof( ULONG):
         if (ulValue < (ULONG) -1)
            *(PULONG)pvData = (ULONG) ulValue;
         else
            fResult = FALSE;
         break;
   
      default:
         fResult = FALSE;
         break;
      }
   if (!fResult)
      break;

   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WriteExtInitData( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
return PrfWriteProfileData( hini, pszApp, pszKey, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL WriteExtInitValue( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
         CHAR           szValue[ 16];
         ULONG          ulValue;

switch (ulBuflen)
   {
   case sizeof( BYTE):
      ulValue = (ULONG) *(PBYTE)pvData;
      break;

   case sizeof( USHORT):
      ulValue = (ULONG) *(PUSHORT)pvData;
      break;

   case sizeof( ULONG):
      ulValue = (ULONG) *(PUSHORT)pvData;
      break;

   default:
      return FALSE;
      break;
   }

_ltoa( ulValue, szValue, 10);

return PrfWriteProfileString( hini, pszApp, pszKey, szValue);
}

// --------------------------------------------------------------------------

ULONG QueryExtInitDataSize( HINI hini, PSZ pszApp, PSZ pszKey)
{
         ULONG          ulDataSize = 0;

PrfQueryProfileSize( hini, pszApp, pszKey, &ulDataSize);
return ulDataSize;
}

