/*****************Module Header *******************************
*
* Module Name: bubblehelp.h
*
* Wireless LAN Monitor GUI library bubble help module header
*
* Copyright (c) WLan Project 2003
*
* $Id: bubblehelp.h,v 1.1 2004-06-21 20:39:18 warped Exp $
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

#ifndef BUBBLEHELP_H
#define BUBBLEHELP_H

/* data structs */
typedef struct _BUBBLEHELPDATA {
  ULONG          cbSize;
  ULONG          flStyle;
  POINTL         ptlOffset;
  ULONG          ulFgColor;
  ULONG          ulBgColor;
  ULONG          ulBorderColor;
  CHAR           szFont[32];
  ULONG          ulTextXMargin;
  ULONG          ulTextYMargin;
  ULONG          ulStartTimeout;
  ULONG          ulStopTimeout;
  ULONG          flShadowStyle;
  ULONG          ulShadowColor;
  ULONG          ulShadowPattern;
  POINTL         ptlShadowOffset;

} BUBBLEHELPDATA, *PBUBBLEHELPDATA;

/* styles for BUBBLEHELPDATA.flStyle */
#define BHELP_STYLE_HLEFT         0x0001
#define BHELP_STYLE_HRIGHT        0x0002
#define BHELP_STYLE_HCENTER       0x0003

#define BHELP_STYLE_VTOP          0x0010
#define BHELP_STYLE_VBOTTOM       0x0020
#define BHELP_STYLE_VCENTER       0x0030

#define BHELP_STYLE_RGBCOLOR      0x8000

/* styles for BUBBLEHELPDATA.flShadowStyle */
#define BHSHADOW_STYLE_NONE       0x0000
#define BHSHADOW_STYLE_RECTL      0x0001

#define BHSHADOW_STYLE_RGBCOLOR   0x8000

/* control message to pass back a PSZ */
/* pointing to the bubble help text   */
/* NOT YET USED */
#define BHN_QUERYHELPTEXT         0x0001

/* prototypes */
BOOL InitializeBubbleHelp( HWND hwnd, PBUBBLEHELPDATA pbhd, PHWND phwndBubbleHelp);
BOOL TerminateBubbleHelp( HWND hwndBubbleHelp);
BOOL ActivateBubbleHelp( HWND hwndBubbleHelp);
BOOL DeactivateBubbleHelp( HWND hwndBubbleHelp);
BOOL UpdateBubbleHelp( HWND hwndBubbleHelp, PSZ pszText);

#endif // BUBBLEHELP_H

