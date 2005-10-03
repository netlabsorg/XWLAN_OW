/****************************** Module Header *******************************
*
* Module Name: init.h
*
* Wireless LAN Monitor GUI library initialization data module header
*
* Copyright (c) WLan Project 2003
*
* $Id: init.h,v 1.7 2005-10-03 12:33:35 cla Exp $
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

#ifndef INIT_H
#define INIT_H

#define a INI_APPNAME

/* access macros for to read and write INIT data */
#define READINITDATA(k,d)            ReadInitData( a, k, &d, sizeof( d))
#define READINITDATAV(k,d)           ReadInitDataV( a, k, &d, sizeof( d))
#define READINITDATAP(k,p,s)         ReadInitData( a, k, p, s)
#define READINITDATAPV(k,p,s)        ReadInitDataV( a, k, p, s)
#define READINITVALUE(k,d)           ReadInitValue( a, k, &d, sizeof( d))
#define READINITVALUEP(k,p,s)        ReadInitValue( a, k, p, s)
#define READINITSTRING(k,d)          ReadInitString( a, k, (PVOID)&d, sizeof( d))
#define READINDEXEDINITDATA(k,i,d)   ReadIndexedInitData( a, k, i, &d, sizeof( d))

#define WRITEINITDATA(k,d)           WriteInitData( a, k, &d, sizeof( d))
#define WRITEINITDATAP(k,p,s)        WriteInitData( a, k, p, s)
#define WRITEINITVALUE(k,d)          WriteInitValue( a, k, &d, sizeof( d))
#define WRITEINITVALUEP(k,p,s)       WriteInitValue( a, k, p, s)
#define WRITEINITSTRING(k,d)         WriteInitString( a, k, d)
#define WRITEINDEXEDINITDATA(k,i,d)  WriteIndexedInitData( a, k, i, &d, sizeof( d))

#define DELETEINITDATA(k,d)          DeleteInitData( a, k)
#define DELETEINDEXEDINITDATA(k,i,d) DeleteIndexedInitData( a, k, i)
#define DELETEINITAPP()              DeleteInitApp( a)

#define READEXTINITDATA(h,k,d)       ReadExtInitData( h, a, k, &d, sizeof( d), TRUE)
#define READEXTINITDATAP(h,k,p,s)    ReadExtInitData( h, a, k, p, s, FALSE)
#define WRITEEXTINITDATA(h,k,d)      WriteExtInitData( h, a, k, &d, sizeof( d))

#define IMPORTINITDATA(h,k,d)        ((READEXTINITDATA(h,k,d)) ? WRITEINITDATA(k,d) : TRUE)
#define EXPORTINITDATA(h,k,d)        ((READINITDATA(k,d)) ? WRITEEXTINITDATA(h,k,d) : TRUE)

#define IMPORTINDEXEDINITDATA(h,k,i,d) ((READEXTINITDATA(h,k,d)) ? WRITEINDEXEDINITDATA(k,i,d) : TRUE)
#define EXPORTINDEXEDINITDATA(h,k,i,d) ((READINDEXEDINITDATA(k,i,d)) ? WRITEEXTINITDATA(h,k,d) : TRUE)

#define INITDATASIZE(k)              QueryInitDataSize( a,k)
#define EXTINITDATASIZE(h,k)         QueryExtInitDataSize( h,a,k)

/* prototypes */
BOOL ReadInitData( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL ReadInitDataV( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL ReadInitValue( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL ReadInitString( PSZ pszApp, PSZ pszKey, PSZ pszString, ULONG ulBuflen);
BOOL ReadIndexedInitData( PSZ pszApp, PSZ pszKey, ULONG ulIndex,
                          PVOID pvData, ULONG ulBuflen);
BOOL WriteInitData( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL WriteInitValue( PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL WriteInitString( PSZ pszApp, PSZ pszKey, PSZ pszString);
BOOL WriteIndexedInitData( PSZ pszApp, PSZ pszKey, ULONG ulIndex,
                           PVOID pvData, ULONG ulBuflen);

ULONG QueryInitDataSize( PSZ pszApp, PSZ pszKey);

BOOL DeleteInitData( PSZ pszApp, PSZ pszKey);
BOOL DeleteIndexedInitData( PSZ pszApp, PSZ pszKey, ULONG ulIndex);
BOOL DeleteInitApp( PSZ pszApp);


BOOL ReadExtInitData( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen, BOOL fCheckSize);
BOOL ReadExtInitValue( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL WriteExtInitData( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL WriteExtInitValue( HINI hini, PSZ pszApp, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
ULONG QueryExtInitDataSize( HINI hini, PSZ pszApp, PSZ pszKey);

#endif // INIT_H

