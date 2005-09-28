/****************************** Module Header *******************************
*
* Module Name: dim.c
*
* Wireless LAN driver driver interface helper module
*
* Copyright (c) WLan Project 2003
*
* $Id: dim.c,v 1.2 2005-09-28 20:33:00 cla Exp $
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

typedef struct _CHANNEL {
   ULONG   ulChannel;
   ULONG   ulFrequency;
} CHANNEL, *PCHANNEL;

static   CHANNEL        achnList[] = {{  1, 2412000}, // 2.4 Ghz band
                                      {  2, 2417000},
                                      {  3, 2422000},
                                      {  4, 2427000},
                                      {  5, 2432000},
                                      {  6, 2437000},
                                      {  7, 2442000},
                                      {  8, 2447000},
                                      {  9, 2452000},
                                      { 10, 2457000},
                                      { 11, 2462000},
                                      { 12, 2467000},
                                      { 13, 2472000},
                                      { 34, 5170000}, // 5 Ghz band
                                      { 36, 5180000}, 
                                      { 38, 5190000}, 
                                      { 40, 5200000}, 
                                      { 42, 5210000}, 
                                      { 44, 5220000}, 
                                      { 46, 5230000}, 
                                      { 48, 5240000}, 
                                      { 52, 5260000}, 
                                      { 56, 5280000}, 
                                      { 60, 5300000}, 
                                      { 64, 5320000}, 
                                      {149, 5745000},
                                      {153, 5765000},
                                      {157, 5785000},
                                      {161, 5805000}};

#define MAX_FREQUENCIES (sizeof( achnList) / sizeof( CHANNEL))

// --------------------------------------------------------------------------

ULONG DimHlpGetChannel( ULONG ulFrequency)
{
         ULONG          ulChannel = 0;
         PCHANNEL       pchn;
         ULONG          i;

for (i = 0, pchn = achnList; i < MAX_FREQUENCIES; i++, pchn++)
   {
   if (ulFrequency == pchn->ulFrequency)
      {
      ulChannel = pchn->ulChannel;
      break;
      }
   }

return ulChannel;
}

