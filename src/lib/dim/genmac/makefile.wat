# genmac - WLAN genmac driver interface module (OpenWatcom build)
# Original: makefile (nmake / icc), MT=1, DLL=1, output extension .dim
#
#   wmake -f makefile.wat [DEBUG=1] [clean]
#
# The exports (DimOpenDriver ...) are marked _Export in genmac.c, which
# wcc386 turns into export records, so there is no EXPORTS list to translate
# (genmac.def only carries LIBRARY/DATA/DESCRIPTION/STACKSIZE).  drvapi finds
# them BY NAME with DosQueryProcAddr.

BASEDIR      = ..\..\..\..
MT           = 1
DLL          = 1
C_FLAGS_USER = -i=wrapper -i=ndis
!include $(BASEDIR)\config\watcom.in

STEM = genmac
OBJS = $(BINDIR)\genmac.obj
LIBS = $(DIMLIB) $(DRVLIB) $(TRCAPILIB) $(WPACLILIB) $(DLTCPLIB) $(COMMONLIB)
DIM  = $(BINDIR)\$(STEM).dim
LNK  = $(CMPDIR)\$(STEM).lnk

all: $(DIM) .SYMBOLIC
	@echo $(STEM) : done

$(DIM): $(OBJS) $(LIBS)
	@%create $(LNK)
	@%append $(LNK) $(LNK_DLL)
	@%append $(LNK) $(LNK_DEBUG)
	@%append $(LNK) option quiet, map=$(BINDIR)\$(STEM).map, stack=0xFFFF
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) name $(DIM)
	@%append $(LNK) file $(OBJS)
	@%append $(LNK) library $(DIMLIB)
	@%append $(LNK) library $(DRVLIB)
	@%append $(LNK) library $(TRCAPILIB)
	@%append $(LNK) library $(WPACLILIB)
	@%append $(LNK) library $(DLTCPLIB)
	@%append $(LNK) library $(COMMONLIB)
	@%append $(LNK) library wpstk
	$(LINK) @$(LNK)

clean: .SYMBOLIC
	@echo $(STEM) : cleaning
	-@del $(OBJS) $(DIM) $(BINDIR)\$(STEM).map >NUL 2>&1
