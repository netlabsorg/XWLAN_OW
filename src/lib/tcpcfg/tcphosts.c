/****************************** Module Header *******************************
*
* Module Name: tcphosts.c
*
* Wireless LAN TCP/IP hosts API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcphosts.c,v 1.2 2008-04-12 00:20:07 cla Exp $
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

APIRET TcpCfgAddHost( PSZ pszNewHostname, ULONG ulAddress)
{
         APIRET         rc = NO_ERROR;
         CHAR           szNewHostLabel[ 16];
         CHAR           szHostsFile[ _MAX_PATH];

         PSZ            pszHostList = NULL;
         ULONG          ulHostListLen = 0;
         PSZ            pszNewHostList = NULL;
         ULONG          ulNewHostListLen;

         PSZ            pszLine;
         PSZ            pszEol;
         PSZ            pszTarget;
         PSZ            pszLabel;
         PSZ            pszHostname;
         CHAR           chBefore;
         CHAR           chAfter;

do
   {
   // check parms
   if ((!pszNewHostname)  ||
       (!*pszNewHostname) ||
       (!ulAddress))
      {
      rc = ERROR_INVALID_PARAMETER;
      break;
      }

   // determine IP label
   strcpy( szNewHostLabel, TcpCfgGetItemLabel( ulAddress));

   // get hosts file
   rc = _getTcpIpConfigFile( TCPCFG_CONFIG_HOSTS, szHostsFile, sizeof( szHostsFile));
   if (rc != NO_ERROR)
      break;

   // read file contents
   rc = WtkReadFile( szHostsFile, &pszHostList, &ulHostListLen);
   if ((rc != NO_ERROR) &&
       (rc != ERROR_OPEN_FAILED))
      break;

   // get memory for new list
   ulNewHostListLen = ulHostListLen + 64;
   pszNewHostList = malloc( ulNewHostListLen);
   if (!ulNewHostListLen)
      {
      rc = ERROR_NOT_ENOUGH_MEMORY;
      break;
      }
   memset( pszNewHostList, 0, ulNewHostListLen);
   pszTarget = pszNewHostList;

   // process current list
   if (pszHostList)
      {
      // take out all CRs
      pszLine = strchr( pszHostList, '\r');
      while (pszLine)
         {
         strcpy( pszLine, pszLine + 1);
         pszLine = strchr( pszHostList, '\r');
         }

      // loop all entries
      pszLine   = pszHostList;
      pszEol    = strchr( pszLine, '\n');
      *pszEol   = 0;
      while (pszLine)
         {
         do
            {
            // filter line if label of new host is contained
            pszLabel = strstr( pszLine, szNewHostLabel);
            if (pszLabel)
               {
               // check trailing char
               // - must not be zero and must be whitespace
               chAfter = *(pszLabel + strlen( szNewHostLabel));
               if ((chAfter) && (isspace( chAfter)))
                  {
                  // ignore original line
                  pszLine = NULL;
                  break;
                  }
               }
   
            // filter line if name of new host is contained
            pszHostname = strstr( pszLine, pszNewHostname);
            if (pszHostname)
               {
               // check leading and trailing char
               // - leading char must be whitespace
               // - trailing char must either be zero or whitespace
               chBefore = *(pszHostname - 1);
               chAfter = *(pszHostname + strlen( pszNewHostname));
               if ((isspace( chBefore)) &&
                   ((!chAfter) || (isspace( chAfter))))
                  {
                  // ignore original line
                  pszLine = NULL;
                  break;
                  }
               }
   
            } while (FALSE);
   
         // copy over line if not ignored
         if (pszLine)
            sprintf( pszTarget, "%s\r\n", pszLine);
   
         // adjust ptr
         pszTarget += strlen( pszTarget);
   
         // next line
         pszLine = pszEol + 1;
         if (*pszLine)
            {
            pszEol  = strchr( pszLine, '\n');
            *pszEol = 0;
            }
         else
            break;
         }
      } // if (pszHostList)

   // add the line for our host
   sprintf( pszTarget, "%s %s\r\n", szNewHostLabel, pszNewHostname);

   // overwrite the host file
   rc = WtkWriteFile( szHostsFile, pszNewHostList, strlen( pszNewHostList), FALSE);

   } while (FALSE);

// cleanup
if (pszHostList) free( pszHostList);
if (pszNewHostList) free( pszNewHostList);
return rc;
}

