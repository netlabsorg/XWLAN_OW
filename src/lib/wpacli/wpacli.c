/****************************** Module Header *******************************
*
* Module Name: _wpacli.c
*
* Wireless LAN WPA_CLI API module
*
* Copyright (c) WLan Project 2006
*
* $Id: wpacli.c,v 1.12 2007-01-31 20:19:37 cla Exp $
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
#include <stdarg.h>

// wtk headers
#define INCL_WTK
#include <wtk.h>

// include own header
#include <project.h>
#include <drvapi.h>
#include "wpacli.h"

#define __MODULE__ "XWLAN genmac"
#include <macros.h>

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#define BSD_SELECT
#include <types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

#define EXENAME_WPASUPPLICANT  "WPA_SUPPLICANT.EXE"
#define CFGFIL_BASENAME        "xwlprot.tmp"

#define WPA_CTRL_IFACE_PORT   9877
#define IPADDR_LOCALHOST      ((127 << 24) | 1)

/* define handle type and structure */
typedef LHANDLE HWPA;
typedef HWPA *PHWPA;

typedef struct _WPACLIDATA {
  USHORT usSocket;
  CHAR   szCookie[ _MAX_PATH];
} WPACLIDATA, *PWPACLIDATA;

// ssid and pid cache
static   BOOL           fWPASSIDCacheInitialized = FALSE;
static   CHAR           szWPASSIDCached[ WLAN_SSID_MAXLEN + 1];
static   PID            pidWpaSuplicant = 0;
static   BOOL           fDebug = FALSE;

// ==========================================================================

#define CACHE_FIRSTINIT    FALSE
#define CACHE_REINIT       FALSE

static VOID _initializeCache( BOOL fReInitialize)
{
   if ((!fWPASSIDCacheInitialized) || (fReInitialize))
      {
      DosEnterCritSec( );
      memset( szWPASSIDCached, 0, sizeof( szWPASSIDCached));
      fWPASSIDCacheInitialized = TRUE;
      DosExitCritSec( );
      }
return;
}

// ==========================================================================

#define CHAR_QUOTE '"'
#define CHAR_HIDE  '*'

static PSZ _quotedValueHidden( PSZ pszStr)
{
         PSZ            pszResult     = pszStr;
static   PSZ            pszCopy       = NULL;
static   PSZ            pszEmptyStr   = "";

         PSZ            pszQuoteStart;
         PSZ            pszQuoteEnd;

do
   {
   // first of all, free previous copy
   if (pszCopy)
      {
      free( pszCopy);
      pszCopy = NULL;
      }

   // check parms
   if ((!pszStr) ||
       (!*pszStr))
      {
      pszResult = pszEmptyStr;
      break;
      }

   // check if quotes are included
   if (!strchr( pszStr, CHAR_QUOTE))
      break;

   // create a copy
   pszCopy = strdup( pszStr);
   if (!pszCopy)
      break;
   pszResult = pszCopy;

   // determine quote start end end
   pszQuoteStart = strchr( pszCopy, CHAR_QUOTE);
   pszQuoteEnd   = strchr( pszQuoteStart + 1, CHAR_QUOTE); 
   if (!pszQuoteEnd)
      pszQuoteEnd = pszQuoteStart + strlen( pszQuoteStart);

   // comment out quoted value
   memset( pszQuoteStart + 1, CHAR_HIDE, pszQuoteEnd - pszQuoteStart - 1);

   } while (FALSE);

return pszResult;
}

// ==========================================================================

static APIENTRY _executeCommand( HWPA hwpa, PSZ pszCommand,
                                 PSZ pszBuffer, ULONG ulBuflen, BOOL fHideQuotedValue)

