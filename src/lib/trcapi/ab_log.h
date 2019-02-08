/*******************************************************************************
MODULE      :   ab_log.h
DESCRIPTION :   Low level debugging via serial port (COM1) and file. Useful when
  other more advanced debugging techniques (PMPrintf, idebug, wdw, ICAT, ...)
  are not possible. For things which runs before/without WPS. F.i. device
  drivers or WPS startup code like xwp and xcenter widgets. Can not be used when
  timing is important.

  Place TraceAB("This is debug text %s\n", "with standard printf formating");
  calls in your souce code wherever you want to be informed about program flow.

  Output file can be set by the #define at the top.

  Output at COM1 in parallel to writting to file is fixed in this source code.
  The com port needs to be set up before. This usually is done during debug
  kernel initialization (kdb.ini). Can be done by mode command too (f.i.
  mode com1:115200,n,8,1). Standard OS/2 driver usually sets 9600 baud only.

  ATTENTION: Depending on com speed and amount of debug data program flow is
  slowed down massively. Intentionally there is no buffering on com output. So
  no debug data gets lost in case of traps or rock solid system hangs. The
  downside is the timing impact. Also keep an eye on the output file size. It
  grows undefinetely without any checks.

  Usually C code in header files is dreadful programming style. This is the
  exception to the rule :-)

2016xxxx AB     Initial
20171220 AB     Adopted for xwlan
*******************************************************************************/

#if AB_LOG > 0

	#define OUTPUT_FILE_NAME  "t:\\AB_xwlan.log"    // full qualified path to existing drive
																									// "AB_snap.log" does not work

  #include <stdio.h>
  #include <stdarg.h>
  #include <builtin.h>

  // static unsigned long com_lock;
  static int iFirstCall = 1;

  static void TraceAB(const char *Format, ... )
    {
    FILE *pfOut;
    va_list arglist;
    static char cBuf[4096] = "";
    char *s;


    DosEnterCritSec();
    va_start( arglist, Format );
    vsprintf( cBuf, Format, arglist );
    va_end( arglist );

    // write debug message to file
    if ( NULL != (pfOut = fopen(OUTPUT_FILE_NAME, "a") ) )
      {
      if ( iFirstCall )
        {
        fprintf( pfOut, "\n\n"__FILE__" "__DATE__" "__TIME__"\n");
        iFirstCall = 0;
        }
      fprintf( pfOut, cBuf );
      fclose(pfOut);
      }

    // write debug message to serial port
    //      DevHelp_AcquireSpinLock(com_lock);
    for ( s = cBuf; *s != '\0'; s++ ) {
      // 20171230 AB old comment below taken from some other project where this was done
      //  with inline asembler. As VAC does not support inline assembler the builtin functions
      //  are used instead.

      /* inp() and outp() are redefined by the DDK in an incompatible
       * way (only words). Instead of messing around with those
       * definitions, it's safer and easier to put the whole thing
       * into an _asm block.
       *
       * The C equivalent would look like this:
       *
       *   while (!(inp(com_base + 5) & 0x20));
       *   outp(com_base, *s);
       */

      while ( !(__inpb(0x3F8 + 5) & 0x20) );
      __outpb(0x3F8, *s);
      }

    DosExitCritSec();
    }

#else		// AB_LOG
  static void TraceAB(const char *Format, ...) {
    }
  #ifndef __WATCOMC__
    #warning_no_AB_LOG_defined !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  #endif
#endif  // AB_LOG

