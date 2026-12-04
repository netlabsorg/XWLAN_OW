# dltcp - dynamic loader for the TCP/IP DLLs (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1.   wmake -f makefile.wat [DEBUG=1] [clean]

BASEDIR = ..\..\..
MT      = 1
!include $(BASEDIR)\config\watcom.in

STEM = dltcp
OBJS = $(BINDIR)\dltcp.obj
!include $(BASEDIR)\config\watcom_lib.in
