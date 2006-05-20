/*****************Module Header *******************************
*
* Module Name: setlang.cmd
*
* Batch for to override the system language
*
* Copyright (c) WLan Project 2003
*
* $Id: setlang.cmd,v 1.3 2006-05-20 13:18:26 cla Exp $
*
* ===========================================================================
*
* This file is part of the WLan Project and is free software.  You can
* redistribute it and/or modify it under the terms of the GNU Library General
* Public License as published by the Free Software Foundation, in version 2
* as it comes in the "COPYING.LIB" file of the WLan Project CVS tree.
* This library is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Library General Public
* License for more details.
*
****************************************************************************/

 rc = 0;
 IniAppName   = 'WifiState';
 IniAppName   = 'Wireless LAN Monitor:Properties';
 IniKeyName   = 'ForceLanguage';
 LanguageList = 'eng deu sve';


 DO 1
    /* check parm */
    PARSE ARG Parm;
    Language = STRIP( LOWER( Parm));

    SELECT
       WHEN (Language = '') THEN
       DO
          PARSE VALUE SysIni( , IniAppName, IniKeyName) WITH Language'0'x;
          IF (Language == 'ERROR:') THEN
             SAY 'using default language: eng';
          ELSE
             SAY 'using language:' Language;
          LEAVE;
       END;

       WHEN (Language = '*') THEN
       DO
          SAY 'setting language to: default eng';
          rcx = SysIni(  , IniAppName, IniKeyName, 'DELETE:');
       END;

       WHEN (LENGTH( Language) \= 3) THEN
       DO
          SAY 'error: invalid language identifier specified.';
          rc = 87; /* ERROR_INVALID_PARAMETER */
       END;

       OTHERWISE
       DO
          rcx = SysIni(  , IniAppName, IniKeyName, Language'0'x);
          PARSE VALUE SysIni( , IniAppName, IniKeyName) WITH Language'0'x;
          IF (Language == 'ERROR:') THEN
             SAY 'error setting language !';
          ELSE
             SAY 'setting language to:' Language;
       END;

    END;

 END;

 RETURN( rc)

/* ------------------------------------------------------------------------- */
LOWER: PROCEDURE

 Lower = 'abcdefghijklmnopqrstuvwxyzÑîÅ';
 Upper = 'ABCDEFGHIJKLMNOPQRSTUVWXYZéôö';

 PARSE ARG String
 RETURN(TRANSLATE(String, Lower, Upper));

