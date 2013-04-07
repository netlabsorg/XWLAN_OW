/*****************Module Header *******************************
*
* Module Name: setdeb.cmd
*
* Batch for to force access to the monitor profile data for DEBUG mode,
* even if no driver is installed or access is not exclusively granted
*
* Copyright (c) WLan Project 2003
*
* $Id: setdeb.cmd,v 1.1 2004-06-21 20:39:15 warped Exp $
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
 IniKeyName   = 'DebugForceDataAccess';

 DO 1
    /* check parm */
    PARSE ARG Parm;
    Val = STRIP( Parm);

    SELECT
       WHEN (Val = '') THEN
       DO
          Setting = SysIni( , IniAppName, IniKeyName);
          IF (Setting = 'ERROR:') THEN
             SAY 'debug not set';
          ELSE
             SAY 'debug is set';
          LEAVE;
       END;

       WHEN (Val = '-') THEN
       DO
          SAY 'setting debug to: off';
          rcx = SysIni(  , IniAppName, IniKeyName, 'DELETE:');
       END;

       WHEN (Val = '+') THEN
       DO
          rcx = SysIni(  , IniAppName, IniKeyName, REVERSE( RIGHT( D2C( 1), 4, '0'x)));
          Setting = SysIni( , IniAppName, IniKeyName);
          IF (Setting == 'ERROR:') THEN
             SAY 'error setting debug !';
          ELSE
             SAY 'setting debug to: on';
       END;

       OTHERWISE
       DO
          SAY 'error: invalid value specified.';
          rc = 87; /* ERROR_INVALID_PARAMETER */
       END;

    END;


 END;

 RETURN( rc)

