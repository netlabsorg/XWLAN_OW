@REM copy all *.c files into debug dir so idebug can find it
@REM only run before starting a debug session with idebug.exe
@REM
@REM 20141030 AB

copy /U  e:\_WORK\XWLAN\TRUNK\debug\*.exe debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\gui\common\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\gui\wlanstat\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\gui\xwlan\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\gui\xwlbind\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\cprofile\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\dim\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\dim\genmac\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\dim\genprism\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\dltcp\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\drvapi\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\tcpcfg\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\trcapi\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\lib\wpacli\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\vio\dimtest\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\vio\llaecs\*.c debug\.
copy /U  e:\_WORK\XWLAN\TRUNK\src\vio\xwlprf\*.c debug\.

