/****************************** Module Header *******************************
*
* Module Name: tcpcfg.c
*
* Wireless LAN TCP/IP configuration API library dummy main module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpcfg.c,v 1.6 2008-04-11 19:00:33 cla Exp $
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

#include <tcpcfg.ih>

// C library headers
#include <stdlib.h>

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

APIRET _getTcpIpConfigFile( PSZ pszFileName, PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;

         PSZ            pszEnvEtc = getenv( "ETC");
         CHAR           szFile[ _MAX_PATH];

do
   {
   if (!pszBuffer)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   if (!pszEnvEtc)
      {
      rc = ERROR_ENVVAR_NOT_FOUND;
      break;
      }

   // assemble filename
   sprintf( szFile, "%s\\%s", pszEnvEtc, pszFileName);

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


