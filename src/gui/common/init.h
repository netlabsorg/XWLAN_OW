/****************************** Module Header *******************************
*
* Module Name: init.h
*
* Wireless LAN Monitor GUI library initialization data module header
*
* Copyright (c) WLan Project 2003
*
* $Id: init.h,v 1.2 2004-07-11 13:53:37 cla Exp $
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

/* access macros for to read and write INIT data */
#define READINITDATA(k,d)            ReadInitData( k, &d, sizeof( d))
#define READINITSTRING(k,d)          ReadInitString(k, (PVOID)&d, sizeof( d))
#define READINDEXEDINITDATA(k,i,d)   ReadIndexedInitData( k, i, &d, sizeof( d))

#define WRITEINITDATA(k,d)           WriteInitData( k, &d, sizeof( d))
#define WRITEINITSTRING(k,d)         WriteInitString( k, d)
#define WRITEINDEXEDINITDATA(k,i,d)  WriteIndexedInitData( k, i, &d, sizeof( d))

#define DELETEINITDATA(k,d)          DeleteInitData( k)
#define DELETEINDEXEDINITDATA(k,i,d) DeleteIndexedInitData( k, i)

#define READEXTINITDATA(h,k,d)       ReadExtInitData( h, k, &d, sizeof( d))
#define WRITEEXTINITDATA(h,k,d)      WriteExtInitData( h, k, &d, sizeof( d))

#define IMPORTINITDATA(h,k,d)        ((READEXTINITDATA(h,k,d)) ? WRITEINITDATA(k,d) : TRUE)
#define EXPORTINITDATA(h,k,d)        ((READINITDATA(k,d)) ? WRITEEXTINITDATA(h,k,d) : TRUE)

#define IMPORTINDEXEDINITDATA(h,k,i,d) ((READEXTINITDATA(h,k,d)) ? WRITEINDEXEDINITDATA(k,i,d) : TRUE)
#define EXPORTINDEXEDINITDATA(h,k,i,d) ((READINDEXEDINITDATA(k,i,d)) ? WRITEEXTINITDATA(h,k,d) : TRUE)

#define INITDATASIZE(k)              QueryInitDataSize( k)

/* prototypes */
BOOL ReadInitData( PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL ReadInitString( PSZ pszKey, PSZ pszString, ULONG ulBuflen);
BOOL ReadIndexedInitData( PSZ pszKey, ULONG ulIndex,
                          PVOID pvData, ULONG ulBuflen);
BOOL WriteInitData( PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL WriteInitString( PSZ pszKey, PSZ pszString);
BOOL WriteIndexedInitData( PSZ pszKey, ULONG ulIndex,
                           PVOID pvData, ULONG ulBuflen);

BOOL QueryInitDataSize( PSZ pszKey);

BOOL DeleteInitData( PSZ pszKey);
BOOL DeleteIndexedInitData( PSZ pszKey, ULONG ulIndex);


BOOL ReadExtInitData( HINI hini, PSZ pszKey, PVOID pvData, ULONG ulBuflen);
BOOL WriteExtInitData( HINI hini, PSZ pszKey, PVOID pvData, ULONG ulBuflen);

#endif // INIT_H

