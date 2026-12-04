# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN TCP/IP configuration API library makefile
#
# Copyright (c) WLan Project 2003-2008
#
# $Id: makefile,v 1.6 2008-04-12 00:32:43 cla Exp $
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
STEM=tcpcfg
OBJS=$(BINDIR)\$(STEM).obj \
$(BINDIR)\tcparp.obj \
$(BINDIR)\tcpdebug.obj \
$(BINDIR)\tcpdhcp.obj \
$(BINDIR)\tcpdns.obj \
$(BINDIR)\tcphosts.obj \
$(BINDIR)\tcpif.obj \
$(BINDIR)\tcplabel.obj \
$(BINDIR)\tcproute.obj \
$(BINDIR)\tcpsetup.obj \

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=Wireless LAN TCP/IP configuration API library makefile
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif

# --- some file definitions for this makefile

DEPENDFILE=$(CMPDIR)\$(STEM).dep

FILESTOCLEAN= \
 $(OBJS)\
 $(BINDIR)\$(STEM).lib \
 $(BINDIR)\$(STEM).lst


# --- general pseudo targets

all: lib
   @echo $(ENDMSG)

lib: $(BINDIR)\$(STEM).lst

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

$(BINDIR)\$(STEM).lib: $(OBJS)

$(BINDIR)\$(STEM).lst: $(BINDIR)\$(STEM).lib

