# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN TCP/IP dynamic linkage library makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.2 2008-04-03 21:24:38 cla Exp $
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
STEM=dltcp
OBJS=$(BINDIR)\$(STEM).obj

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in
DESCRIPTION=Wireless LAN TCP/IP dynamic linkage library makefile
!ifndef CALLED
!if [@echo $(STARTMSG)]
!endif
!endif


# --- define APIs and the libs here for to retrieve the ordinals
DYNAPIS=socket soclose sock_init ioctl recv bind send connect bsdselect sock_errno psock_errno inet_addr inet_ntoa bswap lswap gethostbyname
DYNLIBS=so32dll tcp32dll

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

getord:
   -@for %%a in ($(DYNAPIS)) do @call getordinal.cmd %%a $(DYNLIBS)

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


