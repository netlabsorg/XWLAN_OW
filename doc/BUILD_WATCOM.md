# Building XWLAN with OpenWatcom

XWLAN is built here with **OpenWatcom 2.0** (`wcc386`, `wlib`, `wlink`, `wrc`,
`wmake`) instead of the original IBM VisualAge C++ / nmake / ilink / rc. The
VisualAge-era files (the nmake `makefile`s, `config\rules.in`, `setenv*.cmd` and
related scripts) are archived under `old\`; the build is now the `makefile.wat`
file in each module directory plus `config\watcom*.in`.

**Status (version 3.15a2):** all 15 code modules build from a clean tree, and the
binaries have been checked (see *Verifying a build*). Both `wlanstat.exe` and the
XCenter widget `xwlan.dll` have been run on real ArcaOS hardware (see *Testing on
real hardware*). **The online help
(`wipfc`) is not built yet** - see *Known gaps*.

## Version

This build is **3.15a2** (`config\config.in`: `VERSION_MAJOR=3`, `VERSION_MINOR=15`,
`VERSIONLIT=v3.15`, `REVISION=a2`). It appears in two places:

* the **Information** page of the Properties notebook: `v3.15a2 (<date> <time>)`
  (the page appends `REVISION` and the build date to `VERSIONLIT`);
* the **BLDLEVEL** signature of every binary: `@#NETLABS:3.15a2#@##1## <date> <host>::::012::@@ ...`
  (`bin\wbldlevel.cmd` writes alpha/beta tags `a<n>`/`b<n>` without a dot, other
  revisions such as `beta12` as `3.14.beta12`). BLDLEVEL.EXE itself lists the
  numeric part as `Revision: 3.15`.

To change it, edit those three lines in `config\config.in` and rebuild
(`build_watcom clean`).

## What you need on the ArcaOS machine

