/****************************** Module Header *******************************
*
* Module Name: getordinal.cmd
*
* Syntax: getordinal <apiname> <libfile> [<libfile> [...]]
*
* Batch for to retrieve an ordinal within a library for a given function.
* The API name is searched case insensitive.
*
* Copyright (c) WLan Project 2003
*
* $Id: getordinal.cmd,v 1.1 2004-06-21 20:39:15 warped Exp $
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
*****************************************************************************/

 '@ECHO OFF';
 call RxFuncAdd    'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
 call SysLoadFuncs
 fApiFound = 0;

 DO 1
    PARSE ARG ApiName LibList;
    ApiName = STRIP( ApiName);
    IF (ApiName = '') THEN
    DO
       SAY 'error: no API name specified.';
       rc = 87;
       LEAVE;
    END;

    IF (LibList = '') THEN
    DO
       SAY 'error: no libraries specified.';
       rc = 87;
       LEAVE;
    END;

    /* search required executable */
    ExecName = 'ILIB.EXE';
    LibExec = SysSearchPath( 'PATH', ExecName);
    IF (LibExec = '') THEN
    DO
       SAY 'error: program file' ExecName 'not found.';
       rc = 87;
       LEAVE;
    END;

    /* search all libraries */
    DO WHILE (LibList \= '')

       PARSE VAR LibList ThisLib LibList;
       IF (POS( '.', ThisLib) = 0) THEN
          ThisLib = ThisLib'.lib';

       Fullname = SysSearchPath( 'LIB', ThisLib);
       IF (Fullname = '') THEN
       DO
          SAY '- skipping' ThisLib', could not be found';
          ITERATE;
       END;

       TmpFile = SysTempFilename( VALUE('TMP',,'OS2ENVIRONMENT')'\ord???.txt');
       'CALL' LibExec Fullname','TmpFile'; >NUL 2>&1';
       IF (rc \= 0) THEN
       DO
          SAY '- error reading' ThisLib
          ITERATE;
       END;

       rc = SysFileSearch( ':'ApiName' (OFFSET', TmpFile, 'Line.');
       IF (Line.0 > 0) THEN
       DO
          DO i = 1 TO Line.0
             PARSE VAR Line.i Ordinal':'ApiName .;
             Ordinal = Ordinal + 0;
             SAY ApiName'() ->' ThisLib':'Ordinal;
             fApiFound = 1;
          END;
       END;


       rcx = SysFileDelete( TmpFile);
       IF (fApiFound) THEN
          LEAVE;
    END;

    IF (\fApiFound) THEN
    DO
       SAY 'error:' ApiName' not found.';
       rc = 2;
    END;

 END;

 RETURN( rc);

