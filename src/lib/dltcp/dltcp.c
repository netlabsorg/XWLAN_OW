/****************************** Module Header *******************************
*
* Module Name: drvtcp.c
*
* Wireless LAN TCP/IP dynamic linkage library module
*
* Copyright (c) WLan Project 2003
*
* $Id: dltcp.c,v 1.6 2008-04-03 21:24:38 cla Exp $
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

#define TCPV40HDRS
#include <types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/route.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netinet/in.h>

#define INCL_WTK
#include <wtk.h>

// include definitions from win/pmwsock.h

#ifndef SOCKET
typedef u_int SOCKET;
#endif

#ifndef FD_SETSIZE
#define FD_SETSIZE      64
#endif

#ifndef fd_set
typedef struct fd_set {
        u_short fd_count;               /* how many are SET? */
        SOCKET  fd_array[FD_SETSIZE];   /* an array of SOCKETs */
} fd_set;
#endif

// ----------------------------------------------------------------------

// definitions for handling system DLLs in _loadFunc()
static   PSZ            pszNameSOCKLIB = "SO32DLL";
static   PSZ            pszNameTCPLIB  = "TCP32DLL";
#define  MODULE_COUNT 2

typedef struct _MODULE {
  PSZ            pszModuleName;
  HMODULE        hmod;
} MODULE, PMODULE;

// --------------------------------------------------------------------------

static PFN _loadFunc( PSZ pszLibName, PSZ pszFuncName)
{
         PFN            pfnResult = NULL;
         APIRET         rc = NO_ERROR;
         CHAR           szError[ 32];
         HMODULE        hmod = NULLHANDLE;
         ULONG          i;
				 PSZ						pszName;
				 char						buffer[_MAX_PATH] = "";

static  MODULE          amod[ MODULE_COUNT] = {0};
static  BOOL            fListInitialized = FALSE;

do
   {
   // setup the list of module names and handles
   if (!fListInitialized)
      {
      amod[ 0].pszModuleName = pszNameSOCKLIB;
      amod[ 1].pszModuleName = pszNameTCPLIB;

      for (i = 0; i < MODULE_COUNT; i++)
         {
         // load module into memory for this process
         // by design of this library it cannot be freed afterwards
         // but we use it for few system DLLs only !
         rc = DosLoadModule( szError, sizeof( szError),
                             amod[ i].pszModuleName,
                             &amod[ i].hmod);
         if (rc != NO_ERROR)
            break;
         }

      fListInitialized = TRUE;
      if (rc != NO_ERROR)
         break;
      }

   // get module handle from list
   for (i = 0; i < MODULE_COUNT; i++)
      {
      if (!strcmp( pszLibName, amod[ i].pszModuleName))
         {
         hmod = amod[ i].hmod;
         break;
         }
      }
   if (!hmod)
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // determine procedure address
	 _strncpy_s(buffer, pszFuncName, _MAX_PATH - 1);
	 pszName = strupr( buffer);
   rc = DosQueryProcAddr( hmod, 0, pszName, &pfnResult);
   if (rc != NO_ERROR)
      break;

   } while (FALSE);

return pfnResult;
}

// ==========================================================================
//     functions of SO32DLL.DLL
// ==========================================================================

typedef int _System FNSOCKET( int domain, int type, int protocol);
typedef FNSOCKET *PFNSOCKET;

int _System socket( int domain, int type, int protocol)
{
static   PFNSOCKET      pfnSOCKET = NULL;

if (!pfnSOCKET)
   pfnSOCKET = (PFNSOCKET) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnSOCKET)
   return pfnSOCKET( domain, type, protocol);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNSOCLOSE( int socket);
typedef FNSOCLOSE *PFNSOCLOSE;

int _System soclose( int socket)
{
static   PFNSOCLOSE     pfnSOCLOSE = NULL;

if (!pfnSOCLOSE)
   pfnSOCLOSE = (PFNSOCLOSE) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnSOCLOSE)
   return  pfnSOCLOSE( socket);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNSOCK_INIT( void );
typedef FNSOCK_INIT *PFNSOCK_INIT;

int _System sock_init( void)
{
static   PFNSOCK_INIT   pfnSOCK_INIT = NULL;

if (!pfnSOCK_INIT)
   pfnSOCK_INIT = (PFNSOCK_INIT) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnSOCK_INIT)
   return  pfnSOCK_INIT();
else
   return 1;
}

// --------------------------------------------------------------------------

typedef int _System FNIOCTL( int socket, int cmd, char * data, int lendata);
typedef FNIOCTL *PFNIOCTL;

int _System ioctl( int socket, int cmd, char * data, int lendata)
{
static   PFNIOCTL       pfnIOCTL = NULL;

if (!pfnIOCTL)
   pfnIOCTL = (PFNIOCTL) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnIOCTL)
   return pfnIOCTL( socket, cmd, data, lendata);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNRECV( int socket, char * buf, int len, int flags);
typedef FNRECV *PFNRECV;

int _System recv( int socket, char * buf, int len, int flags)
{
static   PFNRECV        pfnRECV  = NULL;

if (!pfnRECV)
   pfnRECV = (PFNRECV) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnRECV)
   return pfnRECV( socket, buf, len, flags);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNBIND( int socket, struct sockaddr * name, int namelen);
typedef FNBIND *PFNBIND;

int _System bind( int socket, struct sockaddr * name, int namelen)
{
static   PFNBIND        pfnBIND    = NULL;

if (!pfnBIND)
   pfnBIND = (PFNBIND) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnBIND)
   return pfnBIND( socket, name, namelen);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNSEND( int socket, char * msg, int len, int flags);
