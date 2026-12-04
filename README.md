# XWLAN

XWLAN is a wireless LAN monitor and configuration tool for OS/2, eComStation
and ArcaOS. It is available as an XWorkplace XCenter widget and as a
standalone program. It works on top of OS/2 WLAN drivers that expose the
"WRND32x$" style driver interface (the DIM/genmac drivers), and can start
`wpa_supplicant` for WPA networks and the ISC `dhclient` for DHCP.

This repository is a conversion of the Subversion history at
<https://svn.netlabs.org/repos/xwlan> (project page:
<https://trac.netlabs.org/xwlan>), covering r1 to r1192. The SVN trunk is
`master`, the SVN branches are git branches, and the SVN tags are git tags.
Each commit message ends with an `SVN-Revision: rN /<path>` line that names
the original revision.

For installation, prerequisites and troubleshooting see
`src/ship/readme.txt` and the help files built from `src/ipf`.

## Licence

Per-file headers refer to the GNU General Public License v2 (`COPYING`) for
programs such as `xwlbind.c`, and to the GNU Library General Public License v2
(`COPYING.LIB`) for libraries and build scripts. Check the header of the file
you are using.

## Source layout

| Path | Contents |
|------|----------|
| `src/lib/*` | Libraries: `drvapi` (driver API), `dim`, `tcpcfg`, `dltcp`, `wpacli` (wpa_supplicant client), `trcapi` (trace), `cprofile` |
| `src/gui/common` | Common GUI library |
| `src/gui/xwlan` | XCenter widget DLL ("Wireless LAN Monitor") |
| `src/gui/wlanstat` | Standalone monitor executable |
| `src/gui/xwlbind` | Module for determining TCP/IP bindings |
| `src/vio/xwlprf`, `src/vio/dimtest`, `src/vio/llaecs` | Text-mode tools (profile tool, DIM test, `llaecs` variant) |
| `src/ipf` | IPF help sources (several languages) |
| `src/nls` | Translations |
| `src/ship` | Installation scripts and files for the distribution package |
| `config/` | nmake include files (`rules.in`, `project.in`, `config.in`, ...) |
| `bin/` | Helper `.cmd` scripts used by the build |

## Building

XWLAN is built on OS/2 with **IBM VisualAge C++** and **nmake**. This is the
toolchain described by the original authors and in `doc/build.txt`. The tree does
not contain an Open Watcom or GCC build, so building with those would be a
port of `config/rules.in` and the makefiles. This README has not been
re-verified with a build since the conversion to git.

### Required tools

| Tool | Notes |
|------|-------|
| IBM VisualAge C++ for OS/2 (`icc`, `ilink`) | VAC 3.65 is used by the current maintainer. The releases were originally built with VAC 3.08. |
| `nmake` | IBM nmake 4.00.001 |
| Resource compiler `rc.exe` | **v4.00.011** (from Toolkit 4). Does not build with `rc` v5.xx. |
| OS/2 Toolkit 4.5 | Headers, libraries, `DLGEDIT.EXE`, `MASM2ALP`, the TCP/IP headers (`sys/socket.h`, `net/if.h`, `tcpdhcp.h`, ...) |
| IPF compiler (`IPFC.EXE`) | Help files |
| `HTEXT.CMD` | Hypertext/2 IPF preprocessor, used for the help sources |
| `FASTDEP.EXE` | Dependency scanner (`bin/makedep.cmd`) |
| `LXLITE.EXE` | Executable packer, used for release builds |
| `ZIP.EXE`, `UNZIP.EXE` | Info-ZIP, used by `make_ship.cmd` |
| `UNLOCK.EXE` | Unlocks DLLs held by the WPS when installing the widget |
| Workplace Shell Toolkit (wpstk) | **v1.7.1 or newer**. Provides the XWorkplace headers the widget includes (`xwp\include\...`) and the `wpstk` library. When using VAC 3.65, build wpstk with VAC 3.65 as well. |
| PMPRINTF (optional) | Debug output (`pmprintf.h`), only for debug builds |

