/****************************** Module Header *******************************
*
* Module Name: tcpdns.c
*
* Wireless LAN TCP/IP DNS config API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdns.c,v 1.1 2008-04-11 19:00:33 cla Exp $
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

#define COMPILE_DISABLEDEBUGOUTPUT 1

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

#define INCL_WTK
#include <wtk.h>

#define OS2
#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <tcpcfg.h>
#include <tcpcfg.ih>

static APIRET _getResolvFile( PSZ pszBuffer, ULONG ulBuflen)
{
return _getTcpIpConfigFile( "resolv2", pszBuffer, ulBuflen);
}

// --------------------------------------------------------------------------

// all parms except ulDNS1 are optional (so ulDNS1 must be > 0)

APIRET TcpCfgSetDNS( PSZ pszDomainName, ULONG ulDNS1, ULONG ulDNS2, ULONG ulDNS3)
{
         APIRET         rc = NO_ERROR;
         CHAR           szResolvFile[ _MAX_PATH];
         CHAR           szResolvData[ 128];
static   PSZ            pszMaskDomain = "domain %s\r\n";
static   PSZ            pszMaskServer = "nameserver %s\r\n";

do
   {
   // check parms
   if (!ulDNS1)
      {
      return ERROR_INVALID_PARAMETER;
      break;
      }
   if (!pszDomainName)
      pszDomainName = "";

   // get filename
   rc = _getResolvFile( szResolvFile, sizeof( szResolvFile));
   if (rc != NO_ERROR)
      break;

   // assemble data
   sprintf( szResolvData, pszMaskDomain, pszDomainName);
   sprintf( &szResolvData[ strlen( szResolvData)],
            pszMaskServer, TcpCfgGetItemLabel( ulDNS1));

   if (ulDNS2)
      sprintf( &szResolvData[ strlen( szResolvData)],
               pszMaskServer, TcpCfgGetItemLabel( ulDNS2));

   if (ulDNS3)
      sprintf( &szResolvData[ strlen( szResolvData)],
               pszMaskServer, TcpCfgGetItemLabel( ulDNS3));

   // delete file first - ignore errors
   WtkDeleteFile( szResolvFile);

   // write file
   rc = WtkWriteFile( szResolvFile, szResolvData, strlen( szResolvData), FALSE);
   if (rc != NO_ERROR)
      break;

   } while (FALSE);

return rc;
}

