/* Watcom compatibility header for VAC-specific constructs */

#ifndef _WATCOM_COMPAT_H
#define _WATCOM_COMPAT_H

#ifdef __WATCOMC__

/* VAC _interrupt(n) generates software interrupt n */
#define _interrupt(n) __asm("int " #n)

/* Watcom doesn't have _strncpy_s by default */
#if !defined(_strncpy_s) && defined(__cplusplus)
/* Use strncpy with bounds checking */
#define _strncpy_s(dest, destsz, src, count) \
    (strncpy((dest), (src), (count)), (dest)[(count) < (destsz) ? (count) : (destsz)-1] = '\0', 0)
#endif

#endif /* __WATCOMC__ */

#endif /* _WATCOM_COMPAT_H */
