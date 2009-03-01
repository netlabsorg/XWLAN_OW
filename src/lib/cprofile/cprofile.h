/****************************** Module Header *******************************
*
* Module Name: cprofile.h
*
* Wireless LAN code proviling library top level include file
*
* Copyright (c) WLan Project 2003
*
* $Id: cprofile.h,v 1.1 2009-03-01 19:58:19 cla Exp $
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

#ifndef CPROFILE_H
#define CPROFILE_H

#include <stdarg.h>

#ifdef DEBUG_CODEPROFILE

#ifdef CPRF_STEM
#define CPRF__SETSTEM CPrfSetOutputStem(CPRF_STEM)
#else
#define CPRF__SETSTEM
#endif

#define CPRF_FUNCENTER    {CPRF__SETSTEM;CPrfWriteLine( __FILE__,  __LINE__, __FUNCTION__, "->"); CPrfModifyIndent( 1);}
#define CPRF_FUNCEXIT     {CPRF__SETSTEM;CPrfModifyIndent( -1);CPrfWriteLine( __FILE__,  __LINE__, __FUNCTION__, "<-");}
#define CPRF_FUNCEXITRC   {CPRF__SETSTEM;CPrfModifyIndent( -1);CPrfWriteLine( __FILE__,  __LINE__, __FUNCTION__, "<- rc=%u/0x%p", rc, rc);}
#define CPRF_FUNCEXITBL   {CPRF__SETSTEM;CPrfModifyIndent( -1);CPrfWriteLine( __FILE__,  __LINE__, __FUNCTION__, "<- result=%u", fResult);}

#else

#define CPRF_FUNCENTER
#define CPRF_FUNCEXIT
#define CPRF_FUNCEXITRC
#define CPRF_FUNCEXITBL

#endif

/* define maximum logbuffer */
#define CPRF_MAXBUF 512

/* output flags */
/* NOTE: CPROFILE_FLAGS_LINENO is ignored if CPROFILE_FLAGS_FILE not set */
#define CPROFILE_FLAGS_FILE     0x0001
#define CPROFILE_FLAGS_LINENO   0x0002
#define CPROFILE_FLAGS_FUNCTION 0x0004
#define CPROFILE_FLAGS_INDENT   0x8000

#define CPROFILE_FLAGS_DEFAULT  (CPROFILE_FLAGS_FILE | CPROFILE_FLAGS_LINENO | \
                                 CPROFILE_FLAGS_FUNCTION | CPROFILE_FLAGS_INDENT)

/* prototypes */
VOID CPrfSetOutputFlags( ULONG ulNewOutputFlags);
ULONG CPrfGetOutputFlags( VOID);
VOID CPrfSetOutputStem( PSZ pszNewStem);
VOID CPrfModifyIndent( LONG lIndentModify);
APIRET CPrfWriteLine( PSZ pszFileName, ULONG ulLineNo,
                      PSZ pszFunctionName, PSZ pszLine, ...);
APIRET CPrfWriteLineV( PSZ pszFileName, ULONG ulLineNo,
                       PSZ pszFunctionName, PSZ pszLine, va_list arg_ptr);

#endif // CPROFILE_H

