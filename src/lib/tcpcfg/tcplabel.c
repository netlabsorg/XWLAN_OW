/****************************** Module Header *******************************
*
* Module Name: tcplabel.c
*
* Wireless LAN TCP/IP label API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcplabel.c,v 1.4 2009-04-25 20:16:12 cla Exp $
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

#include <tcpcfg.h>
#include <tcpcfg.ih>

// --------------------------------------------------------------------------

PSZ TcpCfgGetItemLabel( ULONG ulIpAddress)
{
         PSZ            pszResult = "";
 struct in_addr         in;

do
   {
   memcpy( &in, &ulIpAddress, sizeof( ULONG));
   pszResult = inet_ntoa( in);

   } while (FALSE);

return pszResult;
}

// --------------------------------------------------------------------------

ULONG TcpCfgGetItemNum( PSZ pszIpLabel)
{
         ULONG          ulResult = 0;

do
   {
   if (pszIpLabel)
      ulResult = inet_addr( pszIpLabel);

   } while (FALSE);

return ulResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsItemLabelValid( PSZ pszIpLabel)
{
         BOOL           fResult = FALSE;
         ULONG          ulResult = 0;

do
   {
   if (pszIpLabel)
      {
      ulResult = inet_addr( pszIpLabel);
      if (ulResult != (ULONG) -1)
         fResult = TRUE;
      }

   } while (FALSE);

return fResult;
}