| Component | Default location | Notes |
|---|---|---|
| OpenWatcom 2.0 | `C:\WATCOM` | `binp\` (OS/2-hosted tools): `wcc386`, `wlink`, `wlib`, `wrc`, `wmake`, `wipfc` |
| OS/2 Toolkit 4.5 | `C:\OS2TK45` | **Required.** Headers (incl. the TCP/IP, WPS and `INCL_*` ones) |
| Workplace Shell Toolkit (WPSTK) | `C:\WPSTK` | **Required.** Needs `lib\watcom\wpstk.lib` and `include\wtk.h` |
| `tee` etc. | `C:\USR\BIN` | optional; only added to the end of `PATH` |

Other locations: set `XWLAN_WATCOM`, `XWLAN_OS2TK`, `XWLAN_WPSTK` before building.
`wenv.cmd` checks all of this and tells you exactly what is missing.

The resulting binaries import only standard OS/2 system DLLs. There is **no
runtime dependency** on WPSTK or on a Watcom runtime DLL: both are linked
statically.

## Building

```
cd \path\to\XWLAN
build_watcom                    everything, release  -> release\
build_watcom clean              clean first, then everything
build_watcom debug              debug build          -> debug\
build_watcom lib\drvapi         just one module (clean it with: build_watcom clean lib\drvapi)
build_watcom list               show the module build order
```

The screen shows one line per module with its errors and a warning count; the
complete output of the run is in `build_watcom.log`. The build stops at the
first module that fails.

To build a module by hand:

```
call wenv.cmd                   sets PATH, INCLUDE, LIB, WATCOM, WIPFC
cd src\gui\xwlan
wmake -f makefile.wat        [DEBUG=1]  [clean]
```

Output locations: `release\` (or `debug\`) for libraries and binaries
(the language DLLs go into its `nls\` subfolder),
`compile\` for generated headers, resources and link scripts.

### What gets built

| Module | Output |
|---|---|
| `lib\trcapi cprofile dltcp wpacli drvapi tcpcfg`, `gui\common`, `lib\dim` | static libraries (`*.lib`) |
| `lib\dim\genmac`, `lib\dim\genprism` | `genmac.dim`, `genprism.dim` (DLLs; exports found by name) |
| `gui\xwlan` | `xwlan.dll` (XCenter widget) + `nls\xwlan<lang>.nls` for deu sve ita nld esp rus |
| `gui\wlanstat` | `wlanstat.exe` (PM program) + `nls\wlst<lang>.nls` |
| `gui\xwlbind` | `xwlbind.dll` (TCP/IP bindings module, loaded once at PM start) |
| `vio\dimtest`, `vio\xwlprf` | `dimtest.exe`, `xwlprf.exe` (text mode) |

## Verifying a build

A clean link proves little: several real problems found while porting linked
and exited successfully. Check the binaries themselves:

```
bldlevel release\xwlan.dll           signature, version, build date
```

and inspect the LX headers. Things worth confirming after any toolchain or
flag change:

* the DIM modules export all 16 `Dim*` functions **undecorated** (the loader
  uses `DosQueryProcAddr` by name) and `xwlan.dll` exports `WgtInitModule`,
  `WgtUnInitModule`, `WgtQueryVersion` at ordinals 1-3;
* every `.nls` and the `.exe`/`.dll` carry their **bound resources** (72 for
  the widget set, 75 for the program set). `wrc` can fail to bind *silently*.

## Decisions that must not be "tidied"

Each of these was forced by something concrete; the reasoning is in the
comments of `config\watcom.in` and `config\watcom_compat.h`.

* **`-5r` (register calling convention).** The WPSTK library is a *static*
  Watcom library built with the register convention; its internals reference
  `strlen_`, `free_`, ... from `clib3r`. Compiling with `-5s` leaves them
  unresolved. WPSTK is a hard dependency that cannot be rebuilt here.
* **`-zp1`.** The original used icc `-Sp1`: every structure is byte-packed.
* **`_PMPRINTF_=1` always** (the original `setenv.cmd` did this too).
  `xPmPrintf()` is declared and defined only under that macro but called
  unconditionally.
* **Include order:** project, WPSTK, Toolkit 4.5 `h\`, then `%WATCOM%\h`.
  Deliberately *not* `%WATCOM%\h\os2`, kLIBC's `C:\USR\INCLUDE` or the VAC
  include directory: mixing them gave the bogus `tcpcfg` failures.
* **No `-zc`** (string literals in code break PM `PSZ` arguments); **`-bm`
  only** for modules that set `MT=1`.
* **Language DLLs compile `resource.c` with `-bd`**, or `wrc` cannot bind
  resources into them (silent non-zero exit).
* **`wrc` is not `rc`: it ORs Windows-RC default styles into controls.** A
  `COMBOBOX ..., CBS_DROPDOWNLIST` came out as `CBS_SIMPLE | CBS_DROPDOWNLIST`
  (invalid in PM), so the combo box could not be created and the **whole dialog
  failed to load** - 16 of 27 dialogs, i.e. blank Properties notebook pages.
  Fixed in the `XWLAN_WRC` block of `src\gui\common\common.rc` with `NOT
  CBS_SIMPLE`. If a dialog ever goes blank again, check the style bits wrc
  emitted for its controls against what IBM rc would give.
  A bound resource count proves nothing about this; only loading the dialogs
  does (`WinLoadDlg` per dialog id, see *Verifying a build*).

## Source changes made for OpenWatcom

All are guarded by `__WATCOMC__` / `XWLAN_WRC`, or are plain bug fixes, so the
VAC build is unaffected. The compatibility layer is `config\watcom_compat.h`
(force-included into every compile with `-fi=`).

| Where | Change |
|---|---|
| `watcom_compat.h` | `_Optlink` defined away (it is a *real* keyword in wcc386; the two callbacks into the C runtime need the default convention), `_interrupt(3)`, `__inpb/__outpb`, `<process.h>` (VAC has `_beginthread` in `<stdlib.h>`), `EOS2ERR`, `_strncpy_s` |
| `_strncpy_s` | Called 55 times, defined nowhere. WPSTK >= 1.7.1 is said to provide it; the installed 1.7.0 does not. Semantics inferred from every call site: bounded copy that always terminates |
| `client.c` | `$` in a macro name (`DRIVERID_CWL350$_00_91`); `(va_list)array` cast (Watcom's `va_list` is an array type) |
| `script.c` | `_threadstore()` replaced by OS/2 thread-local memory |
| `xwlbind.c` | `_DLL_InitTerm`+`_CRT_init` replaced by Watcom's `LibMain` |
| `common.rc` | `AF_*` accelerator flags mapped to wrc's bare keywords (`-dXWLAN_WRC`); wrc also sets the explicit `AF_CHAR` bit on character accelerators (`0x0011` instead of IBM's literal `0x0010`) |
| `*.dlg` (`gui\common`, `wlanstat`) | Removed every `PRESPARAMS PP_FONTNAMESIZE` that forced `9.WarpSans` / `9.WarpSans Bold`, so dialogs use the system default font and size. Only the monospaced WEP-key entry fields (`__KEYFONT__`, `10.System VIO`) are kept. The `__APPFONT__` macros in `common.ih` are now unused |
| `tcpdhcp.c` | PM programs (`dhcpmon`) are started in their own session (`DosStartSession`), never through `system("start ...")`: inside the Workplace Shell (XCenter widget) that deadlocked the desktop. The old PM branch also lost its opening bracket (two `_strncpy_s` calls, the second overwrote the first); the non-PM branch keeps the fixed command |
| `wpacli.c` (`_executeCommand`) | **Needed for `wpa_supplicant` 2.12.** The reply buffer was not cleared between datagrams. 2.12 sends an event (`<3>CTRL-EVENT-NETWORK-ADDED 0`) just before the reply to `ADD_NETWORK`; XWLAN skips the event but read the next, shorter reply (`0` + newline) over the same buffer, giving `0` + newline + the rest of the event, which never matched `"0"`. The connect stopped after `ADD_NETWORK` (network `0  any  [DISABLED]`, icon stays on the magnifier, error beep). The buffer is now cleared before every `recv()`, and the loop gives up after 15 x 2 s without a reply (it used to wait forever) |
| `xwlan.c`, `xwlproperties.c` | Robustness: the `WM_CREATE` check used `&&` where `||` was meant (NULL dereference), the private data `malloc` was not checked, messages before `WM_CREATE` dereferenced a NULL widget, and `ShowPropertiesDlg` used `pData` before its NULL check |
| `tcpcfg.c` + callers | New `TcpCfgSystem()`: runs a command through `cmd.exe` in an **invisible** child session and waits for it (termination queue, 60 s limit) instead of `system()`, which opened a visible `cmd.exe` window per call (radio off/on flashed a dozen). Used by `tcpdhcp.c`, `tcproute.c`, `tcpsetup.c`, `drvtcp.c` |
| `tcpif.c` | `COMPILE_IFCONFIGWITHEXE 0`: interfaces are set with the socket `ioctl` path, not eight `ifconfig` processes |
| `drvapi.c` | `WLanIpApiInitialize()` (tidying unused interface slots) runs in a background thread, so a slow TCP/IP call cannot hold up XCenter |
| `client.c`, `client.h`, `wlclient.c`, `xwlan.c` | **Andy's worker-thread patch** (`mt.diff`, against revision 1192): driver, TCP/IP, DHCP and supplicant work and the dialogs that do such work run on a second thread with its own message queue; the window thread only paints, handles the menu, tooltip and drag and drop. The thread function uses `_Optlink`, which `watcom_compat.h` defines away (default convention matches `_beginthread`). Verified on real hardware together with the points above: XCenter loads fast, connects, Properties/Scan/Profile dialogs work, radio off/on repeatedly with no freeze and no flashing windows |
| `wpacli.c` | Supplicant session started `SSF_RELATED_INDEPENDENT` instead of `SSF_RELATED_CHILD` (the upstream source flips between the two because of a hang, issue #51); this is the variant tested on ArcaOS |
| `genmac.c` | `_stripQuotesAndBlanks` tested an **unassigned** pointer (`if (p)` instead of `if (pszString)`) |
| `pmhelper.c` | `ulHorzMargin` was used **uninitialised**; now 0 |

Left alone on purpose: `wpacli.c` tests `usSocket == -1` on a `USHORT` (always
false). It looks like a bug but is harmless - the next call, `bind()`, fails on
the invalid handle and sets the error. "Fixing" the test would make it worse:
its `break` leaves `rc` at `NO_ERROR`.

## Testing on real hardware

`wlanstat.exe` has been run on a real ArcaOS PC (QCA9377 card, `QCA6174.OS2`
driver, WPA2-PSK network) with the `.dim` modules and `wpa_supplicant.exe`
copied next to it (`xwlan\` sub-folder): scan, connect, DHCP, default route and
radio off/on all work. Things learned:

* The program looks for `*.dim` and `wpa_supplicant.exe` in its own folder or in
  `xwlan\` below it. Without them it lists no device and does nothing.
* A **visible** supplicant window at debug level `-d`/`-dd` can freeze the
  desktop (the supplicant prints a failing NDIS request in a loop). The level and
  the visibility are saved in OS2.INI; the defaults are hidden and `INFO`.
* When both the Ethernet and the WiFi interface get an address on one subnet,
  XWLAN asks whether to disable the other interface (Yes) or to annul the WiFi
  configuration (No, `lan1` goes to `0.0.0.0`). That is by design.
* The XCenter widget `xwlan.dll` was also verified on that PC: it loads, connects,
  paints, and its Properties notebook opens, with no desktop freeze. Two defects
  had to be fixed first (both only show when the code runs **inside the Workplace
  Shell process**, as an XCenter widget):
  * `tcpdhcp.c` stopped the DHCP client with `system("start dhcpmon /t")`. `start`
    needs the Workplace Shell, which was waiting for the widget thread: a deadlock
    that froze the desktop. PM programs are now started in their own session
    (`DosStartSession`) and nothing waits for them.
  * `WLanIpApiInitialize()` (tidying unused interface slots) ran `ifconfig` through
    `system()` eight times (eight flashing `cmd.exe` windows, each sometimes
    blocking for ~10 s) in XCenter's own thread. `tcpif.c` now uses the socket
    `ioctl` path (`COMPILE_IFCONFIGWITHEXE 0`), and `drvapi.c` runs the loop in a
    background thread so it can never hold XCenter up.
* **`wpa_supplicant` 2.12** (OS/2 build of 2026-11-25, `wpa_supplicant_2.12_os2_20261125.zip`)
  works with this version: it connects to a WPA2-PSK network and holds the
  association (`wpa_state=COMPLETED`). The 2.10-devel build of 2021 also works.
  How the 2.12 problem was found: `wpa_cli` against the running supplicant showed a
  network `0  any  [DISABLED]` (XWLAN had stopped after `ADD_NETWORK`), and a trace of
  XWLAN's own commands and replies showed the corrupted `ADD_NETWORK` reply (see the
  `wpacli.c` row above). Use the same `wpa_supplicant.exe`/`wpa_cli.exe` pair from one
  release, in the `xwlan\` folder next to the `.dim` modules (the program looks there
  first).
* When the Ethernet and the WiFi interface are both on the same subnet and you
  answer **Yes** (disable the Ethernet interface), the default route can be gone
  afterwards: the WiFi keeps its address but only the local network is reachable.
  This happens with both supplicant versions; it is not fixed yet (the code that
  restores routes after that question is in `client.c`).
* Only one client can own the driver at a time (`ClientGetExclusiveDriverAccess`):
  with the widget running, `wlanstat.exe` shows a red icon; close XCenter first to
  use `wlanstat`.
* Replacing the widget: close XCenter, then `C:\OS2\UNLOCK.EXE xwlan.dll` and copy
  (no reboot needed). Keep a copy of the old DLL and **check that it exists**
  before overwriting. The original 2019 build is kept in
  `old\release\xwlan_2019_original.dll` (MD5 `23f663f6d850580a6d5bb8ba7130cf2e`).
* The tools used to find these (`widgethost.c`, a small XCenter-like host that
  loads the widget DLL and calls its exports, and `inidump.c`, which lists the
  saved settings) are in `old\diagnostics\`.

## Known gaps

1. **Help files (`wipfc`).** The help is written in *HyperText/2* source
   (`src\ipf\*.txt` / `*.inc`), which needs the `htext` tool; it is not installed
   and could not be found online. Until a converter exists:
   * `compile\xwlanipf.rch` (the `IDPNL_*` help-panel IDs that `gui\common`
     needs to compile) is generated by `bin\wmkrch.cmd` straight from
     `src\ipf\xwlaneng.inc`;
   * `src\ipf` has no makefile at all now: the original nmake one and the
     non-working stub are both in `old\src\ipf\`.
2. **Packaging.** `make_ship.cmd` is a 4OS2 script that expects `.xqs`
   exception-symbol files (from `mapxqs`) and the compiled help.
3. Only a release build has been run end to end; `debug` has not been exercised.

## Archived: files from the earlier, unverified attempt

Moved to `old\` (same relative paths, so restoring is a plain move back):
`wmakefile`, `test_build_*.cmd`, `gen_project_h.cmd`,
`config\watcom_example.make`, `src\ipf\makefile_watcom` (a non-working help
stub), `src\lib\trcapi\watcom_compat.h`, and 8 generated `*.err` files from
`src\`. Nothing in the build uses them.
