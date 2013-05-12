# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor utility makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.22 2009-03-01 19:58:18 cla Exp $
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

STEM=wlanstat
SHORTSTEM=wlst

# --- select between creating a separate NLS DLL

!ifdef NLS

# - create resource DLL
DLL=1
DLLEXT=.nls
OBJS=$(BINDIR)\$(SHORTSTEM)$(NLS).obj
RES=$(CMPDIR)\$(SHORTSTEM)$(NLS).res
DEF=$(STEM)res.def

!else

# - create wlanstat program - include printf.obj for log function via PMPRINTF
MT=1
OBJS=$(BINDIR)\wlanstat.obj \
$(BINDIR)\wlclient.obj \
$(BINDIR)\wlframe.obj \
$(BINDIR)\printf.obj

RES=$(CMPDIR)\$(STEM).res
DEF=$(STEM).def
LIBS=$(COMMONLIB) $(DRVLIB) $(TCPCFGLIB) $(TRCAPILIB) $(WPACLILIB) $(DLTCPLIB) $(CPRFLIB)
!endif

LXLITE=1
#PMPRINTF=1

EXTLIBS=wpstk

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=Wireless LAN Monitor utility makefile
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

DEPENDFILE=$(CMPDIR)\wlanstat.dep
LIBDEPENDFILE=$(CMPDIR)\common.dep

FILESTOCLEAN=$(DEPENDFILE) \
 $(OBJS) \
 $(BINDIR)\$(STEM) \
 $(BINDIR)\$(STEM).map \
 $(CMPDIR)\$(STEM).res \
 $(CMPDIR)\$(SHORTSTEM)*.res \
 $(BINDIR)\resource.obj \
 $(NLSFILE)


# --- general pseudo targets

all: exe nls
   @echo $(ENDMSG)

run: exe
   @ECHO launching WLan Status standalone executable...
   @start  $(BINDIR)\$(STEM).exe
   @echo $(ENDMSG)

level: exe
   @bldlevel $(BINDIR)\$(STEM).exe
   @echo $(ENDMSG)

clean:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
   @echo $(ENDMSG)

install: all
   @echo Nothing to install here (only to prevent nmake error message) >NUL
   
# --- special pseudo targets

exe: $(BINDIR)\$(STEM).exe

nls:
    @for %%a in ($(NLSSUPPORTED)) do @$(MAKE) /nologo buildnls NLS=%%a CALLED=1

buildnls: $(BINDIR)\$(SHORTSTEM)$(NLS).nls

rel:
   @$(MAKE) /nologo NDEBUG=1 MAKELEVEL=1

res: $(RES)

dep:
   $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)

!include $(BASEDIR)\config\common.in

# --- include dependencies - create dependency file if not present

!if [@dir $(DEPENDFILE) >NUL 2>&1 || $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)]
!endif
!include $(DEPENDFILE)

!include $(LIBDEPENDFILE)


!ifndef NLS
# --- create executable
$(BINDIR)\$(STEM).exe: $(LIBS) $(OBJS) $(RES) $(DEF) $(PMPRINTF)

# --- create res file
$(RES): $(STEM).rc $(STEM).dlg \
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
$(BINDIR)\$(SHORTSTEM)$(NLS).nls: $(LIBS) $(OBJS) $(RES) $(DEF)

# --- use own rule for res file in order to use only one rc file (no implicit rule applies)
$(CMPDIR)\$(SHORTSTEM)$(NLS).res: $(STEM).rc $(NLSSRCFILE)
   copy $(NLSSRCFILE) $(NLSFILE) >NUL 2>&1
   $(RC) -r $(RC_FLAGS) $(STEM).rc $*.res

# --- keep the implicit DLL rule happy: make obj name identical to dll name
$(BINDIR)\$(SHORTSTEM)$(NLS).obj: $(BINDIR)\resource.obj
     @copy $(BINDIR)\resource.obj $(BINDIR)\$(SHORTSTEM)$(NLS).obj >NUL 2>&1

!endif