typedef FNSEND *PFNSEND;

int _System send( int socket, char * msg, int len, int flags)
{
static   PFNSEND        pfnSEND    = NULL;

if (!pfnSEND)
   pfnSEND = (PFNSEND) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnSEND)
   return pfnSEND( socket, msg, len, flags);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNCONNECT( int socket, struct sockaddr * name, int namelen);
typedef FNCONNECT *PFNCONNECT;

int _System connect( int socket, struct sockaddr * name, int namelen)
{
static   PFNCONNECT     pfnCONNECT = NULL;

if (!pfnCONNECT)
   pfnCONNECT = (PFNCONNECT) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnCONNECT)
   return pfnCONNECT( socket, name, namelen);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNBSDSELECT( int socket, struct fd_set * readfds, struct fd_set * writefds,
                                 struct fd_set * exceptfds, struct timeval * timeout);
typedef FNBSDSELECT *PFNBSDSELECT;

int _System bsdselect(int socket, struct fd_set * readfds, struct fd_set * writefds,
                      struct fd_set * exceptfds, struct timeval * timeout)
{
static   PFNBSDSELECT   pfnBSDSELECT = NULL;

if (!pfnBSDSELECT)
   pfnBSDSELECT = (PFNBSDSELECT) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnBSDSELECT)
   return pfnBSDSELECT( socket, readfds, writefds, exceptfds, timeout);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef int _System FNSOCK_ERRNO( void );

typedef FNSOCK_ERRNO *PFNSOCK_ERRNO;

int _System sock_errno( void )
{
static   PFNSOCK_ERRNO   pfnSOCK_ERRNO = NULL;

if (!pfnSOCK_ERRNO)
   pfnSOCK_ERRNO = (PFNSOCK_ERRNO) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnSOCK_ERRNO)
   return pfnSOCK_ERRNO();
else
   return -1;
}

// --------------------------------------------------------------------------

typedef void _System FNPSOCK_ERRNO( char * msg);

typedef FNPSOCK_ERRNO *PFNPSOCK_ERRNO;

void  _System psock_errno( char * msg)
{
static   PFNPSOCK_ERRNO   pfnPSOCK_ERRNO = NULL;

if (!pfnPSOCK_ERRNO)
   pfnPSOCK_ERRNO = (PFNPSOCK_ERRNO) _loadFunc( pszNameSOCKLIB, __FUNCTION__);

if (pfnPSOCK_ERRNO)
   pfnPSOCK_ERRNO( msg);

return;
}


// ==========================================================================
//     functions of TCP32DLL.DLL
// ==========================================================================

typedef unsigned long _System FNINET_ADDR( char *cp);
typedef FNINET_ADDR *PFNINET_ADDR;

unsigned long _System inet_addr( char *cp)
{
static   PFNINET_ADDR   pfnINET_ADDR = NULL;

if (!pfnINET_ADDR)
   pfnINET_ADDR = (PFNINET_ADDR) _loadFunc( pszNameTCPLIB, __FUNCTION__);

if (pfnINET_ADDR)
   return pfnINET_ADDR( cp);
else
   return -1;
}

// --------------------------------------------------------------------------

typedef char * _System FNINET_NTOA( struct in_addr);
typedef FNINET_NTOA *PFNINET_NTOA;

char * _System inet_ntoa(  struct in_addr addr)
{
static   PFNINET_NTOA   pfnINET_NTOA = NULL;

if (!pfnINET_NTOA)
   pfnINET_NTOA = (PFNINET_NTOA) _loadFunc( pszNameTCPLIB, __FUNCTION__);

if (pfnINET_NTOA)
   return pfnINET_NTOA( addr);
else
   return (char *)-1;
}

// --------------------------------------------------------------------------

typedef unsigned short _System FNBSWAP( unsigned short a);
typedef FNBSWAP *PFNBSWAP;

unsigned short _System bswap( unsigned short a)
{
static   PFNBSWAP       pfnBSWAP  = NULL;

if (!pfnBSWAP)
   pfnBSWAP = (PFNBSWAP) _loadFunc( pszNameTCPLIB, __FUNCTION__);

if (pfnBSWAP)
   return pfnBSWAP( a);
else
   return a;
}

// --------------------------------------------------------------------------

typedef unsigned long _System FNLSWAP( unsigned long a);
typedef FNLSWAP *PFNLSWAP;

unsigned long _System lswap( unsigned long a)
{
static   PFNLSWAP       pfnLSWAP  = NULL;

if (!pfnLSWAP)
   pfnLSWAP = (PFNLSWAP) _loadFunc( pszNameTCPLIB, __FUNCTION__);

if (pfnLSWAP)
   return pfnLSWAP( a);
else
   return a;
}

// --------------------------------------------------------------------------

typedef struct hostent * _System FNGETHOSTBYNAME(  char *);
typedef FNGETHOSTBYNAME *PFNGETHOSTBYNAME;

struct hostent * _System gethostbyname( char * name)
{
static   PFNGETHOSTBYNAME pfnGETHOSTBYNAME = NULL;

if (!pfnGETHOSTBYNAME)
   pfnGETHOSTBYNAME = (PFNGETHOSTBYNAME) _loadFunc( pszNameTCPLIB, __FUNCTION__);

if (pfnGETHOSTBYNAME)
   return pfnGETHOSTBYNAME( name);
else
   return NULL;
}

