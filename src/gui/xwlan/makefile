# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor XCenter Widget makefile
#
# Based on work of Markus Montkowski
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.20 2009-03-01 19:58:18 cla Exp $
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

# --- select between creating a separate NLS DLL

!ifdef NLS

# - create resource DLL
DLLEXT=.nls
OBJS=$(BINDIR)\$(STEM)$(NLS).obj
RES=$(CMPDIR)\$(STEM)$(NLS).res
DEF=$(STEM)res.def

!else

# - create xwlan widget - include printf.obj for log function via PMPRINTF
MT=1
OBJS=$(BINDIR)\$(STEM).obj \
$(BINDIR)\xwlproperties.obj
# $(BINDIR)\printf.obj

RES=$(CMPDIR)\$(STEM).res
DEF=$(STEM).def
LIBS=$(COMMONLIB) $(DRVLIB) $(TCPCFGLIB) $(TRCAPILIB) $(DLTCPLIB) $(WPACLILIB)  $(CPRFLIB)

!endif

DLL=1
#PMPRINTF=1
LXLITE=1

EXTLIBS=wpstk

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=Wireless LAN Monitor XCenter Widget makefile
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif

# --- definitions to create a copy from NLS rch file
!ifndef NLS
NLSSRCFILE=$(BASEDIR)\src\nls\common\commoneng.rch
!else
NLSSRCFILE=$(BASEDIR)\src\nls\common\common$(NLS).rch
!endif

NLSFILE=$(CMPDIR)\commonnls.rch

# keep the dependency scanner happy - make sure the file exists
!if [@if not exist $(NLSFILE) type NUL > $(NLSFILE)]
!endif

# --- some file definitions for this makefile

DEPENDFILE=$(CMPDIR)\$(STEM).dep
LIBDEPENDFILE=$(CMPDIR)\common.dep

FILESTOCLEAN=$(DEPENDFILE) \
 $(BINDIR)\$(STEM)*.obj \
 $(BINDIR)\$(STEM).dll \
 $(BINDIR)\$(STEM)*.nls \
 $(BINDIR)\$(STEM)*.map \
 $(CMPDIR)\$(STEM)*.res \
 $(BINDIR)\xwlproperties.obj \
 $(BINDIR)\resource.obj \
 $(NLSFILE)

# --- general pseudo targets

all: dll nls
   @echo $(ENDMSG)

run: dll
   @echo Warning: the xCenter widget version be executed only manually with xCenter!
   @echo $(ENDMSG)

level: dll
   @bldlevel $(BINDIR)\$(STEM).dll
   @echo $(ENDMSG)

clean:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
   @echo $(ENDMSG)

!ifdef XWP_PLUGINPATH
install: all
    @-md $(XWP_PLUGINPATH)\xwlan >NUL 2>&1
    @echo Installing XWLan XCenter widget...
    @for %%i in ($(XWP_PLUGINPATH)\xwlan*.dll) do @unlock %%i >NUL 2>&1
    @copy $(BINDIR)\xwlan*.dll $(XWP_PLUGINPATH)
    @copy $(BINDIR)\xwlan???.nls $(XWP_PLUGINPATH)\xwlan
    @echo $(ENDMSG)
!else
install:
!error environment variable XWP_PLUGINPATH not set
!endif

# --- special pseudo targets

dll: $(BINDIR)\$(STEM).dll

rel:
   @$(MAKE) /nologo NDEBUG=1 MAKELEVEL=1

res: $(RES)

nls:
    @for %%a in ($(NLSSUPPORTED)) do @$(MAKE) /nologo buildnls NLS=%%a CALLED=1

buildnls: $(BINDIR)\$(STEM)$(NLS).nls

dep:
   $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)

!include $(BASEDIR)\config\common.in

# --- include dependencies - create dependency file if not present

!if [@dir $(DEPENDFILE) >NUL 2>&1 || $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)]
!endif
!include $(DEPENDFILE)

!include $(LIBDEPENDFILE)

# -----------------------------------------------------------

!ifndef NLS

# --- create executable
$(BINDIR)\$(STEM).dll: $(LIBS) $(OBJS) $(RES) $(DEF) $(PMPRINTF)

$(RES): $(STEM).rc \
        ..\common\common.rc ..\common\common.rch ..\common\common.dlg \
        ..\common\common.men ..\common\bmp\*.bmp ..\common\ico\*.ico \
        ..\common\selectdlg.dlg ..\common\selectdlg.rch ..\common\selectdlg.rc \
        ..\common\propertiesdlg.dlg ..\common\propertiesdlg.rch ..\common\propertiesdlg.rc \
        ..\common\profiledlg.dlg ..\common\profiledlg.rch ..\common\profiledlg.rc \
        ..\common\status.rc ..\common\status.rch \
        ..\common\statusbmpcnr.dlg ..\common\statusbmpcnr.rch ..\common\statusbmpcnr.rc \
        ..\common\scandlg.dlg ..\common\scandlg.rch ..\common\scandlg.rc \
        $(NLSSRCFILE)
   copy $(NLSSRCFILE) $(NLSFILE) >NUL 2>&1
   $(RC) -r $(RC_FLAGS) $(STEM).rc $*.res
!endif


# -----------------------------------------------------------

!ifdef NLS
# --- create NLS dll
$(BINDIR)\$(STEM)$(NLS).nls: $(LIBS) $(OBJS) $(RES) $(DEF)

# --- use own rule for res file in order to use only one rc file (no implicit rule applies)
$(CMPDIR)\$(STEM)$(NLS).res: $(STEM).rc $(NLSSRCFILE)
   copy $(NLSSRCFILE) $(NLSFILE) >NUL 2>&1
   $(RC) -r $(RC_FLAGS) $(STEM).rc $*.res

# --- keep the implicit DLL rule happy: make obj name identical to dll name
$(BINDIR)\$(STEM)$(NLS).obj: $(BINDIR)\resource.obj
     @copy $(BINDIR)\resource.obj $(BINDIR)\$(STEM)$(NLS).obj >NUL 2>&1
!endif

