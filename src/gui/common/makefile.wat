# common - Wireless LAN Monitor GUI library (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1.   wmake -f makefile.wat [DEBUG=1] [clean]
#
# The largest module (~16000 lines).  Its resources (.rc/.dlg/.men/.rch) are not
# compiled here: they are compiled into each consumer's own .res
# (src\gui\xwlan, src\gui\wlanstat), exactly as in the original build.

BASEDIR = ..\..\..
MT      = 1
!include $(BASEDIR)\config\watcom.in

STEM = common
OBJS = $(BINDIR)\common.obj $(BINDIR)\bindings.obj $(BINDIR)\client.obj $(BINDIR)\init.obj $(BINDIR)\pmhelper.obj $(BINDIR)\profile.obj $(BINDIR)\profile1000.obj $(BINDIR)\defaults.obj $(BINDIR)\status.obj $(BINDIR)\statusbmpcnr.obj $(BINDIR)\profiledlg.obj $(BINDIR)\properties.obj $(BINDIR)\propertiesdlg.obj $(BINDIR)\selectdlg.obj $(BINDIR)\keygen.obj $(BINDIR)\nwepgen.obj $(BINDIR)\script.obj $(BINDIR)\scandlg.obj $(BINDIR)\browser.obj $(BINDIR)\abtrace.obj
!include $(BASEDIR)\config\watcom_lib.in
