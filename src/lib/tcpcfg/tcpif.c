/****************************** Module Header *******************************
*
* Module Name: tcpif.c
*
* Wireless LAN TCP/IP interface API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpif.c,v 1.15 2009-06-22 20:17:25 cla Exp $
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

#define COMPILE_ENABLEVERBOSEOUTPUT 0
#define COMPILE_IFCONFIGWITHEXE     0   // 1 = 'ifconfig' through system(): one cmd.exe window per call, slow inside XCenter

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_TCPIPCFG
#include <trcapi.h>

#define INCL_WTK
#include <wtk.h>

#include <tcpcfg.h>
#include <tcpcfg.ih>

// --- define combinations of flags

// Flags for interfaces after system startp
// flags=3c2a<BROADCAST,LOOPBACK,NOTRAILERS,DEFMTU,MULTICAST,BRIDGE,SNAP>
#define TCPCFG_IFFLAGS_UNUSED          /* 0x3c2a */ \
        (IFF_BRIDGE | IFF_SNAP |       /* 0x3000 */ \
         IFF_DEFMTU | IFF_MULTICAST |  /* 0x0c00 */ \
         IFF_NOTRAILERS |              /* 0x0020 */ \
         IFF_LOOPBACK | IFF_BROADCAST) /* 0x000a */ \

// Flags for interfaces being deleted with ifconfig
// flags=bc62<BROADCAST,NOTRAILERS,RUNNING,DEFMTU,MULTICAST,BRIDGE,SNAP,LOOPBRD>
#define TCPCFG_IFFLAGS_DELETED                 /* 0xbc62 */ \
        (IFF_BRIDGE | IFF_SNAP | IFF_LOOPBRD | /* 0xb000 */ \
         IFF_DEFMTU | IFF_MULTICAST |          /* 0x0c00 */ \
         IFF_RUNNING | IFF_NOTRAILERS |        /* 0x0060 */ \
         IFF_BROADCAST)                        /* 0x0002 */ \

// Flags for interfaces being configured with ifconfig

// flags==8843<UP,BROADCAST,RUNNING,MULTICAST,LOOPBRD>
#define TCPCFG_IFFLAGS_UPRUNNING               /* 0x8843 */ \
        (IFF_LOOPBRD |                         /* 0x8000 */ \
         IFF_MULTICAST |                       /* 0x0800 */ \
         IFF_RUNNING |                         /* 0x0040 */ \
         IFF_BROADCAST | IFF_UP)               /* 0x0003 */ \

// flags==B863<UP,BROADCAST,RUNNING,NOTRAILERS,MULTICAST,LOOPBRD,SNAP,BRIDGE>
#define TCPCFG_IFFLAGS_UPRUNNING_2             /* 0xb863 */ \
        (IFF_BRIDGE | IFF_SNAP | IFF_LOOPBRD | /* 0xb000 */ \
         IFF_MULTICAST |                       /* 0x0800 */ \
         IFF_RUNNING | IFF_NOTRAILERS |        /* 0x0060 */ \
         IFF_BROADCAST | IFF_UP)               /* 0x0003 */ \

// --------------------------------------------------------------------------

BYTE _getRandomAddressByte( VOID)
{
         BYTE           bResult = 0;
         DATETIME       dt = {0};
         time_t         now;

while( bResult < 1 || bResult > 252)
   {
   DosGetDateTime( &dt);
   time( &now);
        bResult = (BYTE) (now * dt.hundredths) % 254;
   DosSleep( 50);
   }

return bResult;
}

// --------------------------------------------------------------------------

