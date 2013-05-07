/*  REXX script to generate a buildlevel string for .def files

    For use with xwlan. Uses enviroment variable %hostname% as build machine entry.
    Date/Time is current build date/time.
    Version/revision/.../years are taken from config.in. YEARS is the last entry
    from config.in which will be processed. Rest of the file after YEARS is not used
    for buildlevel.
    
    This script uses checkdef.cmd to set description string in .def file.
    
    ARG(1) is directory for config.in
    ARG(2) when set 1 or 2 outputs additional messages usefull for debuging this script

    20130422 AB initial (adopted from 4os2)

*/

VendorName = 'NETLABS'  /* no more than 31 chars */
BuildMachine = value('hostname',,'OS2ENVIRONMENT')
ASD      = ''
Language = ''           /* f.i. EN or empty string */
Country  = ''           /* f.i. AT or empty string */
CPU      = ''           /* U for uniprocessor or empty string */
FixPack  = ''           /* */
Description = 'XWLAN - Wireless LAN Monitor XCenter Widget - Copyright WLan Project'

/* process command line parameters
called with second parameter (fTrace) 1 outputs debug messages
called with second parameter (fTrace) 2 outputs even more debug info   */

fTrace = 0
PARSE ARG ConfigDir fTrace

/* limit vendor name */
IF LENGTH(VendorName) > 31 THEN DO
    VendorName = LEFT(VendorName,31)
END

/* get version info from config.in */
file = ConfigDir'\config.in'
IF fTrace > 0 THEN SAY 'ConfigFile='file
IF (lines(file) = 0) THEN SAY '- error:' file 'could not be opened.';

DO WHILE lines(file) > 0
    line = LINEIN(file)
    pos = LASTPOS('VERSION_MAJOR' , line)
    IF pos > 0 THEN DO
        line=TRANSLATE(line, ' ', '=')
        ver_maj = WORD(line, pos + 1)
        IF fTrace > 0 THEN SAY 'Major='ver_maj
    END
    pos = LASTPOS('VERSION_MINOR' , line)
    IF pos > 0 THEN DO
        line=TRANSLATE(line, ' ', '=')
        ver_min = WORD(line, pos + 1)
        IF fTrace > 0 THEN SAY 'Minor='ver_min
    END
    pos = LASTPOS('REVISION' , line)
    IF pos > 0 THEN DO
        line=TRANSLATE(line, ' ', '=')
        ver_rev = WORD(line, pos + 1)
 /*       ver_rev = LEFT(ver_rev, WORDLENGTH(ver_rev, 1) - 1);
        ver_rev = RIGHT(ver_rev, WORDLENGTH(ver_rev, 1) - 1); */
        IF fTrace > 0 THEN SAY 'Revision='ver_rev
    END
    pos = LASTPOS('BUILD' , line)
    IF pos > 0 THEN DO
        line=TRANSLATE(line, ' ', '=')
        ver_build = WORD(line, pos + 1)
        IF fTrace > 0 THEN SAY 'Build='ver_build
    END
    pos = LASTPOS('PATCH' , line)
    IF pos > 0 THEN DO
        line=TRANSLATE(line, ' ', '=')
        ver_patch = WORD(line, pos + 1)
        IF fTrace > 0 THEN SAY 'Patch='ver_patch
    END
    pos = LASTPOS('YEARS' , line)
    IF pos > 0 THEN DO
        line=TRANSLATE(line, ' ', '=')
        ver_years = WORD(line, pos + 1)
        IF fTrace > 0 THEN SAY 'Years='ver_years
        /* do not process rest of the file */
        LEAVE
    END
END 

/* Append years to description string */
Description = Description' 'ver_years 
 
IF WORDLENGTH(ver_rev, 1) > 0 THEN ver_min = ver_min'.'ver_rev
IF fTrace > 0 THEN SAY 'Version='ver_maj'.'ver_min

/* limit max. build string length */
IF LENGTH(ver_build) > 7 THEN ver_build = LEFT(ver_build,7)

/* compose date and time strings */
datetime = DATE('S')
datetime = INSERT('-', datetime ,6)
datetime = INSERT('-', datetime ,4)
time = TIME()
time = TRANSLATE(time, ' ', ':')
hour = WORD(time, 1)
minu=  WORD(time, 2)
IF LENGTH(hour) < 2 THEN hour = INSERT('0',hour)
IF LENGTH(minu) < 2 THEN minu = INSERT('0',minu)
time = hour':'minu
/* datetime = year'-'month'-'day' 'time */
datetime = datetime' 'time
IF fTrace > 1 THEN SAY 'datetime='datetime

/* compose Feature string (:ASD:EN:US:4b:U:8101) */
Feature=':'ASD':'Language':'Country':'ver_build':'CPU':'FixPack
IF fTrace > 1 THEN  SAY 'Feature='Feature 

/* build time stamp und build machine string */
/* date/time have to be 26 chars (leading ' ' required) */
IF LENGTH(BuildMachine) > 11 THEN DO
    BuildMachine = LEFT(BuildMachine, 11)
    END
bldmachlen = LENGTH(BuildMachine)
IF fTrace > 1 THEN SAY 'bldmach='BuildMachine'<-- len='bldmachlen
datimmach = LEFT(datetime, 24)
datimmach = datimmach' 'BuildMachine
IF fTrace > 1 THEN SAY datimmach'<--'

/* bldlevel do not display more than 79 characters */
IF LENGTH(Description) > 79 THEN DO
    Description = LEFT(Description, 79)
    SAY 'Description lenght corrected'
    END


FullString = "@#"VendorName':'ver_maj'.'ver_min'#@##1## 'datimmach''Feature'@@  'Description""
IF fTrace > 1 THEN SAY FullString

param = value('REXXParms', FullString,'OS2ENVIRONMENT')
'@call checkdef.cmd REXXParms new '
