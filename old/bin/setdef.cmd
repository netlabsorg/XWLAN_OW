@ECHO OFF
: ****************Module Header *******************************
: 20180102 AB this file seems to be not needed anymore
:
: Module Name: setdef.cmd
:
: Batch for to check version numbers in definition files
:
: Copyright (c) WLan Project 2003
:
: $Id$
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
: **************************************************************************
:
: NETLABS:1.02.002 - 20040621 V1.02      release - First public release
: NETLABS:1.02.003 - 20040813 V1.03      release
: NETLABS:1.03.004 - 20041019 test       release
: NETLABS:1.03.005 - 20041110 test       release
: NETLABS:1.03.006 - 20041121 test       release
: NETLABS:1.10.007 - 20041124 V1.10      release
: NETLABS:1.11.008 - 20041124 V1.11      release
: NETLABS:1.12.009 - 20050120 V1.12      release
: NETLABS:1.20.010 - 20050515 V1.20      release
: NETLABS:1.99.011 - 20050918 V1.99      beta release
: NETLABS:2.00.012 - 20051106 V2.00      release
: NETLABS:2.00.013 - 20051111 V2.00      GenMac DIM fix
: NETLABS:2.00.014 - 20051119 V2.00      General DIM fix (driver handle init)
: NETLABS:2.00.015 - 20051119 V2.00      QueryBinding fix
: NETLABS:2.01.016 - 20051119 V2.01      Release, BLDLEVEL not set !
: NETLABS:2.02.017 - 20051123 V2.02      Release with Trap fix / extended scan dialog
: NETLABS:2.10.018 - 20051213 V2.10      Release
: NETLABS:2.11.019 - 20051219 V2.11      Release
: NETLABS:2.12.020 - 20051222 V2.12      Release
: NETLABS:2.13.021 - 20060408 V2.13      Release
: NETLABS:2.14.022 - 20060520 V2.14      Release
: NETLABS:2.99.023 - 20060921 V2.99      Beta ktk
: NETLABS:3.00.024 - 20061003 V3.00      Beta xwlan300_024.zip
:                                        Hermann Ulrichskoetter - ulrichsk@gmx.de
:                                        Thorolf Godawa         - Thorolf@Godawa.de
:                                        Adrian Gschwendt       - ktk@netlabs.org
:                                        Paul Smedley           - paul@smedley.info
: NETLABS:3.00.025 - 20061024 V3.00      genmac300_025.zip (genmac.dim)
:                                        Hermann Ulrichskoetter - ulrichsk@gmx.de
: NETLABS:3.00.026 - 20061112 V3.00      Release
: NETLABS:3.10.027 - 20071224 V3.10      V3.10 RC1 release
: NETLABS:3.10.028 - 20080126 V3.10      V3.10 GA release
: NETLABS:3.10.029 - 20080417 V3.11b     V3.11b1 for Matthias Schirbock
: NETLABS:3.10.030 - 20090427 V3.11b3    V3.11b1 for Stefan Schmol, Jan Lauer
: NETLABS:3.10.031 - 20090427 V3.10.1    V3.11b3 fÅr eCS2.0 rc7
: NETLABS:3.12.000 - 20150919 V3.12      V3.12 AB - Andreas Buchinger dhclient + a lot of fixes
: NETLABS:3.13.000 - 20171208 V3.13      V3.13 AB fix trap
: NETLABS:3.14.000 - 20171231 V3.14b2    V3.14b2 AB

 checkdef.cmd NETLABS:3.14.beta2 S %TOOLENV_PRJDIR%\work\src

