# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor profile utility makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.6 2009-03-01 19:58:24 cla Exp $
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

STEM=xwlprf

# - create program
OBJS=$(BINDIR)\$(STEM).obj
DEF=$(STEM).def
LIBS=$(DRVLIB)

MT=1
LXLITE=1

LIBS=$(COMMONLIB) $(DRVLIB) $(TCPCFGLIB) $(WPACLILIB) $(DLTCPLIB)  $(TRCAPILIB) $(CPRFLIB)
EXTLIBS=wpstk

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=Wireless LAN Monitor profile utility makefile
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif

# --- some file definitions for this makefile

DEPENDFILE=$(CMPDIR)\$(STEM).dep
LIBDEPENDFILE=$(CMPDIR)\common.dep

FILESTOCLEAN=$(DEPENDFILE) \
 $(OBJS) \
 $(BINDIR)\$(STEM).obj \
 $(BINDIR)\$(STEM).map \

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

clean:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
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

# -----------------------------------------------------------


# --- create executable
$(BINDIR)\$(STEM).exe: $(LIBS) $(OBJS) $(DEF) $(PMPRINTF) $(COMMONLIB)

