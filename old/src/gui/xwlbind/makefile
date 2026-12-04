# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor Module for determining TCP/IP Bindings
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.4 2009-03-01 19:58:18 cla Exp $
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

STEM=xwlbind

# - create DLL
MT=1
OBJS=$(BINDIR)\$(STEM).obj \

DEF=$(STEM).def
LIBS=$(DRVLIB) $(TRCAPILIB) $(COMMONLIB)  $(CPRFLIB)

DLL=1
PMPRINTF=1
LXLITE=1

EXTLIBS=wpstk

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=Wireless LAN Monitor Module for determining TCP/IP Bindings
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif

# --- some file definitions for this makefile

DEPENDFILE=$(CMPDIR)\$(STEM).dep
LIBDEPENDFILE=$(CMPDIR)\common.dep

FILESTOCLEAN=$(DEPENDFILE) \
 $(BINDIR)\$(STEM)*.obj \
 $(BINDIR)\$(STEM).dll \
 $(BINDIR)\$(STEM)*.map \

# --- general pseudo targets

all: dll
   @echo $(ENDMSG)

run: dll
   @echo Warning: the TCP/IP Bindins module can not be run!
   @echo $(ENDMSG)

level: dll
   @bldlevel $(BINDIR)\$(STEM).dll
   @echo $(ENDMSG)

clean:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
   @echo $(ENDMSG)

install: all
   @echo Nothing to install in here (only to prevent nmake error message) >NUL

# --- special pseudo targets

dll: $(BINDIR)\$(STEM).dll

rel:
   @$(MAKE) /nologo NDEBUG=1 MAKELEVEL=1 CALLED=1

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
$(BINDIR)\$(STEM).dll: $(LIBS) $(OBJS) $(DEF) $(PMPRINTF)

