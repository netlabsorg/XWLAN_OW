# xwlbind - TCP/IP bindings determination module (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1, DLL=1.
#
#   wmake -f makefile.wat [DEBUG=1] [clean]
#
# This DLL has NO exports (xwlbind.def has none).  It is registered in OS2.INI
# (SYS_DLLS / LoadOneTime) so PM loads it once at startup; its entry point does
# the work and then deliberately FAILS the load so the DLL never stays in memory.
# The entry point is LibMain under OpenWatcom (see xwlbind.c).

BASEDIR = ..\..\..
MT      = 1
DLL     = 1
!include $(BASEDIR)\config\watcom.in

STEM    = xwlbind
OBJS    = $(BINDIR)\xwlbind.obj
LIBS    = $(DRVLIB) $(TRCAPILIB) $(COMMONLIB) $(CPRFLIB)
DLLFILE = $(BINDIR)\$(STEM).dll
LNK     = $(CMPDIR)\$(STEM).lnk

all: $(DLLFILE) .SYMBOLIC
	@echo $(STEM) : done

$(DLLFILE): $(OBJS) $(LIBS)
	@%create $(LNK)
	@%append $(LNK) $(LNK_DLL)
	@%append $(LNK) $(LNK_DEBUG)
	@%append $(LNK) option quiet, map=$(BINDIR)\$(STEM).map
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) name $(DLLFILE)
	@%append $(LNK) file $(BINDIR)\xwlbind.obj
	@%append $(LNK) library $(DRVLIB)
	@%append $(LNK) library $(TRCAPILIB)
	@%append $(LNK) library $(COMMONLIB)
	@%append $(LNK) library $(CPRFLIB)
	@%append $(LNK) library wpstk
	$(LINK) @$(LNK)

clean: .SYMBOLIC
	@echo $(STEM) : cleaning
	-@del $(OBJS) $(DLLFILE) $(BINDIR)\$(STEM).map >NUL 2>&1
