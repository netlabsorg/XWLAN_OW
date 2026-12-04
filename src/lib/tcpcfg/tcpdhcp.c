/****************************** Module Header *******************************
*
* Module Name: tcpdhcp.c
*
* Wireless LAN TCP/IP DHCP API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcpdhcp.c,v 1.12 2009-04-25 20:16:11 cla Exp $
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


#define COMPILE_DETACHCLIENTDAEMON     0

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

// time to giv up when startin/stopping the DHCP client daemon
#define WAIT_DHCPCD_STARTSTOP     50

// defines for handling updtae of client deamon CFG file
#define DHCP_CONFIG_BACKUPFILEEXT ".bak"
#define DHCP_CONFIG_BUFFERSIZE    8192

// structure to hold DHCP client deamon config

#define DHCP_LOGITEM_SYSERR    0x0001
#define DHCP_LOGITEM_OBJERR    0x0002
#define DHCP_LOGITEM_PROTERR   0x0004
#define DHCP_LOGITEM_WARNING   0x0008
#define DHCP_LOGITEM_EVENT     0x0010
#define DHCP_LOGITEM_ACTION    0x0020
#define DHCP_LOGITEM_INFO      0x0040
#define DHCP_LOGITEM_ACNTING   0x0080
#define DHCP_LOGITEM_TRACE     0x1000

#define MAXOPTIONS 64

typedef struct _DHCPCDCFGDATA {
  CHAR           szClientId[16];
  ULONG          ulInterface;
  ULONG          ulNumLogFiles;
  ULONG          ulLogFileSize;
  CHAR           szLogFileName[ CCHMAXPATH];
  ULONG          ulLogItems;
  PSZ            pszOptionList;
  BOOL           fAcceptOtherOptions;
  CHAR           szDnsUpdateCommand[ CCHMAXPATH];
} DHCPCDCFGDATA, *PDHCPCDCFGDATA;

typedef struct _DHCPOPTION {
  BOOL           fProcessed;
  BOOL           fRequest;
  PSZ            pszValue;
  PSZ            pszComment;
} DHCPOPTION, *PDHCPOPTION;

// global data
static char cEnvBuf[4092];

// --------------------------------------------------------------------------

static APIRET _killProcess( PSZ pszExeName, ULONG ulLoopWait)
{
         APIRET         rc = NO_ERROR;
         ULONG          ulIndex = 0;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
do
   {
   // check parms
   if ((!pszExeName)  ||
       (!*pszExeName))
      break;

   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc == NO_ERROR)
      {

      while (WtkQueryProcess( hp, pszExeName, ulIndex, &pi) == NO_ERROR)
         {
         rc = DosKillProcess( DKP_PROCESS, pi.pid);
         TcpDebugMsg( "%3u: kill %s - %u/0x%04x", rc, pszExeName, pi.pid, pi.pid);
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

static APIRET _execute( ULONG ulSessionType, ULONG ulProgType, PVOID pEnvironment,
                        PSZ pszCommand, va_list arg_ptr)
{
         APIRET         rc = NO_ERROR;
         CHAR           szOrgCommand[ 2 * _MAX_PATH];
         CHAR           szCommand[ 2 * _MAX_PATH];
         PID            pid;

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
         // PM programs (dhcpmon): 'start' asks the Workplace Shell to launch the
         // program.  Called from a DLL inside the shell's own process (XCenter
         // widget), system() waited for cmd.exe while the shell waited for the
         // widget thread: deadlock, desktop frozen.  Start such a program in a
         // separate session and do not wait for it.
         if (ulProgType == EXECUTE_PMTYPE_PM)
            {
                     STARTDATA      sdPm;
                     ULONG          ulSessionPm;
                     PID            pidPm;

            sprintf( szCommand, "/C start %s", szOrgCommand);
            memset( &sdPm, 0, sizeof( sdPm));
            sdPm.Length      = sizeof( sdPm);
            sdPm.Related     = SSF_RELATED_INDEPENDENT;
            sdPm.FgBg        = SSF_FGBG_BACK;
            sdPm.PgmControl  = SSF_CONTROL_INVISIBLE;
            sdPm.PgmTitle    = "XWLAN";
            sdPm.PgmName     = "cmd.exe";
            sdPm.PgmInputs   = szCommand;
            sdPm.SessionType = SSF_TYPE_WINDOWABLEVIO;
            rc = DosStartSession( &sdPm, &ulSessionPm, &pidPm);
            if (rc == ERROR_SMG_START_IN_BACKGROUND)
               rc = NO_ERROR;
            break;
            }

         // execute command
         // enclose in brackets so that we can use output redirection
         _strncpy_s( szCommand, "(", sizeof( szCommand) - 1 );
         switch (ulProgType)
            {
            case EXECUTE_PMTYPE_VIO:
               break;

            case EXECUTE_PMTYPE_PM:
               // append (not copy): keep the opening bracket, otherwise the
               // command ends up as ' start x >NUL 2>&1)' with a stray bracket
               strcat( szCommand, " start ");
               break;
            }
         strcat( szCommand, szOrgCommand);
         strcat( szCommand, " >NUL 2>&1)");

         if (TcpCfgSystem( szCommand) == -1)
            rc = _doserrno;

         break; // case EXECUTE_SESSION_SAME:

      // - - - - - - - - - - - - - - - - - -

      case EXECUTE_SESSION_SEPARATE:
         {
                  STARTDATA      stdata;
                  ULONG          ulSession;
                  char           PgmTitle[ 2 * _MAX_PATH];

            sprintf( PgmTitle, "%s", szOrgCommand);
            sprintf( szCommand, "/C %s", szOrgCommand);

            memset( &stdata, 0, sizeof( stdata));
            stdata.Length      = sizeof( stdata);
            stdata.Related     = SSF_RELATED_INDEPENDENT;   // 20140216 AB this was SSF_RELATED_CHILD, should fix unkillable dhclient window (hope so)
            stdata.FgBg        = SSF_FGBG_BACK;
            stdata.PgmInputs   = szCommand;
//            stdata.PgmControl  = SSF_CONTROL_INVISIBLE;
            stdata.PgmControl  = SSF_CONTROL_INVISIBLE || SSF_CONTROL_MAXIMIZE;
            stdata.Environment = pEnvironment;
            stdata.PgmTitle   = PgmTitle;
            stdata.PgmName    = "cmd.exe";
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

   // provide message
   TcpDebugMsg( "%s %s\n", szCommand, (ulProgType == EXECUTE_PMTYPE_VIO) ? "VIO" : "not VIO");
   TcpDebugMsg( "rc=%3u, pid=%d;%c %s\n", rc, pid,
                (ulSessionType == EXECUTE_SESSION_SEPARATE) ? '.' : ':',
                szOrgCommand);

   // wait some time for PM calls
   if (ulProgType == EXECUTE_PMTYPE_PM)
      DosSleep( 200);

   } while (FALSE);

return rc;
}

// - - - - - - - -

static APIRET _executeCommand( ULONG ulProgType, PVOID pEnvironment, PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start (arg_ptr, pszCommand);
rc = _execute( EXECUTE_SESSION_SAME, ulProgType, pEnvironment, pszCommand, arg_ptr);
va_end (arg_ptr);
return rc;
}

// - - - - - - - -

static APIRET _executeCommandSession( ULONG ulProgType, PVOID pEnvironment, PSZ pszCommand, ...)
{
         APIRET         rc = NO_ERROR;
         va_list        arg_ptr;

va_start (arg_ptr, pszCommand);
rc = _execute( EXECUTE_SESSION_SEPARATE, ulProgType, pEnvironment, pszCommand, arg_ptr);
va_end (arg_ptr);
return rc;
}

// --------------------------------------------------------------------------

#define COMMENT_SPACE 14

#define PTR_DHCPOPTION(i) (padoTable + i)
#define MAX_DHCPOPTIONS 255

BOOL _setDhcpClientConfig( ULONG ulInterface, PDHCPCFG pdhcpcfg)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         ULONG          i;

         BOOL           fUpdateConfigFile = TRUE;
         BOOL           fBackupConfigFile = FALSE;

         CHAR           szConfigFile[ CCHMAXPATH];
         CHAR           szConfigBackupFile[ CCHMAXPATH];

         ULONG          ulSpaceLen;

static   PSZ            szEaName = "XWLAN.DHCPCFG";
         CHAR           szEaValue[ 32];
         ULONG          ulValueLen;

         PSZ            pszCurrentCfgData = NULL;
         ULONG          ulCurrentCfgDataLen;

         PDHCPOPTION    padoTable = NULL;
         PDHCPOPTION    pdo;
         ULONG          ulOptionValueLen;

         PSZ            pszRequiredCfgData = NULL;

static   PSZ            pszRequest = "option";
static   PSZ            pszReject  = "reject";

TRC_FUNCENTER;

do
   {
   // check parms
   if (!pdhcpcfg)
      break;

   // is DHCP client to be configured
   if (!pdhcpcfg->fEnableConfigure)
      break;

   // delete DHCP logfile
   if (pdhcpcfg->fResetLog)
      WtkDeleteFile( pdhcpcfg->szLogfile);

   // delete DHCP client DB file, if requested
   if (pdhcpcfg->fResetClientDb)
      {
      rc = _getTcpIpConfigFile( TCPCFG_CONFIG_DHCPCDDB,
                                szConfigFile, sizeof( szConfigFile));
      if (rc != NO_ERROR)
         break;
      WtkDeleteFile( szConfigFile);
      }

   // determine config file
   rc = _getTcpIpConfigFile( TCPCFG_CONFIG_DHCPCDCFG,
                             szConfigFile, sizeof( szConfigFile));
   if (rc != NO_ERROR)
      break;

   // --------------------------------------------------------

   // initialize data

   // determine EA value to be used
   _strncpy_s( szEaValue, VERSIONLIT, sizeof( szEaValue) - 1 );

   // get memory for and setup option table
   // for 255 optios, but 1-based table !
   padoTable = calloc( MAX_DHCPOPTIONS + 1, sizeof( DHCPOPTION));
   if (!padoTable)
      break;

   // ----- setup general options

   pdo = PTR_DHCPOPTION( 1);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = TRUE;
   pdo->pszComment = "request Subnet Mask";

   pdo = PTR_DHCPOPTION( 3);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = TRUE;
   pdo->pszComment = "request Router (Gateway)";

   pdo = PTR_DHCPOPTION( 26);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = TRUE;
   pdo->pszComment = "request MTU size";

   pdo = PTR_DHCPOPTION( 28);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = TRUE;
   pdo->pszComment = "request Broadcast Address";

   // ----- setup DNS options

   pdo = PTR_DHCPOPTION( 6);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = pdhcpcfg->fOptionDNS;
   pdo->pszComment = "request Domain Name Server";

   pdo = PTR_DHCPOPTION( 15);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = pdhcpcfg->fOptionDNS;
   pdo->pszComment = "request Domain Name";

   pdo = PTR_DHCPOPTION( 33);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = pdhcpcfg->fOptionDNS;
   pdo->pszComment = "request Static Routes";


   // ----- setup hostname option

   pdo = PTR_DHCPOPTION( 12);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = pdhcpcfg->fOptionHostname;
   pdo->pszValue   = getenv( "HOSTNAME");
   pdo->pszComment = "provide hostname";

   // ----- setup class options
   // NOTE: currently not supported by GUI, hencse always inactive

   pdo = PTR_DHCPOPTION( 60);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = pdhcpcfg->fOptionClassOptions;
   pdo->pszValue   = "IBMWARP_V4.1";
   pdo->pszComment = "provide Vendor Class";

   pdo = PTR_DHCPOPTION( 77);
   pdo->fProcessed = TRUE;
   pdo->fRequest   = pdhcpcfg->fOptionClassOptions;
   pdo->pszValue   = "IBMWARP_V4.1";
   pdo->pszComment = "provide User Class";

   // --------------------------------------------------------

   // determine required content

   // get memory and assemble data
   pszRequiredCfgData = malloc( DHCP_CONFIG_BUFFERSIZE);
   if (!pszRequiredCfgData)
      break;

   // ---------------------

   // write header
   _strncpy_s( pszRequiredCfgData,
           "#\n"
           "#   DHCP Client Deamon Configuration file  - generated by\n"
           "#\n"
           "#   " PROGNAME " " VERSIONLIT "\n"
           "#   Copyright (c) " AUTHOR ", " YEARS "\n"
           "#   for " PROJECT " - " HOMEPAGE "\n"
           "#\n"
           "#   IMPORTANT NOTE:\n"
           "#     While " PROGNAME " is configured to maintain this file,\n"
           "#     do not modify it manually, otherwise your changes will\n"
           "#     be overwritten on the next request for a DHCP lease !\n"
           "#\n"
           "\n", DHCP_CONFIG_BUFFERSIZE - 1 );

   // ---------------------

   // write host settings
   sprintf( &pszRequiredCfgData[ strlen( pszRequiredCfgData)],
            "# define host settings\n"
            "clientid  MAC\n"
            "interface lan%u\n"
            "\n",
            ulInterface);

   // ---------------------

   // write logging settings
   if (pdhcpcfg->fEnableLog)
      sprintf( &pszRequiredCfgData[ strlen( pszRequiredCfgData)],
               "# define logging\n"
               "numLogFiles   %u\n"
               "logFileSize   %u\n"
               "logFileName   %s\n"
               "logItem       SYSERR\n"
               "logItem       OBJERR\n"
               "logItem       PROTERR\n"
               "logItem       WARNING\n"
               "logItem       EVENT\n"
               "logItem       ACTION\n"
               "logItem       INFO\n"
               "logItem       ACNTING\n"
               "logItem       TRACE\n"
               "\n",
               pdhcpcfg->ulNumLogfiles,
               pdhcpcfg->ulLogfileSizeKb,
               pdhcpcfg->szLogfile);

   // ---------------------

   // start options section
   strcat( pszRequiredCfgData,
           "# define DHCP options\n");

   // determine longest value
   ulOptionValueLen = 0;
   for ( i = 1, pdo = PTR_DHCPOPTION( 1); i <= MAX_DHCPOPTIONS; i++, pdo++)
      {
      // check values of processed options only
      if ((!pdo->fProcessed) || (!pdo->pszValue))
         continue;

      ulOptionValueLen = MAX( ulOptionValueLen,  strlen( pdo->pszValue));
      }

   // process all options in table (1-based !)
   for ( i = 1, pdo = PTR_DHCPOPTION( 1); i <= MAX_DHCPOPTIONS; i++, pdo++)
      {
      // here list processed options only
      if (!pdo->fProcessed)
         continue;

      if (pdo->pszValue)
         {
         // options with values are only _provided_ to the DHC Server
         // so there is no need in rejecting them
         if (pdo->fRequest)
            sprintf( &pszRequiredCfgData[ strlen( pszRequiredCfgData)],
                     "%s %-3u \"%s\" % *s %s\n",
                     pszRequest,
                     i,
                     pdo->pszValue,
                     ulOptionValueLen - strlen( pdo->pszValue) + 1,
                     "#",
                     pdo->pszComment);

         }
      else
         sprintf( &pszRequiredCfgData[ strlen( pszRequiredCfgData)],
                  "%s %-3u % *s %s\n",
                  (pdo->fRequest) ? pszRequest : pszReject,
                  i,
                  ulOptionValueLen + 4,
                  "#",
                  pdo->pszComment);
      }


   // end options section
   strcat( pszRequiredCfgData, "\n");

   // ---------------------

   if (pdhcpcfg->fRejectOtherOptions)
      {
      if (TrcIsMsgTraceActive( TRCMSG_DHCPREJECTOPTIONS))
         {
         strcat( pszRequiredCfgData,
                 "# explicitely reject all other options not specified above\n"
                 "# This is a workaround for the problem that the statement\n"
                 "# 'otherOptions' may reject all options!\n");
         // do not reject option 255, this is just the end marker
         for ( i = 1, pdo = PTR_DHCPOPTION( 1); i < MAX_DHCPOPTIONS; i++, pdo++)
            {
            // here list unprocessed options only
            if (!pdo->fProcessed)
               sprintf( &pszRequiredCfgData[ strlen( pszRequiredCfgData)],
                        "reject %u\n", i);
            }

         } // if (TrcIsMsgTraceActive( TRCMSG_DHCPREJECTOPTIONS))
      else
         {
         strcat( pszRequiredCfgData,
                 "# reject all other options not specified above\n"
                 "otherOptions reject\n"
                 "\n");

         } // else if (TrcIsMsgTraceActive( TRCMSG_DHCPREJECTOPTIONS))

      } // if (pdhcpcfg->fRejectOtherOptions)

   // ---------------------

// currently not supported by GUI
// if (pdhcpcfg->fExecDnsaUpdate)
//    strcat( pszRequiredCfgData,
//            "\r\n"
//            "# execute command to update IBM DDNS server\r\n"
//            "updateDNSA \"nsupdate -h%s -d%s -s\"d;a;*;a;a;%s;s;%s;3110400;q\" -q\"\r\n"
//            "\r\n");



   // --------------------------------------------------------

   // if file exists, back it up if it was not written by us
   if (WtkFileExists( szConfigFile))
      {
      // read current file
      rc = WtkReadFile( szConfigFile, &pszCurrentCfgData, &ulCurrentCfgDataLen);
      if (rc != NO_ERROR)
         fUpdateConfigFile = TRUE;
      else
         {
         // check if it does carry the EA
         ulValueLen = sizeof( szEaValue);
         memset( szEaValue, 0, ulValueLen);
         rc = WtkReadStringEa( szConfigFile,
                               szEaName,
                               szEaValue,
                               &ulValueLen);

         switch (rc)
            {
            // EA found, lets check if timestamp is ok
            case NO_ERROR:
               fBackupConfigFile = FALSE;

               // update the config file if content is different
               fUpdateConfigFile = strcmp( pszCurrentCfgData,
                                           pszRequiredCfgData);
               break;

            // no matching EA found or any other error
            default:
               fBackupConfigFile = TRUE;
               fUpdateConfigFile = TRUE;
               break;

            } // switch (rc)

         } // else if (rc != NO_ERROR)

      } // if (WtkFileExists( szConfigFile))

   // --------------------------------------------------------

   // create backup file if necessary
   if (fBackupConfigFile)
      {
      // determine name of backup file
      _strncpy_s( szConfigBackupFile, szConfigFile, sizeof(szConfigBackupFile) - 6 );		// leave some space for extension .bak
      _strncpy_s( strrchr( szConfigBackupFile, '.'), DHCP_CONFIG_BACKUPFILEEXT, 5 );

      // delete file if exists
      WtkDeleteFile( szConfigBackupFile);

      // create the backup copy
      DosCopy( szConfigFile, szConfigBackupFile, DCPY_EXISTING);

      } // if (fBackupConfigFile)

   // --------------------------------------------------------

   if (fUpdateConfigFile)
      {
      // make sure to delete the file (in case of attrs being set)
      WtkDeleteFile( szConfigFile);

      // write file
      rc = WtkWriteFile( szConfigFile, pszRequiredCfgData, strlen( pszRequiredCfgData), FALSE);
      fResult = (rc == NO_ERROR);
      if (!fResult)
         break;

      // append timestamp as EA, so that we do make a backup copy of it
      WtkWriteStringEa( szConfigFile, szEaName, szEaValue);

      } // if (fUpdateConfigFile)

   fResult = TRUE;

   } while (FALSE);

// cleanup
if (pszRequiredCfgData) free( pszRequiredCfgData);
if (pszCurrentCfgData)  free( pszCurrentCfgData);
if (padoTable)          free( padoTable);

TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgTerminateDHCPClient( VOID)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;

do
   {
   // commented out for V3.01
   // - giving up the lease does not make sense for WLANs
   // - end of live of te lease is to be controled by the lease TTL
   // - speeds up reconnection significantly
   // give up current lease
   // _executeCommand( EXECUTE_PMTYPE_PM, 0, "dhcpmon /l");

   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // terminate DHCP client
   _executeCommand( EXECUTE_PMTYPE_PM, 0, "dhcpmon /t");

   // take some time to make sure that DHCPCD is down
   DosSleep( WAIT_DHCPCD_STARTSTOP);

   // kill dhcpstrt.exe as well
   _killProcess( "DHCPSTRT.EXE", WAIT_DHCPCD_STARTSTOP);

   // a previous "dhcpmon /t" may not have worked if issued
   // during a dhcpstrt command. Then the client will hang
   // and do not work anylonger, in such cases we explicitely kill it

   TcpDebugMsg( "%3u: killing dhcpcd and dhclient.exe", rc);
   _killProcess( "DHCPCD.EXE", WAIT_DHCPCD_STARTSTOP);
   _killProcess( "DHCLIENT.EXE", WAIT_DHCPCD_STARTSTOP);

   } while (FALSE);

TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgRequestDhcpLease( ULONG ulInterface, PDHCPCFG pdhcpcfg,
                             BOOL fSetLLAAddress)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;
         PSZ            EnvValue = "";        /* environment variable */
         char           *pChar;

