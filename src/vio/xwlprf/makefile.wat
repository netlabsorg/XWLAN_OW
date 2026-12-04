# xwlprf - profile utility, text-mode (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1.
#
#   wmake -f makefile.wat [DEBUG=1] [clean]
#
# xwlprf.def: NAME XWLPRF WINDOWCOMPAT -> LNK_VIO (system os2v2),
# STACKSIZE 0xFFFF -> option stack=0xFFFF.

BASEDIR = ..\..\..
MT      = 1
!include $(BASEDIR)\config\watcom.in

STEM    = xwlprf
OBJS    = $(BINDIR)\xwlprf.obj
LIBS    = $(COMMONLIB) $(DRVLIB) $(TCPCFGLIB) $(WPACLILIB) $(DLTCPLIB) $(TRCAPILIB) $(CPRFLIB)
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
	@%append $(LNK) file $(BINDIR)\xwlprf.obj
	@%append $(LNK) library $(COMMONLIB)
	@%append $(LNK) library $(DRVLIB)
	@%append $(LNK) library $(TCPCFGLIB)
	@%append $(LNK) library $(WPACLILIB)
	@%append $(LNK) library $(DLTCPLIB)
	@%append $(LNK) library $(TRCAPILIB)
	@%append $(LNK) library $(CPRFLIB)
	@%append $(LNK) library wpstk
	$(LINK) @$(LNK)

clean: .SYMBOLIC
	@echo $(STEM) : cleaning
	-@del $(OBJS) $(EXEFILE) $(BINDIR)\$(STEM).map >NUL 2>&1
