/* ***************************** Module Header *******************************
 *
 * watcom_compat.h - IBM VisualAge C++ -> OpenWatcom source compatibility
 *
 * Force-included into EVERY XWLAN compile by config\watcom.in (-fi=), so the
 * original sources keep building unchanged with icc and need no per-file
 * #ifdefs for the few VAC-isms below.  Everything here is guarded by
 * __WATCOMC__ and is a no-op for any other compiler.
 *
 * What wcc386 already understands and therefore needs NO shim (verified by
 * compiling probes with OpenWatcom 2.0 on ArcaOS):
 *   _Export / __export, _Seg16, #pragma strings(readonly), #pragma pack(),
 *   // comments, _System
 *
 * ===========================================================================
 */

#ifndef XWLAN_WATCOM_COMPAT_H
#define XWLAN_WATCOM_COMPAT_H

#ifdef __WATCOMC__

/* ---------------------------------------------------------------------------
 * <process.h>
 *
 * VAC declares _beginthread() and _endthread() in <stdlib.h>; OpenWatcom
 * declares them in <process.h>.  script.c and xwlprf.c (and anything added
 * later) include only <stdlib.h>, and a call with no prototype is compiled
 * with the default calling convention rather than the callee's - harmless by
 * luck here, a bug waiting to happen elsewhere.  One include here covers every
 * file.  (Both functions need -bm, i.e. MT=1, which those modules set.)
 * ------------------------------------------------------------------------- */
#include <process.h>

/* ---------------------------------------------------------------------------
 * _Optlink
 *
 * wcc386 ACCEPTS _Optlink as a genuine calling-convention keyword, which is a
 * trap rather than a convenience: XWLAN uses it in exactly two places, both
 * CALLBACKS handed to the C runtime (a qsort comparator in profile.c and the
 * thread entry point passed to _beginthread in script.c).  With IBM's runtime
 * that matched, because the runtime is Optlink too.  OpenWatcom's runtime
 * calls its callbacks with the compiler's DEFAULT convention, so a true
 * _Optlink callback would be entered with its arguments in the wrong places
 * and crash at the first call.
 *
 * Define it away so those callbacks use the default convention that the
 * Watcom runtime expects.  (If a genuine Optlink boundary to foreign code ever
 * appears, mark it explicitly - do not rely on this macro.)
 * ------------------------------------------------------------------------- */
#ifdef _Optlink
#undef _Optlink
#endif
#define _Optlink

/* ---------------------------------------------------------------------------
 * _interrupt(n) - VAC intrinsic from <builtin.h> that emits "int n".
 * Only ever used as _interrupt(3), a debug breakpoint ("just in case ...").
 * Watcom has no such intrinsic; build it with an inline-assembler pragma.
 * ------------------------------------------------------------------------- */
void __xwlan_int3( void);
#pragma aux __xwlan_int3 = "int 3";

#define _interrupt(n)  __xwlan_int3()

/* ---------------------------------------------------------------------------
 * __inpb / __outpb - VAC port I/O intrinsics from <builtin.h>.
 * Used only by the optional serial-port debug trace in trcapi\ab_log.h.
 * ------------------------------------------------------------------------- */
unsigned char __xwlan_inpb( unsigned short usPort);
#pragma aux __xwlan_inpb = "in al, dx" parm [dx] value [al];

void __xwlan_outpb( unsigned short usPort, unsigned char ucValue);
#pragma aux __xwlan_outpb = "out dx, al" parm [dx] [al];

#define __inpb(p)       __xwlan_inpb(p)
#define __outpb(p,v)    __xwlan_outpb(p,v)

/* ---------------------------------------------------------------------------
 * EOS2ERR
 *
 * IBM's <errno.h> defines EOS2ERR as 60, an errno value meaning "OS/2 error".
 * client.c uses it differently: as the RETURN VALUE of system() in the
 * (active) separate-trigger path -
 *
 *       if (system( szCommand) == EOS2ERR)  rc = _doserrno;
 *
 * i.e. "if the launch failed, take the OS/2 error code".  OpenWatcom's
 * system() reports a failed launch by returning -1 (and sets _doserrno), so
 * -1 is what preserves that intent under this runtime.  Defining it as the
 * IBM value 60 would make the test fire only when the launched program
 * happens to exit with code 60, and never on a real launch failure.
 * ------------------------------------------------------------------------- */
#ifndef EOS2ERR
#define EOS2ERR  (-1)
#endif

/* ---------------------------------------------------------------------------
 * _strncpy_s( dest, src, count)
 *
 * Used at 55 call sites (client.c, genmac.c, drvaccess.c, wpacli.c, ...) but
 * defined NOWHERE in this source tree and declared by NO header.  With the
 * original IBM build it was resolved at link time from the Workplace Shell
 * Toolkit: doc/build.txt says "wpstk1.7.1 or newer is needed ... otherwise
 * _strncpy_s will not be found".  The WPSTK installed here is 1.7.0 (see
 * WPSTK_VERSION in wpstk.h) and its library has no such symbol, so the
 * OpenWatcom build supplies its own.
 *
 * Semantics, inferred from EVERY call site rather than guessed: the count is
 * always sizeof(dest)-1, or a length clamped to sizeof(dest)-1 immediately
 * beforehand, and the destination is pre-zeroed.  That is "bounded copy that
 * always terminates": strncpy() of at most <count> bytes, then dest[count]=0.
 * (If you build against a WPSTK that really exports _strncpy_s, define
 * XWLAN_HAVE_WPSTK_STRNCPY_S to use the library's version instead.)
 * ------------------------------------------------------------------------- */
#ifndef XWLAN_HAVE_WPSTK_STRNCPY_S
#include <string.h>
/* "static __inline": most translation units that see this never call it, and
 * an unreferenced plain static function draws a W202 in every one of them. */
static __inline char * _strncpy_s( char * pszDest, const char * pszSrc, size_t cbCount)
{
strncpy( pszDest, pszSrc, cbCount);
pszDest[ cbCount] = '\0';
return pszDest;
}
#endif

#endif /* __WATCOMC__ */

#endif /* XWLAN_WATCOM_COMPAT_H */