ULONG TcpCfgGetInterfaceConfigItem( ULONG ulInterface, ULONG ulRequestCode)
{
         ULONG          ulItem = 0;
         ULONG          ulFunc;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         IFREQ          ifreq;
         PSOCKADDR_IN   psa_in;
         ULONG          ulAddrSize = sizeof( SOCKADDR_IN);

do
   {
   // check parameters
   // determine ioctl function code
   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:    ulFunc = SIOCGIFADDR;    break;
      case TCPCFG_IF_ITEM_NETMASK:    ulFunc = SIOCGIFNETMASK; break;
      case TCPCFG_IF_ITEM_FLAGS:      ulFunc = SIOCGIFFLAGS;   break;
      case TCPCFG_IF_ITEM_METRIC:     ulFunc = SIOCGIFMETRIC;  break;
      case TCPCFG_IF_ITEM_BCADDRESS:  ulFunc = SIOCGIFBRDADDR; break;
      case TCPCFG_IF_ITEM_DSTADDRESS: ulFunc = SIOCGIFDSTADDR; break;
      default:                        ulItem = -1;             break;
      }
   if (ulItem == -1)
      break;

   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

   // get interface item
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   rc = ioctl( usSocket, ulFunc, (PSZ)&ifreq, sizeof( ifreq));
   if (rc == -1)
      {
      rc = SOCKETERROR();
      break;
      }

   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:
      case TCPCFG_IF_ITEM_NETMASK:
      case TCPCFG_IF_ITEM_BCADDRESS:
      case TCPCFG_IF_ITEM_DSTADDRESS:
         psa_in = (PSOCKADDR_IN) &ifreq.ifr_addr;
         ulItem = psa_in->sin_addr.s_addr;
         break;

      case TCPCFG_IF_ITEM_FLAGS:
         ulItem = (ULONG) ifreq.ifr_flags & 0xFFFF;
         break;

      case TCPCFG_IF_ITEM_METRIC:
         ulItem = (ULONG) ifreq.ifr_metric;
         break;

      } // switch (ulRequestCode)

   } while (FALSE);

// cleanup
CLOSESOCKET( usSocket);
return ulItem;
}

// --------------------------------------------------------------------------

PSZ TcpCfgGetInterfaceConfigItemLabel( ULONG ulInterface, ULONG ulRequestCode)
{
// only valid for address items
switch (ulRequestCode)
   {
   case TCPCFG_IF_ITEM_ADDRESS:
   case TCPCFG_IF_ITEM_NETMASK:
   case TCPCFG_IF_ITEM_BCADDRESS:
   case TCPCFG_IF_ITEM_DSTADDRESS:
      break;
   default:
      return "";
   }
return TcpCfgGetItemLabel( TcpCfgGetInterfaceConfigItem( ulInterface, ulRequestCode));
}

// --------------------------------------------------------------------------

APIRET TcpCfgSetInterfaceConfigItem( ULONG ulInterface, ULONG ulRequestCode, ULONG ulValue)
{
         ULONG          ulItem = 0;
         ULONG          ulFunc;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         IFREQ          ifreq;
         PSOCKADDR_IN   psa_in;
         ULONG          ulAddrSize = sizeof( SOCKADDR_IN);

do
   {
   // check parameters
   // determine ioctl function code
   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:    ulFunc = SIOCSIFADDR;    break;
      case TCPCFG_IF_ITEM_NETMASK:    ulFunc = SIOCSIFNETMASK; break;
      case TCPCFG_IF_ITEM_FLAGS:      ulFunc = SIOCSIFFLAGS;   break;
      case TCPCFG_IF_ITEM_METRIC:     ulFunc = SIOCSIFMETRIC;  break;
      case TCPCFG_IF_ITEM_BCADDRESS:  ulFunc = SIOCSIFBRDADDR; break;
      case TCPCFG_IF_ITEM_DSTADDRESS: ulFunc = SIOCSIFDSTADDR; break;
      case TCPCFG_IF_ITEM_MTU:        ulFunc = SIOCSIFMTU;     break;
      case TCPCFG_IF_DELETE:          ulFunc = SIOCDIFADDR;    break;

      default:
         rc = ERROR_INVALID_PARAMETER;
         break;
      }
   if (rc != NO_ERROR)
      break;

   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

   // prepare interface structure
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   switch (ulRequestCode)
      {
      case TCPCFG_IF_ITEM_ADDRESS:
      case TCPCFG_IF_ITEM_NETMASK:
      case TCPCFG_IF_ITEM_BCADDRESS:
      case TCPCFG_IF_ITEM_DSTADDRESS:
         psa_in = (PSOCKADDR_IN) &ifreq.ifr_addr;
         psa_in->sin_addr.s_addr = ulValue;
         break;

      case TCPCFG_IF_ITEM_FLAGS:
         ifreq.ifr_flags = (USHORT) ulValue;
         break;

      case TCPCFG_IF_ITEM_METRIC:
         ifreq.ifr_metric = (USHORT) ulValue;
         break;

      case TCPCFG_IF_ITEM_MTU:
         ifreq.ifr_flags = (USHORT) ulValue;
         break;

      } // switch (ulRequestCode)

   // set item
   rc = ioctl( usSocket, ulFunc, (PSZ)&ifreq, sizeof( ifreq));
   TcpDebugMsg( "%s(%u) deleted lan%lu, rc=%ld", __FILE__, __LINE__, ulInterface, rc);
   if (rc == -1)
      {
      rc = SOCKETERROR();
      break;
      }

   } while (FALSE);

