/*
	20180609 Andreas Buchinger, check if pmprintf.dll is available on this system
	and if yes use it to output debug messages.
	
	History:
	--------
	20190923 AB			taken from wpa_supplicant/wpa_debug.c and adopted to xwlan
	
*/

#define INCL_DOSERRORS    /* DOS error values */
#define INCL_DOSMODULEMGR

#include <os2.h>
#include <errno.h>

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "abtrace.h"
#ifdef  _PMPRINTF_

static int xPmPrintfChecked 	= FALSE;
static int xPmPrintfAvail 		= FALSE;

APIRET xPmPrintfCheckAvail(void);

static ULONG /*_System*/ (* APIENTRY _PmPrintfVa)( char *Format, va_list args );
static ULONG /*_System*/ (* APIENTRY _I_PmpfSetMacroHeader)( char *Format, va_list args );
static ULONG /*_System*/ (* APIENTRY _PmPrintf)( char *Format, ... );


ULONG xPmPrintfVa( char *Format, va_list args)
	{
	APIRET  rc              = ERROR_INVALID_FUNCTION;				/* Return code                       */

	// now printf via pmprintf.dll if possible
	if ( xPmPrintfCheckAvail() == NO_ERROR)
		{
		rc = _PmPrintfVa(Format, args );
		}
	return rc;
	}


ULONG x_I_PmpfSetMacroHeader( char *Format, va_list args )
	{
	APIRET  rc              = ERROR_INVALID_FUNCTION;				/* Return code                       */

	// now printf via pmprintf.dll if possible
	if ( xPmPrintfCheckAvail() == NO_ERROR)
		{
		rc = _I_PmpfSetMacroHeader(Format, args );
		}
	return rc;
	}


int xPmPrintf( const char *Format, ... )
	{
  va_list  args;
	APIRET  rc              = ERROR_INVALID_FUNCTION;				/* Return code                       */

	// now printf via pmprintf.dll if possible
	if ( xPmPrintfCheckAvail() == NO_ERROR)
		{
    va_start(args, Format);
    rc = xPmPrintfVa((unsigned char *) Format, args);
    va_end(args);
		}
	return rc;
	}


APIRET xPmPrintfCheckAvail()
	{
	HMODULE hPmprintf;												/* Module handle                     */
	APIRET  rc              = NO_ERROR;				/* Return code                       */
	
	// check for pmprintf.dll only once
	if ( !xPmPrintfChecked )
		{
		PSZ      ModuleName     = "PMPRINTF.DLL";  	/* Name of module   */
		UCHAR    LoadError[256] = "";          			/* Area for Load failure information */
 		
		xPmPrintfChecked = TRUE;
		if ( DosQueryModuleHandle("PMPRINTF", &hPmprintf) != NO_ERROR ) {
			// printf("no PMPRINTF.DLL\n");
			}
		else
			{
			rc = DosLoadModule(LoadError,        			/* Failure information buffer */
									sizeof(LoadError),       			/* Size of buffer             */
									ModuleName,              			/* Module to load             */
									&hPmprintf);          				/* Module handle returned     */
			if (rc != NO_ERROR) /* printf("DosLoadModule error: return code = %ld\n", rc) */;
			else
				{
				// printf("Module %s loaded.\n", ModuleName);
	
				rc = DosQueryProcAddr(hPmprintf,								// Handle to module
//															10,											// ProcName specified
//															NULL,										// ProcName (not specified)
															0,												// ProcName specified
															"PmPrintfVa",							// ProcName (not specified)
															(PFN *)&_PmPrintfVa);			// Address returned
	
				rc |= DosQueryProcAddr(hPmprintf,								// Handle to module
//															9,											// ProcName specified
//															NULL,										// ProcName (not specified)
															0,												// ProcName specified
															"I_PmpfSetMacroHeader",		// ProcName (not specified)
															(PFN *)&_I_PmpfSetMacroHeader);			// Address returned
	
				rc |= DosQueryProcAddr(hPmprintf,								// Handle to module
//															7,											// ProcName specified
//															NULL,										// ProcName (not specified)
															0,												// ProcName specified
															"PmPrintf",								// ProcName (not specified)
															(PFN *)&_PmPrintf);				// Address returned
	
				// printf("rc=%ld, hPmprintf=%ld\n", rc, hPmprintf);
				if ( rc == NO_ERROR )
					{	// pmprintf.dll found
					xPmPrintfAvail = TRUE;
					// TRACE("");
					}
				else
					{	// no pmprintf.dll
					xPmPrintfAvail = FALSE;
					// TRACE("");
					}
				}
			}
		}
	
	if ( xPmPrintfAvail == TRUE) return NO_ERROR;
	else return ERROR_INVALID_FUNCTION;
	}

#endif /* (__DEBUG_PMPRINTF__) || (PMPRINTF) || (__PMPRINTF__) || (_PMPRINTF_) */


