/****************************** Module Header *******************************
*
* Module Name: _wpacli.c
*
* Wireless LAN WPA_CLI API module
*
* Copyright (c) WLan Project 2006
*
* $Id: wpacli.c,v 1.30 2009-04-25 20:16:12 cla Exp $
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
#include "wpacli.h"
#include "wpacli.ih"

/* select trace type for modules of this module */
#include <tracedefs.h>
#define  TRC_MSGTYPE TRCMSG_DRIVERACCESS
#include <trcapi.h>

#include <profile.h>
#include <properties.h>

#define AB_LOG  0
#include "ab_log.h"
#include "abtrace.h"

#define TCPV40HDRS
#define BSD_SELECT
#include <types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

#define CFGFIL_BASENAME        "xwlprot.tmp"

#define WPA_CTRL_IFACE_PORT   9877
#define WPA_REPLY_MAXTIMEOUTS 15     // x 2 seconds
#define IPADDR_LOCALHOST      ((127 << 24) | 1)

/* define handle type and structure */
typedef LHANDLE HWPA;
typedef HWPA *PHWPA;

typedef struct _WPACLIDATA {
  USHORT usSocket;
  CHAR   szCookie[ _MAX_PATH];
} WPACLIDATA, *PWPACLIDATA;

static   PID            pidWpaSuplicant = 0;

static int	WpaSupVerMajor = 0;
static int	WpaSupVerMinor = 0;
static int	WpaSupVerRC = 0;

