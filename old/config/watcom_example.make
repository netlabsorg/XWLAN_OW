# ***************************** Module Header *******************************
#
# Example module makefile for OpenWatcom (wmake)
# Converted from src/lib/drvapi/makefile
#
# Usage: wmake -f watcom_example.make
#        wmake -f watcom_example.make DEBUG=1
#        wmake -f watcom_example.make NDEBUG=1
#
# ===========================================================================

BASEDIR = ..\..\..
!include $(BASEDIR)\config\watcom.in

STEM    = drvapi
DESCRIPTION = Wireless LAN driver API library (Watcom build)

OBJS = \
	$(BINDIR)\$(STEM).obj \
	$(BINDIR)\drvaccess.obj \
	$(BINDIR)\drvwepkey.obj \
	$(BINDIR)\drvtcp.obj \
	$(BINDIR)\drvbindings.obj

# No RES, no DEF for static library
LIBTARGET = $(BINDIR)\$(STEM).lib

all: $(LIBTARGET)
	@echo Build complete: $(LIBTARGET)

$(LIBTARGET): $(OBJS)
	$(CLIB) $(CLIB_FLAGS) $@ $(OBJS)

clean:
	@for %f in ($(OBJS) $(LIBTARGET)) do @if exist %f del %f
	@echo Clean done

# Dependencies (generate with: wmake -f watcom_example.make deps)
deps:
	$(BASEDIR)\bin\makedep.cmd $(BINDIR) $(CMPDIR)\$(STEM).dep

!if exist($(CMPDIR)\$(STEM).dep)
!include $(CMPDIR)\$(STEM).dep
!endif
