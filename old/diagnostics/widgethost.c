/* widgethost.c - minimal XCenter-like host for xwlan.dll (diagnostics only)
 *   widgethost <path-to-xwlan.dll> <logfile>
 * Calls WgtQueryVersion, WgtInitModule, WgtUnInitModule exactly like XCenter
 * and logs every step (flushed) so a hang shows where it stopped.
 */
#define INCL_DOS
#define INCL_WIN
#include <os2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

typedef ULONG (APIENTRY *PFNINIT)(HAB, HMODULE, HMODULE, PVOID *, PSZ);
typedef VOID  (APIENTRY *PFNUNINIT)(VOID);
typedef VOID  (APIENTRY *PFNVER)(PULONG, PULONG, PULONG);

static FILE *lg;
static void L(const char *f, ...)
{
   va_list va;
   va_start(va, f);
   vfprintf(lg, f, va);
   va_end(va);
   fputs("\n", lg);
   fflush(lg);
}

int main(int argc, char **argv)
{
   HAB hab; HMQ hmq; HMODULE hmod = 0;
   CHAR szFail[260]; APIRET rc;
   PFNINIT pInit = 0; PFNUNINIT pUnInit = 0; PFNVER pVer = 0;
   PVOID pClasses = 0; CHAR szErr[600]; ULONG cls, a = 0, b = 0, c = 0;

   if (argc < 3) return 1;
   lg = fopen(argv[2], "w");
   if (!lg) return 2;

   hab = WinInitialize(0);
   hmq = WinCreateMsgQueue(hab, 0);
   L("hab=%lx hmq=%lx", (ULONG)hab, (ULONG)hmq);

   rc = DosLoadModule(szFail, sizeof(szFail), argv[1], &hmod);
   L("DosLoadModule rc=%lu fail=[%s] hmod=%lu", rc, szFail, (ULONG)hmod);
   if (rc) return 3;

   rc = DosQueryProcAddr(hmod, 1, NULL, (PFN *)&pInit);
   L("ordinal 1 (init) rc=%lu", rc);
   rc = DosQueryProcAddr(hmod, 2, NULL, (PFN *)&pUnInit);
   L("ordinal 2 (uninit) rc=%lu", rc);
   rc = DosQueryProcAddr(hmod, 3, NULL, (PFN *)&pVer);
   L("ordinal 3 (version) rc=%lu", rc);

   pVer(&a, &b, &c);
   L("WgtQueryVersion -> %lu.%lu.%lu", a, b, c);

   memset(szErr, 0, sizeof(szErr));
   L("calling WgtInitModule ...");
   cls = pInit(hab, hmod, 0, &pClasses, szErr);
   L("WgtInitModule returned %lu classes, classes=%p err=[%s]", cls, pClasses, szErr);

   if (cls == 1 && pClasses)
   {
      /* XCENTERWIDGETCLASS starts with PCSZ pcszPMClass; XCENTERWIDGET starts with
         hwndWidget, habWidget, pfnwpDefWidgetProc; pGlobals follows */
      PSZ pszClass = *(PSZ *)pClasses;
      PULONG pw = (PULONG)calloc(1, 8192);
      PULONG pg = (PULONG)calloc(1, 8192);
      HWND hwnd;
      QMSG qm; ULONG t0;
      pw[1] = (ULONG)hab;
      pw[2] = (ULONG)WinDefWindowProc;
      pw[3] = (ULONG)pg;                    /* pGlobals */
      L("creating widget window, class [%s]", pszClass);
      hwnd = WinCreateWindow(HWND_DESKTOP, pszClass, "", WS_VISIBLE, 0, 0, 100, 24,
                             NULLHANDLE, HWND_TOP, 1, pw, NULL);
      L("WinCreateWindow -> hwnd=%lx (err %lx)", (ULONG)hwnd, (ULONG)WinGetLastError(hab));
      {
         SIZEL szl; MRESULT mr;
         szl.cx = szl.cy = 0;
         L("sending XN_QUERYSIZE ...");
         mr = WinSendMsg(hwnd, WM_CONTROL, MPFROM2SHORT(7000, 1), MPFROMP(&szl));
         L("XN_QUERYSIZE -> %lu, size %ld x %ld", (ULONG)mr, szl.cx, szl.cy);
      }
      DosQuerySysInfo(QSV_MS_COUNT, QSV_MS_COUNT, &t0, sizeof(t0));
      while (1)
      {
         ULONG now;
         if (WinPeekMsg(hab, &qm, NULLHANDLE, 0, 0, PM_REMOVE))
            WinDispatchMsg(hab, &qm);
         else
            DosSleep(20);
         DosQuerySysInfo(QSV_MS_COUNT, QSV_MS_COUNT, &now, sizeof(now));
         if (now - t0 > 8000) break;
      }
      L("message loop ran 8 s without hanging (painted)");
      if (hwnd) WinDestroyWindow(hwnd);
      L("widget window destroyed");
   }

   L("calling WgtUnInitModule ...");
   pUnInit();
   L("WgtUnInitModule returned");

   DosFreeModule(hmod);
   L("done");
   WinDestroyMsgQueue(hmq);
   WinTerminate(hab);
   fclose(lg);
   return 0;
}
