/*
	History:
	--------
	20170820 AB 		trace definitions for pmprintf untility
	20180923 AB			merged some stuff from wpa_supplicant/wpa_debug.c and adopted to xwlan
	20181021 AB			added #define ABTRACE_INCLUDED
	20181117 AB			fixed xPmP... prototypes
*/

#ifndef ABTRACE_INCLUDED
	#define ABTRACE_INCLUDED

	#if defined  (__DEBUG_PMPRINTF__) || (PMPRINTF) || (__PMPRINTF__) || (_PMPRINTF_)
		#ifndef _PMPRINTF_
			#define  _PMPRINTF_
		#endif
	
		#include <stdarg.h>
		#include <stdio.h>
		#include <stdlib.h>
	
		#include "pmprintf.h"
		#include <STDARG.H>
	
		#if defined( __WATCOMC__ ) || (__GNUC__)
	// compilers which support VA_ARGS
			#define TRACEF( ... )   PmpfF ( ( __VA_ARGS__ ) )        // doesn't work for VAC3.65 and ICCv4
			#define TRACE( ... )    Pmpf  ( ( __VA_ARGS__ ) )        // doesn't work for VAC3.65 and ICCv4
		#else
	// old compilers withoug VA_ARGS support (__IBM_CPP__) ...
			#define TRACE(text)                                             PmpfF((text))
			#define TRACE1(text, param1)                                    PmpfF((text, param1))
			#define TRACE2(text, param1, param2)                            PmpfF((text, param1, param2))
			#define TRACE3(text, param1, param2, param3)                    PmpfF((text, param1, param2, param3))
			#define TRACE4(text, param1, param2, param3, param4)            PmpfF((text, param1, param2, param3, param4))
			#define TRACE5(text, param1, param2, param3, param4, param5)    PmpfF((text, param1, param2, param3, param4, param5))
		#endif  // VA_ARGS
	
	#else // no PMPRINTF debugging
		#if defined( __WATCOMC__ ) || (__GNUC__)
	// compilers which support VA_ARGS
			#define TRACEF( ... )
			#define TRACE( ... )
		#else
	// old compilers withoug VA_ARGS support (__IBM_CPP__) ...
			#define TRACE(text)
			#define TRACE1(text, param1)
			#define TRACE2(text, param1, param2)
			#define TRACE3(text, param1, param2, param3)
			#define TRACE4(text, param1, param2, param3, param4)
			#define TRACE5(text, param1, param2, param3, param4, param5)
		#endif  // VA_ARGS
	#endif  // __DEBUG_PMPRINTF__
	
	#ifdef _PMPRINTF_
		ULONG xPmPrintfVa( char *Format, va_list args);
		ULONG x_I_PmpfSetMacroHeader( char *Format, va_list args );
		int xPmPrintf( const char *Format, ... );
	#endif /* (__DEBUG_PMPRINTF__) || (PMPRINTF) || (__PMPRINTF__) || (_PMPRINTF_) */

#endif 	// ABTRACE_INCLUDED
