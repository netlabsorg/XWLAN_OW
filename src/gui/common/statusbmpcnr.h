/****************************** Module Header *******************************
*
* Module Name: statusbmpcnr.h
*
* Wireless LAN Monitor GUI library status bitmap container module header
*
* Copyright (c) WLan Project 2003
*
* $Id: statusbmpcnr.h,v 1.6 2005-01-26 21:47:33 cla Exp $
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

#ifndef STATUSBMPCNR_H
#define STATUSBMPCNR_H

ULONG LaunchStatusBitmapsDialog( HWND hwnd, HMODULE hmodResource, HPOINTER hptrSysIcon,
                                 PSTATUSBITMAPFILELIST psbflCurrent, PSZ pszNewResource,
                                 PSTATUSBITMAPFILELIST psbflNew);

BOOL StatusInitializeBitmapContainer( HWND hwnd, HMODULE hmodResource,
                                      ULONG ulCnrId,
                                      PSTATUSBITMAPFILELIST psbfl,
                                      PSZ pszNewResource);

MRESULT StatusDrawBitmapItem( HWND hwnd, MPARAM mp1, MPARAM mp2,
                              BOOL fDrawSelection);


#endif // STATUSBMPCNR_H

