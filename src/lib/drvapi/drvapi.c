/****************************** Module Header *******************************
*
* Module Name: drvapi.c
*
* Wireless LAN driver API library dummy main module
*
* Copyright (c) WLan Project 2003
*
* $Id: drvapi.c,v 1.3 2008-03-29 23:41:16 cla Exp $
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

#include "drvaccess.h"
#include "drvtcp.h"


// --------------------------------------------------------------------------

static VOID _printfTimestamp( PSZ pszMessage)
{

#ifdef DEBUG
         PPIB           ppib;
         PTIB           ptib;
         DATETIME       dt;
static   PSZ            pszTimeStampMask = "(0x%08x:%u) %s %02u.%02u.%02u,%02u\n";

if (!pszMessage)
   pszMessage = "";

DosGetInfoBlocks( &ptib, &ppib);
DosGetDateTime( &dt);
printf( pszTimeStampMask, ppib->pib_ulpid, ptib->tib_ordinal,
        pszMessage, dt.hours, dt.minutes, dt.seconds, dt.hundredths);
#endif
return;
}

// --------------------------------------------------------------------------

APIRET WLanDriverInitialize( VOID)

{
         APIRET         rc = NO_ERROR;

// _printfTimestamp( __FUNCTION__ " >>>" );

do
   {
   rc = WLanIpApiInitialize();
   if (rc != NO_ERROR)
      break;

   rc = WLanDriverAccessInitialize();
   if (rc != NO_ERROR)
      break;
   } while (FALSE);


// _printfTimestamp( __FUNCTION__ " <<<" );
return rc;
}

// --------------------------------------------------------------------------

APIRET WLanDriverTerminate( VOID)

{
WLanIpApiTerminate();
WLanDriverAccessTerminate();
return NO_ERROR;
}

