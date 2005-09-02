# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN driver genprism driver interface module makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.1 2005-09-02 19:47:00 cla Exp $
#
# ===========================================================================
#
# This file is part of the WLan Project and is free software.  You can
# redistribute it and/or modify it under the terms of the GNU Library General
# Public License as published by the Free Software Foundation, in version 2
# as it comes in the "COPYING.LIB" file of the WLan Project CVS tree.
# This library is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Library General Public
# License for more details.
#
# ***************************************************************************

MT=1
STEM=genprism
OBJS=$(BINDIR)\$(STEM).obj
MAP=$(BINDIR)\$(STEM).map
DEF=$(STEM).def
DLL=1
DLLEXT=.dim
LXLITE=1
EXTLIBS=wpstk

# include main definitions
BASEDIR=..\..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=WLAN genprism driver interface module makefile
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif


# --- define APIs and the libs here for to retrieve the ordinals
DYNAPIS=socket soclose sock_init ioctl inet_addr inet_ntoa
DYNLIBS=so32dll tcp32dll

# --- some file definitions for this makefile

DEPENDFILE=$(CMPDIR)\$(STEM).dep

FILESTOCLEAN= \
 $(OBJS) $(MAP) \
 $(BINDIR)\$(STEM)$(DLLEXT) \
 $(BINDIR)\$(STEM).lst


# --- general pseudo targets

all: exe
   @echo $(ENDMSG)

exe: $(BINDIR)\$(STEM)$(DLLEXT)

clean:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
   @echo $(ENDMSG)

dep:
   $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)

# --- include dependencies - create dependency file if not present

!if [@dir $(DEPENDFILE) >NUL 2>&1 || $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)]
!endif
!include $(DEPENDFILE)

# --- build library

$(BINDIR)\$(STEM)$(DLLEXT): $(OBJS) $(DEF)

$(BINDIR)\$(STEM).obj: $(STEM).c

