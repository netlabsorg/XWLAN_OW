/****************************** Module Header *******************************
*
* Module Name: init.c
*
* Wireless LAN Monitor GUI library initialization data module
*
* Copyright (c) WLan Project 2003
*
* $Id: init.c,v 1.2 2004-07-11 13:53:36 cla Exp $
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

#include <common.h>

#define __MODULE__ __APPNAME__ " Init"   // macros

// --------------------------------------------------------------------------

BOOL ReadInitData( PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
memset( pvData, 0, ulBuflen);
return ReadExtInitData( HINI_USERPROFILE, pszKey, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL ReadInitString( PSZ pszKey, PSZ pszString, ULONG ulBuflen)
{
memset( pszString, 0, ulBuflen);
return PrfQueryProfileString( HINI_USERPROFILE, INI_APPNAME, pszKey, NULL, pszString, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL ReadIndexedInitData( PSZ pszKey, ULONG ulIndex, PVOID pvData, ULONG ulBuflen)
{
         CHAR           szTmp[ 128];

if (!pszKey)
   return FALSE;

sprintf( szTmp, "%s_%i", pszKey, ulIndex);
return ReadInitData( szTmp, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL WriteInitData( PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
return PrfWriteProfileData( HINI_USERPROFILE, INI_APPNAME, pszKey, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL WriteInitString( PSZ pszKey, PSZ pszString)
{
return PrfWriteProfileString( HINI_USERPROFILE, INI_APPNAME, pszKey, pszString);
}

// --------------------------------------------------------------------------

BOOL DeleteInitData( PSZ pszKey)
{
if (!pszKey)
   return FALSE;

return WriteInitData( pszKey, NULL, 0);
}

// --------------------------------------------------------------------------

BOOL QueryInitDataSize( PSZ pszKey)
{
         ULONG          ulDataSize = 0;

do
   {
   // check parms
   if (!pszKey)
      return FALSE;

   PrfQueryProfileSize( HINI_USERPROFILE, INI_APPNAME, pszKey, &ulDataSize);

   } while (FALSE);

return ulDataSize;
}

// --------------------------------------------------------------------------

BOOL WriteIndexedInitData( PSZ pszKey, ULONG ulIndex, PVOID pvData, ULONG ulBuflen)
{
         CHAR           szTmp[ 128];

if (!pszKey)
   return FALSE;

sprintf( szTmp, "%s_%i", pszKey, ulIndex);
return WriteInitData( szTmp, pvData, ulBuflen);
}

// --------------------------------------------------------------------------

BOOL DeleteIndexedInitData( PSZ pszKey, ULONG ulIndex)
{
         CHAR           szTmp[ 128];

if (!pszKey)
   return FALSE;

sprintf( szTmp, "%s_%i", pszKey, ulIndex);
return WriteInitData( szTmp, NULL, 0);
}

// --------------------------------------------------------------------------

BOOL ReadExtInitData( HINI hini, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
         BOOL           fResult = FALSE;
         ULONG          ulValueLen = ulBuflen;
do
   {
   fResult = PrfQueryProfileData( hini, INI_APPNAME, pszKey, pvData, &ulValueLen);
   if (!fResult)
      break;

   fResult = (ulValueLen == ulBuflen);
   } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

BOOL WriteExtInitData( HINI hini, PSZ pszKey, PVOID pvData, ULONG ulBuflen)
{
return PrfWriteProfileData( hini, INI_APPNAME, pszKey, pvData, ulBuflen);
}

