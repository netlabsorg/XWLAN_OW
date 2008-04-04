/****************************** Module Header *******************************
*
* Module Name: tcparp.c
*
* Wireless LAN TCP/IP ARP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcparp.c,v 1.6 2008-04-04 22:05:21 cla Exp $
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

#define COMPILE_USEEXECUTE         1
#define COMPILE_DISABLEDEBUGOUTPUT 1
#define COMPILE_USEFIXEDBUFFER     0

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

typedef struct _INDEXDATA {
   ULONG   ulAddress;
   USHORT  usInterfaceIndex;
   ULONG   ulNetmask;
   ULONG   ulBroadcastAddess;
} INDEXDATA, *PINDEXDATA;

typedef struct _INDEXDATATABLE {
         USHORT         ci;
         INDEXDATA      aid[1];
} INDEXDATATABLE, *PINDEXDATATABLE;


// --------------------------------------------------------------------------

// struct  arptab {
//         struct  in_addr at_iaddr;   4   /* internet address */
//         u_char  at_enaddr[6];       6   /* ethernet address */
//         u_char  at_timer;           1   /* minutes since last reference */
//         u_char  at_flags;           1   /* flags */
//         struct  mbuf *at_hold;      4   /* last packet until resolved/timeout */
//         u_short at_rcf;             2   /* token ring routing control field */
//         u_short at_rseg[8];        16   /* token ring routing segments */
// #ifdef OS2
//         u_long  at_millisec;        4   /* TOD milliseconds of last update */
//         short   at_interface;       2   /* interface index */
// #endif
// };

// struct arpreq {
//         struct  sockaddr arp_pa;                /* protocol address */
//         struct  sockaddr arp_ha;                /* hardware address */
//         int     arp_flags;                      /* flags */
// };

// struct sockaddr_in {
//         short   sin_family;
//         u_short sin_port;
//         struct  in_addr sin_addr;
//         char    sin_zero[8];
// };
// 
// struct sockaddr {
//         u_short sa_family;
//         char    sa_data[14];
// };

// sizeof(ARPTAB) == 40
// required size 44 !!???

#define ARPTAB_SIZE 44

#if COMPILE_USEEXECUTE
APIRET TcpCfgFlushArpTable( VOID)
{
         APIRET         rc = NO_ERROR;

if (system( "arp -f") == -1)
   rc = _doserrno;

return rc;
}
#else

APIRET TcpCfgFlushArpTable( VOID)
{
         ULONG          i;
         USHORT         usSocket = 0;
         ULONG          ulArpCount;
         ULONG          ulSize;
         ULONG          ulAddress;
         ULONG          ulInterfaceIndex;

         PINDEXDATATABLE pidt;
         PINDEXDATA     pid;
         PVOID          pvIndexData = NULL;

         PARPTAB        pat = NULL;
         PARPTAB        patThis;
         ARPREQ         ar;
         PSOCKADDR_IN   psa_in;
         PSOCKADDR      psa;

do
   {
   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

   // get list of all interfaces
   ulSize = 128;
   pvIndexData = malloc( ulSize);
   if (!pvIndexData)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( pvIndexData, 0, ulSize);
   rc = ioctl( usSocket, SIOSTATAT, (PSZ)pvIndexData, ulSize);
   if (rc != 0)
      {
      rc = sock_errno();
      psock_errno( NULL);
      break;
      }
   pidt = (PINDEXDATATABLE)pvIndexData;
   printf( "found interfaces:\n"
           "-----------------\n");
   for (i = 0, pid =  pidt->aid; i < pidt->ci; i++, pid++)
      {
               CHAR           szAddress[ 15];
               CHAR           szNetmask[ 15];
               CHAR           szBroadcastAddess[ 15];

      strcpy( szAddress,         TcpCfgGetItemLabel( pid->ulAddress));
      strcpy( szNetmask,         TcpCfgGetItemLabel( pid->ulNetmask));
      strcpy( szBroadcastAddess, TcpCfgGetItemLabel( pid->ulBroadcastAddess));
      printf( "%3u %15s %15s %15s\n",
              pid->usInterfaceIndex,
              szAddress,
              szNetmask,
              szBroadcastAddess);
      }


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
   ulSize = ulArpCount * ARPTAB_SIZE;
   pat = malloc( ulSize);
   if (!pat)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // get ARP table entry
   memset( pat, 0XEE, ulSize);
   memset( pat, 0x11, sizeof( ARPTAB));

   rc = ioctl( usSocket, SIOSTATARP, (PSZ)pat, ulSize);
   if (rc != 0)
      {
      rc = sock_errno();
      psock_errno( NULL);
      break;
      }

   // process all route entries
   for (i = 0, patThis = pat; i < ulArpCount; i++, patThis++)
      {
      ulAddress = pat->at_iaddr.s_addr;
      ulInterfaceIndex =  pat->at_interface;
      printf( "ARP entry: %s interface index: %u\n", 
              TcpCfgGetItemLabel( ulAddress),
              ulInterfaceIndex);

      // get arp entry
      memset( &ar, 0, sizeof( ar));
      ar.arp_flags = ATF_PUBL;

      // set internet address
      psa_in = (PSOCKADDR_IN) &ar.arp_pa;
      psa_in->sin_family       = AF_INET;
      psa_in->sin_addr.s_addr  =  ulAddress;

      // set hardware address
      psa = (PSOCKADDR) &ar.arp_ha;
      psa_in = (PSOCKADDR_IN) &patThis->at_enaddr;
      psa->sa_family  = psa_in->sin_family;
      memcpy( &psa->sa_data, &psa_in->sin_addr.s_addr, 6);

      rc = ioctl( usSocket, SIOCDARP, (PSZ)&ar, sizeof( ar));
      if (rc != 0)
         {
         rc = sock_errno();
         psock_errno( NULL);
         break;
         }

      } // for (i = 0, patThis = pat; i < ulArpCount; i++, patThis++)

   } while (FALSE);

// cleanup
CLOSESOCKET( usSocket);
if (pat) free( pat);
if (pvIndexData) free( pvIndexData);
return rc;
}

#endif

