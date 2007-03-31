/****************************** Module Header *******************************
*
* Module Name: _wpacli.c
*
* Wireless LAN WPA_CLI API module
*
* Copyright (c) WLan Project 2006
*
* $Id: wpacli.c,v 1.23 2007-03-31 19:22:56 cla Exp $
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
#define INCL_WIN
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

#define __MODULE__ "XWLAN WPACLI"
#include <macros.h>

#define INI_APPNAME "Wireless LAN Monitor:Properties"
#include <init.h>

#define BSD_SELECT
#include <types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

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

static   PID            pidWpaSuplicant = 0;
static   BOOL           fDebug = FALSE;

#if 0
#define DPRINTF_TCPTIP(p) printf p
#else
#define DPRINTF_TCPTIP(p)
#endif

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
      DPRINTF_TCPTIP(( "XWLAN.WPACLI: send failed (%u)\n", __LINE__));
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
            DPRINTF_TCPTIP(( "XWLAN.WPACLI: recv failed (%u)\n", __LINE__));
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
      DPRINTF_TCPTIP(( "XWLAN.WPACLI: bind failed (%u)\n", __LINE__));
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
      DPRINTF_TCPTIP(( "XWLAN.WPACLI: connect failed (%u)\n", __LINE__));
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
      {
      DPRINTF_TCPTIP(( "XWLAN.WPACLI: ATTACH failed (%u)\n", __LINE__));
      break;
      }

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

static APIRET _launchSupplicant( PSZ pszTitle, PSZ pszParms, PPID ppid)
{
         APIRET         rc = NO_ERROR;
         STARTDATA      stdata;
         ULONG          ulSession;
         CHAR           szExecutable[ _MAX_PATH];
         CHAR           szError[ 32];

do
   {
   // determine DIM executable path - we load supplicant from that
   rc = WtkGetModulePath( (PFN)__FUNCTION__, szExecutable, sizeof( szExecutable));
   if (rc != NO_ERROR)
      break;
   strcat( szExecutable, "\\" EXENAME_WPASUPPLICANT);

   // prepare STARTDATA
   // - set the position so that the window is always completely
   //   visible, as long as it is not larger than the screen
   memset( szError, 0, sizeof( szError)); 
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length        = sizeof( stdata);
   stdata.PgmTitle      = pszTitle;
   stdata.PgmName       = szExecutable;
   stdata.PgmInputs     = pszParms;
   stdata.InheritOpt    = SSF_INHERTOPT_SHELL;
   stdata.PgmControl    = SSF_CONTROL_INVISIBLE | SSF_CONTROL_SETPOS;
   stdata.InitXPos      = 0; 
   stdata.InitYPos      = 0;
   stdata.InitXSize     = (USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CXSCREEN);
   stdata.InitYSize     = (USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYSCREEN) -
                          (USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYTITLEBAR);
   stdata.ObjectBuffer  = szError;
   stdata.ObjectBuffLen = sizeof( szError);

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

APIRET WpaCliStartSupplicant( ULONG ulIpInterface, PWPASUPCTL pwsc)
{
         APIRET         rc = NO_ERROR;
         CHAR           szParms[ 2 * _MAX_PATH];
         CHAR           szTitle[ 2 * _MAX_PATH];
         PSZ            pszDetailLevel;

do
   {
   // check parms
   if (!pwsc)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // start WPA supplicant if not already active
   pidWpaSuplicant = _isSupplicantActive( pidWpaSuplicant);
   if (pidWpaSuplicant)
      break;

   // prepare title
   strcpy( szTitle, __PROGNAME__ " - WPA Supplicant");
   if (strlen( pwsc->szOutputLevelDesc))
      sprintf( &szTitle[ strlen( szTitle)], " - %s", pwsc->szOutputLevelDesc);

   // determine output level
   switch (pwsc->ulOutputLevel)
      {
      case WPACLI_SUPPLICANTDEBUGLEVEL_ERROR:
         pszDetailLevel = "-qq";
         break;

      case WPACLI_SUPPLICANTDEBUGLEVEL_WARNING:
         pszDetailLevel = "-q";
         break;

      default:
      case WPACLI_SUPPLICANTDEBUGLEVEL_INFO:
         pszDetailLevel = "";
         break;

      case WPACLI_SUPPLICANTDEBUGLEVEL_DEBUG:
         pszDetailLevel = "-d";
         break;

      case WPACLI_SUPPLICANTDEBUGLEVEL_MSGDUMP:
         pszDetailLevel = "-dd";
         break;
      }

   // assemble parameters
   sprintf( szParms, " -i lan%u -C dummy %s", ulIpInterface, pszDetailLevel);
   if (pwsc->ulOutputOptions & WPACLI_SUPPLICANT_STYLE_TIMESTAMPS)
      strcat( szParms, " -t");
   if (pwsc->ulOutputOptions & WPACLI_SUPPLICANT_STYLE_KEYS)
      strcat( szParms, " -K");

   // check for debug option to make supplicant visible by default
   // NOTE: visibility controled directly by the GUI app is enabled by 
   //       WpaCliShowSupplicantWindow();
   READINITVALUE( "Debug_WPASupplicant", fDebug);
   if (!fDebug)
      strcat( szParms, " -B"); // normally run supplicant in background

   // start session
   rc = _launchSupplicant( szTitle, szParms, &pidWpaSuplicant);
   if (rc != NO_ERROR)
      break;
   // give up some time
   DosSleep( 500);

   pidWpaSuplicant = _getSupplicantPid();
   if (fDebug)
      printf( "XWLAN.WPACLI: launched wpa supplicant rc %u pid %u with %s\n", 
              rc, pidWpaSuplicant, szParms);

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

      // disabled this check code, as always only a "*" is returned as the PSK
//    sprintf( szCheckReply, "\"%s\"", ped->keydata.wpa.szPsk);
//    EXECUTECOMMAND_HIDEQUOTEDVALUE( "GET_NETWORK 0 psk", 0); CHECKREPLY( szCheckReply);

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

   // execute new scan
   EXECUTECOMMAND( "SCAN", 0);

   } while (FALSE);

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

// cleanup
if (hwpa) _closeConnection( hwpa);
return rc;
} 

