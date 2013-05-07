/****************************** Module Header *******************************
*
* Module Name: tcpcfg.c
*
* Wireless LAN TCP/IP configuration API library dummy main module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpcfg.c,v 1.10 2008-08-17 21:35:40 cla Exp $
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

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>

#include <tcpcfg.h>
#include <tcpcfg.ih>

// --------------------------------------------------------------------------

APIRET _libGetSocket( PUSHORT pusSocket)
{
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;

do
   {
   if (!pusSocket)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   *pusSocket = -1;

   // get socket
   sock_init();
   usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);
   if (usSocket == SOCKET_ERROR)
      {
      rc = _getSocketError();
      break;
      }

   // hand over socket
   *pusSocket = usSocket;
   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET _libCloseSocket( USHORT usSocket)
{
if (usSocket) soclose( usSocket);
return NO_ERROR;
}

// --------------------------------------------------------------------------

APIRET _getSocketError( VOID)
{
// psock_errno( NULL);
return sock_errno();
}

// --------------------------------------------------------------------------

APIRET _getTcpIpConfigFile( ULONG ulConfigFileType, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
static   PSZ            pszExecutable = "DHCPCD.EXE";

         PSZ            pszEnvEtc = getenv( "ETC");
         CHAR           szFile[ _MAX_PATH];
         PSZ            pszEtcFilename = NULL;

do
   {
   // check parms
   if ((!pszBuffer) ||
       (!ulBuflen))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   switch (ulConfigFileType)
      {
      case TCPCFG_CONFIG_SETUP:
         // check for location of MPTS
         rc = DosSearchPath( SEARCH_IGNORENETERRS | SEARCH_ENVIRONMENT,
                             "PATH",
                             pszExecutable,
                             szFile,
                             sizeof( szFile));
         if (rc != NO_ERROR)
            break;
         strcpy( strrchr( szFile, '\\'), "\\setup.cmd");
         break;

      case TCPCFG_CONFIG_RESOLV2:   pszEtcFilename = "resolv2";    break;
      case TCPCFG_CONFIG_HOSTS:     pszEtcFilename = "hosts";      break;
      case TCPCFG_CONFIG_DHCPCDDB:  pszEtcFilename = "dhcpc.db";   break;
      case TCPCFG_CONFIG_DHCPCDCFG: pszEtcFilename = "dhcpcd.cfg"; break;

      default:
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc != NO_ERROR)
      break;

   // assemble etc filename here
   if (pszEtcFilename)
      sprintf( szFile, "%s\\%s", pszEnvEtc, pszEtcFilename);

   // check buffer
   if (strlen( szFile) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }

   // hand over result
   strcpy( pszBuffer, szFile);

   } while (FALSE);

return rc;
}

