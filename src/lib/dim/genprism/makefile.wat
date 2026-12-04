# genprism - WLAN genprism driver interface module (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1, DLL=1, output extension .dim
#
#   wmake -f makefile.wat [DEBUG=1] [clean]
#
# Exports are marked _Export in genprism.c (see genmac\makefile.wat).

BASEDIR = ..\..\..\..
MT      = 1
DLL     = 1
!include $(BASEDIR)\config\watcom.in

STEM = genprism
OBJS = $(BINDIR)\genprism.obj
DIM  = $(BINDIR)\$(STEM).dim
LNK  = $(CMPDIR)\$(STEM).lnk

all: $(DIM) .SYMBOLIC
	@echo $(STEM) : done

$(DIM): $(OBJS) $(DRVLIB) $(TRCAPILIB)
	@%create $(LNK)
	@%append $(LNK) $(LNK_DLL)
	@%append $(LNK) $(LNK_DEBUG)
	@%append $(LNK) option quiet, map=$(BINDIR)\$(STEM).map, stack=0xFFFF
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) name $(DIM)
	@%append $(LNK) file $(OBJS)
	@%append $(LNK) library $(DRVLIB)
	@%append $(LNK) library $(TRCAPILIB)
	@%append $(LNK) library wpstk
	$(LINK) @$(LNK)

clean: .SYMBOLIC
	@echo $(STEM) : cleaning
	-@del $(OBJS) $(DIM) $(BINDIR)\$(STEM).map >NUL 2>&1