{
         APIRET         rc = NO_ERROR;
         PSZ            p;
         PWPACLIDATA    pwcd = (PWPACLIDATA) hwpa;

         LONG           lResult = -1;
         CHAR           szCommand[ 2 * _MAX_PATH];
         ULONG          ulReplyLen;
         struct         timeval tv = {2,0}; // timeout after 2 secs
         fd_set         rfds;

do
   {
   // check parms
   if ((!pszCommand)  ||
       (!*pszCommand) ||
       (!pszBuffer)  ||
       (!ulBuflen))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }
   memset( pszBuffer, 0, ulBuflen);

   // display command
   if (fDebug)
      printf( "XWLAN.WPACLI: REQ: %s\n",
              (fHideQuotedValue) ? _quotedValueHidden( pszCommand) : pszCommand);

   // prepend cookie to command
   if (pwcd->szCookie[ 0])
      {
      sprintf( szCommand, "%s %s", pwcd->szCookie, pszCommand);
      pszCommand = szCommand;
      }

   // send command
   lResult = send( pwcd->usSocket, pszCommand, strlen( pszCommand), 0);
   if (lResult < 0)
       {
       rc = ERROR_WRITE_FAULT;
       break;
       }

   // watch out for reply connection
   for (;;)
      {
      FD_ZERO( &rfds);
      FD_SET( pwcd->usSocket, &rfds);
      lResult = select( pwcd->usSocket + 1, &rfds, NULL, NULL, &tv);
      if (FD_ISSET( pwcd->usSocket, &rfds))
         {
         // receive reply
         lResult = recv( pwcd->usSocket, pszBuffer, ulBuflen, 0);

         // exit on error
         if (lResult < 0)
            {
            rc = ERROR_READ_FAULT;
            break;
            }
         // ignore other output of wpa_supplicant
         // and read next reply
         if ((lResult > 0) && *pszBuffer == '<')
            continue;

         // received reply for our request
         p = pszBuffer +  strlen( pszBuffer) - 1;
         while ((p > pszBuffer) && (*p <= ' '))
            {
            *p = 0;
            p--;
            }

         break;
         }

      } // for (;;)

   // debug display command
   if (fDebug)
      printf( "XWLAN.WPACLI: REP: %s\n",
              (fHideQuotedValue) ? _quotedValueHidden( pszBuffer) : pszBuffer);

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

static APIRET _closeConnection( HWPA hwpa)
{
         PWPACLIDATA    pwcd = (PWPACLIDATA) hwpa;

if ((pwcd) && (pwcd->usSocket))
   soclose( pwcd->usSocket);
return NO_ERROR;
}

// --------------------------------------------------------------------------

static APIRET _openConnection( PHWPA phwpa)
{
         APIRET         rc = NO_ERROR;
         PWPACLIDATA    pwcd = NULL;
         CHAR           szReply[ 64];
         ULONG          ulRetries = 100;

         struct sockaddr_in local;
         struct sockaddr_in dest;

do
   {
   // check parms
   if (!phwpa)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // allocate memory
   pwcd = malloc( sizeof( WPACLIDATA));
   if (!pwcd)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( pwcd, 0, sizeof( WPACLIDATA));

   // get socket
   pwcd->usSocket = socket( PF_INET, SOCK_DGRAM, 0);
   if (pwcd->usSocket == -1)
      break;

   // make local port available
   memset( &local, 0, sizeof( local));
   local.sin_family      = AF_INET;
   local.sin_addr.s_addr = htonl( IPADDR_LOCALHOST);
   if (bind( pwcd->usSocket, (struct sockaddr *) &local, sizeof( local)) < 0)
      {
      rc = ERROR_GEN_FAILURE;
      break;
      }

   // connect to remote port
   memset( &dest, 0, sizeof( dest));
   dest.sin_family      = AF_INET;
   dest.sin_addr.s_addr = htonl( IPADDR_LOCALHOST);
   dest.sin_port        = htons( WPA_CTRL_IFACE_PORT);
   if (connect( pwcd->usSocket, (struct sockaddr *) &dest, sizeof( dest)) < 0)
      {
      rc = ERROR_GEN_FAILURE;
      break;
      }

   // give back handle
   *phwpa = (HWPA) pwcd;

   // get cookie - try several times
   do {
      rc = _executeCommand( *phwpa, "GET_COOKIE", pwcd->szCookie, sizeof( pwcd->szCookie), FALSE);
      if (rc != NO_ERROR)
         DosSleep( 200);
      } while ((rc) && (ulRetries--));
   if (rc != NO_ERROR)
      break;

   // attach
   rc = _executeCommand( *phwpa, "ATTACH", szReply, sizeof( szReply), FALSE);
   if (rc != NO_ERROR)
      break;

   } while (FALSE);

// cleanup
if ((rc) && (pwcd) && (pwcd->usSocket))
   {
   _closeConnection( *phwpa);
   *phwpa = NULLHANDLE;
   }
return rc;
}

// ==========================================================================

#define _getSupplicantPid()  _isSupplicantActive(0)

static PID _isSupplicantActive( PID pid)
{
         PID            pidResult = 0;
         APIRET         rc = NO_ERROR;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         ULONG          ulProcessInstance;

do
   {
   // get process list snapshot
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc != NO_ERROR)
      break;

   // check all instances of supplicant
   ulProcessInstance = 0;
   while (!WtkQueryProcess( hp, EXENAME_WPASUPPLICANT, ulProcessInstance, &pi))
      {
      if (pid)
         {
         // check for supplicant or its owning vio process
         if ((pi.pid       == pid) ||
             (pi.pidParent == pid))
            {
            pidResult = pid;
            break;
            }
         } // if (pid)
      else
         {
         // return first pid
         pidResult = pi.pid;
         break;
         }
      // next instance
      ulProcessInstance++;
      } // while (!WtkQueryProcess...

   } while (FALSE);

// cleanup
if (hp) WtkTerminateProcessStatus( hp);
return pidResult;
}

