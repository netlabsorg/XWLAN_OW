@REM clean up output directories and copy wpa_supplicant into it's place for testing new builds
@REM run to make a full rebuild
@REM
@REM 20141030 AB

call nmake clean

md debug
copy src\ship\wpa_supplicant\wpa_supplicant.exe .\debug
md release
copy src\ship\wpa_supplicant\wpa_supplicant.exe .\release
