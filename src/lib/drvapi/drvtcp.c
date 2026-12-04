/****************************** Module Header *******************************
*
* Module Name: drvtcp.c
*
* Wireless LAN driver API library TCP/IP module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvtcp.c,v 1.87 2009-04-25 21:59:32 cla Exp $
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

#define COMILE_RESETROUTEWITHEXE    0

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

// --- DRVAPI related

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#include <drvapi.h>
#include <drvapi.ih>

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_TCPIPCFG
#include <trcapi.h>
#define AB_LOG  0
#include "ab_log.h"

#define INCL_WTK
#include <wtk.h>

// ==========================================================================

static APIRET _resetForInterface( ULONG ulInterface, BOOL fDeleteDefaultRoute)
{
         APIRET         rc = NO_ERROR;

do
   {
   // remove arp entries
   rc = TcpCfgFlushArpTable();
   TcpDebugMsg( "%3u: flush ARP table %s(%d) - _resetForInterface()", rc, __FILE__, __LINE__);
   if (rc != NO_ERROR)
      break;

   // delete all routes and the default route for that interface
   if (fDeleteDefaultRoute)
      {
#if COMILE_RESETROUTEWITHEXE
       rc = TcpCfgSystem( "route -fh");
      TcpDebugMsg( "%3u: delete routes (EXE)", rc);
#else
      rc = TcpCfgDeleteInterfaceRoutes( ulInterface);
      TcpDebugMsg( "%3u: delete interface routes for lan%u", rc, ulInterface);
#endif
      rc = TcpCfgDeleteDefaultRoute();
      TcpDebugMsg( "%3u: delete default route", rc);
      rc = NO_ERROR;
      }

   } while (FALSE);

return rc;
}

// ==========================================================================

BOOL WLanConfigureStaticIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                     BOOL fSetLLAAddress)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         CHAR           szIpAddress[ 32];
         CHAR           szNetmask[ 32];
         ULONG          ulNetmask;
         ULONG          ulMTUSize;
         UCHAR          uchFirstByte;


TRC_FUNCENTER;

TraceAB("WLanConfigureStaticIpInterface\n");
do
   {

   // check parms
   if ((!ptcd) ||
       (ptcd->ulIpAddress == -1))
      break;

   // determine string values
   strcpy( szIpAddress, TcpCfgGetItemLabel( ptcd->ulIpAddress));
   strcpy( szNetmask,  TcpCfgGetItemLabel( ptcd->ulNetmask));
   ulNetmask = ptcd->ulNetmask;

   // use default netmask, if none specified
   if (ptcd->ulNetmask == -1)
      {
      uchFirstByte = *((PUCHAR) &ptcd->ulIpAddress);
      if (uchFirstByte <= 128)
         strcpy( szNetmask, "255.0.0.0");
      else if (uchFirstByte < 191)
         strcpy( szNetmask, "255.255.0.0");
      else
         strcpy( szNetmask, "255.255.255.0");
      ulNetmask = TcpCfgGetItemNum( szNetmask);
      }

   // determine MTU value
   switch (ptcd->ulMTUType)
      {
      case WLAN_MTUTYPE_ETHERNETMAX:
         ulMTUSize = WLAN_MTUSIZE_MAX;
         break;

      default:
      case WLAN_MTUTYPE_DSL:
         ulMTUSize = WLAN_MTUSIZE_DSL;
         break;

      case WLAN_TCPCFG_MANUALLY:
         ulMTUSize = ptcd->ulMTUSize;
         break;
      }

   // tear interface down
   // remove default route only if it is to be set afterwards
   WLanUnconfigureStaticIpInterface( ulInterface, ptcd->fCfgGateway, fSetLLAAddress);

   // set interface address
   rc = TcpCfgSetInterface( ulInterface, ptcd->ulIpAddress, ulNetmask,
                            0, ulMTUSize);
   TcpDebugMsg( "%3u: config lan%u to %s netmask %s mtu %u",
                rc, ulInterface, szIpAddress, szNetmask, ulMTUSize);
   if (rc != NO_ERROR)
      break;

   // set default route
   if (ptcd->fCfgGateway)
      // add route (has been deleted above)
      {
      rc = TcpCfgSetDefaultRoute( ptcd->ulGatewayAddress);
      TcpDebugMsg( "%3u: add default route to %s for interface %u",
                   rc, TcpCfgGetItemLabel( ptcd->ulGatewayAddress), ulInterface);
      if (rc != NO_ERROR)
         break;
      }

   // configure naming service
   if (ptcd->fCfgNameserver)
      {
      rc = TcpCfgSetDNS( ptcd->szDomainName, ptcd->ulNameserverAddress, 0, 0);
      if (rc != NO_ERROR)
         break;
      }

   // interface configured
   fResult = TRUE;

   } while (FALSE);

TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanUnconfigureStaticIpInterface( ULONG ulInterface, BOOL fDeleteDefaultRoute,
                                       BOOL fSetLLAAddress)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;

do
   {
   // reset arp table and default) routes
   rc = _resetForInterface( ulInterface, fDeleteDefaultRoute);
   if (rc != NO_ERROR)
      break;

   // delete interface
   if ((!fSetLLAAddress) || (!TcpCfgIsLLAAddressSet( ulInterface)))
      {
      rc = TcpCfgDeleteInterface( ulInterface);
      TcpDebugMsg( "%3u: delete lan%u", rc, ulInterface);
      if (rc != NO_ERROR)
         break;
      }

   // set LLA address
   if (fSetLLAAddress)
      TcpCfgSetLLAAddress( ulInterface);

   // interface configured
   fResult = TRUE;

   } while (FALSE);

TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanSuspendStaticIpInterface( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;
do
   {
   // reset arp table and default) routes
   rc = _resetForInterface( ulInterface, TRUE);
   if (rc != NO_ERROR)
      break;

   // delete interface, if no LLA address is set
   if (!TcpCfgIsLLAAddressSet( ulInterface))
      {
      rc = TcpCfgEnableInterface( ulInterface, FALSE);
      TcpDebugMsg( "%3u: take lan%u down", rc, ulInterface);
      if (rc != NO_ERROR)
         break;
      }

   // interface configured
   fResult = TRUE;

   } while (FALSE);

TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL WLanResumeStaticIpInterface( ULONG ulInterface)
{

         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;

do
   {
   // enable interface
   rc = TcpCfgEnableInterface( ulInterface, TRUE);
   TcpDebugMsg( "%3u: take lan%u up", rc, ulInterface);
   if (rc != NO_ERROR)
      break;

   // interface configured
   fResult = TRUE;

   } while (FALSE);


TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

APIRET WLanConfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                 PDHCPCFG pdhcpcfg, PBOOL pfInterfaceConfigured,
                                 BOOL fSetLLAAddress)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;
         ULONG          i;
         DHCPCFG        dhcpcfg;

TRC_FUNCENTER;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;


   // check if interface is available
   if (!TcpCfgIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   // check if configuration is required
   if (ptcd->ulCfgType == WLAN_TCPCFG_NONE)
      break;


   // ----------------------------------------------------------

   // for all other configuration options, first reset
   // interfaces currently waiting for a DHCP request

   for (i = 0; i < 10; i++)
      {
      if (TcpCfgIsIpInterfaceAvailable( i))
         {
         if (TcpCfgIsIpInterfaceWaitingForDHCPConfig( i))
            {
            if (fSetLLAAddress)
               TcpCfgSetLLAAddress( i);
            else
               {
               TcpDebugMsg( "%3u: set lan%u to address 0", rc, ulInterface);
               TcpCfgDeleteInterface( i);
               }
            }
         }
      }

   // ----------------------------------------------------------

   // check if DHCP configuration is required
   if (ptcd->ulCfgType == WLAN_TCPCFG_DHCP)
      {

      fInterfaceConfigured = TcpCfgRequestDhcpLease( ulInterface,
                                                     pdhcpcfg,
                                                     fSetLLAAddress);
      break;
      }

   // ----------------------------------------------------------

   // check if static configuration is required
   if (ptcd->ulCfgType == WLAN_TCPCFG_MANUALLY)
      {
      fInterfaceConfigured =
         WLanConfigureStaticIpInterface( ulInterface, ptcd, fSetLLAAddress);
      break;
      }

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   {
   *pfInterfaceConfigured = fInterfaceConfigured;
   TcpDebugMsg("%s(%d), WLAN interface %d configured", __FILE__, __LINE__, ulInterface);
   }
   else TcpDebugMsg("%s(%d), WLAN interface %d NOT configured", __FILE__, __LINE__, ulInterface);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanUnconfigureIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd,
                                   PBOOL pfInterfaceConfigured, BOOL fSetLLAAddress)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

TRC_FUNCENTER;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;

   if (pfInterfaceConfigured)
      fInterfaceConfigured = *pfInterfaceConfigured;


   // check if interface is available
   if (!TcpCfgIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   switch (ptcd->ulCfgType)
      {
      case WLAN_TCPCFG_NONE:
         if (WLanUnconfigureStaticIpInterface( ulInterface,
                                               FALSE,
                                               fSetLLAAddress))
            fInterfaceConfigured = TRUE;
         break;

      case WLAN_TCPCFG_MANUALLY:
         if (WLanUnconfigureStaticIpInterface( ulInterface,
                                               ptcd->fCfgGateway,
                                               fSetLLAAddress))
            fInterfaceConfigured = TRUE;
         break;

      case WLAN_TCPCFG_DHCP:
         if (TcpCfgReleaseDhcpLease( ulInterface, TRUE, TRUE, fSetLLAAddress))
            fInterfaceConfigured = TRUE;
         break;

      } // switch (ptcd->ulCfgType)

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   {
   *pfInterfaceConfigured = fInterfaceConfigured;
   TcpDebugMsg("%s(%d), WLAN interface %d configured", __FILE__, __LINE__, ulInterface);
   }
   else TcpDebugMsg("%s(%d), WLAN interface %d NOT configured", __FILE__, __LINE__, ulInterface);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSuspendIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

TRC_FUNCENTER;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;

   if (pfInterfaceConfigured)
      fInterfaceConfigured = *pfInterfaceConfigured;

   // check if interface is available
   if (!TcpCfgIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   if (WLanSuspendStaticIpInterface( ulInterface))
      fInterfaceConfigured = TRUE;

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanResumeIpInterface( ULONG ulInterface, PTCPCFGDATA ptcd, PBOOL pfInterfaceConfigured)
{
         APIRET         rc = NO_ERROR;
         BOOL           fInterfaceConfigured = FALSE;

TRC_FUNCENTER;

do
   {
   // check parms
   if (!ptcd)
      break;
   if (ulInterface > 9)
      break;

   if (pfInterfaceConfigured)
      fInterfaceConfigured = *pfInterfaceConfigured;

   // check if interface is available
   if (!TcpCfgIsIpInterfaceAvailable( ulInterface))
      {
      rc = ERROR_FILE_NOT_FOUND;
      break;
      }

   // ----------------------------------------------------------

   if (WLanResumeStaticIpInterface( ulInterface))
      fInterfaceConfigured = TRUE;

   } while (FALSE);

// report config flag
if (pfInterfaceConfigured)
   *pfInterfaceConfigured = fInterfaceConfigured;

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

static APIRET _getInterfaceItemLabel( ULONG ulInterface, ULONG ulInterfaceItem,
                                      PSZ pszBuffer, ULONG ulBuflen)
{
         APIRET         rc = NO_ERROR;
         PSZ            pszAddr;

do
   {
   // checkparms
   if (ulInterface > 9)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // determine adddress
   pszAddr = TcpCfgGetInterfaceConfigItemLabel( ulInterface, ulInterfaceItem);

   // check buffer, hand over result
   if (strlen( pszAddr) + 1 > ulBuflen)
      {
      rc = ERROR_BUFFER_OVERFLOW;
      break;
      }
   memset( pszBuffer, 0, ulBuflen);
   strcpy( pszBuffer, pszAddr);

   } while (FALSE);

return rc;
}

APIRET WLanGetInterfaceIpLabel( ULONG ulInterface, PSZ pszBuffer, ULONG ulBuflen)
{
return  _getInterfaceItemLabel( ulInterface, TCPCFG_IF_ITEM_ADDRESS, pszBuffer, ulBuflen);
}

APIRET WLanGetInterfaceIpNetmask( ULONG ulInterface, PSZ pszBuffer, ULONG ulBuflen)
{
return  _getInterfaceItemLabel( ulInterface, TCPCFG_IF_ITEM_NETMASK, pszBuffer, ulBuflen);
}

// --------------------------------------------------------------------------

APIRET WLanCheckRangeConflict( ULONG ulInterface, PULONG pulConflictingInterface)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         ULONG          ulNetAddress;
         ULONG          ulNetMask;
         ULONG          ulHostPart;

         ULONG          ulCheckNetAddress;
         ULONG          ulCheckNetMask;

         ULONG          ulComonNetMask;

// disable profiling for this API, since it is called very often!
// TRC_FUNCENTER;

do
   {
   // check parms
   if ((ulInterface > 9) ||
       (!pulConflictingInterface))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   *pulConflictingInterface = -1;

   // determine net part of address of interface to check
   ulNetAddress = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_ADDRESS);
   ulNetMask    = TcpCfgGetInterfaceConfigItem( ulInterface, TCPCFG_IF_ITEM_NETMASK);

   // don't check for an inactive address
   if (!ulNetAddress)
      break;

   // don't check if it is an LLA address
   if (TcpCfgIsLLAAddressSet( ulNetAddress))
      break;

   // now compare with all other interfaces
   for (i = 0; ((i < 10) && (rc == NO_ERROR)); i++)
      {
      // don't check the specified interface
      if (ulInterface == i)
         continue;

      // interface must be available
      if (!TcpCfgIsIpInterfaceAvailable( i))
         continue;

      // determine net address part for interface to check
      ulCheckNetAddress = TcpCfgGetInterfaceConfigItem( i, TCPCFG_IF_ITEM_ADDRESS);
      ulCheckNetMask    = TcpCfgGetInterfaceConfigItem( i, TCPCFG_IF_ITEM_NETMASK);

      // don't check unconfigured interfaces
      if (!ulCheckNetAddress)
         continue;

      // first, see which netmask to take
      ulComonNetMask  = MIN( ulNetMask, ulCheckNetMask);

      // mask the labels
      ulNetAddress      &= ulComonNetMask;
      ulCheckNetAddress &= ulComonNetMask;

      // now check the range
      if (ulNetAddress == ulCheckNetAddress)
         {
         rc = ERROR_SHARING_VIOLATION;
         *pulConflictingInterface = i;
         }
      }

   } while (FALSE);

// TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

#define DUMMY_ADDRESS "192.168.255.255"
#define DUMMY_NETMASK "255.255.255.255"

APIRET WLanIpApiInitialize( VOID)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;
         USHORT         usFlags;

TRC_FUNCENTER;

do
   {

   // loop through all interfaces and complete configurations
   for (i = 0; ((i < 10) && (rc == NO_ERROR)); i++)
      {
      if (TcpCfgIsIpInterfaceAvailable( i))
         {
         // set LLA address for available interfaces
         // if not configured
         // --- disabled for WXLAN 3.10 GA as it would make the
         //     LLA addresses being set on LOAD of the widget DLL already
         // TcpCfgSetLLAAddress( i);
         }
      else
         {
         // configure unavailable interfaces as
         // they may cause DHCP client to hag/fail:

         // just setting the flags doesn't work, so
         // configure the interface and delete it

         // configure and delete interface
         rc = TcpCfgSetInterface( i,
                                  TcpCfgGetItemNum( DUMMY_ADDRESS),
                                  TcpCfgGetItemNum( DUMMY_NETMASK),
                                  0, 0);
         TcpDebugMsg( "%3u: config lan%u to %s netmask %s",
                      rc, i, DUMMY_ADDRESS, DUMMY_NETMASK);

         rc = TcpCfgDeleteInterface( i);
         TcpDebugMsg( "%3u: delete lan%u", rc, i);

         rc = NO_ERROR;
         }
      }

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanIpApiTerminate( VOID)
{
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;
TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanSetGatewayName( PSZ pszName)
{
         APIRET         rc = NO_ERROR;
         CHAR           szDefaultGateway[ 64];


TRC_FUNCENTER;

do
   {
   // check parms
   if ((!pszName) ||
       (!*pszName))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // query default interface
   rc = TcpCfgQueryDefaultGateway( szDefaultGateway, sizeof( szDefaultGateway));
   if (rc != NO_ERROR)
      break;

   // add to hosts list
   rc = TcpCfgAddHost( pszName, TcpCfgGetItemNum( szDefaultGateway));

   } while (FALSE);

TRC_FUNCEXITRC;
return rc;
}

