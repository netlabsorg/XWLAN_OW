/* 20130126 Andreas Buchinger (AB) */
/*
    Script to set up environment settings for building xwlan
*/

/* first check if 4OS2 is our command processor */
Address CMD '@set 4os2test_env=%@eval[2 + 2]';
if (value('4os2test_env',, 'OS2ENVIRONMENT') = '4') then
  'set 4os2test_env=1';
else
  'set 4os2test_env=';

/* Path to you lokal xwp plugin directory */
'set XWP_PLUGINPATH=m:\xworkplace\plugins\xcenter'

/* do not use both of below settings together cause then printf would be linked 2 times, 20180926 still true? */
 'set DEBUG=1'
 'set PMPRINTF='      /* include own printf.c if set */
 'set _PMPRINTF_=1'   /* use pmprintf.dll for debug messages */
 'set PMPRINTFDIR=p:\util\pmprintf'

/* Compiler vac3 must be set for vac3.08 and vac3.65 */
'set CFG_COMPILER=vac3'
'set CFG_WARPTK=V4'
'set CFG_TREE=DEV'
'set CFG_MT=1'

/* Additional setting when using vac3.65 is done via icc365 own setenv.cmd */
/*'REM set COMPILER365=yes' */
'set CPPLOCAL='

/* Clear watcom environment as otherwise rules.in falsely thinks we are using watcom */
'set watcom='

/* Clear include do not use local settings */
'set include='

/* Set environment for os2 toolkit */
/* When not set in config.sys this is done with a script usually located in
    your toolkit directory. Called setenv.cmd or similar. On my systems I use a script
    called envtk45.cmd located in one of the directories in my PATH for this task */
'call envtk45.cmd %1'

/* Used compiler environment must be set before calling wtkenv */
/* When not set in config.sys this is done with a script usually located in
    your compilers root directory. Called setenv.cmd or similar. On my
    systems I use a script called envicc365.cmd loacated in one of the directories
    in my PATH for this task */
'call envicc365.cmd %1'
"@echo Don't forget to edit the hack at the beginning of rules.in (COMPILER365, CPPLOCAL) !!!!!"

/* Optionaly use os2 toolkit v4.5 headers
   When not commented out corrects envar INCLUDE to point to toolkit v4.5 first */
/*'call envtk45.cmd'*/

/* set up Workplace Shell Toolkit */
'call p:\wpstk170\bin\wtkenv.cmd vac3.65'

/* put %unixroot%\usr\libexec\bin\find.exe out of the way */
'call set path=m:\os2;%path%'

