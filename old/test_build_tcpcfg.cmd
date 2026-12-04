ECHO OFF
REM Test build tcpcfg with OpenWatcom
SET WATCOM=C:\WATCOM
SET PATH=%WATCOM%\binp;%WATCOM%\binw;%PATH%
SET BEGINLIBPATH=%WATCOM%\binp\dll;C:\OS2\DLL
SET INCLUDE=%WATCOM%\h;%WATCOM%\h\os2;C:\OS2TK45\h;C:\USR\INCLUDE;C:\USR\INCLUDE\386;C:\Programs\ibmcxxo\include;C:\WPSTK\include;D:\Projects\Network\XWLAN\src\gui\common\xwp\include;D:\Projects\Network\XWLAN\config;D:\Projects\Network\XWLAN\compile;D:\Projects\Network\XWLAN\src\gui\common;D:\Projects\Network\XWLAN\src\lib\drvapi;D:\Projects\Network\XWLAN\src\lib\tcpcfg;D:\Projects\Network\XWLAN\src\lib\dim;D:\Projects\Network\XWLAN\src\lib\wpacli;D:\Projects\Network\XWLAN\src\lib\dltcp;D:\Projects\Network\XWLAN\src\lib\trcapi;D:\Projects\Network\XWLAN\src\lib\cprofile;D:\Projects\Network\XWLAN\src\nls\common
SET LIB=C:\OS2TK45\lib;C:\USR\LIB;C:\WPSTK\lib\watcom
SET WIPFC=%WATCOM%\WIPFC

D:
CD D:\Projects\Network\XWLAN\src\lib\tcpcfg
wmake -f makefile_watcom
ECHO Build completed with errorlevel: %ERRORLEVEL%
