/* inidump.c - list the XWLAN keys in OS2.INI (diagnostics only)
 *   inidump [app]    default app: "Wireless LAN Monitor:Properties"
 */
#define INCL_DOS
#define INCL_WIN
#define INCL_WINSHELLDATA
#include <os2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
   PSZ pszApp = (argc > 1) ? (PSZ)argv[1] : (PSZ)"Wireless LAN Monitor:Properties";
   ULONG cb = 0, i;
   PSZ keys, k;

   if (!PrfQueryProfileSize(HINI_USER, pszApp, NULL, &cb) || !cb)
   {
      printf("no keys for [%s]\n", pszApp);
      return 1;
   }
   keys = (PSZ)calloc(1, cb + 2);
   PrfQueryProfileData(HINI_USER, pszApp, NULL, keys, &cb);
   for (k = keys; *k; k += strlen(k) + 1)
   {
      ULONG cbv = 0;
      if (PrfQueryProfileSize(HINI_USER, pszApp, k, &cbv) && cbv)
      {
         PBYTE v = (PBYTE)calloc(1, cbv + 1);
         PrfQueryProfileData(HINI_USER, pszApp, k, v, &cbv);
         printf("%-32s (%lu) ", k, cbv);
         if (cbv && v[cbv - 1] == 0 && strlen((char *)v) == cbv - 1)
            printf("\"%s\"", (char *)v);
         else
            for (i = 0; i < cbv && i < 16; i++) printf("%02x ", v[i]);
         printf("\n");
         free(v);
      }
   }
   return 0;
}