`bin\required.cmd` is run from `config\project.in` and checks that
`ICC.EXE`, `DLGEDIT.EXE`, `IPFC.EXE`, `ZIP.EXE`, `UNZIP.EXE`, `FASTDEP.EXE`,
`LXLITE.EXE`, `HTEXT.CMD` and `UNLOCK.EXE` are on the `PATH`, and that
`WTK.H` is on the `INCLUDE` path.

### Environment

`setenv.cmd` (VAC 3.65) and `setenv308.cmd` (VAC 3.08) are the maintainer's
own environment scripts and contain paths from his machine (`p:\wpstk170`,
`m:\xworkplace\plugins\xcenter`, `p:\util\pmprintf`, `envtk45.cmd`,
`envicc365.cmd`). Copy and adapt one of them. The settings that matter are:

```
set CFG_COMPILER=vac3
set CFG_WARPTK=V4
set CFG_TREE=DEV
set CFG_MT=1
set watcom=
set include=
set XWP_PLUGINPATH=<directory where the widget DLL is copied by "nmake install">
```

Then set up the VAC and Toolkit environments and run Workplace Shell
Toolkit's `wtkenv.cmd vac3.65` (or `vac3.08`).

Other settings:

- `DEBUG=1` builds into `debug\`. `NDEBUG=1` (or unsetting `DEBUG`) builds
  into `release\`. Objects go to `compile\`.
- `PMPRINTF=1` links an own printf. `_PMPRINTF_=1` uses `pmprintf.dll`
  (directory in `PMPRINTFDIR`). Do not combine `DEBUG=1` with `PMPRINTF=1`.
- `XWP_PLUGINPATH` must be set for `nmake install`. The makefile stops
  with an error if it is not.

### Build steps

```
nmake            (short help)
nmake clean      (nc.cmd)
nmake all        (n.cmd: docs, libraries, GUI and text-mode programs)
nmake rel        (release build, same as nmake all NDEBUG=1)
nmake install    (build and copy the widget and help files to XWP_PLUGINPATH)
nmake level      (show BLDLEVEL of the release modules)
```

Run `nmake clean` before `nmake all` when you change versions. A single
module can be built with `nmake MODULE=gui\xwlan ARG=ALL`. The full list of
targets is in `bin\help.txt`.

### Gotchas (from `doc/build.txt`)

- `rc.exe` v5.xx does not work, use v4.00.011.
- nmake does not always keep `COMPILER365=1` from the VAC 3.65 `setenv.cmd`.
  Because of this, `config\rules.in` sets it again at the top. Edit that
  hack (`COMPILER365` / `CPPLOCAL`) to match your compiler.
- Move `%unixroot%\usr\libexec\bin\find.exe` out of the `PATH`. The build
  needs `\os2\find.exe`.
- wpstk 1.7.1 or newer is needed, otherwise `_strncpy_s` is not found at
  link time.
- `DEBUG=1` together with `PMPRINTF=1` may not build.

### Making a release package

1. Set the version in `config\config.in` (`VERSION_MAJOR`, `VERSION_MINOR`,
   `VERSIONLIT`, `REVISION`, `BUILD`). `bin\make_buildlevel.cmd` uses these
   for the BLDLEVEL information.
2. Clear `DEBUG`, then run `nc.cmd` and `n.cmd`.
3. Run `make_ship.cmd` (`make_ship CLEAN` first removes old files). It
   creates `..\xwlan_ship`, copies the distribution files there and zips
   the package.

## Debugging the WPS widget

If an XCenter DLL blocks the WPS at startup, boot to a command line with
`PROTSHELL=L:\OS2\CMD.EXE` in `CONFIG.SYS` and start `pmshell` from there. Or
rename the widget DLL in `<xworkplace>\plugins\xcenter` first. `doc/build.txt`
also describes starting `pmshell` under `idebug`.

## History

The project began as the "WLan Project" and was imported from CVS to SVN in
2004. Most commits in the history are by the SVN user `cla` (about 1030),
followed by `andib` (about 90), with a few from `warped`, `stevenhl` and
`ktk`. The tags `cla_V102` ... `cla_V310` and `ab_V312beta` ...
`ab_v3.14beta12` appear to be the releases of those two main developers. The
3.12 to 3.14 releases are described in `doc/build.txt` and `src/ship/readme.txt`
as the work of Andreas Buchinger. Author information in the converted history
is only the SVN user name.
