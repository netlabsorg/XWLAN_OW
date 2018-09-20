/****************************** Module Header *******************************
*
* Module Name: tcphosts.c
*
* Wireless LAN TCP/IP hosts API module
*
* Copyright (c) WLan Project 2003-2008
*
* $Id: tcphosts.c,v 1.6 2009-08-14 19:10:34 cla Exp $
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

#define COMPILE_PRINTDEBUG_MODIFICATIONS 0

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
#include <tcpcfg.h>
#include <tcpcfg.ih>

// --------------------------------------------------------------------------

APIRET TcpCfgAddHost( PSZ pszNewHostname, ULONG ulAddress)
{
         APIRET         rc = NO_ERROR;
         BOOL           fLineFound = FALSE;
         BOOL           fModified = FALSE;

         CHAR           szHostsFile[ _MAX_PATH];
         CHAR           szNewLine[ CCHMAXPATH];
         ULONG          ulNewLineLen;

         PSZ            pszHostList = NULL;
         ULONG          ulHostListLen = 0;

         PSZ            pszLine;
         PSZ            pszEol;
         ULONG          ulLineLen;
         PSZ            pszNextLine;
         CHAR           chBefore;
         CHAR           chAfter;
         PSZ            pszHostnamePos;
         PSZ            pszCommentPos;
         PSZ            pszFirstEol;
         ULONG          ulNewHostnameLen;

TRC_FUNCENTER;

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

   // determine IP label and the line to be included
   sprintf( szNewLine, "%s %s", TcpCfgGetItemLabel( ulAddress), pszNewHostname);
   ulNewLineLen = strlen( szNewLine);

   // get hosts file
   rc = _getTcpIpConfigFile( TCPCFG_CONFIG_HOSTS, szHostsFile, sizeof( szHostsFile));
   if (rc != NO_ERROR)
      break;

   // read file contents
   rc = WtkReadFile( szHostsFile, &pszHostList, &ulHostListLen);
   if ((rc != NO_ERROR) &&
       (rc != ERROR_OPEN_FAILED))
      break;

   // check for the hostname first
   // process current list
   if (pszHostList)
      {

      pszFirstEol = strchr( pszHostList, '\n');
      pszHostnamePos = pszHostList;
      pszHostnamePos = strstr( pszHostnamePos, pszNewHostname);
      ulNewHostnameLen = strlen( pszNewHostname);
      while (pszHostnamePos)
         {

         // find begin of line
         if (pszHostnamePos < pszFirstEol)
            pszLine = pszHostList;
         else
            {
            pszLine = pszHostnamePos;
            while (*pszLine != '\n') {pszLine--;}
            pszLine++;
            }

         // find end of line
         pszEol = strchr( pszLine, '\n');

         // find comment in line
         pszCommentPos = strchr( pszLine, '#');
         if ((pszCommentPos) && (pszCommentPos > pszEol))
            pszCommentPos = NULL;

         // check if this line needs to be eliminated
         do
            {
            // hostname may not come after the comment
            if ((pszCommentPos) && (pszCommentPos < pszHostnamePos))
               break;

            // check if its not a part of another name
            chBefore = *(pszHostnamePos - 1);
            chAfter  = *(pszHostnamePos + ulNewHostnameLen);
            if (!isspace( chBefore))
               break;
            if ((chAfter) && (!isspace( chAfter)))
               break;

            // if it matches the required line, don't eliminate it
            if (!fLineFound)
               {
               ulLineLen = pszEol - pszLine - 1;
               if ((ulNewLineLen == ulLineLen) &&
                   (!strncmp( pszLine, szNewLine, ulLineLen)))
                  {
#if COMPILE_PRINTDEBUG_MODIFICATIONS
                  PmPrintf( "> searched line found: %s\n", szNewLine);
#endif
                  fLineFound = TRUE;
                  break;
                  }

               } // if (!fLineFound)


#if COMPILE_PRINTDEBUG_MODIFICATIONS
            {
            PSZ p = pszLine;
            PmPrintf( "> eliminate line :");
            while (p < pszEol) {PmPrintf( "%c", *p); p++;};
            PmPrintf("\n");
            }
#endif

            // eliminate this line
            if (pszEol)
               strcpy( pszLine, pszEol + 1);
            else
               // cut of last line
               *pszLine = 0;

            // changes need to be saved
            fModified = TRUE;

            } while (FALSE);

         // next line
         pszHostnamePos = (pszEol) ? strstr( pszEol, pszNewHostname) : NULL;
         }

      } // if (pszHostList)

   // save changes
   if (fModified)
      {
#if COMPILE_PRINTDEBUG_MODIFICATIONS
      PmPrintf( "> write modifications\n");
#endif
      rc = WtkWriteFile( szHostsFile, pszHostList, strlen( pszHostList), FALSE);
      }

   if (!fLineFound)
      {
#if COMPILE_PRINTDEBUG_MODIFICATIONS
      PmPrintf( "> adding req. line: %s\n", szNewLine);
#endif
      strcat( szNewLine, "\r\n");
      rc = WtkWriteFile( szHostsFile, szNewLine, strlen( szNewLine), TRUE);
      }

   } while (FALSE);

// cleanup
if (pszHostList) free( pszHostList);
TRC_FUNCEXITRC;
return rc;
}

