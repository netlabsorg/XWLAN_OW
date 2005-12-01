/****************************** Module Header *******************************
*
* Module Name: script.h
*
* Wireless LAN Monitor GUI library script module header
*
* Copyright (c) WLan Project 2003
*
* $Id: script.h,v 1.6 2005-12-01 22:00:27 cla Exp $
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

#ifndef SCRIPT_H
#define SCRIPT_H

#define SCRIPT_ACTION_CONNECT    0
#define SCRIPT_ACTION_DISCONNECT 1

// pszVars (opt.) point to CR delimited vars

APIRET ExecuteScript( PSZ pszScriptPath, PTID ptid, ULONG ulAction, PSZ pszEnvVars);
APIRET QueryScriptName(  PSZ pszScriptPath, PSZ pszBuffer, ULONG ulBuflen);
APIRET QueryScriptLogName(  PSZ pszScriptPath, PSZ pszBuffer, ULONG ulBuflen);

APIRET EditScript( PSZ pszScriptPath);
APIRET ViewScriptLog( PSZ pszScriptPath);


#endif // SCRIPT_H

