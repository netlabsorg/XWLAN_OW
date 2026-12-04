# drvapi - Wireless LAN driver API library (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1.   wmake -f makefile.wat [DEBUG=1] [clean]

BASEDIR = ..\..\..
MT      = 1
!include $(BASEDIR)\config\watcom.in

STEM = drvapi
OBJS = $(BINDIR)\drvapi.obj $(BINDIR)\drvaccess.obj $(BINDIR)\drvwepkey.obj $(BINDIR)\drvtcp.obj $(BINDIR)\drvbindings.obj
!include $(BASEDIR)\config\watcom_lib.in
