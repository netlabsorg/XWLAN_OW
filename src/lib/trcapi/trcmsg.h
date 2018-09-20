/****************************** Module Header *******************************
*
* Module Name: init.h
*
* Wireless LAN Monitor trace library debug message module header
*
* Copyright (c) WLan Project 2003
*
* $Id: trcmsg.h,v 1.4 2009-04-25 20:16:12 cla Exp $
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

#ifndef TRCMSG_H
#define TRCMSG_H

#ifdef TRC_STEM
#define TRC__SETSTEM TrcSetOutputStem(TRC_STEM)
#else
#define TRC__SETSTEM
#endif

#ifndef TRC_MSGTYPE
#define TRC_MSGTYPE -1
#endif

#define TRC_FUNC         {TRC__SETSTEM;TrcMsg( TRC_MSGTYPE, __FILE__,  __LINE__, __FUNCTION__, "***%s", " ");}
#define TRC_FUNCENTER    {TRC__SETSTEM;TrcMsg( TRC_MSGTYPE, __FILE__,  __LINE__, __FUNCTION__, "->%s", " "); TrcModifyIndent( 1);}
#define TRC_FUNCEXIT     {TRC__SETSTEM;TrcModifyIndent( -1);TrcMsg( TRC_MSGTYPE, __FILE__,  __LINE__, __FUNCTION__, "<-%s", " ");}
#define TRC_FUNCEXITRC   {TRC__SETSTEM;TrcModifyIndent( -1);TrcMsg( TRC_MSGTYPE, __FILE__,  __LINE__, __FUNCTION__, "<- rc=%u/0x%p", rc, rc);}
#define TRC_FUNCEXITBL   {TRC__SETSTEM;TrcModifyIndent( -1);TrcMsg( TRC_MSGTYPE, __FILE__,  __LINE__, __FUNCTION__, "<- result=%u", fResult);}
#define TRC_FUNCEXITHNDL {TRC__SETSTEM;TrcModifyIndent( -1);TrcMsg( TRC_MSGTYPE, __FILE__,  __LINE__, __FUNCTION__, "<- handle=%u", hResult);}

/* output flags */
/* NOTE: TRC_FLAGS_LINENO is ignored if TRC_FLAGS_FILE not set */
#define TRC_FLAGS_FILE     0x0001
#define TRC_FLAGS_LINENO   0x0002
#define TRC_FLAGS_FUNCTION 0x0004
#define TRC_FLAGS_INDENT   0x8000

#define TRC_FLAGS_DEFAULT  (TRC_FLAGS_FILE | TRC_FLAGS_LINENO | \
                            TRC_FLAGS_FUNCTION | TRC_FLAGS_INDENT)


#ifndef __stdarg_h
#include <stdarg.h>
#endif

/* define callback procedure for activation */
typedef BOOL FNTRCQUERYACTIVE( ULONG ulMsgType);
typedef FNTRCQUERYACTIVE *PFNTRCQUERYACTIVE;

/* prototypes */
VOID TrcInitialize( PFNTRCQUERYACTIVE pfnqa);
VOID TrcSetOutputFlags( ULONG ulNewOutputFlags);
ULONG TrcGetOutputFlags( VOID);
VOID TrcSetOutputStem( PSZ pszNewStem);
VOID TrcModifyIndent( LONG lIndentModify);
APIRET TrcMsgLine( ULONG ulMsgType, PSZ pszLine, ...);
APIRET TrcMsg( ULONG ulMsgType, PSZ pszFileName, ULONG ulLineNo,
               PSZ pszFunctionName, PSZ pszLine, ...);
APIRET TrcMsgV( ULONG ulMsgType, PSZ pszFileName, ULONG ulLineNo,
                PSZ pszFunctionName, PSZ pszLine, va_list arg_ptr);
BOOL TrcIsMsgTraceActive( ULONG ulMsgType);

#endif // TRCMSG_H