TRC_FUNCENTER;

do
   {
   // release lease
   TcpCfgReleaseDhcpLease( ulInterface, FALSE, FALSE, fSetLLAAddress);

#if COMPILE_DETACHCLIENTDAEMON
   // start client daemon
   //_executeCommand( EXECUTE_PMTYPE_PM, 0, "detach dhcpcd");

   // take some time to make sure that DHCPCD is up again
   DosSleep( WAIT_DHCPCD_STARTSTOP);
#endif

   // delete interface just in case a LLA address is set
   rc = TcpCfgDeleteInterface( ulInterface);
   TcpDebugMsg( "%3u: delete lan%u", rc, ulInterface);

   // set DHCP config
   _setDhcpClientConfig( ulInterface, pdhcpcfg);

   // request DHCP lease - must be executed in separate session
   //_executeCommandSession( EXECUTE_PMTYPE_VIO, 0, "dhcpstrt -i lan%u -d 0", ulInterface);

   // 20140215 AB assemble environment for dhclient process first
   memset (cEnvBuf, 0, sizeof(cEnvBuf) );
   pChar = cEnvBuf;

   DosScanEnv("PATH",&EnvValue);       // Get contents of PATH environment variable
   sprintf(cEnvBuf, "PATH=");
   _strncpy_s(cEnvBuf + strlen(cEnvBuf), EnvValue, sizeof(cEnvBuf) - 256 - _MAX_PATH - _MAX_PATH);   // preserve some room for ETC, logfile, ...
   pChar = cEnvBuf + strlen(cEnvBuf) + 1;

   DosScanEnv("ETC",&EnvValue);        // Get contents of ETC environment variable
   pChar += 1 + sprintf(pChar, "ETC=%s", EnvValue);
   pChar += 1 + sprintf (pChar, "DHCLIENT_BEEP=%s", pdhcpcfg->fDhclientBeepEnable == TRUE ? "on" : "off");

   DosScanEnv("UNIXROOT",&EnvValue);        // Get contents of environment variable
   pChar += 1 + sprintf(pChar, "UNIXROOT=%s", EnvValue);

   // 20140215 AB, if logging is enabled (prefered) dhclient is started detached, otherwise dhclient runs in VIO window
	 if (pdhcpcfg->fEnableLog)
      {
      sprintf (pChar, "DHCLIENT_LOGFILE=%s", pdhcpcfg->szLogfile);
      _executeCommandSession( EXECUTE_PMTYPE_PM, cEnvBuf, "%s lan%u 2>&1 %c>%s", "dhclient.exe", ulInterface, pdhcpcfg->fResetLog == FALSE ? '>' : ' ', pdhcpcfg->szLogfile);
      }
   else
      {
      sprintf (pChar, "DHCLIENT_LOGFILE=%s", "none");
//      _executeCommandSession( EXECUTE_PMTYPE_VIO, cEnvBuf, "wait_cli 2 & mode 85,95 & %s lan%u", "dhclient.exe", ulInterface);
//      DosSleep( 500);
      _executeCommandSession( EXECUTE_PMTYPE_VIO, cEnvBuf, "mode 85,95 & %s lan%u", "dhclient.exe", ulInterface);
      //_executeCommandSession( EXECUTE_PMTYPE_VIO, cEnvBuf, "%s lan%u", "dhclient.exe", ulInterface);
      }

   fResult = TRUE;
   } while (FALSE);

