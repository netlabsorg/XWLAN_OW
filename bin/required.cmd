EXTPROC CHECKPRG
: ***************************** Module Header ******************************\
:
: Module Name: required.cmd
:
: Checks for all required programs for compiling the WLan project
:
: Requires external command processor checkprg.cmd.
:
: Copyright (c) WLan Project 2003
:
: $Id: required.cmd,v 1.2 2004-12-13 21:55:59 cla Exp $
:
: ===========================================================================
:
: This file is part of the WLan Project and is free software.  You can
: redistribute it and/or modify it under the terms of the GNU Library General
: Public License as published by the Free Software Foundation, in version 2
: as it comes in the "COPYING.LIB" file of the WLan Project CVS tree.
: This library is distributed in the hope that it will be useful, but WITHOUT
: ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
: FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Library General Public
: License for more details.
:
: ***************************************************************************
ENV:PATH  IPFC.EXE      IBM C Compiler
ENV:PATH  DLGEDIT.EXE   Toolkit for OS/2 Warp
ENV:PATH  IPFC.EXE      IPF Compiler
ENV:PATH  ZIP.EXE       ZIP.EXE of Info-ZIP
ENV:PATH  UNZIP.EXE     UNZIP.EXE of Info-ZIP
ENV:PATH  FASTDEP.EXE   Fast Dependency Scanner
ENV:PATH  LXLITE.EXE    Executable Packer
ENV:PATH  HTEXT.CMD     Hypertext/2 IPF Preprocessor
ENV:INCLUDE WTK.H       Workplace Shell Toolkit
