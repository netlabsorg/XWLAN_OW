/****************************** Module Header *******************************
*
* Module Name: dim.c
*
* Wireless LAN driver driver interface helper module
*
* Copyright (c) WLan Project 2003
*
* $Id: dim.c,v 1.1 2005-09-24 21:04:20 cla Exp $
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

#pragma strings(readonly)

#define INCL_DOS
#define INCL_ERRORS
#include <os2.h>

// C library headers
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INCL_WTK
#include <wtk.h>

#include <dim.ih>
#include <macros.h>

static  ULONG aulFrequencies[] = { 2412000,  /* 01 */
                                   2417000,  /* 02 */
                                   2422000,  /* 03 */
                                   2427000,  /* 04 */
                                   2432000,  /* 05 */
                                   2437000,  /* 06 */
                                   2442000,  /* 07 */
                                   2447000,  /* 08 */
                                   2452000,  /* 09 */
                                   2457000,  /* 10 */
                                   2462000,  /* 11 */
                                   2467000,  /* 12 */
                                   2472000}; /* 13 */

#define MAX_FREQUENCIES (sizeof( aulFrequencies) / sizeof( ULONG))

// --------------------------------------------------------------------------

ULONG DimHlpGetChannel( ULONG ulFrequency)
{
         ULONG          ulChannel = 0;
         ULONG          i;

for (i = 0; i < MAX_FREQUENCIES; i++)
   {
   if (ulFrequency == aulFrequencies[ i])
      {
      ulChannel = i + 1;
      break;
      }
   }

return ulChannel;
}

