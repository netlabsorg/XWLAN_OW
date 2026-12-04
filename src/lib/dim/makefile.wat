# dim - driver interface module helper library (OpenWatcom build)
# Original: makefile (nmake / icc).  NOT multithreaded there (no MT=1).
#
# This builds only dim.lib.  The two driver-interface DLLs (genmac.dim,
# genprism.dim) are separate modules in the subdirectories below; the original
# makefile called them from here, build_watcom.cmd builds them directly.
#
#   wmake -f makefile.wat [DEBUG=1] [clean]

BASEDIR = ..\..\..
!include $(BASEDIR)\config\watcom.in

STEM = dim
OBJS = $(BINDIR)\dim.obj
!include $(BASEDIR)\config\watcom_lib.in
