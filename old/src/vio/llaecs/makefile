# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor LLA Address Initialization Utility makefile
#
# Copyright (c) WLan Project 2008
#
# $Id: makefile,v 1.5 2009-03-01 19:58:24 cla Exp $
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

STEM=llaecs

# - create program
OBJS=$(BINDIR)\$(STEM).obj
DEF= $(CMPDIR)\$(STEM).def
LIBS=$(DRVLIB)

MT=1
LXLITE=1

LIBS=$(COMMONLIB) $(TCPCFGLIB) $(TRCAPILIB)  $(CPRFLIB)
EXTLIBS=wpstk tcp32dll so32dll

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=LLAECS utility makefile
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif

# --- some file definitions for this makefile

DEPENDFILE=$(CMPDIR)\$(STEM).dep
LIBDEPENDFILE=$(CMPDIR)\common.dep


# --- general pseudo targets

all: exe
   @echo $(ENDMSG)

run: exe
   @ECHO launching WLan Status DIM test executable...
   @$(BINDIR)\$(STEM).exe
   @echo $(ENDMSG)

level: exe
   @bldlevel $(BINDIR)\$(STEM).exe
   @echo $(ENDMSG)

cfg: $(LLAECS_CFGFILES)
   @echo writing config for $(PROGNAME) $(VERSIONLIT)
   @echo $(ENDMSG)

# --- special pseudo targets

exe: $(BINDIR)\$(STEM).exe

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

# --- define files to delete - after inclusion of common.in !

FILESTOCLEAN=$(DEPENDFILE) \
 $(OBJS) \
 $(BINDIR)\$(STEM).obj \
 $(BINDIR)\$(STEM).map \
 $(CMPDIR)\$(STEM).def \
 $(LLAECS_CFGFILES)

clean:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
   @echo $(ENDMSG)

# -----------------------------------------------------------


# --- create executable
$(BINDIR)\$(STEM).exe: $(LLAECS_CFGFILES) $(COMMONLIB) $(LIBS) $(OBJS) $(DEF)

# --- create def file - we can't use a precreated one as the version info would be overwritten
$(DEF):
   @echo NAME LLAECS WINDOWCOMPAT>$(DEF)
   @echo DESCRIPTION '@#$(__BLDLEVEL__)#@LLAECS - LLA Address Initialization Module - Copyright $(__AUTHOR__) $(__YEARS__)'>>$(DEF)
   @echo PROTMODE>>$(DEF)
   @echo STACKSIZE  0xFFFF>>$(DEF)

