/* builtin.h - OpenWatcom replacement for IBM VisualAge's <builtin.h>.
 *
 * Lives in config\watcom\ (NOT config\) on purpose: the original icc build
 * puts config\ on its include path, and this stub would shadow VAC's real
 * header there.  Only the OpenWatcom build (config\watcom.in / wenv.cmd) adds
 * this directory to INCLUDE.
 *
 * XWLAN uses only three things from the real header - _interrupt(3),
 * __inpb and __outpb - and all three are provided by config\watcom_compat.h,
 * which is force-included into every compile.  So nothing is needed here.
 */
#ifndef XWLAN_WATCOM_BUILTIN_H
#define XWLAN_WATCOM_BUILTIN_H
#endif