// --------------------------------------------------------------------------

static APIRET _launchSupplicant( PSZ pszParms, PPID ppid, BOOL fDebug)
{
         APIRET         rc = NO_ERROR;
         STARTDATA      stdata;
         ULONG          ulSession;
         CHAR           szExecutable[ _MAX_PATH];
         CHAR           szError[ 32];

do
   {
   // check if we need debug output
   READINITVALUE( "Debug_WPASupplicant", fDebug);

   // determine DIM executable path - we load supplicant from that
   rc = WtkGetModulePath( (PFN)__FUNCTION__, szExecutable, sizeof( szExecutable));
   if (rc != NO_ERROR)
      break;
   strcat( szExecutable, "\\" EXENAME_WPASUPPLICANT);

   // prepare STARTDATA
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length        = sizeof( stdata);
   stdata.PgmTitle      = __PROGNAME__ " - WPA supplicant";
   stdata.PgmName       = szExecutable;
   stdata.PgmInputs     = pszParms;
   stdata.InheritOpt    = SSF_INHERTOPT_SHELL;
   stdata.PgmControl    = (fDebug) ? SSF_CONTROL_MAXIMIZE : SSF_CONTROL_INVISIBLE;
   stdata.ObjectBuffer  = szError;
   stdata.ObjectBuffLen = sizeof( szError);
   memset( szError, 0, sizeof( szError)); 

   // launch session
   rc = DosStartSession( &stdata, &ulSession, ppid);

   // session may be started in background with no problems
   // ignore error
   if (rc == ERROR_SMG_START_IN_BACKGROUND)
      rc = NO_ERROR;

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WpaCliStartSupplicant( ULONG ulIpInterface)
{
         APIRET         rc = NO_ERROR;
         CHAR           szParms[ 2 * _MAX_PATH];

do
   {
   // initialize cache
   _initializeCache( CACHE_FIRSTINIT);

   // start WPA if not previously started WPA supplicant
   pidWpaSuplicant = _isSupplicantActive( pidWpaSuplicant);
   if (!pidWpaSuplicant)
      {

      // check if we need debug output
      READINITVALUE( "Debug_WPASupplicant", fDebug);

      // assemble parameters
      sprintf( szParms, " -i lan%u -C dummy", ulIpInterface);
      if (!fDebug)
         strcat( szParms, " -B"); // normally run supplicant in background

      // with increased debug level, turn on debug output
      switch (fDebug)
         {
         case 2:
            strcat( szParms, " -d");
            break;

         case 3:
            strcat( szParms, " -dd");
            break;
         }

      // start session
      rc = _launchSupplicant( szParms, &pidWpaSuplicant, fDebug);
      if (rc != NO_ERROR)
         break;
      // give up some time
      DosSleep( 500);

      pidWpaSuplicant = _getSupplicantPid();
      if (fDebug)
         printf( "XWLAN.WPACLI: launched wpa supplicant rc %u pid %u with %s\n", 
                 rc, pidWpaSuplicant, szParms);
      }

   } while (FALSE);

return rc;
}

// --------------------------------------------------------------------------

APIRET WpaCliKillSupplicant( PULONG pulInstanceCount)
{
         APIRET         rc = NO_ERROR;
         BOOL           fKilled = FALSE;
         HPROCSTAT      hp = NULLHANDLE;
         PROCESSINFO    pi;
         ULONG          ulProcessInstance;


do
   {
   // get process list snapshot
   rc = WtkInitializeProcessStatus( &hp, 0);
   if (rc != NO_ERROR)
      break;

   // kill all instances of supplicant
   ulProcessInstance = 0;
   while (!WtkQueryProcess( hp, EXENAME_WPASUPPLICANT, ulProcessInstance, &pi))
      {
      // kill the process
      rc = DosKillProcess( DKP_PROCESS, pi.pid);
      fKilled = TRUE;

      // next instance
      ulProcessInstance++;
      }

   // give up some time and wait for all instances to end
   if (fKilled)
      {
      do
         {
         // give up some time
         DosSleep( 500);

         // refesh status list snapshot
         rc = WtkRefreshProcessStatus( hp, WTK_PROCSTATUS_REFRESH_ALWAYS, NULL);
         if (rc != NO_ERROR)
            {
            DosSleep( 2000);
            break;
            }

         // bail out if no more instances active
         if (!WtkQueryProcess( hp, EXENAME_WPASUPPLICANT, 0, &pi))
            break;

         } while (TRUE);

      } // if (fKilled)

   // return result
   rc = (fKilled) ? NO_ERROR : ERROR_FILE_NOT_FOUND;
   if (pulInstanceCount)
      *pulInstanceCount = ulProcessInstance;

   } while (FALSE);

// cleanup
if (hp) WtkTerminateProcessStatus( hp);
return rc;
}

// --------------------------------------------------------------------------

#define EXECUTECOMMAND(c,p)                                                 \
  sprintf( szCommand, c, p);                                                \
  rc = _executeCommand( hwpa, szCommand, szReply, sizeof( szReply), FALSE); \
  if (rc  != NO_ERROR)                                                      \
     break;                                                                 \

#define EXECUTECOMMAND_HIDEQUOTEDVALUE(c,p)                                 \
  sprintf( szCommand, c, p);                                                \
  rc = _executeCommand( hwpa, szCommand, szReply, sizeof( szReply), TRUE);  \
  if (rc  != NO_ERROR)                                                      \
     break;                                                                 \

#define CHECKREPLY(v)                              \
  if (stricmp( szReply,v))                         \
     {                                             \
     if (fDebug)                                   \
        printf( "XWLAN.WPACLI: break on error\n"); \
     rc = ERROR_GEN_FAILURE;                       \
     break;                                        \
     }                                             \


APIRET WpaCliConnect( PCONNECTIONDATA pcd, PENCRYPTIONDATA ped)
{
         APIRET         rc = NO_ERROR;

         HWPA           hwpa = NULLHANDLE;
         CHAR           szCommand[ 2 * _MAX_PATH];
         CHAR           szReply[ 256];
         CHAR           szCheckReply[ 128];

         CHAR           szSSID[ WLAN_SSID_MAXLEN + 1];
         CHAR           szConfigFile[ _MAX_PATH];

         PSZ            pszProto;
         PSZ            pszPairWise;
         PSZ            pszGroup;
         PSZ            pszKeyManagement;

do
   {
   // check parms
   if ((!pcd) || (!ped))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   if ((!pidWpaSuplicant) || (!_isSupplicantActive( pidWpaSuplicant)))
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // check if we need debug output
   READINITVALUE( "Debug_WPASupplicant", fDebug);

   // determine ssid to be connected
   strncpy( szSSID, pcd->auchNetworkName, pcd->usNameLength);
   szSSID[ pcd->usNameLength] = 0;

   // initialize cache
   _initializeCache( CACHE_FIRSTINIT);

// // check if WPA supplicant is already configured to the desired target
// if (!strcmp( szWPASSIDCached, szSSID))
//    {
//    DPRINTF(( __FUNCNAME__": wpa supplicant already started for: %s (rc %u)\n", szWPASSIDCached, rc));
//    break;
//    }

   // determine configuration
   switch (ped->usEncType)
      {
      case WLAN_ENC_WPA_PSK:
         pszProto         = "WPA";
         pszPairWise      = "TKIP";
         pszGroup         = "TKIP";
         pszKeyManagement = "WPA-PSK";

         break;
      case WLAN_ENC_WPA2_PSK:
         pszProto         = "WPA2";
         pszPairWise      = "CCMP";
         pszGroup         = "CCMP";
         pszKeyManagement = "WPA-PSK";
         break;
      }

   // open connection
   rc = _openConnection( &hwpa);
   if (rc != NO_ERROR)
      break;



   // setup scan parameter, let wpa supplicant also scan for hidden stations
   EXECUTECOMMAND( "AP_SCAN %u", 2);
   CHECKREPLY( "OK");

   // now check if already connected
   do
      {
      rc = NO_ERROR;
      sprintf( szCheckReply, "\"%s\"", szSSID);
      EXECUTECOMMAND( "GET_NETWORK 0 ssid", 0);         CHECKREPLY( szCheckReply);
      EXECUTECOMMAND( "GET_NETWORK 0 proto", 0);        CHECKREPLY( pszProto);
      EXECUTECOMMAND( "GET_NETWORK 0 pairwise", 0);     CHECKREPLY( pszPairWise);
      EXECUTECOMMAND( "GET_NETWORK 0 group", 0);        CHECKREPLY( pszGroup);
      EXECUTECOMMAND( "GET_NETWORK 0 key_mgmt", 0);     CHECKREPLY( pszKeyManagement);
      sprintf( szCheckReply, "\"%s\"", ped->keydata.wpa.szPsk);
      EXECUTECOMMAND_HIDEQUOTEDVALUE( "GET_NETWORK 0 psk", 0); CHECKREPLY( szCheckReply);

      // make sure network zero is enabled
      EXECUTECOMMAND( "ENABLE_NETWORK %u", 0);          CHECKREPLY( "OK");

      break;

      } while (FALSE);

   // if already configured
   if (rc == NO_ERROR)
      break;

   // remove network definition with index zero - ignore error
   EXECUTECOMMAND( "REMOVE_NETWORK %u", 0);

   // add network definition
   EXECUTECOMMAND( "ADD_NETWORK", 0);                                    CHECKREPLY( "0");
   EXECUTECOMMAND( "SET_NETWORK 0 ssid \"%s\"", szSSID);                 CHECKREPLY( "OK");
   EXECUTECOMMAND( "SET_NETWORK 0 proto %s",    pszProto);               CHECKREPLY( "OK");
   EXECUTECOMMAND( "SET_NETWORK 0 pairwise %s", pszPairWise);            CHECKREPLY( "OK");
   EXECUTECOMMAND( "SET_NETWORK 0 group %s",    pszGroup);               CHECKREPLY( "OK");
   EXECUTECOMMAND( "SET_NETWORK 0 key_mgmt %s", pszKeyManagement);       CHECKREPLY( "OK");
   EXECUTECOMMAND_HIDEQUOTEDVALUE( "SET_NETWORK 0 psk \"%s\"",  ped->keydata.wpa.szPsk); CHECKREPLY( "OK");
   EXECUTECOMMAND( "ENABLE_NETWORK %u", 0);                              CHECKREPLY( "OK");

   } while (FALSE);

// cleanup
if (rc != NO_ERROR)
   {
   // setup cache
   strcpy( szWPASSIDCached, szSSID);
   }

if (hwpa) _closeConnection( hwpa);
return rc;
}

// --------------------------------------------------------------------------

APIRET WpaCliDisconnect( VOID)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         HWPA           hwpa = NULLHANDLE;
         CHAR           szCommand[ 64];
         CHAR           szReply[ 128];

do
   {
   if ((!pidWpaSuplicant) || (!_isSupplicantActive( pidWpaSuplicant)))
      {
      rc = ERROR_INVALID_FUNCTION;
      break;
      }

   // open connection
   rc = _openConnection( &hwpa);
   if (rc != NO_ERROR)
      break;

   // remove network definition with index zero - ignore error
   EXECUTECOMMAND( "REMOVE_NETWORK %u", 0)

   // empty cache to allow reconnection
   _initializeCache( CACHE_REINIT);

   } while (FALSE);

// cleanup
if (hwpa) _closeConnection( hwpa);
return rc;
} 

// --------------------------------------------------------------------------

APIRET WpaCliTerminate( VOID)
{
         APIRET         rc = NO_ERROR;
         ULONG          i;

         HWPA           hwpa = NULLHANDLE;
         CHAR           szCommand[ 64];
         CHAR           szReply[ 128];

do
   {
   // if not active, were done
   if ((!pidWpaSuplicant) || (!_isSupplicantActive( pidWpaSuplicant)))
      break;

   // open connection
   rc = _openConnection( &hwpa);
   if (rc != NO_ERROR)
      break;

   // remove network definition with index zero - ignore error
   EXECUTECOMMAND( "TERMINATE", 0)

   // check for WPA supplicant to really terminate
   while (_isSupplicantActive( pidWpaSuplicant))
      {
      DosSleep( 200);
      }

   } while (FALSE);


// always empty cache to allow reconnection
_initializeCache( CACHE_REINIT);

// cleanup
if (hwpa) _closeConnection( hwpa);
return rc;
} 


// --------------------------------------------------------------------------

#define WPASUPPCTRL_SHOWWINDOW  0x1234
#define WPASUPPCTRL_HIDEWINDOW  0x4321
static   PSZ            pszWpaSupplicantQueueName = "\\QUEUES\\WPA_SUPPLICANT\\CONTROL";

APIRET WpaShowSupplicantWindow( BOOL fShow)
{
         APIRET         rc = NO_ERROR;
         HQUEUE         hq = NULLHANDLE;
         PID            pidQueue;

do
   {
   // create queue
   rc = DosOpenQueue( &pidQueue, &hq, pszWpaSupplicantQueueName);
   if (rc != NO_ERROR)
      break;

   // send action item
   rc = DosWriteQueue( hq,
                      (fShow) ? 
                         WPASUPPCTRL_SHOWWINDOW :
                         WPASUPPCTRL_HIDEWINDOW, 
                       0, NULL, 0);

   } while (FALSE);

// cleanup
if (hq) DosCloseQueue( hq);
return rc;
} 

