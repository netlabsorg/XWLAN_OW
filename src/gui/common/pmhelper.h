/****************************** Module Header *******************************
*
* Module Name: pmhelper.h
*
* Wireless LAN Monitor GUI library PM helper module header
*
* Copyright (c) WLan Project 2003
*
* $Id: pmhelper.h,v 1.3 2005-05-15 19:05:51 cla Exp $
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

#ifndef PMHELPER_H
#define PMHELPER_H

/* prototypes */
BOOL PmhShowTasklistEntry( HWND hwndFrame, BOOL fShow);
BOOL PmhIsTasklistEntryVisible( HWND hwndFrame);
BOOL PmhDestroyTasklistEntry( HWND hwndFrame);

BOOL PmhToggleDialogBorder( HWND hwnd);
BOOL PmhKeepFrameOnScreen( HWND hwndFrame);
BOOL PmhWriteStringToWindow( HWND hwnd, ULONG ulFgColor, ULONG ulBgColor, PSZ pszString);
BOOL PmhSizeWindowToString( HWND hwnd, PSZ pszString);
BOOL PmhGetSwitchEntry( HWND hwnd, PSWENTRY pswEntry);

ULONG PmhGetStringDrawLen( HPS hps, PSZ pszString);

BOOL PmhRotateBitmap( HBITMAP hbmp, ULONG ulRotation);

#endif // PMHELPER_H

