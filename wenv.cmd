/* wenv.cmd - OpenWatcom build environment for XWLAN
 *
 * Usage (on the ArcaOS machine, from a command prompt):
 *
 *     call wenv.cmd          set the environment in this shell
 *     wmake -f makefile.wat      (then build any module by hand)
 *
 * It sets WATCOM, PATH, BEGINLIBPATH, DPATH, INCLUDE, LIB and WIPFC in the
 * CALLING shell.  build_watcom.cmd calls it for you.
 *
 * Tool locations default to the standard ArcaOS dev-VM layout and can be
 * overridden with environment variables set BEFORE calling:
 *
 *     XWLAN_WATCOM   OpenWatcom root              (default C:\WATCOM)
 *     XWLAN_OS2TK    OS/2 Toolkit 4.5 root        (default C:\OS2TK45)
 *     XWLAN_WPSTK    Workplace Shell Toolkit root (default C:\WPSTK)
 *
 * WHY NO %~dp0:  that is a Windows NT CMD feature; OS/2's CMD.EXE does not
 * have it.  A REXX script finds its own directory with PARSE SOURCE instead.
 *
 * WHY INCLUDE IS ORDERED THIS WAY (do not "tidy" it):
 *   - Toolkit 4.5 comes BEFORE the OpenWatcom headers.  The sources need the
 *     IBM headers (WPS/XCenter types, TCP/IP sockets, INCL_* switches), and
 *     OpenWatcom ships its own, different os2.h.  Whichever is first wins.
 *   - OpenWatcom's h\os2 subdirectory is deliberately NOT on the path: it
 *     would shadow the Toolkit's os2def.h / pmwin.h.
 *   - kLIBC's C:\USR\INCLUDE and VisualAge's include directory are deliberately
 *     NOT on the path either.  Both define the C runtime and the BSD socket
 *     headers differently from Watcom's, and mixing them was the cause of the
 *     "No prototype found for strcpy" noise in earlier attempts.
 *   - config\watcom comes first so its builtin.h stub wins over VAC's.
 */

call RxFuncAdd 'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
call SysLoadFuncs

env = 'OS2ENVIRONMENT'

