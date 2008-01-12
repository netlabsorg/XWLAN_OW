# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor helpfiles makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.13 2008-01-12 22:28:09 cla Exp $
#
# ===========================================================================
#
# This file is part of the WLan Project and is free software.  You can
# redistribute it and/or modify it under the terms of the GNU General
# Public License as published by the Free Software Foundation, in version 2
# as it comes in the "COPYING" file of the WLan Project CVS tree.
# This program is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
# for more details.
#
# ***************************************************************************

STEM=xwlan
NLSHELPLIST=eng $(NLSSUPPORTED)

# include configuration (compiler options),
# also defines $(BINDIR), $(INCDIR) etc.
BASEDIR=..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=Wireless LAN Monitor helpfiles makefile
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif

INCLUDEDFILES=\
$(CFGHEADER) \
$(CFGDIZ) \
$(CFGCMD) \
*$(NLS).inc \
title.inc \
common\*.$(NLS) \
..\nls\common\common$(NLS).rch \
..\ship\xcenter\xwlan\script\samples\xwlan*.cmd \
..\gui\common\bmp\*

# --- definitions for this makefile

FILESTOCLEAN= \
 $(CMPDIR)\file_id.diz\
 $(CMPDIR)\$(STEM)*.ipf\
 $(CMPDIR)\$(STEM)*.hlp\
 $(CMPDIR)\$(STEM)*.inf\
 $(CMPDIR)\$(STEM)ipf.rch

!ifdef NLS
!if "$(TYPE)" == "INF"
TARGET=$(CMPDIR)\$(STEM)$(NLS).inf
!ifndef PANEL
PANEL=Wireless
!endif
!endif
!if "$(TYPE)" == "HLP"
TARGET=$(CMPDIR)\$(STEM)$(NLS).hlp
!ifndef PANEL
PANEL=Wireless
!endif
!endif
!ifndef TYPE
!error internal error: invalid type
!endif
!endif

# --- extend include path for bitmaps etc
INCLUDE=common;..\nls\common;..\gui\common\bmp;..\ship\xcenter\xwlan\script\samples;$(INCLUDE)

# --- generic pseudotargets

# --- rebuild only


!ifdef NLS
ALL:
!else
ALL:
  @for %%a in ($(NLSHELPLIST)) do @$(MAKE) $(ARG) /nologo BUILD TYPE=HLP NLS=%%a CALLED=1
  @for %%a in ($(NLSHELPLIST)) do @$(MAKE) $(ARG) /nologo BUILD TYPE=INF NLS=%%a CALLED=1
  @echo $(ENDMSG)
!endif

# --- show always, rebuild if new

VIEW: SHOW

VIEWINF: SHOWINF

!ifdef NLS
SHOW: BUILD
   start view $(TARGET) $(PANEL)

SHOWINF: SHOW
!else
SHOW:
  @for %%a in ($(NLSHELPLIST)) do @$(MAKE) $(ARG) /nologo ALL  TYPE=HLP NLS=%%a CALLED=1
  @for %%a in ($(NLSHELPLIST)) do @$(MAKE) $(ARG) /nologo SHOW TYPE=INF NLS=%%a CALLED=1
  @echo $(ENDMSG)

SHOWINF:
  @for %%a in ($(NLSHELPLIST)) do @$(MAKE) $(ARG) /nologo SHOW TYPE=INF NLS=%%a CALLED=1
  @echo $(ENDMSG)
!endif

!ifdef XWP_PLUGINPATH
INSTALL: ALL
    @-md $(XWP_PLUGINPATH)\xwlan >NUL 2>&1
    @echo Installing Helpfiles for XWLan XCenter Widget...
    @copy $(CMPDIR)\xwlan???.hlp $(XWP_PLUGINPATH)\xwlan
    @copy $(CMPDIR)\xwlan???.inf $(XWP_PLUGINPATH)\xwlan
    @echo $(ENDMSG)
!else
INSTALL:
!error environment variable XWP_PLUGINPATH not set
!endif

# --- rebuild outdated, show new HLPs only

NEW:
  @for %%a in ($(NLSHELPLIST)) do @$(MAKE) $(ARG) /nologo BUILD  SHOWIFNEW=1 NLS=%%a CALLED=1
  @for %%a in ($(NLSHELPLIST)) do @$(MAKE) $(ARG) /nologo BUILDINF SHOWIFNEW=1 NLS=%%a CALLED=1

# --- build pseudo subtargets

BUILD: $(TARGET)

# --- cleanup

CLEAN:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
    @echo $(ENDMSG)

!include $(BASEDIR)\config\common.in

# --- buld hep and inf files

$(CMPDIR)\$(STEM)$(NLS).hlp: $(STEM)h$(NLS).txt $(INCLUDEDFILES)
   htext /N /H /RCH $(STEM)h$(NLS).txt $(CMPDIR)\$(STEM)h$(NLS).ipf $(TARGET) $(CMPDIR)\$(STEM)ipf.rch
!ifdef SHOWIFNEW
  @start view $(TARGET) $(PANEL)
!endif

$(CMPDIR)\$(STEM)$(NLS).inf: $(STEM)i$(NLS).txt $(INCLUDEDFILES)
   htext /N $(STEM)i$(NLS).txt $(CMPDIR)\$(STEM)i$(NLS).ipf $(TARGET)
!ifdef SHOWIFNEW
  @start view $(TARGET) $(PANEL)
!endif

