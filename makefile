# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor top level makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.3 2005-09-02 19:46:55 cla Exp $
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
LIBMODULELIST=lib\drvapi lib\dim gui\common
GUIMODULELIST=gui\xwlan gui\wlanstat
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

ALL: DOC GUI

RUN:
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=RUN

REL: RELLIB RELGUI

LEVEL: LEVELGUI

INSTALL: LIB
  @for %%a in ($(INSTALLMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=INSTALL

INSTREL: RELLIB
  @for %%a in ($(INSTALLMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=INSTALL NDEBUG=1

GUI: DOC LIB
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=ALL

RELGUI: DOC RELLIB
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

LIB: DOC
  @for %%a in ($(LIBMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a ARG=ALL

RELLIB: DOC
  @for %%a in ($(LIBMODULELIST)) do @$(MAKE) $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL


LEVELGUI: RELLIB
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

