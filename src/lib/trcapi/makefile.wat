# trcapi - Wireless LAN trace library (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1.   wmake -f makefile.wat [DEBUG=1] [clean]

BASEDIR = ..\..\..
MT      = 1
!include $(BASEDIR)\config\watcom.in

STEM = trcapi
OBJS = $(BINDIR)\trcapi.obj $(BINDIR)\trcmsg.obj
!include $(BASEDIR)\config\watcom_lib.in
