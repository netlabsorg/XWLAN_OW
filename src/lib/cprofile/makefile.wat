# cprofile - profile library (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1.   wmake -f makefile.wat [DEBUG=1] [clean]

BASEDIR = ..\..\..
MT      = 1
!include $(BASEDIR)\config\watcom.in

STEM = cprofile
OBJS = $(BINDIR)\cprofile.obj
!include $(BASEDIR)\config\watcom_lib.in