TRC_FUNCEXITBL;
return fResult;
}

// --------------------------------------------------------------------------

BOOL TcpCfgReleaseDhcpLease( ULONG ulInterface, BOOL fDeleteRoutes,
                             BOOL fDeleteInterface, BOOL fSetLLAAddress)
{
         BOOL           fResult = FALSE;
         APIRET         rc = NO_ERROR;

TRC_FUNCENTER;

do
   {
   // delete the default route all routes and for that interface
   if (fDeleteRoutes)
      {
      TcpCfgDeleteInterfaceRoutes( ulInterface);
      TcpCfgDeleteDefaultRoute();
      }

   // terminate client
   TcpCfgTerminateDHCPClient();

   // delete interface
   if ((!fSetLLAAddress) || (!TcpCfgIsLLAAddressSet( ulInterface)))
      {
      rc = TcpCfgDeleteInterface( ulInterface);
      TcpDebugMsg( "%3u: delete lan%u", rc, ulInterface);
      }

   // remove arp entries
   rc = TcpCfgFlushArpTable();
   TcpDebugMsg( "%3u: flush ARP table", rc);

   // set LLA address
   if (fSetLLAAddress)
      TcpCfgSetLLAAddress( ulInterface);

   fResult = TRUE;

   } while (FALSE);

TRC_FUNCEXITBL;
return fResult;
}


