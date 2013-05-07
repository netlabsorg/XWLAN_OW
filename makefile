# ***************************** Module Header *******************************
#
# Module Name: makefile
#
# Wireless LAN Monitor top level makefile
#
# Copyright (c) WLan Project 2003
#
# $Id: makefile,v 1.21 2009-03-01 19:58:17 cla Exp $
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
PRJINC=$(BASEDIR)\config\project.in
!include $(BASEDIR)\config\rules.in

# --- module list
#     NOTE:
#      - module names must be identical to the subdirectory below
#        src directory
#      - keep module gui\common before all other gui submodules
#      - keep module wis last in order to have all required
#        files available !
DIMMODULELIST=lib\dim
LIBMODULELIST=lib\trcapi lib\tcpcfg lib\drvapi lib\wpacli lib\dltcp lib\cprofile gui\common
GUIMODULELIST=gui\xwlan gui\wlanstat gui\xwlbind
VIOMODULELIST=vio\dimtest vio\xwlprf
DOCMODULELIST=ipf
LLAECSODULELIST=gui\common vio\llaecs

INSTALLMODULELIST=$(GUIMODULELIST) $(DOCMODULELIST)

# --- define directories to cleanup in main makefile
DIRSTOCLEAN=compile debug release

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

default: help

!endif

# --- other pseudotargets
#     currently all mapped to legacy modules

# NOTE: DOC must be build before GUI, as it generates header files

all: doc gui vio

run:
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=RUN

rel: doc relgui relvio

level: levelgui

install: dim
  @for %%a in ($(INSTALLMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=INSTALL

instrel: reldim
  @for %%a in ($(INSTALLMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=INSTALL NDEBUG=1

gui: doc dim
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=ALL

vio: dim
  @for %%a in ($(VIOMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=ALL

relgui: doc reldim
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

relvio: reldim
  @for %%a in ($(VIOMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

dim: lib
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=ALL

reldim: rellib
  @for %%a in ($(DIMMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

lib: doc
  @for %%a in ($(LIBMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=ALL

rellib: doc
  @for %%a in ($(LIBMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

levelgui: reldim
  @for %%a in ($(GUIMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a NDEBUG=1 ARG=LEVEL

llaecs:
  @for %%a in ($(LLAECSODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=ALL

relllaecs:
  @for %%a in ($(LLAECSODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a NDEBUG=1 ARG=ALL

doc:
  @for %%a in ($(DOCMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=ALL

view: show

show:
  @for %%a in ($(DOCMODULELIST)) do @$(MAKE) /nologo $(ARG) MODULE=%%a ARG=VIEWINF


help:
  @type bin\help.txt

clean:
  @echo cleaning up directories ...
  @for %%a in ($(DIRSTOCLEAN)) do @bin\kd %%a
  @echo Done.


!include $(BASEDIR)\config\common.in

nls: $(CFGCMD) $(CFGHEADER)
!ifndef  XWLAN_BUILD_NLSTARGETDIR
  @echo error: XWLAN_BUILD_NLSTARGETDIR must be set to execute this target.
!else
  @echo creating NLS pack files ...
  @call packnls
  @echo Done.
!endif

cfg: $(CFGFILES)
  @echo writing config for $(PROGNAME) $(VERSIONLIT)

