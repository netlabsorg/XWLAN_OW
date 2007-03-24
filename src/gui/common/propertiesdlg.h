/****************************** Module Header *******************************
*
* Module Name: propertiesdlg.h
*
* Wireless LAN Monitor GUI library properties dialog module header
*
* Copyright (c) WLan Project 2003
*
* $Id: propertiesdlg.h,v 1.6 2007-03-24 00:38:02 cla Exp $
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

#ifndef PROPERTIESDLG_H
#define PROPERTIESDLG_H

#include <profile.h>
#include <client.h>

typedef struct _PROPERTIESDLGDATA {
         HPOINTER       hptrSysIcon;
         HMODULE        hmodResource;
         HWND           hwndNotebook;
         PSZ            pszHelpLibrary;
         PSZ            pszInfLibrary;
         BOOL           fTcpCfgChanged;
         BOOL           fBitmapsChanged;
         BOOL           fWpaSupported;

         BOOL           fDriverChanged;
         CHAR           szNewDriverName[ 20];
         ULONG          ulItemDriver;

         PDRIVERLIST    pdl;
         PROPERTIESDATA pd;
         PCLIENTDATA    pcd;

         STATUSBITMAPFILELIST sbflOrg;

} PROPERTIESDLGDATA, *PPROPERTIESDLGDATA;

ULONG LaunchPropertiesNotebook( HWND hwndOwner, PPROPERTIESDLGDATA psdd);

#endif // PROPERTIESDLG_H

