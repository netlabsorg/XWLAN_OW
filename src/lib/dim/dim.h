/****************************** Module Header *******************************
*
* Module Name: dim.h
*
* Wireless LAN driver interface module header
*
* Copyright (c) WLan Project 2003
*
* $Id: dim.h,v 1.7 2005-10-23 16:38:03 cla Exp $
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

#ifndef DIM_H
#define DIM_H

#include <drvaccess.h>

#define DIM_MODULEVERSION 0x1001

#define DIM_MODULEID_GENPRISM 0x1000
#define DIM_MODULEID_GENMAC   0x1001

/* prototypes */
APIRET APIENTRY DimVerifyVersion( ULONG ulVersion);
ULONG APIENTRY DimQueryModuleIdentifier( VOID);

BOOL APIENTRY DimIsDriverSupported( PSZ pszDriverName);
APIRET APIENTRY DimQueryAvailableDrivers( PDRIVERLIST pdl, PULONG pulDriverCount);
APIRET APIENTRY DimQueryDriverTitle( PSZ pszDriverName, PSZ pszBuffer, ULONG ulBuflen);

HFILE APIENTRY DimOpenDriver( PSZ pszDriverName);
APIRET APIENTRY DimGetDriverInfo( HFILE hfileDriver, PDRIVERREVDATA pdrd);
APIRET APIENTRY DimGetSSIDInfo( HFILE hfileDriver, PSSIDDATA psd);
APIRET APIENTRY DimGetSNRInfo( HFILE hfileDriver, PSIGNALDATA psd);
APIRET APIENTRY DimSetupConnection( HFILE hfileDriver, PCONNECTIONDATA pcd, PENCRYPTIONDATA ped);
APIRET APIENTRY DimEnableRadio( HFILE hfileDriver, BOOL fEnable);
APIRET APIENTRY DimQueryIpInterface( HFILE hfileDriver, PULONG pulInterface);
APIRET APIENTRY DimCloseDriver( HFILE hfileDriver);
APIRET APIENTRY DimScan( HFILE hfileDriver, PSCANINFOLIST psil, PULONG pulInfoCount);


#endif // DIM_H

