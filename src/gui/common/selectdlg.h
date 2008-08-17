/****************************** Module Header *******************************
*
* Module Name: selectdlg.h
*
* Wireless LAN Monitor GUI library select dialog module header
*
* Copyright (c) WLan Project 2003
*
* $Id: selectdlg.h,v 1.6 2008-08-17 21:35:39 cla Exp $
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
         CHAR           szProfileName[ PROFILE_NAME_MAXLEN + 1];
         ULONG          ulGlobalCapabilities;
         BOOL           fMultipleNetworks;
         BOOL           fCurrentProfileChanged;
         BOOL           fTcpCfgChanged;
         PSZ            pszHelpLibrary;
         PSZ            pszInfLibrary;
         CHAR           szProfilePath[ _MAX_PATH];
         BOOL           fDHCPClientCfgActive;
} SELECTDLGDATA, *PSELECTDLGDATA;

ULONG LaunchSelectDialog( HWND hwndOwner, PSELECTDLGDATA psdd);

#endif // SELECTDLG_H

