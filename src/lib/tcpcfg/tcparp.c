/****************************** Module Header *******************************
*
* Module Name: tcparp.c
*
* Wireless LAN TCP/IP ARP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcparp.c,v 1.2 2008-04-02 16:50:47 cla Exp $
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

do
   {
// // get socket
// rc = GETSOCKET( &usSocket);
// if (rc != NO_ERROR)
//    break;

   // get socket
   sock_init();

   // int socket(domain, type, protocol)

// fails on SIOCGARP      *
// fails on SIOSTATCNTAT  #

// #define IPPROTO_IP              0               /* dummy for IP */
// #define IPPROTO_ICMP            1               /* control message protocol */
// #define IPPROTO_IGMP            2               /* group mgmt protocol */
// #define IPPROTO_GGP             3               /* gateway^2 (deprecated) */
// #define IPPROTO_TCP             6               /* tcp */
// #define IPPROTO_EGP             8               /* exterior gateway protocol */
// #define IPPROTO_PUP             12              /* pup */
// #define IPPROTO_UDP             17              /* user datagram protocol */
// #define IPPROTO_IDP             22              /* xns idp */
// #define IPPROTO_TP              29              /* tp-4 w/ class negotiation */
// #define IPPROTO_EON             80              /* ISO cnlp */
// #define IPPROTO_ENCAP           98              /* encapsulation header */
// 
// #define IPPROTO_RAW             255             /* raw IP packet */
// #define IPPROTO_MAX             256

// ---  AF_INET

// usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_UDP);  // # 10038 Socket operation on non-socket
// usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_ICMP); // # 10038 Socket operation on non-socket
// usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP);  // * 10047 Address family not supported by protocol family
// usSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_IP);   // * 10047

// usSocket = socket( AF_INET, SOCK_DGRAM,  IPPROTO_UDP);  // # 10047
// usSocket = socket( AF_INET, SOCK_DGRAM,  IPPROTO_ICMP); // # 10038 Socket operation on non-socket
// usSocket = socket( AF_INET, SOCK_DGRAM,  IPPROTO_TCP);  // # 10038 Socket operation on non-socket
// usSocket = socket( AF_INET, SOCK_DGRAM,  IPPROTO_IP);   // * 10047

// usSocket = socket( AF_INET, SOCK_RAW,    IPPROTO_UDP);  // * 10047
// usSocket = socket( AF_INET, SOCK_RAW,    IPPROTO_ICMP); // * 10047
// usSocket = socket( AF_INET, SOCK_RAW,    IPPROTO_TCP);  // * 10047
// usSocket = socket( AF_INET, SOCK_RAW,    IPPROTO_IP);   // * 10047

// ---  PF_INET

// usSocket = socket( PF_INET, SOCK_STREAM, IPPROTO_UDP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_INET, SOCK_STREAM, IPPROTO_ICMP); // # 10038 Socket operation on non-socket
// usSocket = socket( PF_INET, SOCK_STREAM, IPPROTO_TCP);  // * 10047
// usSocket = socket( PF_INET, SOCK_STREAM, IPPROTO_IP);   // * 10047

// usSocket = socket( PF_INET, SOCK_DGRAM,  IPPROTO_UDP);  // # 10047
// usSocket = socket( PF_INET, SOCK_DGRAM,  IPPROTO_ICMP); // # 10038 Socket operation on non-socket
// usSocket = socket( PF_INET, SOCK_DGRAM,  IPPROTO_TCP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_INET, SOCK_DGRAM,  IPPROTO_IP);   // * 10047

// usSocket = socket( PF_INET, SOCK_RAW,    IPPROTO_UDP);  // * 10047
// usSocket = socket( PF_INET, SOCK_RAW,    IPPROTO_ICMP); // * 10047
// usSocket = socket( PF_INET, SOCK_RAW,    IPPROTO_TCP);  // * 10047
// usSocket = socket( PF_INET, SOCK_RAW,    IPPROTO_IP);   // * 10047

// --- PF_OS2

// usSocket = socket( PF_OS2,  SOCK_STREAM, IPPROTO_UDP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_STREAM, IPPROTO_ICMP); // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_STREAM, IPPROTO_TCP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_STREAM, IPPROTO_IP);   // # 10036 Operation now in progress (on "get ARP count")

// usSocket = socket( PF_OS2,  SOCK_DGRAM,  IPPROTO_UDP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_DGRAM,  IPPROTO_ICMP); // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_DGRAM,  IPPROTO_TCP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_DGRAM,  IPPROTO_IP);   // # 10036 Operation now in progress (on "get ARP count")

// usSocket = socket( PF_OS2,  SOCK_RAW,    IPPROTO_UDP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_RAW,    IPPROTO_ICMP); // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_RAW,    IPPROTO_TCP);  // # 10038 Socket operation on non-socket
// usSocket = socket( PF_OS2,  SOCK_RAW,    IPPROTO_IP);   // # 10038 Socket operation on non-socket

   if (usSocket == -1)
      break;

   // get ARP table count
   ulArpCount = 0;
   rc = ioctl( usSocket,  SIOSTATCNTAT, (PSZ)&ulArpCount, sizeof( ulArpCount));
   if (rc != 0)
      {
      rc = sock_errno();
      psock_errno( NULL);
      break;
      }

printf( "ARP count: %u\n", ulArpCount);

   // no entry present, we'Re done
   if (!ulArpCount)
      break;

   // get memory
   ulSize = ulArpCount * sizeof( ARPREQ);
   par = malloc( ulSize);
   if (!par)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( par, 0, ulSize);

   // get ARP table
   rc = ioctl( usSocket, SIOCGARP, (PSZ)par, sizeof( ARPREQ));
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

