@REM
@REM This script copies all necessary files to ..\xwlan_ship directory and zip it all
@REM together for distribution
@REM
@REM A full release build have to be done before.
@REM
@REM This script may use 4os2 extensions. Not tested with plain cmd.exe.
@REM
@REM 20140616 AB, initial
@REM 20140623 AB, added wpa_supplicant
@REM 20140927 AB, copy only wpa_supplicant.exe not complete package and add deb.cmd
@REM 20150223 AB, cleanup some unnecessary files and added clean option, without 'clean'
@REM              only changed files are updated
@REM 20171208 AB, added upload .txt file
@REM 20181011 AB, better option checking (/clean & clean)
@REM
@REM

@IF NOT "%1". == "". GOTO SkipHelp
@echo Use with option 'clean' to clean up directories first

:SkipHelp
@IF %1. == CLEAN. GOTO Clean
@IF %1. == /CLEAN. GOTO Clean

@IF "%1". == "". GOTO NoClean
@echo Unknown option %1
@GOTO END

:Clean
@echo ...cleaning up
@del /SQYX ..\xwlan_ship\*
:NoClean

@if NOT DIREXIST ..\xwlan_ship                          ( md ..\xwlan_ship )
@if NOT DIREXIST ..\xwlan_ship\xcenter                  ( md ..\xwlan_ship\xcenter )
@if NOT DIREXIST ..\xwlan_ship\xcenter\xwlan            ( md ..\xwlan_ship\xcenter\xwlan )
@REM if NOT DIREXIST ..\xwlan_ship\wpa_supplicant           ( md ..\xwlan_ship\wpa_supplicant )

@copy /U .\release\wlanstat.exe                         ..\xwlan_ship\xcenter\.
@copy /U .\release\wlanstat.xqs                         ..\xwlan_ship\xcenter\.
@copy /U .\release\xwlan.dll                            ..\xwlan_ship\xcenter\.
@copy /U .\release\*.dim                                ..\xwlan_ship\xcenter\xwlan\.
@copy /U .\release\xwlbind.dll                          ..\xwlan_ship\xcenter\xwlan\.

@copy /U .\release\xwlprf.exe                           ..\xwlan_ship\xcenter\xwlan\.
@copy /U .\release\xwlprf.xqs                           ..\xwlan_ship\xcenter\xwlan\.
@copy /U .\release\dimtest.exe                          ..\xwlan_ship\xcenter\xwlan\.
@copy /U .\release\dimtest.xqs                          ..\xwlan_ship\xcenter\xwlan\.

@copy /U .\compile\*.hlp                                ..\xwlan_ship\xcenter\xwlan\.
@copy /U .\compile\*.inf                                ..\xwlan_ship\xcenter\xwlan\.

@copy /U .\release\*.nls                                ..\xwlan_ship\xcenter\xwlan\.

@copy /U .\src\ship\*                                   ..\xwlan_ship\.

@copy /U .\src\ship\wpa_supplicant\wp*                  ..\xwlan_ship\xcenter\xwlan\.
@REM ToDo: .conf file is needed in next dir too for wlanstat
@copy /U .\src\ship\wpa_supplicant\wp*conf              ..\xwlan_ship\xcenter\.

@copy /U .\bin\deb.cmd                                  ..\xwlan_ship\xcenter\.

@copy /U .\src\upload\xwlan314.txt                      ..\xwlan_ship\.

@cd ..\xwlan_ship
@REM perfect solution would extract version from config.in but...
@zip -r xwlan314.zip *

@cd ..\trunk
:END

