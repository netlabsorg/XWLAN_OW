# dimtest - DIM test utility, text-mode (OpenWatcom build)
# Original: makefile (nmake / icc).  NOT multithreaded there (no MT=1).
#
#   wmake -f makefile.wat [DEBUG=1] [clean]
#
# dimtest.def: NAME DIMTEST WINDOWCOMPAT -> LNK_VIO (system os2v2: a text-mode
# program that may run in a window), STACKSIZE 0xFFFF -> option stack=0xFFFF.

BASEDIR = ..\..\..
!include $(BASEDIR)\config\watcom.in

STEM    = dimtest
OBJS    = $(BINDIR)\dimtest.obj
LIBS    = $(DRVLIB) $(COMMONLIB) $(TRCAPILIB) $(CPRFLIB)
EXEFILE = $(BINDIR)\$(STEM).exe
LNK     = $(CMPDIR)\$(STEM).lnk

all: $(EXEFILE) .SYMBOLIC
	@echo $(STEM) : done

$(EXEFILE): $(OBJS) $(LIBS)
	@%create $(LNK)
	@%append $(LNK) $(LNK_VIO)
	@%append $(LNK) $(LNK_DEBUG)
	@%append $(LNK) option quiet, map=$(BINDIR)\$(STEM).map, stack=0xFFFF
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) name $(EXEFILE)
	@%append $(LNK) file $(BINDIR)\dimtest.obj
	@%append $(LNK) library $(DRVLIB)
	@%append $(LNK) library $(COMMONLIB)
	@%append $(LNK) library $(TRCAPILIB)
	@%append $(LNK) library $(CPRFLIB)
	@%append $(LNK) library wpstk
	$(LINK) @$(LNK)

clean: .SYMBOLIC
	@echo $(STEM) : cleaning
	-@del $(OBJS) $(EXEFILE) $(BINDIR)\$(STEM).map >NUL 2>&1
