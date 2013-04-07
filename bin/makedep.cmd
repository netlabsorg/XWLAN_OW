/****************************** Module Header *******************************
*
* Module Name: makedep.cmd
*
* Batch for to encapsulate the call to makedep
*
* Copyright (c) WLan Project 2003
*
* $Id: makedep.cmd,v 1.2 2008-08-16 15:37:19 cla Exp $
*
* ===========================================================================
*
* This file is part of the WLan Project and is free software.  You can
* redistribute it and/or modify it under the terms of the GNU Library General
* Public License as published by the Free Software Foundation, in version 2
* as it comes in the "COPYING.LIB" file of the WLan Project CVS tree.
* This library is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Library General Public
* License for more details.
*
****************************************************************************/

 PARSE ARG OutDir DepFileName;

 '@fastdep -o' OutDir '-d' DepFileName '-a- *.c *.h *.rc 2>&1 | find /v "warning include file"'

