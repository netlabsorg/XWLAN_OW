/* build_watcom.cmd - build XWLAN with OpenWatcom (wcc386, wlib, wlink, wrc, wipfc)
 *
 * Usage (on the ArcaOS machine):
 *
 *     build_watcom                     build everything, release
 *     build_watcom debug               build everything, debug (-> debug\)
 *     build_watcom clean               clean first, then build everything
 *     build_watcom lib\drvapi          build just one module (several allowed)
 *     build_watcom clean lib\drvapi    clean + build one module
 *     build_watcom list                show the module build order
 *
 * Output:   release\   (or debug\)   libraries and binaries
 *           compile\                 generated headers, resources, link scripts
 *           build_watcom.log         the FULL output of the last run
 *
 * The screen shows one line per module plus its ERRORS and a warning count;
 * everything (every warning) is in build_watcom.log.  The build stops at the
 * first module that fails.  Requires: OpenWatcom, OS/2 Toolkit 4.5 and the
 * Workplace Shell Toolkit - see wenv.cmd for where they are expected.
 */

call RxFuncAdd 'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
call SysLoadFuncs

parse source . . me
base = left( me, lastpos( '\', me) - 1)
log  = base'\build_watcom.log'

/* ---- the modules, in dependency order (mirrors the original makefile:
 *      libraries first, gui\common before anything that links common.lib,
 *      the DIM modules before the GUI programs that load them) */
mods = 'lib\trcapi lib\cprofile lib\dltcp lib\wpacli lib\drvapi lib\tcpcfg',
       'gui\common lib\dim lib\dim\genprism lib\dim\genmac',
       'gui\xwlan gui\wlanstat gui\xwlbind vio\dimtest vio\xwlprf'

/* ---- command line */
parse arg args
do_clean = 0
flags    = ''
sel      = ''
do i = 1 to words( args)
   a = word( args, i)
   select
      when translate( a) = 'CLEAN'   then do_clean = 1
      when translate( a) = 'DEBUG'   then flags = flags 'DEBUG=1'
      when translate( a) = 'RELEASE' then nop
      when translate( a) = 'LIST'    then do
         do j = 1 to words( mods); say '  'word( mods, j); end
         exit 0
      end
      otherwise sel = sel a
   end
end
if sel \= '' then mods = strip( sel)

/* ---- environment */
call directory base
call 'wenv.cmd'
if result \= 0 then do
   say 'build_watcom: environment setup failed'
   exit 1
end

/* ---- generated headers (project.h from config\config.in etc.) */
call SysMkDir base'\compile'
'@call bin\makeconf.cmd config\config.in compile\project.h   >NUL 2>&1'
'@call bin\makeconf.cmd config\config.in compile\project.cmd >NUL 2>&1'
if exist( 'src\diz\file_id.diz') then,
   '@call bin\makeconf.cmd config\config.in src\diz\file_id.diz compile\file_id.diz >NUL 2>&1'
if \ exist( 'compile\project.h') then do
   say 'build_watcom: compile\project.h was not generated (bin\makeconf.cmd failed)'
   exit 1
end

/* the help-panel ID header (IDPNL_*): gui\common\common.h includes it.  The
 * original produced it as a side effect of HyperText/2 compiling the help
 * source; bin\wmkrch.cmd derives it from the same source. */
call SysFileDelete 'compile\xwlanipf.rch'
'@call "'base'\bin\wmkrch.cmd" "'base'"'
if \ exist( 'compile\xwlanipf.rch') then do
   say 'build_watcom: compile\xwlanipf.rch was not generated (bin\wmkrch.cmd failed)'
   exit 1
end

call SysFileDelete log
call lineout log, 'XWLAN OpenWatcom build  'date() time()'   flags:'flags
call lineout log, ''

say ''
say 'XWLAN build ('word( 'release debug', 1 + (pos( 'DEBUG', flags) > 0))')  -  log: build_watcom.log'
say copies( '-', 70)

failed = ''
do i = 1 to words( mods) while failed = ''
   m = word( mods, i)
   mrc = BuildModule( m)
   if mrc \= 0 then failed = m
end

call directory base
say copies( '-', 70)
if failed = '' then do
   say 'BUILD OK'
   call lineout log, 'BUILD OK'
   exit 0
end
say 'BUILD FAILED in 'failed'   (full output: build_watcom.log)'
call lineout log, 'BUILD FAILED in 'failed
exit 1

/* ------------------------------------------------------------------------ */

BuildModule: procedure expose base log flags do_clean
   parse arg m
   dir = base'\src\'m
   tag = translate( m, '_', '\')
   tmp = base'\compile\build_'tag'.log'
   if \ exist( dir'\makefile.wat') then do
      say left( m, 24)'no makefile.wat - skipped'
      return 0
   end
   call directory dir
   if do_clean then,
      '@wmake -h -f makefile.wat 'flags' clean >NUL 2>&1'
   call SysFileDelete tmp
   '@wmake -h -f makefile.wat 'flags' >'tmp' 2>&1'
   mrc = rc

   /* append to the master log; count warnings, show errors */
   call lineout log, '===== 'm' ====='
   nwarn = 0
   nerr  = 0
   errs  = ''
   do while lines( tmp) > 0
      l = linein( tmp)
      call lineout log, l
      if pos( 'Warning!', l) > 0 then nwarn = nwarn + 1
      if pos( 'Error', l) > 0 then do
         nerr = nerr + 1
         if nerr <= 12 then errs = errs || '    'l||'0d0a'x
      end
   end
   call stream tmp, 'C', 'CLOSE'
   call lineout log, ''

   if mrc = 0 then,
      say left( m, 24)'ok       ('nwarn' warnings)'
   else do
      say left( m, 24)'FAILED   ('nerr' errors, 'nwarn' warnings)'
      call charout , errs
      if nerr > 12 then say '    ... and' (nerr - 12) 'more - see build_watcom.log'
   end
   return mrc

exist: procedure
   parse arg f
   return stream( f, 'C', 'QUERY EXISTS') \= ''
