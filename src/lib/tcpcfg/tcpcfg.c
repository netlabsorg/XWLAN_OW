/****************************** Module Header *******************************
*
* Module Name: tcpcfg.c
*
* Wireless LAN TCP/IP configuration API library dummy main module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpcfg.c,v 1.5 2008-04-10 23:28:10 cla Exp $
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
