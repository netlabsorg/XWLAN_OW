/*
 *      CHECKDEF.CMD - C.Langanke 2004
 *
 *      Syntax: checkdef <version info> <action> <basedir>
 *
 *    This program checks the version number of all definition files
 *    within the specified tree.
 *
 *    Valid actions:
 *      CHECK - display match/mismatch only
 *      SET   - sets version info (valid version info must be
 *              already present for that!)
 *      NEW   - sets new version info with new full version string
 *              specified (valid version info must be
 *              already present for that!)
 *      NEWQ  - same as NEW but suppress output message
 *
 *    Release tag must follow the following syntax:
 *      VENDORID - upper case character of vendor name
 *      Version  - major, minor and release number
 *
 *    Samples: SET NETLABS:1.00.00
 *             NEW @#netlabs.org/wlan:3.12.0#@##1## 2013-04-29 20:54        MACHINE::::001::@@  XWLAN 2003-2013
 *    Names including blanks are not supported !
 */
/* The first comment is used as online help text */
/*****************Module Header *******************************
*
* Module Name: checkdef.cmd
*
* Batch for to check version numbers in definition files
*
* Copyright (c) WLan Project 2003
*
* $Id$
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

 /* eventually show help */
 ARG Parm .
 IF ((Parm = '') | (POS('?', Parm) > 0)) THEN
 DO
    rc = ShowHelp();
    EXIT(ERROR.INVALID_PARAMETER);
 END;

 call RxFuncAdd    'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
 call SysLoadFuncs

 /* dafault values */
 GlobalVars = GlobalVars '';
 rc = ERROR.NO_ERROR;
 Quiet = 0;

 ValidActions = 'CHECK SET NEW NEWQ';


 DO 1

    /* get parm */
    PARSE ARG parmVar .
    thisParms = value( parmVar , , "OS2ENVIRONMENT" )
    thisParms = strip( strip( thisParms ), 'B', '"' )
  
    PARSE ARG VersionInfo Action BaseDir;

    IF (VersionInfo = 'REXXParms') THEN DO
        VersionInfo = thisParms
    END
    
    /*
    SAY 'VerInfo='VersionInfo
    SAY 'Action='Action
    SAY 'BaseDir='BaseDir
    */

    IF (VersionInfo = '') THEN
    DO
       SAY 'error: no version info specified.';
       rc = ERROR.INVALID_PARAMETER;
       LEAVE;
    END;

    /* check for valid action */
    IF (Action = '') THEN
       Action = 'C';
    ELSE
    DO
       Action = TRANSLATE( Action);
       IF (POS( Action, 'CHECK')) THEN
          Action = 'C';
       ELSE IF (POS( Action, 'SET')) THEN
          Action = 'S';
       ELSE IF (POS( Action, 'NEWQ')) THEN DO
          Action = 'N';
          Quiet = 1;
          END
       ELSE IF (POS( Action, 'NEW')) THEN
          Action = 'N';
       ELSE
       DO
          SAY 'error: invalid action' action 'specified.';
          rc = ERROR.INVALID_PARAMETER;
          LEAVE;
       END;
    END;

    IF (BaseDir = '') THEN
       BaseDir = '.';


    /* check all files */
    rc = SysFileTree( BaseDir'\*.def', 'File.', 'FOS');
    IF (rc \= ERROR.NO_ERROR) THEN
    DO
       SAY 'error in SysFileTree, rc='rc;
       LEAVE;
    END;

    IF (File.0 = 0) THEN
    DO
       SAY 'error: no module definition files found.';
       rc = ERROR.FILE_NOT_FOUND;
       LEAVE;
    END;

    DO i = 1 TO File.0
       rcx = ProcessDefFile( File.i, Action, VersionInfo);
    END;

 END;

 EXIT( rc);

/* ------------------------------------------------------------------------- */
HALT:
 SAY 'Abbruch durch Benutzer.';
 EXIT(ERROR.GEN_FAILURE);

/* ------------------------------------------------------------------------- */
ShowHelp: PROCEDURE EXPOSE (GlobalVars)

 /* show title */
 SAY;
 SAY Title;
 SAY;

 PARSE SOURCE . . ThisFile

 /* skip header */
 DO i = 1 TO 3
    rc = LINEIN(ThisFile);
 END;

 /* show help text */
 ThisLine = LINEIN(Thisfile);
 DO WHILE (ThisLine \= ' */')
    SAY SUBSTR(ThisLine, 7);
    ThisLine = LINEIN(Thisfile);
 END;

 /* close file */
 rc = LINEOUT(Thisfile);

 RETURN('');


