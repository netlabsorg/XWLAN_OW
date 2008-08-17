/****************************** Module Header *******************************
*
* Module Name: profiledlg.h
*
* Wireless LAN Monitor GUI library profile dialog module header
*
* Copyright (c) WLan Project 2003
*
* $Id: profiledlg.h,v 1.7 2008-08-17 21:35:38 cla Exp $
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

#ifndef PROFILEDLG_H
#define PROFILEDLG_H

#include <profile.h>

typedef struct _PROFILEDLGDATA {
         HPOINTER       hptrSysIcon;
         HMODULE        hmodResource;
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         ULONG          ulGlobalCapabilities;
         BOOL           fMultipleNetworks;
         BOOL           fChanged;
         BOOL           fTcpCfgChanged;
         PSZ            pszHelpLibrary;
         PSZ            pszInfLibrary;
         PROFILEDATA    pd;
         BOOL           fDHCPClientCfgActive;
         PSZ            pszTitleUnnamed;
} PROFILEDLGDATA, *PPROFILEDLGDATA;

ULONG LaunchProfileNotebook( HWND hwndOwner, PPROFILEDLGDATA ppdd, ULONG ulAction);
#define PROFILE_ACTION_EDIT 0x0000
#define PROFILE_ACTION_COPY 0x0001

#endif // PROFILEDLG_H

