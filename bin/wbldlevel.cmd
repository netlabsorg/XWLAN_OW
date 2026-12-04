/* wbldlevel.cmd - write the BLDLEVEL signature as a wlink directive
 *
 * Usage:  wbldlevel.cmd <project root>
 *
 * Writes <root>\compile\bldlevel.lnk containing one line
 *
 *     option description '@#NETLABS:3.15a2#@##1## 2026-12-03 18:14   HOST::::012::@@  XWLAN - ...'
 *
 * which every module's link script includes ("@compile\bldlevel.lnk"), so
 * BLDLEVEL.EXE shows version, build date and build machine for each binary.
 *
 * This is the OpenWatcom counterpart of bin\make_buildlevel.cmd, which patched
 * the DESCRIPTION line of each module's .def file.  wlink does not read .def
 * files, so the same string is produced here and handed over as a directive.
 * The string is composed exactly like the original: vendor NETLABS, version
 * <MAJOR>.<MINOR>[.<REVISION>] and build number from config.in, date/time of
 * this build, the build machine from %HOSTNAME%, and the description, which
 * BLDLEVEL does not display beyond 79 characters.
 */

parse arg root
root = strip( root, 'B', '"')                         /* the caller may quote it */
if root = '' then do
   parse source . . me
   root = left( me, lastpos( '\', me) - 1)
   root = left( root, lastpos( '\', root) - 1)       /* bin\.. */
end

cfg = root'\compile\config.wmk'
if stream( cfg, 'C', 'QUERY EXISTS') = '' then do
   say 'wbldlevel: 'cfg' not found (wenv.cmd creates it)'
   exit 1
end

/* the settings we need, from the wmake-includable copy of config.in */
maj = '';  min = '';  rev = '';  bld = '';  yrs = ''
do while lines( cfg) > 0
   l = linein( cfg)
   parse var l name '=' val
   select
      when name = 'VERSION_MAJOR' then maj = strip( val)
      when name = 'VERSION_MINOR' then min = strip( val)
      when name = 'REVISION'      then rev = strip( val)
      when name = 'BUILD'         then bld = strip( val)
      when name = 'YEARS'         then yrs = strip( val)
      otherwise nop
   end
end
call stream cfg, 'C', 'CLOSE'

vendor  = 'NETLABS'
desc    = 'XWLAN - Wireless LAN Monitor XCenter Widget - Copyright WLan Project' yrs
if length( desc) > 79 then desc = left( desc, 79)   /* BLDLEVEL shows no more */

ver = maj'.'min
if rev \= '' then do
   /* alpha/beta tags like a2 or b3 are written 3.15a2, anything else 3.14.beta12 */
   if datatype( substr( rev, 2), 'W') & pos( left( rev, 1), 'abAB') > 0 then ver = ver||rev
   else ver = ver'.'rev
end
if length( bld) > 7 then bld = left( bld, 7)

/* date/time as yyyy-mm-dd hh:mm, padded to the 24 characters BLDLEVEL expects */
d = date( 'S')
stamp = left( d, 4)'-'substr( d, 5, 2)'-'right( d, 2) left( time(), 5)
host = value( 'HOSTNAME',, 'OS2ENVIRONMENT')
if length( host) > 11 then host = left( host, 11)

feature = '::::'bld'::'                              /* :ASD:lang:country:build:cpu:fixpack */
sig = '@#'vendor':'ver'#@##1## 'left( stamp, 24)' 'host||feature'@@  'desc

out = root'\compile\bldlevel.lnk'
call SysFileDelete out
call lineout out, "option description '"sig"'"
call stream out, 'C', 'CLOSE'
exit 0
