/* wpactl.c - talk to wpa_supplicant's UDP control interface like XWLAN does
 *   wpactl <file>        one command per line; prints the reply of each
 * (diagnostics only)
 */
#define INCL_DOS
#include <os2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TCPV40HDRS
#define BSD_SELECT
#include <types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

#define PORT 9877

static int s;
static char cookie[128];

static int cmd(const char *c, char *rep, int cb)
{
   char buf[1024];
   struct timeval tv = {2, 0};
   fd_set rfds;
   int n;

   if (cookie[0]) sprintf(buf, "%s %s", cookie, c); else strcpy(buf, c);
   if (send(s, buf, strlen(buf), 0) < 0) return -1;
   for (;;)
   {
      FD_ZERO(&rfds); FD_SET(s, &rfds);
      tv.tv_sec = 2; tv.tv_usec = 0;
      n = select(s + 1, &rfds, NULL, NULL, &tv);
      if (n <= 0) { strcpy(rep, "(timeout)"); return 0; }
      n = recv(s, rep, cb - 1, 0);
      if (n < 0) return -1;
      rep[n] = 0;
      if (n > 0 && rep[0] == '<') { printf("   event: %s\n", rep); continue; }
      while (n > 0 && rep[n - 1] <= ' ') rep[--n] = 0;
      return n;
   }
}

int main(int argc, char **argv)
{
   struct sockaddr_in local, dest;
   char rep[1024], line[512];
   FILE *f;
   int i;

   if (argc < 2) return 1;
   sock_init();
   s = socket(PF_INET, SOCK_DGRAM, 0);
   memset(&local, 0, sizeof(local));
   local.sin_family = AF_INET; local.sin_addr.s_addr = htonl(((127 << 24) | 1));
   if (bind(s, (struct sockaddr *)&local, sizeof(local)) < 0) { printf("bind failed\n"); return 2; }
   memset(&dest, 0, sizeof(dest));
   dest.sin_family = AF_INET; dest.sin_addr.s_addr = htonl(((127 << 24) | 1)); dest.sin_port = htons(PORT);
   if (connect(s, (struct sockaddr *)&dest, sizeof(dest)) < 0) { printf("connect failed\n"); return 3; }

   for (i = 0; i < 10; i++)
   {
      cookie[0] = 0;
      if (cmd("GET_COOKIE", rep, sizeof(rep)) > 0 && strcmp(rep, "(timeout)")) { strncpy(cookie, rep, sizeof(cookie) - 1); break; }
      DosSleep(200);
   }
   printf("GET_COOKIE -> [%s]\n", cookie);
   cmd("ATTACH", rep, sizeof(rep));
   printf("ATTACH -> [%s]\n", rep);

   f = fopen(argv[1], "r");
   if (!f) return 4;
   while (fgets(line, sizeof(line), f))
   {
      int n = strlen(line);
      while (n > 0 && line[n - 1] <= ' ') line[--n] = 0;
      if (!n) continue;
      cmd(line, rep, sizeof(rep));
      /* hide a psk value in the output */
      if (strstr(line, " psk ")) printf("%s -> [%s]\n", "SET_NETWORK ... psk <hidden>", rep);
      else printf("%s -> [%s]\n", line, rep);
   }
   fclose(f);
   return 0;
}