/* ------------------------------------------------------------------------- */
ProcessDefFile: PROCEDURE EXPOSE (GlobalVars)
 PARSE ARG File, Action, VersionInfo;

 BldLevelStartTag = '@#';
 BldLevelEndTag   = '#@';
 fSetInfo = (Action = 'S' | Action = 'N');

 DO 1
    IF (File = '') THEN LEAVE;

    IF (STREAM( File, 'C', 'OPEN READ') \= 'READY:') THEN
    DO
       SAY '- error:' File 'could not be opened.';
       rc = ERROR.ACCESS_DENIED;
    END;

    NewFileContents = '';
    fDescriptionChanged = FALSE;

    DO WHILE (LINES( File) > 0)
       ThisLine = LINEIN( File);

       IF (TRANSLATE( WORD( ThisLine, 1)) = 'DESCRIPTION') THEN
       DO
          DescStart = WORDINDEX( ThisLine, 2);
          DescValue = SUBSTR( ThisLine, DescStart);
          DescStartLine = SUBSTR( ThisLine, 1, DescStart - 1);

          /* check and strip off quotes */
          QuoteStart = LEFT( DescValue, 1);
          QuoteEnd   = RIGHT( DescValue, 1);
          IF (QuoteStart \= QuoteEnd) THEN
          DO
             SAY '- error: DESCRIPTION syntax error in' File
             LEAVE;
          END;
          DescValue = SUBSTR( DescValue, 2, LENGTH( DescValue) - 2);

          /* check for BLDLEVEL tags and parse off */
          IF (LEFT( DescValue, 2) \= BldLevelStartTag) THEN
          IF (QuoteStart \= QuoteEnd) THEN
          DO
             SAY '- error: no BLDLEVEL signature in' File
             LEAVE;
          END;
          IF (POS( BldLevelEndTag, DescValue) = 0) THEN
          DO
             SAY '- error: no BLDLEVEL signature end tag in' File
             LEAVE;
          END;
          PARSE VAR DescValue(BldLevelStartTag)DescVersion(BldLevelEndTag)DescLiteral;
          IF (Action = 'N') THEN DO
            DescValue = VersionInfo
          END
          
          /* display status */
          CALL CHAROUT, '-' DescVersion ' - ' FILESPEC( 'N', File)' ';
          IF (DescVersion = VersionInfo) THEN
             SAY 'match';
          ELSE
          DO
             IF (fSetInfo) THEN
             DO
                IF (Quiet = 0) THEN SAY '*** changed ***';
                ThisLine = DescStartLine''QuoteStart''BldLevelStartTag''VersionInfo''BldLevelEndTag''DescLiteral''QuoteEnd;
                IF (Action = 'N') THEN DO
                  ThisLine = DescStartLine''QuoteStart''VersionInfo''QuoteEnd;
                  /*SAY 'DescValue=----->'DescValue'<-----'*/
                END
                fDescriptionChanged = TRUE;
             END;
             ELSE
                IF (Quiet = 0) THEN SAY '*** mismatch ***';
          END;


       END;

       /* contents for new file */
       IF (fSetInfo) THEN
          NewFileContents = NewFileContents''CrLf''ThisLine;
    END;

    IF ((fSetInfo) & (fDescriptionChanged)) THEN
    DO
       /* close and rewrite file */
       rcx = STREAM( File, 'C', 'CLOSE');

       /* write tmp file */
       Contents = SUBSTR( NewFileContents, 3);
       TmpFile = SysTempFilename( VALUE( 'TMP',,env)'\checkdef.???');
       IF (LINEOUT( TmpFile, Contents)) THEN
       DO
          SAY '- error: cannot write' TmpFile;
          EXIT( 99);
       END;
       rcx = LINEOUT( TmpFile);

       /* copy over file */
       'COPY' TmpFile File Redirection;
       IF (rc \= 0) THEN
       DO
          SAY '- error: cannot write' File;
          EXIT( 99);
       END;
       rcx = SysFileDelete( TmpFile);

    END;

 END;

 IF (File \= '') THEN
    rcx = STREAM( File, 'C', 'CLOSE');

 RETURN( ERROR.NO_ERROR);

