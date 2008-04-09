/****************************** Module Header *******************************
*
* Module Name: tcparp.c
*
* Wireless LAN TCP/IP ARP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcparp.c,v 1.7 2008-04-09 19:55:03 cla Exp $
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

// --------------------------------------------------------------------------

// NOTE: for unknown reasons, the returned size of
//       each ARPTAB entry is 44 bytes, not 40 !
#define ARPTAB_SIZE (sizeof( ARPTAB) + 4)

APIRET TcpCfgFlushArpTable( VOID)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         USHORT         usSocket = 0;
         ULONG          ulArpCount;
         ULONG          ulSize;
         ULONG          ulAddress;

         PARPTAB        pat = NULL;
         PARPTAB        patThis;
         ARPREQ         ar;
         PSOCKADDR_IN   psa_in;

do
   {
   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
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

   // no entry present, we're done
   if (!ulArpCount)
      break;

   // get memory
   ulSize = ulArpCount * ARPTAB_SIZE;
   pat = malloc( ulSize);
   if (!pat)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }

   // get ARP table entry
   memset( pat, 0, ulSize);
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
      // determine IP address in ARP entry
      ulAddress = pat->at_iaddr.s_addr;

      // prepare ARP entry delete request
      memset( &ar, 0, sizeof( ar));
      psa_in = (PSOCKADDR_IN) &ar.arp_pa;
      psa_in->sin_family       = AF_INET;
      psa_in->sin_addr.s_addr  = ulAddress;

      // delete entry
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
return rc;
}