// cleanup
CLOSESOCKET( usSocket);
return ulItem;
}

// --------------------------------------------------------------------------

APIRET TcpCfgSetInterface( ULONG ulInterface, ULONG ulAddress,
                           ULONG ulNetmask, ULONG ulMetric, ULONG ulMtu)
{
         APIRET         rc = NO_ERROR;

#if COMPILE_IFCONFIGWITHEXE
         CHAR           szCommand[ 2 * CCHMAXPATH];
         CHAR           szAddress[ 32];
         CHAR           szNetmask[ 32];
#else
         ULONG          ulBroadcast;
         ULONG          ulDestination;
#endif

TRC_FUNCENTER;

do
   {
#if COMPILE_IFCONFIGWITHEXE
   if (!ulMtu)
      ulMtu = 1500;
   strcpy( szAddress, TcpCfgGetItemLabel( ulAddress));
   strcpy( szNetmask, TcpCfgGetItemLabel( ulNetmask));
   sprintf( szCommand,
            "ifconfig lan%u %s netmask %s metric %u mtu %u",
            ulInterface,
            szAddress,
            szNetmask,
            ulMetric,
            ulMtu);
   rc = system( szCommand);
   TcpDebugMsg( "%3u: execute command: %s", rc, szCommand);
#else
   // perform configuration
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_ADDRESS , ulAddress);
   if (rc != NO_ERROR)
      break;
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_NETMASK, ulNetmask);
   if (rc != NO_ERROR)
      break;
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_METRIC, ulMetric);
   if (rc != NO_ERROR)
      break;
   ulBroadcast = ulAddress | ~ulNetmask;
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_BCADDRESS, ulBroadcast);
   if (rc != NO_ERROR)
      break;

   // set flags accordingly
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS, TCPCFG_IFFLAGS_UPRUNNING);
   if (rc != NO_ERROR)
      break;

   // set MTU
   if ((!ulMtu) || (ulMtu > 1500))
      ulMtu = 1500;
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_MTU, ulMtu);
   if (rc != NO_ERROR)
      break;

// don't use - slows down the configuration of unconfigured interfaces
// // set network route to interface
// ulDestination = ulAddress | ulNetmask;
// rc = TcpCfgSetRoute( ulAddress, ulDestination);
// if (rc != NO_ERROR)
//    break;

#endif

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgDeleteInterface( ULONG ulInterface)
{

         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;

do
   {
   // delete interface
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_DELETE, 0);
   if (rc != NO_ERROR)
      break;

   // set flags accordingly
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS, TCPCFG_IFFLAGS_DELETED);
   if (rc != NO_ERROR)
      break;

   } while (FALSE);


TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

