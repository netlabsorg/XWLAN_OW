# tcpcfg - TCP/IP configuration library (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1.   wmake -f makefile.wat [DEBUG=1] [clean]

BASEDIR = ..\..\..
MT      = 1
!include $(BASEDIR)\config\watcom.in

STEM = tcpcfg
OBJS = $(BINDIR)\tcpcfg.obj $(BINDIR)\tcparp.obj $(BINDIR)\tcpdebug.obj $(BINDIR)\tcpdhcp.obj $(BINDIR)\tcpdns.obj $(BINDIR)\tcphosts.obj $(BINDIR)\tcpif.obj $(BINDIR)\tcplabel.obj $(BINDIR)\tcproute.obj $(BINDIR)\tcpsetup.obj
!include $(BASEDIR)\config\watcom_lib.in
