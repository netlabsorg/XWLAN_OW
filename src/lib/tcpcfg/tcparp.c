/****************************** Module Header *******************************
*
* Module Name: tcparp.c
*
* Wireless LAN TCP/IP ARP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcparp.c,v 1.3 2008-04-03 20:03:39 cla Exp $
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
#define COMPILE_USEFIXEDBUFFER     1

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

#if COMPILE_DISABLEDEBUGOUTPUT
#undef DEBUG
#endif
#include <tcpcfg.h>
#include <tcpcfg.ih>

// --------------------------------------------------------------------------

// SIOCDARP delete arp entry
// SIOCGARP Gets the arp table entries. 
//          The data parameter is a pointer to an arpreq structure, 
//          as defined in <NET\IF_ARP.H>. The arp table entry passed 
//          as an argument is returned from the arp tables if it exists.

APIRET TcpCfgFlushArpTable( VOID)
{
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         ULONG          ulArpCount;
         ULONG          ulSize;
         PARPREQ        par = NULL;
         PSOCKADDR_IN   psa_in;

do
   {
   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

#if COMPILE_USEFIXEDBUFFER
   ulArpCount = 1;
#else
   // get ARP table count
   ulArpCount = 0;
   rc = ioctl( usSocket,  SIOSTATCNTAT, (PSZ)&ulArpCount, sizeof( ulArpCount));
   if (rc != 0)
      {
      rc = sock_errno();
      psock_errno( NULL);
      break;
  
   // no entry present, we're done
   if (!ulArpCount)
      break;
      }
#endif

   // get memory
   ulSize = ulArpCount * sizeof( ARPREQ);
   par = malloc( ulSize);
   if (!par)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

// struct arpreq {
//         struct  sockaddr arp_pa;                /* protocol address */
//         struct  sockaddr arp_ha;                /* hardware address */
//         int     arp_flags;                      /* flags */
// }

// struct sockaddr_in {
//         short   sin_family;
//         u_short sin_port;
//         struct  in_addr sin_addr;
//         char    sin_zero[8];
// };


   memset( par, 0, ulSize);
   par->arp_flags = ATF_PUBL;
   psa_in = (PSOCKADDR_IN) &par->arp_pa;
   psa_in->sin_family       = AF_INET;
   psa_in->sin_addr.s_addr  = TcpCfgGetItemNum( "172.16.32.1");
   strcpy( psa_in->sin_zero, "lan3");

   // get ARP table entry
   rc = ioctl( usSocket, SIOCGARP, (PSZ)par, sizeof( ARPREQ));

// // delete ARP table entries
// rc = ioctl( usSocket, SIOCDARP, (PSZ)par, sizeof( ARPREQ));
   if (rc != 0)
      {
      rc = sock_errno();
      psock_errno( NULL);
      break;
      }

   } while (FALSE);

// cleanup
CLOSESOCKET( usSocket);
if (par)      free( par);
return rc;
}