static APIRET _modifyInterfaceFlags( ULONG ulInterface, ULONG ulFlag, BOOL fEnable)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulFlags;
do
   {
   // get current flags
   ulFlags = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS);
   if (ulFlags == -1)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // modify flag
   if (fEnable)
      ulFlags |= ulFlag;
   else
      ulFlags &= ~ulFlag;

   // set new flags
   rc = TcpCfgSetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS, ulFlags);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET TcpCfgEnableInterface( ULONG ulInterface, BOOL fEnable)
{
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;
rc = _modifyInterfaceFlags( ulInterface, IFF_UP, fEnable);
TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsLLAAddressSet( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         ULONG          ulAddress;

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

// get address
ulAddress = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_ADDRESS);

if ((CHAR1FROMMP( ulAddress) == 169) &&
    (CHAR2FROMMP( ulAddress) == 254))
   fResult = TRUE;


#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITBL;
#endif

return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgSetLLAAddress( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         CHAR           szIpAddress[ 32];
         BOOL           fDebugShowCommands = FALSE;

TRC_FUNCENTER;

do
   {

   // don't touch configured interfaces
   if (TcpCfgIsIpInterfaceConfigured( ulInterface))
      break;

   // don't set if LLA address is set
   if (TcpCfgIsLLAAddressSet( ulInterface))
      {
      fResult = TRUE;
      break;
      }

   // assemble address
   sprintf( szIpAddress, "169.254.%u.%u",
            240 + ulInterface, _getRandomAddressByte());

   // set adress
   rc = TcpCfgSetInterface( ulInterface,
                            TcpCfgGetItemNum( szIpAddress),
                            -1, 0, 0);
   if (rc != NO_ERROR)
      break;

   // done
   fResult = TRUE;

   } while (FALSE);

TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsIpInterfaceAvailable( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         USHORT         usSocket = 0;
         IFREQ          ifreq;

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // get socket
   rc = GETSOCKET( &usSocket);
   if (rc != NO_ERROR)
      break;

   // check if interface is available
   memset( &ifreq, 0, sizeof( ifreq));
   sprintf( ifreq.ifr_name, "lan%u", ulInterface);
   rc = ioctl( usSocket, SIOCGIFVALID, (PSZ)&ifreq, sizeof( ifreq));
   fResult = (rc == 0);

   } while (FALSE);

// cleanup
CLOSESOCKET( usSocket);

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITBL;
#endif

return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsIpInterfaceConfigured( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         CHAR           szLabel[ 32];

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // if LLA address is set, take interface as not being configured
   if (TcpCfgIsLLAAddressSet( ulInterface))
      break;

   // get label
   strcpy( szLabel, TcpCfgGetInterfaceConfigItemLabel( ulInterface, TCPCFG_IF_ITEM_ADDRESS));
   if (!strlen( szLabel))
      break;

   // interface is available
   fResult = (strcmp( szLabel, "0.0.0.0") > 0);

   } while (FALSE);

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITBL;
#endif

return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsIpInterfaceWaitingForDHCPConfig( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         CHAR           szLabel[ 32];
         ULONG          ulFlags;

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // if LLA address is set, take interface as not being configured
   if (TcpCfgIsLLAAddressSet( ulInterface))
      break;

   // get label
   strcpy( szLabel, TcpCfgGetInterfaceConfigItemLabel( ulInterface, TCPCFG_IF_ITEM_ADDRESS));
   if (!strlen( szLabel))
      break;

   // get flags
   ulFlags = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_FLAGS);

   // interface is waiting
   if (strcmp( szLabel, "0.0.0.0") == 0)
      {
      if ((ulFlags == TCPCFG_IFFLAGS_UPRUNNING) ||
          (ulFlags == TCPCFG_IFFLAGS_UPRUNNING_2))
         fResult = TRUE;
      }

   } while (FALSE);

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITBL;
#endif

return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgIsIpInterfaceUp( ULONG ulInterface)
{
         BOOL           fResult = FALSE;
         USHORT         usFlags;

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCENTER;
#endif

do
   {
   // check parms
   if (ulInterface > 9)
      break;

   // get interface flags
   usFlags = TcpCfgGetInterfaceFlags( ulInterface);
   if (!usFlags)
      break;

   // interface is available
   fResult = ((usFlags & IFF_UP) == IFF_UP);

   } while (FALSE);

#if COMPILE_ENABLEVERBOSEOUTPUT
TRC_FUNCEXITBL;
#endif

return fResult;
}

// --------------------------------------------------------------------------

VOID TcpCfgTriggerWanConnection( VOID)
{
         PHOSTENT       phostend;

TRC_FUNCENTER;
phostend = gethostbyname( "wlan.netlabs.org");
TRC_FUNCEXIT;
return;
}

