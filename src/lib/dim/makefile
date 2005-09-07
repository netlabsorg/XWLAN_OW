# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor driver interface modules top level makefile
#
# Copyright (c) WLan Project 2005
#
# $Id: makefile,v 1.2 2005-09-07 20:23:16 cla Exp $
#
# ===========================================================================
#
# ***************************************************************************

# --- include main definitions

BASEDIR=..\..\..
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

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

all: modules

!endif

run:

debug:

level:


# --- targets for submodules

clean:
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) $(ARG) DIMMODULE=%%a DIMARG=CLEAN

modules:
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) $(ARG) DIMMODULE=%%a DIMARG=all

