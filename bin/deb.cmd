/**/


 call RxFuncAdd    'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
 call SysLoadFuncs

 IniAppname = 'Wireless LAN Monitor:Properties';
 OptionList = 'Debug_TcpConfigCommands';


 DO 1

    /* check parms */
    ARG Parm .;
    SELECT
       WHEN (Parm = 'ON')  THEN fDebug = 1;
       WHEN (Parm = 'OFF') THEN fDebug = 0;
       OTHERWISE                fDebug = 1;
    END;

    CALL CHAROUT, 'turning debug ';
    IF (fDebug) THEN
       SAY 'on.';
    ELSE
       SAY 'off.';

    DO WHILE (OptionList \= '')
       PARSE VAR OptionList ThisKey OptionList;
       IF (fDebug) THEN
          rcx = SysIni(, IniAppname, ThisKey, fDebug'0'x);
       ELSE
          rcx = SysIni(, IniAppname, ThisKey, 'DELETE:');
    END;

 END;

 RETURN( 0);

