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

#include <stdio.h>
#include <string.h>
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

// --------------------------------------------------------------------------

// Run a command like system() does, but without the flashing cmd.exe window.
// system() starts cmd.exe as a windowable VIO program; from a PM process that
// opens a visible window for the duration of the command.  Here the command
// is run by cmd.exe in an INVISIBLE child session, and this function waits for
// its end through a termination queue.  Returns the exit code of the command,
// or -1 if the session could not be started or did not end in time.

#define TCPCFG_SYSTEM_TIMEOUT_MS  60000

int TcpCfgSystem( PSZ pszCommand)
{
         static ULONG   ulSequence = 0;
         int            iResult = -1;
         APIRET         rc;
         STARTDATA      sd;
         ULONG          ulSession;
         PID            pidSession;
         HQUEUE         hq = NULLHANDLE;
         CHAR           szQueue[ 64];
         CHAR           szArgs[ 1024];
         PPIB           ppib;
         PTIB           ptib;
         REQUESTDATA    rd;
         ULONG          cbData = 0;
         PVOID          pvData = NULL;
         BYTE           bPrio = 0;
         ULONG          ulWaited = 0;

if ((!pszCommand) || (strlen( pszCommand) > sizeof( szArgs) - 8))
   return -1;

DosGetInfoBlocks( &ptib, &ppib);
sprintf( szQueue, "\\QUEUES\\XWLSYS%04lX%04lX%04lX.QUE",
         (ULONG)ppib->pib_ulpid, (ULONG)ptib->tib_ptib2->tib2_ultid, (ULONG)(ulSequence++ & 0xFFFF));
rc = DosCreateQueue( &hq, QUE_FIFO | QUE_CONVERT_ADDRESS, szQueue);
if (rc != NO_ERROR)
   return -1;

sprintf( szArgs, "/C %s", pszCommand);
memset( &sd, 0, sizeof( sd));
sd.Length      = sizeof( sd);
sd.Related     = SSF_RELATED_CHILD;
sd.FgBg        = SSF_FGBG_BACK;
sd.TraceOpt    = SSF_TRACEOPT_NONE;
sd.PgmTitle    = "XWLAN";
sd.PgmName     = "cmd.exe";
sd.PgmInputs   = (PBYTE) szArgs;
sd.TermQ       = (PBYTE) szQueue;
sd.InheritOpt  = SSF_INHERTOPT_PARENT;
sd.SessionType = SSF_TYPE_WINDOWABLEVIO;
sd.PgmControl  = SSF_CONTROL_INVISIBLE;

rc = DosStartSession( &sd, &ulSession, &pidSession);
if (rc == ERROR_SMG_START_IN_BACKGROUND)
   rc = NO_ERROR;

if (rc == NO_ERROR)
   {
   // wait for the termination record: USHORT session id, USHORT result
   while (1)
      {
      rc = DosReadQueue( hq, &rd, &cbData, &pvData, 0, DCWW_NOWAIT, &bPrio, NULLHANDLE);
      if (rc == NO_ERROR)
         {
         if ((pvData) && (cbData >= 4))
            iResult = (int) ((PUSHORT) pvData)[ 1];
         else
            iResult = 0;
         if (pvData)
            DosFreeMem( pvData);
         break;
         }
      if (rc != ERROR_QUE_EMPTY)
         break;
      if (ulWaited >= TCPCFG_SYSTEM_TIMEOUT_MS)
         break;
      DosSleep( 20);
      ulWaited += 20;
      }
   }

DosCloseQueue( hq);
return iResult;
}

