/****************************** Module Header *******************************
*
* Module Name: tcpdhcp.c
*
* Wireless LAN TCP/IP DHCP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdhcp.c,v 1.2 2008-04-10 21:56:13 cla Exp $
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

/*
 * DHCPMON command line options:
 *
 *   -l = request DHCP client to release IP address
 *   -t = request DHCP client to terminate
 *   -r = request DHCP client to renew the IP address
 *   -v = verbose messages
 *   -qQUEUENAME = send notifications to \QUEUES\QUEUENAME
 */


#define COMPILE_DISABLEDEBUGOUTPUT 1
#define COMPILE_DETACHCLIENTDAEMON 0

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

// time to giv up when startin/stopping the DHCP client daemon
#define WAIT_DHCPCD_STARTSTOP     50

// --------------------------------------------------------------------------

static APIRET _killProcess( PSZ pszExeName, ULONG ulLoopWait)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulIndex = 0;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         BOOL           fDebugShowCommands = FALSE;

do
   {
   // check parms
   if ((!pszExeName)  ||
       (!*pszExeName))
      break;

   READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);

   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc == NO_ERROR)
      {

      while (WtkQueryProcess( hp, pszExeName, ulIndex, &pi) == NO_ERROR)
         {
         rc = DosKillProcess( DKP_PROCESS, pi.pid);
         if (fDebugShowCommands)
            printf( "XWLAN: %3u: kill %s - %u/0x%04x\n", rc, pszExeName, pi.pid, pi.pid);
         ulIndex++;
         }
      rc = NO_ERROR;

     WtkTerminateProcessStatus( hp);

     // give up some time
     DosSleep( ulLoopWait);
     }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

#define EXECUTE_SESSION_SAME     0
#define EXECUTE_SESSION_SEPARATE 1

#define EXECUTE_PMTYPE_VIO 0
#define EXECUTE_PMTYPE_PM  1

static APIRET _execute( ULONG ulSessionType, ULONG ulProgType,
                        PSZ pszCommand, va_list arg_ptr)
{
         APIRET         rc = NO_ERROR;
         CHAR           szOrgCommand[ _MAX_PATH];
         CHAR           szCommand[ _MAX_PATH];

         BOOL           fDebugShowCommands = FALSE;

do
   {
   // check parms
   if ((!pszCommand) ||
       (!*pszCommand))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // assemble command
   vsprintf( szOrgCommand, pszCommand, arg_ptr);


   // determine the way to call the command
   switch (ulSessionType)
      {

      case EXECUTE_SESSION_SAME:
         // execute command
         // enclose in brackets so that we can use output redirection
         strcpy( szCommand, "(");
         switch (ulProgType)
            {
            case EXECUTE_PMTYPE_VIO:
               break;
      
            case EXECUTE_PMTYPE_PM:
               strcpy( szCommand, " start ");
               break;
            }
         strcat( szCommand, szOrgCommand);
         strcat( szCommand, " >NUL 2>&1)");
      
         if (system( szCommand) == -1)
            rc = _doserrno;

         break; // case EXECUTE_SESSION_SAME:

      // - - - - - - - - - - - - - - - - - -

      case EXECUTE_SESSION_SEPARATE:
         {
                  STARTDATA      stdata;
                  ULONG          ulSession;
                  PID            pid;
         
            sprintf( szCommand, "/C %s", szOrgCommand);
         
            memset( &stdata, 0, sizeof( stdata));
            stdata.Length      = sizeof( stdata);
            stdata.Related     = SSF_RELATED_CHILD;
            stdata.FgBg        = SSF_FGBG_BACK;
            stdata.PgmInputs   = szCommand;
            stdata.PgmControl  = SSF_CONTROL_INVISIBLE;
            switch (ulProgType)
               {
               default:
                  stdata.SessionType = SSF_TYPE_DEFAULT;
                  break;
         
               case EXECUTE_PMTYPE_VIO:
                  stdata.SessionType = SSF_TYPE_WINDOWABLEVIO;
                  break;
         
               case EXECUTE_PMTYPE_PM:
                  stdata.SessionType = SSF_TYPE_PM;
                  break;
               }
            rc = DosStartSession( &stdata, &ulSession, &pid);
            if (rc == ERROR_SMG_START_IN_BACKGROUND)
               rc = NO_ERROR;
         }

         break; // case EXECUTE_SESSION_SEPARATE:

      } // switch (ulSessionType)


   // check if we need debug output
   READINITVALUE( "Debug_TcpConfigCommands", fDebugShowCommands);
   if (fDebugShowCommands)
      printf( "XWLAN: %3u%c %s\n", rc,
              (ulSessionType == EXECUTE_SESSION_SEPARATE) ? '.' : ':', 
              szOrgCommand);

   // wait some time for PM calls
   if (ulProgType == EXECUTE_PMTYPE_PM)
      DosSleep( 200);

   } while (FALSE);

return rc;
}