// 20131026 AB return output of dhclient.exe --version

#define PIPESIZE 4096
#define HF_STDERR 2      /* Standard output handle */

APIRET TcpCheckDhClient(PSZ pszBuffer, int iBufLen)
   {
   int i = 0;
   HPIPE hpR, hpW;
   RESULTCODES resc;
   APIRET      rc                = NO_ERROR;             /* Return code                 */
   ULONG ulRead, ulWritten;
   CHAR achBuf[PIPESIZE], szFailName[CCHMAXPATH];
   UCHAR uchEnvString[64]  = "ANYTHING=HERE        \0";  /* Environment string */
   UCHAR uchArgString[64]  = "dhclient\0 --version \0";  /* Argument string    */
   HFILE hfSave = -1;
   HFILE hfNew = HF_STDERR;
   PSZ p1 = pszBuffer;

   DosDupHandle( HF_STDERR, &hfSave); /* Saves standard output handle      */
   DosCreatePipe(&hpR, &hpW, PIPESIZE); /* Creates pipe                      */
   DosDupHandle(hpW, &hfNew); /* Duplicates standard output handle */

   rc = DosExecPgm(szFailName,
              sizeof(szFailName),      /* Starts child process      */
              EXEC_SYNC,
              uchArgString,
              (PSZ) NULL,
              &resc,
              "dhclient.exe");

   DosClose(hpW);                      /* Closes write handle to ensure     */
                                       /* Notification at child termination */
   DosDupHandle(hfSave, &hfNew);       /* Brings stdout back                */

   // Read from the pipe and copy first line to buffer
   if (!rc)
      {
      do
         {
         DosRead(hpR, achBuf, sizeof(achBuf), &ulRead);
         if (ulRead)
            {
            for (i = 0; i < (iBufLen - 1) && i < ulRead && achBuf[i] != '\0' && achBuf[i] != '\n' && achBuf[i] != '\r'; i++)
               {
               *pszBuffer = achBuf[i];
               pszBuffer++;
               }
            *pszBuffer = '\0';
            TrcMsgLine( TRC_MSGTYPE, "buffer='%s'", p1);
            }
         } while ( ulRead );
      }

   return rc;
   }


