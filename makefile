# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor top level makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.11 2006-10-03 15:55:25 cla Exp $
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

# --- include main definitions

BASEDIR=.
!include $(BASEDIR)\config\rules.in

# --- module list
#     NOTE:
#      - module names must be identical to the subdirectory below
#        src directory
#      - keep module gui\common before all other gui submodules
#      - keep module wis last in order to have all required
#        files available !
DIMMODULELIST=lib\dim
LIBMODULELIST=lib\drvapi lib\wpacli lib\dltcp gui\common
GUIMODULELIST=gui\xwlan gui\wlanstat gui\xwlbind
VIOMODULELIST=vio\dimtest vio\xwlprf
DOCMODULELIST=ipf

INSTALLMODULELIST=$(GUIMODULELIST) $(DOCMODULELIST)

# --- default targets

# - generic default target for building a module

!ifdef MODULE

VERBOSE:
  @REM echo --- calling $(MODULE) with $(ARG)
  @cd src\$(MODULE)
  @$(MAKE) /nologo $(ARG)
  @echo.
  @cd $(MAKEDIR)

!else

# - default target for normal operation

DEFAULT: HELP

!endif

# --- other pseudotargets
#     currently all mapped to legacy modules

# NOTE: DOC must be build before GUI, as it generates header files

ALL: DOC GUI VIO

RUN:
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=RUN

REL: RELDIM RELGUI RELVIO

LEVEL: LEVELGUI

INSTALL: DIM
  @for %%a in ($(INSTALLMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=INSTALL

INSTREL: RELDIM
  @for %%a in ($(INSTALLMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=INSTALL NDEBUG=1

GUI: DOC DIM
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=ALL

VIO: DIM
  @for %%a in ($(VIOMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=ALL

RELGUI: DOC RELDIM
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

RELVIO: RELDIM
  @for %%a in ($(VIOMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

DIM: LIB
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=ALL

RELDIM: RELLIB
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

LIB:
  @for %%a in ($(LIBMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=ALL

RELLIB:
  @for %%a in ($(LIBMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

LEVELGUI: RELDIM
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a NDEBUG=1 ARG=LEVEL

DOC:
  @for %%a in ($(DOCMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=ALL

VIEW: SHOW

SHOW:
  @for %%a in ($(DOCMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=VIEWINF



HELP:
  @type bin\help.txt

CLEAN:
  @echo cleaning up directories ...
  @for %%a in ($(DIRSTOCLEAN)) do @bin\kd %%a

