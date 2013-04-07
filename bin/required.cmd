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
: $Id: required.cmd,v 1.3 2007-12-22 20:05:15 cla Exp $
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
ENV:PATH  ICC.EXE       IBM Visual Age Compiler
ENV:PATH  DLGEDIT.EXE   Developers Toolkit for eComStation or OS/2
ENV:PATH  IPFC.EXE      IPF Compiler
ENV:PATH  ZIP.EXE       ZIP.EXE of Info-ZIP
ENV:PATH  UNZIP.EXE     UNZIP.EXE of Info-ZIP
ENV:PATH  FASTDEP.EXE   Fast Dependency Scanner
ENV:PATH  LXLITE.EXE    Executable Packer
ENV:PATH  HTEXT.CMD     Hypertext/2 IPF Preprocessor
ENV:INCLUDE WTK.H       Workplace Shell Toolkit
