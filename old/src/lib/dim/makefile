# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor driver interface modules top level makefile
#
# Copyright (c) WLan Project 2005
#
# $Id: makefile,v 1.3 2005-09-24 21:04:21 cla Exp $
#
# ===========================================================================
#
# ***************************************************************************

STEM=dim
OBJS=$(BINDIR)\$(STEM).obj

# --- include main definitions

BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

# --- some file definitions for this makefile

DEPENDFILE=$(CMPDIR)\$(STEM).dep

FILESTOCLEAN= \
 $(OBJS)\
 $(BINDIR)\$(STEM).lib \
 $(BINDIR)\$(STEM).lst

# --- module list
#     NOTE:
#      - module names must be identical to the subdirectory below scp directory
DIMMODULELIST=genprism genmac

# - generic default target for building a module

!ifdef DIMMODULE

all: verbose

VERBOSE:
  @REM --- calling $(DIMMODULE) with $(DIMARG)
  @cd $(DIMMODULE)
  @$(MAKE) /nologo $(DIMARG)
  @echo.
  @cd $(MAKEDIR)

!else

all: lib modules

!endif

run:

debug:

level:

lib: $(BINDIR)\$(STEM).lst

dep:
   $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)

# --- targets for submodules

clean:
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) $(ARG) DIMMODULE=%%a DIMARG=CLEAN
   @echo cleaning up files ...
   -@for %%a in ($(FILESTOCLEAN)) do @del %%a /N >NUL 2>&1

modules:
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) $(ARG) DIMMODULE=%%a DIMARG=all

!include $(BASEDIR)\config\common.in

# --- include dependencies - create dependency file if not present
!if [@dir $(DEPENDFILE) >NUL 2>&1 || $(BASEDIR)\bin\makedep $(BINDIR) $(DEPENDFILE)]
!endif
!include $(DEPENDFILE)

# --- build helper library

$(BINDIR)\$(STEM).obj: $(STEM).c

$(BINDIR)\$(STEM).lib: $(OBJS)

$(BINDIR)\$(STEM).lst: $(BINDIR)\$(STEM).lib

