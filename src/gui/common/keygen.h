/****************************** Module Header *******************************
*
* Module Name: keygen.h
*
* Wireless LAN Monitor GUI library key generator main module header
*
* Copyright (c) WLan Project 2003
*
* $Id: keygen.h,v 1.2 2004-11-04 20:22:40 cla Exp $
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

#ifndef KEYGEN_H
#define KEYGEN_H

typedef struct _KEYGEN {
         ULONG          ulKeyCount;
         ULONG          ulKeyLen;
         ULONG          ulKeyGenerator;
         PVOID          pvData;
} KEYGEN, *PKEYGEN;

/* prototypes */
APIRET KeyGenDialog( HWND hwndOwner, HWND hwndParent, HMODULE hmodResource,
                     HPOINTER hptrSysIcon, PKEYGEN ppkg);

#endif // KEYGEN_H

