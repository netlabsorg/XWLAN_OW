/****************************** Module Header *******************************
*
* Module Name: selectdlg.h
*
* Wireless LAN Monitor GUI library select dialog module header
*
* Copyright (c) WLan Project 2003
*
* $Id: selectdlg.h,v 1.1 2004-06-21 20:39:25 warped Exp $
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

#ifndef SELECTDLG_H
#define SELECTDLG_H

#include <profile.h>

typedef struct _SELECTDLGDATA {
         HPOINTER       hptrSysIcon;
         HMODULE        hmodResource;
         USHORT         usActiveProfileID;
         ULONG          ulSelectedProfileNo;
         BOOL           fCurrentProfileChanged;
         BOOL           fTcpCfgChanged;
         BOOL           afProfilePresent[ WLAN_KEY_COUNT];
         PSZ            pszHelpLibrary;
         PSZ            pszInfLibrary;
         CHAR           szProfilePath[ _MAX_PATH];
} SELECTDLGDATA, *PSELECTDLGDATA;

MRESULT EXPENTRY SelectDlgProc( HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2);

#endif // SELECTDLG_H

