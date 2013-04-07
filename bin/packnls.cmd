/*
 *      PACKNLS.CMD - V1.0 C.Langanke 2008
 *
 *      Syntax: PACKNLS
 *      
 *      packs the NLS files for all languages.
 *      See variable ReqVars for required environment variables.
 */
/****************************** Module Header *******************************
*
* Module Name: packnls.cmd
*
* Batch for to pack NLS files for translation.
*
* Copyright (c) WLan Project 2003
*
* $Id: packnls.cmd,v 1.2 2008-01-16 20:25:47 cla Exp $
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

 SIGNAL ON HALT

 TitleLine = STRIP(SUBSTR(SourceLine(2), 3));
 PARSE VAR TitleLine CmdName'.CMD 'Info
 Title     = CmdName Info

 env          = 'OS2ENVIRONMENT';
 TRUE         = (1 = 1);
 FALSE        = (0 = 1);
 CrLf         = '0d0a'x;
 Redirection  = '> NUL 2>&1';
 '@ECHO OFF'

 /* OS/2 Error codes */
 ERROR.NO_ERROR           =   0;
 ERROR.INVALID_FUNCTION   =   1;
 ERROR.FILE_NOT_FOUND     =   2;
 ERROR.PATH_NOT_FOUND     =   3;
 ERROR.ACCESS_DENIED      =   5;
 ERROR.NOT_ENOUGH_MEMORY  =   8;
 ERROR.INVALID_FORMAT     =  11;
 ERROR.INVALID_DATA       =  13;
 ERROR.NO_MORE_FILES      =  18;
 ERROR.WRITE_FAULT        =  29;
 ERROR.READ_FAULT         =  30;
 ERROR.GEN_FAILURE        =  31;
 ERROR.INVALID_PARAMETER  =  87;
 ERROR.ENVVAR_NOT_FOUND   = 203;

 GlobalVars = 'Title CmdName CrLf env TRUE FALSE Redirection ERROR.';

 call RxFuncAdd    'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
 call SysLoadFuncs

 /* dafault values */
 GlobalVars = GlobalVars '';
 rc = ERROR.NO_ERROR;

 EnvScript = 'compile\project.cmd'

 ReqVars =  'XWLAN_BUILD_NLSTARGETDIR FILESTEM VERSION_MAJOR VERSION_MINOR',
            'NLS_SOURCEFILES NLS_INCLUDEFILES NLSSUPPORTED';
 GlobalVars = GlobalVars ReqVars;


 DO 1
    /* check for required files */
    IF (\FileExist( EnvScript)) THEN
    DO
       SAY CmdName': error:' EnvScript 'not found';
       rc = ERROR.FILE_NOT_FOUND;
       LEAVE;
    END;
    'CALL' EnvScript;

    /* get required values from environment */
    VarList = ReqVars;
    DO WHILE (VarList \= '')
       PARSE VAR VarList ThisVar VarList;
       VarValue = VALUE( ThisVar,,env);
       IF (VarValue = '') THEN
       DO
          SAY CmdName': error: variable' ThisVar 'not set';
          rc = ERROR.ENVVAR_NOT_FOUND;
          LEAVE;
       END;
       IF (rc \= ERROR.NO_ERROR) THEN LEAVE;
       INTERPRET( ThisVar'= VarValue');
    END;

    /* create default pack */
    rc = CreateNlsPack();

    /* create all additional packs */
    LanguageList = NLSSUPPORTED;
    DO WHILE (LanguageList \= '')
       PARSE VAR LanguageList ThisLanguage LanguageList;
       rc = CreateNlsPack( ThisLanguage);
    END;

 END;

 EXIT( rc);

/* ------------------------------------------------------------------------- */
HALT:
 SAY 'Abbruch durch Benutzer.';
 EXIT(ERROR.GEN_FAILURE);

/* ------------------------------------------------------------------------- */
FileExist: PROCEDURE
 PARSE ARG FileName

 RETURN(STREAM(Filename, 'C', 'QUERY EXISTS') > '');

/* ========================================================================= */
CreateNlsPack: PROCEDURE EXPOSE (GlobalVars)
 PARSE ARG Language;

 rc = ERROR.NO_ERROR;

 DO 1
    SELECT
       WHEN (Language = '') THEN
       DO
          LanguageId    = 'eng';
          ZipStemSuffix = '_nls.zip';
       END;
       OTHERWISE
       DO
          LanguageId    = Language;
          ZipStemSuffix = '_nls_'Language'.zip';
       END;
    END;

    /* determine name of zip file */
    ZipName = XWLAN_BUILD_NLSTARGETDIR'\'FILESTEM''VERSION_MAJOR''VERSION_MINOR''ZipStemSuffix;

    /* exchange language id in file list */
    SourceFiles  = StrReplace( NLS_SOURCEFILES,  'eng', LanguageId);
    IncludeFiles = StrReplace( NLS_INCLUDEFILES, 'eng', LanguageId);

    /* create tmp directory and copy files */
    TmpDir = SysTempFilename( VALUE('TMP',,env)'\xwlannls.???');
    rcx = CopyFiles( TmpDir,           SourceFiles);
    rcx = CopyFiles( TmpDir'\include', IncludeFiles);

    /* write script file */
    ScriptFile = TmpDir'\make.cmd';
    rc = LINEOUT( ScriptFile, '@ECHO OFF');
    rc = LINEOUT( ScriptFile, ' SETLOCAL');
    rc = LINEOUT( ScriptFile, ' SET INCLUDE=include;%INCLUDE%');
    rc = LINEOUT( ScriptFile, ' CALL HTEXT xwlani'LanguageId'.txt');
    rc = LINEOUT( ScriptFile);

    /* set timestamp for files */
    'call touchrel' TmpDir;

    /* pack zip file */
    CurrentDir = DIRECTORY();
    rcx = DIRECTORY( TmpDir);
    rcx = SysFileDelete( ZipName);
    'zip -qro' ZipName '. -i *';
    rcx = DIRECTORY( '..');
    rcx = DIRECTORY( CurrentDir);

    /* cleanup */
    'call kd' TmpDir;

 END
 RETURN( rc);

/* ========================================================================= */
StrReplace: PROCEDURE EXPOSE (GlobalVars)
 PARSE ARG str, old, new

 DO 1
    IF (old = new) THEN LEAVE;
    p = POS( old, str);
    DO WHILE (p > 0)
       str = OVERLAY( new, str, p);
       p = POS( old, str);
    END;
 END;
 RETURN( str);

/* ========================================================================= */
CopyFiles: PROCEDURE EXPOSE (GlobalVars)
 PARSE ARG TargetDir, FileList;

 rc = ERROR.NO_ERROR;

 DO 1
    /* create directory */
    rcx = SysMkDir( TargetDir);

    /* create all additional packs */
    DO WHILE (FileList \= '')
       PARSE VAR FileList ThisFile FileList;
       'COPY' ThisFile TargetDir '>NUL';
       IF (rc \= ERROR.NO_ERROR) THEN
       DO
          SAY CmdName': error: cannot copy' ThisFile;
          LEAVE;
       END;
    END;

 END;

 RETURN( rc);

