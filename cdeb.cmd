@REM copy all *.c files into debug dir so idebug can find it
@REM only run before starting a debug session with idebug.exe
@REM
@REM 20141030 AB initial
@REM 20171216 AB changed to relative path

copy /U  .\debug\*.exe debug\.
copy /U  .\src\gui\common\*.c debug\.
copy /U  .\src\gui\wlanstat\*.c debug\.
copy /U  .\src\gui\xwlan\*.c debug\.
copy /U  .\src\gui\xwlbind\*.c debug\.
copy /U  .\src\lib\cprofile\*.c debug\.
copy /U  .\src\lib\dim\*.c debug\.
copy /U  .\src\lib\dim\genmac\*.c debug\.
copy /U  .\src\lib\dim\genprism\*.c debug\.
copy /U  .\src\lib\dltcp\*.c debug\.
copy /U  .\src\lib\drvapi\*.c debug\.
copy /U  .\src\lib\tcpcfg\*.c debug\.
copy /U  .\src\lib\trcapi\*.c debug\.
copy /U  .\src\lib\wpacli\*.c debug\.
copy /U  .\src\vio\dimtest\*.c debug\.
copy /U  .\src\vio\llaecs\*.c debug\.
copy /U  .\src\vio\xwlprf\*.c debug\.



