/**/


 call RxFuncAdd    'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
 call SysLoadFuncs

 IniAppname = 'Wireless LAN Monitor:Properties';
 OptionList = 'Debug_TcpConfigCommands Debug_ConnectionData';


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
       SAY '-' ThisKey;
       IF (fDebug) THEN
          DebugValue = fDebug'0'x
       else
          DebugValue = 'DELETE:';
       rcx = SysIni(, IniAppname, ThisKey, DebugValue);
    END;

 END;

 RETURN( 0);

