# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor GUI library makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.13 2008-08-17 21:35:37 cla Exp $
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
STEM=common
OBJS=$(BINDIR)\$(STEM).obj \
$(BINDIR)\bindings.obj \
$(BINDIR)\client.obj \
$(BINDIR)\init.obj \
$(BINDIR)\pmhelper.obj \
$(BINDIR)\profile.obj \
$(BINDIR)\profile1000.obj \
$(BINDIR)\defaults.obj \
$(BINDIR)\status.obj \
$(BINDIR)\statusbmpcnr.obj \
$(BINDIR)\profiledlg.obj \
$(BINDIR)\properties.obj \
$(BINDIR)\propertiesdlg.obj \
$(BINDIR)\selectdlg.obj \
$(BINDIR)\keygen.obj \
$(BINDIR)\nwepgen.obj \
$(BINDIR)\script.obj \
$(BINDIR)\scandlg.obj \
$(BINDIR)\browser.obj \
$(BINDIR)\abtrace.obj \

# include main definitions
BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

DESCRIPTION=Wireless LAN Monitor GUI library makefile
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

all: $(CFGHEADER) $(IPFHDR) lib pmprintf
   @echo $(ENDMSG)

lib: $(BINDIR)\$(STEM).lst

clean:
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1
   @echo $(ENDMSG)

dep:
   $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)

!include $(BASEDIR)\config\common.in

# --- include dependencies - create dependency file if not present

!if [@dir $(DEPENDFILE) >NUL 2>&1 || $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)]
!endif
!include $(DEPENDFILE)

# --- build library

$(BINDIR)\$(STEM).lib: $(OBJS)

$(BINDIR)\$(STEM).lst: $(BINDIR)\$(STEM).lib

# --- special pseudo targets

!ifdef PMPRINTF
pmprintf: $(BINDIR)\printf.obj
!endif

!ifdef _PMPRINTF_
pmprintf: $(BINDIR)\abtrace.obj
!endif

