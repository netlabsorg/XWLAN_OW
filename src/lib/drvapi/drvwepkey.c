/****************************** Module Header *******************************
*
* Module Name: wepkey.c
*
* Wireless LAN driver API library WEP key module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvwepkey.c,v 1.3 2009-04-25 20:16:11 cla Exp $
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

// NOTE: no TRC_FUNCENTER/TRC_FUNEXIT macros required/intended in this file

#define INCL_ERRORS
#define INCL_DOS
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include <drvapi.h>
#include <drvapi.ih>

#include "abtrace.h"
#include "macros.h"

// --------------------------------------------------------------------------

// This function converts the string returned from the entry field to a key
// which can be written to the WLAN card. Both text and hex string formats are
// suported.

BOOL WLanEncodeWepKey( PBYTE pbBuffer, ULONG ulBuflen, PSZ pszKey, USHORT usEncType, PUSHORT pusKeyType)
{
         BOOL           fResult = FALSE;
         USHORT         usKeyType = WLAN_KEYTYPE_UNKNOWN;

         ULONG          ulCharsConverted;
         ULONG          ulStrLen;
         ULONG          ulHexStrMaxlen;
         ULONG          ulKeyLen;
         CHAR           szTmp[ 3];

do
   {
   // check parms
   if ((!pbBuffer) ||
       (!pszKey)   ||
       (!pusKeyType))
      break;


   // transform key
   memset( pbBuffer, 0, ulBuflen);
   switch (usEncType)
      {
      case WLAN_ENC_DISABLED:
         fResult = TRUE;
         break;

      // --------------------

      case WLAN_ENC_WEP64:
      case WLAN_ENC_WEP128:
         ulHexStrMaxlen = (usEncType == WLAN_ENC_WEP64) ? 12 : 28;
         ulKeyLen       = (usEncType == WLAN_ENC_WEP64) ? 5  : 13;

         ulStrLen = strlen( pszKey);
         if (ulStrLen)
            {
            ulCharsConverted = 0;
            if (!strnicmp( pszKey, "0x", 2))
               {
               // check strlen
               if (ulStrLen != ulHexStrMaxlen)
                  break;

               usKeyType = WLAN_KEYTYPE_HEX;
               memset( szTmp, 0, sizeof( szTmp));
               for (ulCharsConverted = 0; ulCharsConverted < ulKeyLen; ulCharsConverted++)
                  {
                  memcpy( szTmp, pszKey + (ulCharsConverted + 1) * 2, 2);
                  *(pbBuffer + ulCharsConverted) = (UCHAR)strtoul( szTmp, NULL, 16);
                  }
               }
            }
            if (!ulCharsConverted)
               {
               usKeyType = WLAN_KEYTYPE_BIN;
               memcpy( pbBuffer, pszKey, ulKeyLen);
               }

         fResult = TRUE;
         break;

      // --------------------

      default:
         if (strlen( pszKey))
            {
//            DPRINTF(( __FUNCTION__": Unknown encryption Type: %u\n",usEncType));
            }
         break;

     } // switch (usEncType)

   // hand over result
   *pusKeyType = usKeyType;

  } while (FALSE);

return fResult;
}

// --------------------------------------------------------------------------

// This function converts the key from the INI file format (directly useable by the WLAN
// card) into a displayable form.

BOOL WLanDecodeWepKey( PSZ pszTarget, ULONG ulBuflen, PUCHAR puchSource, USHORT usEncType, USHORT usKeyType)
{

         BOOL           fResult = FALSE;
         CHAR           szTmp[ 64];


switch( usKeyType)
   {
   case WLAN_KEYTYPE_HEX:

      switch( usEncType)
         {
         case WLAN_ENC_WEP64:
            sprintf( szTmp,"0x%02x%02x%02x%02x%02x",
                     puchSource[ 0],
                     puchSource[ 1],
                     puchSource[ 2],
                     puchSource[ 3],
                     puchSource[ 4]);
            fResult = TRUE;
            break;

         case WLAN_ENC_WEP128:
            sprintf( szTmp, "0x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x",
                     puchSource[ 0],
                     puchSource[ 1],
                     puchSource[ 2],
                     puchSource[ 3],
                     puchSource[ 4],
                     puchSource[ 5],
                     puchSource[ 6],
                     puchSource[ 7],
                     puchSource[ 8],
                     puchSource[ 9],
                     puchSource[ 10],
                     puchSource[ 11],
                     puchSource[ 12]);
            fResult = TRUE;
            break;

         case WLAN_ENC_DISABLED:
            fResult = TRUE;
            break;

         default:
//            DPRINTF(__FUNCTION__": Unknown encryption Type: %u",usEncType);
            break;

         } // switch( usEncType)

      break; // case WLAN_KEYTYPE_HEX:

   case WLAN_KEYTYPE_BIN:
      strcpy( szTmp, puchSource);
      fResult = TRUE;
      break; // case WLAN_KEYTYPE_BIN:

   default:
      if (puchSource[ 0])
         {
//         DPRINTF(__FUNCTION__": Unknown Key Type: %u",usKeyType);
         }
      break;

  } // switch( usKeyType)

// copy key, if buffer fits
if (fResult)
   {
   if (strlen( szTmp) + 1 > ulBuflen)
      fResult = FALSE;
   else
      strcpy( pszTarget, szTmp);
   }

return fResult;
}