#if 0
#define DPRINTF_TCPTIP  xPmPrintf
#else
#define DPRINTF_TCPTIP	//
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
         ULONG          ulTimeouts = 0;     // 2026: give up after WPA_REPLY_MAXTIMEOUTS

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
   TrcMsgLine( TRC_MSGTYPE, "REQ: %s", (fHideQuotedValue) ? _quotedValueHidden( pszCommand) : pszCommand);

   // prepend cookie to command
   if (pwcd)    // 20171208 AB trap on startup while reassociate and non valid profile #46, #37
     {
     if (pwcd->szCookie[ 0])
        {
        sprintf( szCommand, "%s %s", pwcd->szCookie, pszCommand);
        pszCommand = szCommand;
        }
   // send command
   lResult = send( pwcd->usSocket, pszCommand, strlen( pszCommand), 0);
   if (lResult < 0)
      {
			DPRINTF_TCPTIP("XWLAN.WPACLI: send failed (%u)", __LINE__);
      rc = ERROR_WRITE_FAULT;
      break;
      }

     // watch out for reply connection
     for (;;)
        {
        FD_ZERO( &rfds);
        FD_SET( pwcd->usSocket, &rfds);
        // 2026: select() may change tv, so set it every time
        tv.tv_sec  = 2;
        tv.tv_usec = 0;
        lResult = select( pwcd->usSocket + 1, &rfds, NULL, NULL, &tv);
        if (FD_ISSET( pwcd->usSocket, &rfds))
           {
           // receive reply
           // 2026: clear the buffer first.  An event message (starting with '<') that was
           // skipped below must not stay in it: wpa_supplicant 2.12 sends events such as
           // <3>CTRL-EVENT-NETWORK-ADDED before the reply, and a short reply (0 + newline) would
           // only overwrite its first characters, so the reply never matched "0".
           memset( pszBuffer, 0, ulBuflen);
           lResult = recv( pwcd->usSocket, pszBuffer, ulBuflen - 1, 0);

           // exit on error
           if (lResult < 0)
              {
							DPRINTF_TCPTIP("XWLAN.WPACLI: recv failed (%u)", __LINE__);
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

        // 2026: no reply at all: this loop used to wait forever
        if (++ulTimeouts >= WPA_REPLY_MAXTIMEOUTS)
           {
           DPRINTF_TCPTIP("XWLAN.WPACLI: no reply from wpa_supplicant (%u)", __LINE__);
           rc = ERROR_TIMEOUT;
           break;
           }

        } // for (;;)

     }
   else
    {
    rc = ERROR_READ_FAULT;
    }

   // show reply
   TrcMsgLine( TRC_MSGTYPE, "REP: %s", (fHideQuotedValue) ? _quotedValueHidden( pszBuffer) : pszBuffer);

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
			DPRINTF_TCPTIP("XWLAN.WPACLI: bind failed (%u)", __LINE__);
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
			DPRINTF_TCPTIP("XWLAN.WPACLI: connect failed (%u)", __LINE__);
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
			DPRINTF_TCPTIP("XWLAN.WPACLI: ATTACH failed (%u)", __LINE__);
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
         CHAR           buffer[ _MAX_PATH * 2];
         CHAR           szError[ 32];

				 ULONG ulWpaWinColumns = 40;
				 ULONG ulWpaWinRows = 15;
         PROPERTIESDATA pd;

do
   {
   // read current properties
   if (!ReadProperties( &pd))
     {
		 xPmPrintf("  no valid properties ");
		 ulWpaWinColumns =  40;
		 ulWpaWinRows =  15;
     }
	 else
		{
		ulWpaWinColumns =  pd.ulWpaWinColumns;
		ulWpaWinRows =  pd.ulWpaWinRows;
		}

	
	 // determine DIM executable path - we load supplicant from that
   rc = WtkGetModulePath( (PFN)__FUNCTION__, szExecutable, sizeof( szExecutable));
   if (rc != NO_ERROR)
      break;
   strcat( szExecutable, "\\" EXENAME_WPASUPPLICANT);	 		// wpa_supplicant.exe

	 sprintf( buffer, "/C SET WPA_SUPPLICANT_RESIZE=%lu,%lu & ", ulWpaWinColumns, ulWpaWinRows);
	 //xPmPrintf("SET WPA_SUPPLICANT_RESIZE=%lu,%lu & ", ulWpaWinColumns, ulWpaWinRows);
	
   strcat( buffer, szExecutable);
   strcat( buffer, pszParms);
   strcat( buffer, " ");

   // prepare STARTDATA
   // - set the position so that the window is always completely
   //   visible, as long as it is not larger than the screen
   memset( szError, 0, sizeof( szError));
   memset( &stdata, 0, sizeof( stdata));
   stdata.Length        = sizeof( stdata);
//   stdata.PgmTitle      = pszTitle;
//   stdata.PgmName       = 0; //szExecutable;      // 20150919 PgmName = 0 to start new session
   stdata.PgmInputs     = buffer;
//   stdata.Related       = SSF_RELATED_INDEPENDENT;// 20150912 AB was not set before beta3 (no .Related)
   stdata.Related       = SSF_RELATED_CHILD;				// 20190204 AB test for .conf
                                                  // 20140216 AB SSF_RELATED_CHILD for dhclient leads to unkillable dhclient window sometimes
   stdata.InheritOpt    = SSF_INHERTOPT_PARENT;		// 20181201 AB reenable instead .Related, still not sure what is better
																									// 20181208 AB switching back to SSF_RELATED_INDEPENDENT - related to hang when wpa_supplicant is fired up? #51
	 stdata.FgBg          = SSF_FGBG_BACK;
   stdata.PgmControl    = SSF_CONTROL_INVISIBLE | SSF_CONTROL_SETPOS;
   stdata.InitXPos      = (USHORT) 8;             // 20150222 AB ToDo: let user define initial position
   stdata.InitYPos      = (USHORT) 48;
   stdata.SessionType   = SSF_TYPE_DEFAULT;
   stdata.InitXSize     = (USHORT) (WinQuerySysValue( HWND_DESKTOP, SV_CXSCREEN) - 48);
   stdata.InitYSize     = (USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYSCREEN) -
                          (USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYTITLEBAR) -
                          (3 * (USHORT) WinQuerySysValue( HWND_DESKTOP, SV_CYBORDER)) - (USHORT) 48;
   stdata.ObjectBuffer  = szError;
   stdata.ObjectBuffLen = sizeof( szError);

   // launch session
   rc = DosStartSession( &stdata, &ulSession, ppid);

	{
	int cx, cy, cyt, cyb;
	char *pbuf = 0;
	
	cx = WinQuerySysValue( HWND_DESKTOP, SV_CXSCREEN);
	cy = WinQuerySysValue( HWND_DESKTOP, SV_CYSCREEN);
	cyt = WinQuerySysValue( HWND_DESKTOP, SV_CYTITLEBAR);
	cyb = WinQuerySysValue( HWND_DESKTOP, SV_CYBORDER);
	DPRINTF_TCPTIP("SV_CXSCREEN=%d, SV_CYSCREEN=%d, SV_CYTITLEBAR=%d, SV_CYBORDER=%d", cx, cy, cyt, cyb );
	DPRINTF_TCPTIP("%s(%d) DosStartSession rc=%d, ppid=0x%04X", __FILE__, __LINE__, rc, ppid);
	}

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
				 APIRET					WpaSupVersion;
				 CHAR						szConfFile[_MAX_PATH];
				 char 					*XwlanTechPreview;
				 BOOL						fWpaConfigFile;

TRC_FUNCENTER;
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
   // 20181216 AB check if .conf file should be used
   PropertiesGetWpaConfigFile(&fWpaConfigFile, szConfFile, sizeof(szConfFile) );
	 XwlanTechPreview=getenv("XWLAN_TECHNOLOGIE_PREVIEW");
	 if (XwlanTechPreview != NULL && fWpaConfigFile) {
			_strncpy_s(szConfFile,	"-c wpa_supplicant.conf", sizeof(szConfFile) - 1);
			}
		else {
			_strncpy_s(szConfFile,	"-C dummy", sizeof(szConfFile) - 1);
			}
		
	 sprintf( szParms, " -i lan%u %s %s", ulIpInterface, szConfFile, pszDetailLevel);
	
	// check if -r and -V option is supported and use it with newer wpa_supplicant builds
	WpaSupVersion = WpaSupplicantVersion();									// CHAR1FROMMP(APIRET) = 0
	if (CHAR4FROMMP(WpaSupVersion) >= 2)                    // CHAR2FROMMP(APIRET) = WpaSupVerRC
		{                                                    	// CHAR3FROMMP(APIRET) = WpaSupVerMinor
		if (CHAR3FROMMP(WpaSupVersion) >= 10)              		// 20200329 AB starting with 2.10.devel -V is supported
			{
			strcat(szParms, " -V");
			}
		if (CHAR3FROMMP(WpaSupVersion) >= 7)                  // CHAR4FROMMP(APIRET) = WpaSupVerMajor
			{
			if (CHAR3FROMMP(WpaSupVersion) > 7 || CHAR2FROMMP(WpaSupVersion) == 0)	// only 2.7 GA and up, not 2.7RCs
				{	// -r option is supported by wpa_supplicant
				strcat(szParms, " -r");
				}
			}
		}                                                  	

   if (pwsc->ulOutputOptions & WPACLI_SUPPLICANT_STYLE_TIMESTAMPS)
      strcat( szParms, " -t");
   if (pwsc->ulOutputOptions & WPACLI_SUPPLICANT_STYLE_KEYS)
      strcat( szParms, " -K");

   // NOTE: visibility controlled directly by the GUI app is enabled by
   //       WpaCliShowSupplicantWindow();
//   if (!TrcIsMsgTraceActive( TRC_MSGTYPE))
  //    strcat( szParms, " -B"); // normally run supplicant in background

   TrcMsgLine( TRC_MSGTYPE, "launch wpa supplicant with parms: %s", szParms);
   xPmPrintf( "launch wpa supplicant with parms: %s", szParms);

   // start session
   rc = _launchSupplicant( szTitle, szParms, &pidWpaSuplicant);
   if (rc != NO_ERROR)
      break;
   // give up some time
   DosSleep( 500);

   // make window bigger


   pidWpaSuplicant = _getSupplicantPid();
   TrcMsgLine( TRC_MSGTYPE, "launched wpa supplicant rc %u pid %u with %s\n", rc, pidWpaSuplicant, szParms);

   } while (FALSE);

TRC_FUNCEXITRC;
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
     TrcMsgLine( TRC_MSGTYPE,              \
                 "break on error\n");              \
     rc = ERROR_GEN_FAILURE;                       \
     break;                                        \
     }                                             \

#define CHECKREPLY2(v1,v2)                              \
  if ((stricmp( szReply,v1)) && (stricmp( szReply,v2))) \
     {                                                  \
     TrcMsgLine( TRC_MSGTYPE,                   \
                 "break on error\n");                   \
     rc = ERROR_GEN_FAILURE;                            \
     break;                                             \
     }                                                  \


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

				 CHAR						szConfFile[_MAX_PATH];
				 char 					*XwlanTechPreview;
				 BOOL						fWpaConfigFile;

TraceAB("WpaCliConnect\n");
TRC_FUNCENTER;
	
	// 20190103 AB ToDo: quick hack for using .conf file
	// 	return immediately with .conf (do not communicate with wpa_supplicant at all)
	PropertiesGetWpaConfigFile(&fWpaConfigFile, szConfFile, sizeof(szConfFile) );
	XwlanTechPreview=getenv("XWLAN_TECHNOLOGIE_PREVIEW");
	if (XwlanTechPreview != NULL && fWpaConfigFile) {
		// .conf file is used, prevent any socket communication
		return 0;
	}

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

   // determine ssid to be connected
   strncpy( szSSID, pcd->auchNetworkName, pcd->usNameLength);
   szSSID[ pcd->usNameLength] = 0;

   xPmPrintf("WpaCliConnect to %s", szSSID);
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
   xPmPrintf(" open connection");
   rc = _openConnection( &hwpa);
   if (rc != NO_ERROR)
      break;

   xPmPrintf(" setup scan");
   // setup scan parameter, let wpa supplicant also scan for hidden stations
   EXECUTECOMMAND( "AP_SCAN %u", 2);
   CHECKREPLY( "OK");

   xPmPrintf(" now check if already connected");
   // now check if already connected
   do
      {
      rc = NO_ERROR;
      sprintf( szCheckReply, "\"%s\"", szSSID);
      EXECUTECOMMAND( "GET_NETWORK 0 ssid", 0);         CHECKREPLY( szCheckReply);
      EXECUTECOMMAND( "GET_NETWORK 0 proto", 0);        CHECKREPLY2( pszProto, "RSN");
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

TRC_FUNCEXITRC;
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

TraceAB("WpaCliDisconnect\n");
TRC_FUNCENTER;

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

TRC_FUNCEXITRC;
return rc;
}

// --------------------------------------------------------------------------

APIRET WpaCliReassociate( VOID)
{
         APIRET         rc = NO_ERROR;

         HWPA           hwpa = NULLHANDLE;
         CHAR           szReply[256] = "";

   TRC_FUNCENTER;

   TraceAB("\n");
   if ((pidWpaSuplicant) || (_isSupplicantActive( pidWpaSuplicant)))
    {
    // open connection
    rc = _openConnection( &hwpa);
    if (rc == NO_ERROR)
      {
      TrcMsgLine( TRC_MSGTYPE, "_openConnection != NO_ERROR");
      // reassociate
      rc = _executeCommand( hwpa, "REASSOCIATE", szReply, sizeof( szReply), FALSE);
      TrcMsgLine( TRC_MSGTYPE, "REASSOCIATE returned '%s'", szReply);

      // cleanup
      if (hwpa) _closeConnection( hwpa);
      }
    }

  TRC_FUNCEXITRC;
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

TraceAB("WpaCliTerminate\n");
TRC_FUNCENTER;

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

TRC_FUNCEXITRC;
return rc;
}

// 20131026 AB return output of wpa_supplicant.exe -version

#define PIPESIZE 4096
#define HF_STDOUT 1      /* Standard output handle */

APIRET WpaCheckSupplicant(PSZ pszBuffer, int iBufLen, PSZ pszPath, int iPathLen)
   {
   int i;
   HPIPE hpR, hpW;
   RESULTCODES resc;
   APIRET rc = NO_ERROR;                                       /* Return code                 */
   ULONG ulRead, ulWritten;
   CHAR achBuf[PIPESIZE], szFailName[CCHMAXPATH];
   UCHAR uchEnvString[64]  = "ANYTHING=HERE        \0";        /* Environment string         */
   UCHAR uchArgStringT[64] = " -version";                      /* Argument string template   */
   UCHAR uchArgString[2 * _MAX_PATH];                          /* Argument string            */
   HFILE hfSave = -1;
   HFILE hfNew = HF_STDOUT;
   PSZ p1;
   CHAR szExecutable[2 * _MAX_PATH + 10] = "";
   CHAR szPath[2 * _MAX_PATH] = "";
   CHAR szBuffer[_MAX_PATH] = "";

   TraceAB("WpaCheckSupplicant\n");
   TRC_FUNCENTER;

   // 20131105 AB ToDo: hack to find path to wpa_supplicant which is loaded in drvaccess.c from .dim module
   //       the hard coded path there is currently "*.dim;xwlan\\*.dim", use this path here too
   //       unfortunately wlanstat.exe and xwlan.dll use different dirs to start .dim module and so different
   //       dirs where to look for wpa_supplicant.exe. First check where's the dim modules
   rc = WtkGetModulePath( (PFN)__FUNCTION__, szPath, sizeof( szPath));  // get current base dir
   if (rc)
     {
     //    TraceAB("FATAL WtkGetModulePath returned %d", rc);
     TrcMsgLine( TRC_MSGTYPE, "WtkGetModulePath returned %d", rc);
     TRC_FUNCEXITRC;
     return ERROR_FILE_NOT_FOUND;
     }

   //    TraceAB("szPath=%s", szPath);
   strcpy( pszPath, szPath);
   strcpy( szExecutable, szPath);
   strcat( szExecutable, "\\*.dim" );
   if (WtkFileMaskExists( szExecutable, szBuffer, sizeof(szBuffer)))
      {  // .dim file(s) in current dir so search for wpa_supplicant here too
      strcpy( szExecutable, szPath);
      strcat( szExecutable, "\\" EXENAME_WPASUPPLICANT);       // compose full filename with path
      if ( !WtkFileExists(szExecutable)   )
         {  // wpa_supplicant does not exist in .dim dir
         TrcMsgLine( TRC_MSGTYPE, "not found in .dim dir '%s'", szExecutable);
         TRC_FUNCEXITRC;
         return ERROR_FILE_NOT_FOUND;
         }
      }
   else
      {  // check if .dim is in .\xwlan sub-dir (xwlan widget)
      strcat(szPath, "\\xwlan");
      //    TraceAB("szPath=%s", szPath);
      strcpy( pszPath, szPath);
      strcpy( szExecutable, szPath);
      strcat( szExecutable, "\\*.dim" );
      if (!WtkFileMaskExists( szExecutable, szBuffer, sizeof(szBuffer)))
         { // .dim not in sub-dir too, return as it does not make sense to search for wpa_supplicant anyway
         TrcMsgLine( TRC_MSGTYPE, "no .dim(s) found '%s'", szExecutable);
         strcpy(pszBuffer, "no *.dim found");   // put back no .dim found meassage
         TRC_FUNCEXITRC;
         return ERROR_FILE_NOT_FOUND;
         }
      // .dim(s) found in sub-dir .\xwlan, now search for wpa_supplicant.exe
      strcpy( szExecutable, szPath);
      strcat( szExecutable, "\\" EXENAME_WPASUPPLICANT);
      if ( !WtkFileExists(szExecutable)   )
         {  // no wpa_supplicant, giving up
         TrcMsgLine( TRC_MSGTYPE, "not found '%s'", szExecutable);
         strcpy(pszBuffer, szPath);   // put back searched path
         TRC_FUNCEXITRC;
         return ERROR_FILE_NOT_FOUND;
         }
      }

   // wpa_supplicant found in .dim directory, now check version
   TrcMsgLine( TRC_MSGTYPE, "wpa supplicant full path is '%s'", szExecutable);
   // compose argument string, exe name needs to be the first argument
   strcpy ( uchArgString, EXENAME_WPASUPPLICANT);
   p1 = uchArgString + strlen(uchArgString);
   *p1 = '\0';
   p1++;
   strcpy ( p1, uchArgStringT);
   p1 += strlen(uchArgStringT);
   *p1 = '\0';
   p1++;
   *p1 = '\0';

#ifdef DEBUG
   for (i = 0; i < sizeof(uchArgStringT) - 1; i++)
      {
      uchArgStringT[i] = uchArgString[i];
      if (uchArgStringT[i] == '\0') uchArgStringT[i] = 'ø';
      }
   uchArgStringT[i] = '\0';
   TrcMsgLine( TRC_MSGTYPE, "full argument string='%s'", uchArgStringT);
#endif

   DosDupHandle( HF_STDOUT, &hfSave);        /* Saves standard output handle      */
   DosCreatePipe(&hpR, &hpW, PIPESIZE);      /* Creates pipe                      */
   DosDupHandle(hpW, &hfNew);                /* Duplicates standard output handle */

   rc = DosExecPgm(szFailName,               // 20170809 can only start apps of the same type, otherwise use DosStartSession
              sizeof(szFailName),            /* Starts child process      */
              EXEC_SYNC,
              uchArgString,
              (PSZ) NULL,
              &resc,
              szExecutable);

   DosClose(hpW);                            /* Closes write handle to ensure     */
                                             /* Notification at child termination */
   DosDupHandle(hfSave, &hfNew);             /* Brings stdout back                */

   // Read from the pipe and write first line to buffer
   p1 = pszBuffer;
   i = 0;
   if (!rc)
      {
      do
         {
         DosRead(hpR, achBuf, sizeof(achBuf), &ulRead);
         if (ulRead)
            {
            for (i = 0; i < (iBufLen - 1) && i < ulRead && achBuf[i] != '\0' && achBuf[i] != '\n' && achBuf[i] != '\r'; i++)
               {
               *p1 = achBuf[i];
               p1++;
               }
            *p1 = '\0';
            TrcMsgLine( TRC_MSGTYPE, "buffer='%s'", p1);
            }
         } while ( ulRead );
      }

   if (p1 = strstr(pszBuffer, "supplicant v"))
			{	// read major.minor version
			if (sscanf (p1+12, "%d.%d", &WpaSupVerMajor, &WpaSupVerMinor) != 0)
				{	// check for RC
				if (p1 = strstr(pszBuffer, "OS/2-RC")) sscanf (p1+7, "%d", &WpaSupVerRC);
				}
			TrcMsgLine( TRC_MSGTYPE, "wpa_supplicant version is %d %d %d", WpaSupVerMajor, WpaSupVerMinor, WpaSupVerRC);
			}
	
	 TRC_FUNCEXITRC;
   return rc;
   }

/*
Return wpa_supplicant version
CHAR1FROMMP(APIRET)	= 0
CHAR2FROMMP(APIRET)	= WpaSupVerRC
CHAR3FROMMP(APIRET)	= WpaSupVerMinor	
CHAR4FROMMP(APIRET)	= WpaSupVerMajor
wpa_supplicant v2.7-devel (OS/2-RC4, Oct 20 2018 14:35:37)-RC3+
*/
APIRET WpaSupplicantVersion()
	{
	APIRET rc = 0;
	
	// was wpa_supplicant checked before?
	if (!WpaSupVerMajor)
		{	// check wpa_supplicant now
		char szBuffer[_MAX_PATH] = "";
		char szPath[_MAX_PATH] = "";
		
		WpaCheckSupplicant(szBuffer, sizeof(szBuffer), szPath, sizeof(szPath));
		}
	
	if (WpaSupVerMajor)
		{
		rc = WpaSupVerMajor;
		rc <<= 8;
		rc |= WpaSupVerMinor;
		rc <<= 8;
		rc |= WpaSupVerRC;
		rc <<= 8;
		rc |= 0;
		}
	
	return rc;
	}