// - - - - - - - -

static APIRET _executeCommand( ULONG ulProgType, PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start (arg_ptr, pszCommand);
rc = _execute( EXECUTE_SESSION_SAME, ulProgType, pszCommand, arg_ptr);
va_end (arg_ptr);
return rc;
}

// - - - - - - - -

static APIRET _executeCommandSession( ULONG ulProgType, PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start (arg_ptr, pszCommand);
rc = _execute( EXECUTE_SESSION_SEPARATE, ulProgType, pszCommand, arg_ptr);
va_end (arg_ptr);
return rc;
}

// --------------------------------------------------------------------------

BOOL TcpCfgTerminateDHCPClient( VOID)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // commented out for V3.01
   // - giving up the lease does not make sense for WLANs
   // - end of live of te lease is to be controled by the lease TTL
   // - speeds up reconnection significantly
   // give up current lease
   // _executeCommand( EXECUTE_PMTYPE_PM, "dhcpmon /l");

   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // terminate DHCP client
   _executeCommand( EXECUTE_PMTYPE_PM, "dhcpmon /t");

   // take some time to make sure that DHCPCD is down
   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // a previous "dhcpmon /t" may not have worked if issued
   // during a dhcpstrt command. Then the client will hang
   // and do not work anylonger, in such cases we explicitely kill it
   _killProcess( "DHCPCD.EXE", WAIT_DHCPCD_STARTSTOP);

   // kill dhcpstrt.exe as well
   _killProcess( "DHCPSTRT.EXE", WAIT_DHCPCD_STARTSTOP);

   } while (FALSE);

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgRequestDhcpLease( ULONG ulInterface, BOOL fSetLLAAddress)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // release lease
   TcpCfgReleaseDhcpLease( ulInterface, FALSE, FALSE, fSetLLAAddress);

#if COMPILE_DETACHCLIENTDAEMON
   // start client daemon
   _executeCommand( EXECUTE_PMTYPE_PM, "detach dhcpcd");

   // take some time to make sure that DHCPCD is up again
   DosSleep( WAIT_DHCPCD_STARTSTOP);
#endif

   // delete interface just in case a LLA address is set
   rc = TcpCfgDeleteInterface( ulInterface);
   printf( "XWLAN: %3u: delete lan%u\n", rc, ulInterface);

   // request DHCP lease - must be executed in separate session
   _executeCommandSession( EXECUTE_PMTYPE_VIO, "dhcpstrt -i lan%u -d 0", ulInterface);

   fResult = TRUE;

   } while (FALSE);

FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgReleaseDhcpLease( ULONG ulInterface, BOOL fDeleteRoutes,
                             BOOL fDeleteInterface, BOOL fSetLLAAddress)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

FUNCENTER;

do
   {
   // terminate client
   TcpCfgTerminateDHCPClient();

   // delete the default route all routes and for that interface
   if (fDeleteRoutes)
      {
      TcpCfgDeleteDefaultRoute();
      TcpCfgDeleteInterfaceRoutes( ulInterface);
      }

   // delete interface
   if ((!fSetLLAAddress) || (!TcpCfgIsLLAAddressSet( ulInterface)))
      {
      rc = TcpCfgDeleteInterface( ulInterface);
      printf( "XWLAN: %3u: delete lan%u\n", rc, ulInterface);
      }

   // remove arp entries
   rc = TcpCfgFlushArpTable();
   printf( "XWLAN: %3u: flush ARP table\n", rc);

   // set LLA address
   if (fSetLLAAddress)
      TcpCfgSetLLAAddress( ulInterface);

   fResult = TRUE;

   } while (FALSE);

FUNCEXITBL;
return fResult;
}

