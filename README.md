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

## Version 3.15a2 (OpenWatcom port)

This version moves the build from IBM VisualAge C++ / nmake to **OpenWatcom 2.0**
(`wcc386`, `wlib`, `wlink`, `wrc`, `wmake`), and carries the fixes found while
running the result on real ArcaOS hardware. Version numbers: the Information
page of the Properties notebook shows `v3.15a2`, and BLDLEVEL shows
`@#NETLABS:3.15a2#@...` on every binary. The details are in
[`doc/BUILD_WATCOM.md`](doc/BUILD_WATCOM.md).

### What changed

* **Build system.** One `makefile.wat` per module plus `config\watcom.in`,
  `config\watcom_lib.in` and `config\watcom_compat.h`; `build_watcom.cmd` builds
  everything and `wenv.cmd` sets up the environment. The VisualAge files
  (nmake makefiles, `setenv*.cmd`, `rules.in` helpers, `xwlan.vpj`) are kept under
  `old\`. The OpenWatcom port needed only a few source changes, all guarded or
  plain bug fixes (listed in `doc/BUILD_WATCOM.md`).
* **Worker thread.** All driver, TCP/IP, DHCP and `wpa_supplicant` work, and the
  dialogs that do such work, now run on a second thread with its own message
  queue. The window thread (the XCenter thread, for the widget) only paints and
  handles the menu, tooltip and drag and drop, so a slow or blocking call can no
  longer stop XCenter or the desktop. This is the `mt.diff` patch contributed by
  Andy.
* **No more desktop freeze with the widget.** The DHCP client monitor
  (`dhcpmon`) was started with `system("start ...")`; inside the Workplace Shell
  process that deadlocked the desktop. PM programs are now started in their own
  session.
* **No more flashing `cmd.exe` windows.** Commands run by the TCP/IP code
  (DHCP stop/start, routes, ARP, setup) go through the new `TcpCfgSystem()`,
  which runs them in an invisible session. Unused interface slots are set up
  through socket `ioctl` calls instead of eight `ifconfig` processes, in a
  background thread.
* **`wpa_supplicant` 2.12 support.** XWLAN did not read the supplicant's replies
  correctly when an event message arrived before the reply (2.12 sends such events);
  the connect stopped after `ADD_NETWORK`. The reply buffer is now cleared for every
  message, and XWLAN no longer waits forever when the supplicant does not answer.
* **Default OS/2 font.** The dialogs no longer force `9.WarpSans`; they use the
  system default font and size.
* **Bug fixes found on the way:** a stray bracket in the DHCP monitor command,
  an uninitialised margin in `pmhelper.c`, an unassigned pointer test in
  `genmac.c`, and the `wrc` default style that made 16 of the 27 dialogs fail to
  load (blank Properties pages).

### Tested on

ArcaOS 5.1, QCA9377 card with the `QCA6174.OS2` driver, WPA2-PSK network,
`wpa_supplicant` 2.10-devel and ISC `dhclient`: scan, connect, DHCP, default
route, radio off/on, the Properties/Scan/Profile dialogs, in both the XCenter
widget and `wlanstat.exe`. `wpa_supplicant` 2.12 (OS/2 build of 2026-11-25) connects
and holds the association with both the XCenter widget and `wlanstat.exe`; Properties
and the radio off/on work with it too.

### Known gaps

* **Online help** is not built: the sources are HyperText/2 (`src\ipf\*.txt`,
  `*.inc`) and the `htext` tool is not available. `compile\xwlanipf.rch` is
  generated from `src\ipf\xwlaneng.inc` so that the code still compiles.
* **Packaging:** `make_ship.cmd` (a 4OS2 script) still expects `.xqs` files and
  the compiled help.
* **Debug build** (`build_watcom debug`) has not been exercised.
* After answering **Yes** to "disable the Ethernet interface" the default route can
  be missing (WiFi reaches only the local network).
* Only one client can own the driver at a time: while the XCenter widget runs,
  `wlanstat.exe` shows a red icon. Close XCenter to use `wlanstat.exe`.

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
| `src/vio/xwlprf`, `src/vio/dimtest` | Text-mode tools (profile tool, DIM test) |
| `src/vio/llaecs` | `llaecs` variant; its VisualAge makefile is in `old\`, it is not part of `build_watcom` |
| `src/ipf` | IPF help sources (several languages) |
| `src/nls` | Translations |
| `src/ship` | Installation scripts and files for the distribution package |
| `config/` | `watcom.in`, `watcom_lib.in`, `watcom_compat.h` (build rules), `config.in` (version and settings) |
| `bin/` | Helper scripts used by the build (`wbldlevel.cmd`, `wmkrch.cmd`) |
| `doc/` | Build notes (`BUILD_WATCOM.md`, `build.txt`), `ToDo.txt` |
| `old/` | Archive: the VisualAge/nmake build files, an earlier unverified OpenWatcom attempt, the original 2019 `xwlan.dll`, and diagnostic tools |

## Building

XWLAN is built on ArcaOS with **OpenWatcom 2.0**. The full description, with
the decisions that must not be changed and how a build is verified, is in
[`doc/BUILD_WATCOM.md`](doc/BUILD_WATCOM.md).

### Required tools

| Tool | Default location | Notes |
|------|------------------|-------|
| OpenWatcom 2.0 | `C:\WATCOM` | `binp\`: `wcc386`, `wlink`, `wlib`, `wrc`, `wmake` (and `wipfc` for the help, not used yet) |
| OS/2 Toolkit 4.5 | `C:\OS2TK45` | headers, including the TCP/IP, WPS and `INCL_*` ones |
| Workplace Shell Toolkit (wpstk) | `C:\WPSTK` | needs `lib\watcom\wpstk.lib` and `include\wtk.h`; linked statically |

Other locations: set `XWLAN_WATCOM`, `XWLAN_OS2TK` or `XWLAN_WPSTK`.
`wenv.cmd` checks everything and says what is missing. The binaries import only
standard OS/2 system DLLs, so there is no run-time dependency on wpstk or on a
Watcom run-time DLL.

### Build steps

```
build_watcom                    everything, release  -> release\
build_watcom clean              clean first, then everything
build_watcom debug              debug build          -> debug\
build_watcom lib\drvapi         one module
build_watcom list               show the module build order
```

The screen shows one line per module; the complete output is in
`build_watcom.log`. Language DLLs go to `release\nls\`.

### Changing the version

Edit `VERSION_MAJOR`, `VERSION_MINOR`, `VERSIONLIT`, `REVISION` (and `BUILD`) in
`config\config.in`, then run `build_watcom clean`. `bin\wbldlevel.cmd` writes the
BLDLEVEL signature from the same values.

### Installing the widget

Close XCenter, run `C:\OS2\UNLOCK.EXE xwlan.dll` in the XCenter plugins folder
and copy the new `xwlan.dll` over the old one (no restart needed). Keep a copy
of the old DLL and check that the copy exists before overwriting. The widget
needs `genmac.dim`, `genprism.dim`, `xwlbind.dll` and `wpa_supplicant.exe` in
the `xwlan\` sub-folder of the plugins folder.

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
