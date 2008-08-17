/*****************Module Header *******************************
*
* Module Name: defaults.c
*
* Wireless LAN Monitor GUI library defaults module
*
* Copyright (c) WLan Project 2003
*
* $Id: defaults.c,v 1.1 2008-08-17 21:38:00 cla Exp $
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
#define INCL_DOS
#define INCL_WIN
#include <os2.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define INCL_WTK
#include <wtk.h>

#include <common.h>

// --------------------------------------------------------------------------

VOID GetDefaultDHCPLogFile( PSZ pszBuffer, ULONG ulSize)
{

         ULONG          ulBootDrive;
         CHAR           szBootDrive[ ] = "?:";
         PSZ            pszEnvLogFiles = getenv( "LOGFILES");
         PSZ            pszEnvTmp = getenv( "TMP");
         PSZ            pszDir;

do
   {
   // check parms
   if ((!pszBuffer) ||
       (!ulSize))
      break;

   // check env vars, use root of boot drive as a fallback
   if (pszEnvLogFiles)
      pszDir = pszEnvLogFiles;
   else if (pszEnvTmp)
      pszDir = pszEnvTmp;
   else
      {
      pszDir = szBootDrive;
      DosQuerySysInfo( QSV_BOOT_DRIVE, QSV_BOOT_DRIVE, &ulBootDrive, sizeof(ULONG));
      *pszDir = (CHAR) ulBootDrive + 'A' - 1;
      }
   
   // check buflen and assemble log filename
   if (strlen( pszEnvTmp) + 
       strlen( DEFAULT_DHCPCFG_LOGFILEMASK) - 3 <= ulSize)
      sprintf( pszBuffer, DEFAULT_DHCPCFG_LOGFILEMASK, pszDir);

   } while (FALSE);

return;
}