/* --- where am I?  (directory of this script = project root) */
parse source . . me
base = left( me, lastpos( '\', me) - 1)

/* --- tool roots */
wat = value( 'XWLAN_WATCOM',, env); if wat = '' then wat = 'C:\WATCOM'
tk  = value( 'XWLAN_OS2TK',, env);  if tk  = '' then tk  = 'C:\OS2TK45'
wtk = value( 'XWLAN_WPSTK',, env);  if wtk = '' then wtk = 'C:\WPSTK'

/* --- sanity check: fail early and say exactly what is missing */
missing = ''
if \ exist( wat'\binp\wcc386.exe')  then missing = missing '  'wat'\binp\wcc386.exe'||'0d0a'x
if \ exist( wat'\binp\wlink.exe')   then missing = missing '  'wat'\binp\wlink.exe'||'0d0a'x
if \ exist( wat'\binp\wrc.exe')     then missing = missing '  'wat'\binp\wrc.exe'||'0d0a'x
if \ exist( wat'\binp\wipfc.exe')   then missing = missing '  'wat'\binp\wipfc.exe'||'0d0a'x
if \ exist( tk'\h\os2.h')           then missing = missing '  'tk'\h\os2.h  (OS/2 Toolkit 4.5)'||'0d0a'x
if \ exist( wtk'\include\wtk.h')    then missing = missing '  'wtk'\include\wtk.h  (Workplace Shell Toolkit)'||'0d0a'x
if \ exist( wtk'\lib\watcom\wpstk.lib') then,
                                         missing = missing '  'wtk'\lib\watcom\wpstk.lib'||'0d0a'x
if missing \= '' then do
   say 'wenv: cannot set up the build environment - not found:'
   say missing
   say 'Set XWLAN_WATCOM / XWLAN_OS2TK / XWLAN_WPSTK to the right places.'
   exit 1
end

/* --- PATH: OS/2 first (its FIND.EXE must beat the GNU one), then Watcom,
 *     then the project tools; GNU tools last (only TEE is wanted from them) */
path = value( 'PATH',, env)
if pos( translate( wat'\binp'), translate( path)) = 0 then do
   path = 'C:\OS2;C:\OS2\SYSTEM;'wat'\binp;'wat'\binw;'base'\bin;'path
   if pos( 'C:\USR\BIN', translate( path)) = 0 then path = path';C:\USR\BIN'
   call value 'PATH', path, env
end

call value 'WATCOM', wat, env

/* the Watcom OS/2 tools are tiny stubs that load their DLLs from here */
blp = value( 'BEGINLIBPATH',, env)
if pos( translate( wat'\binp\dll'), translate( blp)) = 0 then,
   call value 'BEGINLIBPATH', wat'\binp\dll;'blp, env

/* message files for the Watcom tools (SYS0318 without this over ssh) */
dp = value( 'DPATH',, env)
if pos( 'C:\OS2', translate( dp)) = 0 then,
   call value 'DPATH', 'C:\OS2;C:\OS2\SYSTEM;'wat'\binp;'dp, env

/* --- INCLUDE (rebuilt from scratch each time, so calling twice is harmless) */
inc = base'\config\watcom;'base'\config;'base'\compile'
inc = inc';'base'\src\gui\common'
inc = inc';'base'\src\lib\drvapi'
inc = inc';'base'\src\lib\tcpcfg'
inc = inc';'base'\src\lib\dim'
inc = inc';'base'\src\lib\wpacli'
inc = inc';'base'\src\lib\dltcp'
inc = inc';'base'\src\lib\trcapi'
inc = inc';'base'\src\lib\cprofile'
inc = inc';'base'\src\nls\common'
inc = inc';'base'\src\gui\common\xwp\include'
inc = inc';'wtk'\include'
inc = inc';'tk'\h'
inc = inc';'wat'\h'
call value 'INCLUDE', inc, env

/* --- LIB: Watcom's own import libs.  The Toolkit lib directory is kept OFF
 *     the path because its os2386.lib has the same name as Watcom's and would
 *     shadow it; reference Toolkit libs (so32dll.lib ...) by explicit path. */
lb = wtk'\lib\watcom;'wat'\lib386\os2;'wat'\lib386'
call value 'LIB', lb, env

call value 'WIPFC', wat'\wipfc', env

/* tell the makefiles where things are, without hardcoding it in them */
call value 'XWLAN_ROOT',  base, env
call value 'XWLAN_OS2TK', tk,   env
call value 'XWLAN_WPSTK', wtk,  env

/* --- compile\config.wmk : the NAME=VALUE settings of config\config.in in a
 *     form wmake can !include.  config.in itself cannot be included: besides
 *     simple settings it holds nmake-style file lists ("NLS_SOURCEFILES= \"
 *     followed by lines like  src\ipf\common\*.eng ) which wmake parses as
 *     targets and rejects (E22: No existing file matches).  Only the simple
 *     one-line settings are copied; the continued lists are skipped. */
call SysMkDir base'\compile'
cfgin  = base'\config\config.in'
cfgwmk = base'\compile\config.wmk'
call SysFileDelete cfgwmk
call lineout cfgwmk, '# generated by wenv.cmd from config\config.in - do not edit'
cont = 0
do while lines( cfgin) > 0
   l = strip( linein( cfgin), 'T')
   if cont then do                       /* inside a continued list: skip */
      cont = ( right( l, 1) = '\')
      iterate
   end
   t = strip( l)
   if t = '' | left( t, 1) = '#' | pos( '=', t) = 0 then iterate
   if right( t, 1) = '\' then do        /* start of a continued list: skip */
      cont = 1
      iterate
   end
   call lineout cfgwmk, t
end
call stream cfgin, 'C', 'CLOSE'
call stream cfgwmk, 'C', 'CLOSE'

/* --- compile\bldlevel.lnk : the BLDLEVEL signature each module's link script
 *     includes (replaces bin\make_buildlevel.cmd patching the .def files) */
'@call "'base'\bin\wbldlevel.cmd" "'base'"'

say 'wenv: OpenWatcom environment ready'
say '  project : 'base
say '  watcom  : 'wat
say '  toolkit : 'tk
say '  wpstk   : 'wtk
exit 0

exist: procedure
   parse arg f
   return stream( f, 'C', 'QUERY EXISTS') \= ''
