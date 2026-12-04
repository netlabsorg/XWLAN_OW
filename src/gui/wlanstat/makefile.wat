# ***************************** Module Header *******************************
#
# wlanstat - Wireless LAN Monitor stand-alone PM program (OpenWatcom build)
#
# Original: makefile (nmake / icc / ilink / rc), MT=1.
#
#   wmake -f makefile.wat [DEBUG=1]          wlanstat.exe + wlst<lang>.nls
#   wmake -f makefile.wat [DEBUG=1] exe      just wlanstat.exe
#   wmake -f makefile.wat [DEBUG=1] nls      just the language DLLs
#   wmake -f makefile.wat [DEBUG=1] clean
#
# wlanstat.def translated: NAME WLANSTAT WINDOWAPI -> LNK_PM (system os2v2_pm),
# STACKSIZE 0xFFFF -> option stack=0xFFFF.
#
# The language DLLs use the SHORT stem "wlst" (wlst<lang>.nls), not "wlanstat",
# exactly as in the original (8.3 file names).
#
# ===========================================================================

BASEDIR       = ..\..\..
MT            = 1
RC_FLAGS_USER = -i=..\common -i=..\..\..\compile

# the language DLLs are DLLs: their (empty) resource.obj must be compiled with
# -bd like any other DLL object, or wrc cannot bind resources into the result
# (it exits non-zero and prints nothing).  The program itself is an EXE.
!ifdef NLS
DLL = 1
!endif
!include $(BASEDIR)\config\watcom.in

STEM      = wlanstat
SHORTSTEM = wlst

!ifdef DEBUG
NLSARG = DEBUG=1
!else
NLSARG =
!endif

COMMONRES = ..\common\common.rc ..\common\common.rch ..\common\common.dlg &
            ..\common\common.men &
            ..\common\selectdlg.dlg ..\common\selectdlg.rch ..\common\selectdlg.rc &
            ..\common\propertiesdlg.dlg ..\common\propertiesdlg.rch ..\common\propertiesdlg.rc &
            ..\common\profiledlg.dlg ..\common\profiledlg.rch ..\common\profiledlg.rc &
            ..\common\status.rc ..\common\status.rch &
            ..\common\statusbmpcnr.dlg ..\common\statusbmpcnr.rch ..\common\statusbmpcnr.rc &
            ..\common\scandlg.dlg ..\common\scandlg.rch ..\common\scandlg.rc

NLSFILE = $(CMPDIR)\commonnls.rch

!ifdef NLS
# ----------------------------------------------------------------------------
# resource-only language DLL  wlst<lang>.nls
# ----------------------------------------------------------------------------

NLSSRCFILE = $(BASEDIR)\src\nls\common\common$(NLS).rch
RES        = $(CMPDIR)\$(SHORTSTEM)$(NLS).res
NLSDLL     = $(BINDIR)\nls\$(SHORTSTEM)$(NLS).nls
LNK        = $(CMPDIR)\$(SHORTSTEM)$(NLS).lnk

all: $(NLSDLL) .SYMBOLIC
	@echo $(SHORTSTEM)$(NLS).nls : done

$(RES): $(STEM).rc $(STEM).dlg $(STEM).rch $(NLSSRCFILE) $(COMMONRES)
	@copy $(NLSSRCFILE) $(NLSFILE) >NUL 2>&1
	$(WRC) $(RC_FLAGS) -fo=$@ $(STEM).rc

$(NLSDLL): $(BINDIR)\resource.obj $(RES)
	-@mkdir $(BINDIR)\nls >NUL 2>&1
	@%create $(LNK)
	@%append $(LNK) system os2v2_dll
	@%append $(LNK) option quiet, map=$(BINDIR)\$(SHORTSTEM)$(NLS).map
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) name $(NLSDLL)
	@%append $(LNK) file $(BINDIR)\resource.obj
	$(LINK) @$(LNK)
	$(WRC) $(RC_BIND_FLAGS) $(RES) $(NLSDLL)

clean: .SYMBOLIC
	@echo $(SHORTSTEM)$(NLS).nls : cleaning
	-@del $(NLSDLL) $(RES) $(BINDIR)\$(SHORTSTEM)$(NLS).map >NUL 2>&1

!else
# ----------------------------------------------------------------------------
# the program  wlanstat.exe
# ----------------------------------------------------------------------------

NLSSRCFILE = $(BASEDIR)\src\nls\common\commoneng.rch
RES        = $(CMPDIR)\$(STEM).res
OBJS       = $(BINDIR)\wlanstat.obj $(BINDIR)\wlclient.obj $(BINDIR)\wlframe.obj
LIBS       = $(COMMONLIB) $(DRVLIB) $(TCPCFGLIB) $(TRCAPILIB) $(WPACLILIB) $(DLTCPLIB) $(CPRFLIB)
EXEFILE    = $(BINDIR)\$(STEM).exe
LNK        = $(CMPDIR)\$(STEM).lnk

all: exe nls .SYMBOLIC
	@echo $(STEM) : done

exe: $(EXEFILE) .SYMBOLIC

$(RES): $(STEM).rc $(STEM).dlg $(STEM).rch $(NLSSRCFILE) $(COMMONRES)
	@copy $(NLSSRCFILE) $(NLSFILE) >NUL 2>&1
	$(WRC) $(RC_FLAGS) -fo=$@ $(STEM).rc

$(EXEFILE): $(OBJS) $(LIBS) $(RES)
	@%create $(LNK)
	@%append $(LNK) $(LNK_PM)
	@%append $(LNK) $(LNK_DEBUG)
	@%append $(LNK) option quiet, map=$(BINDIR)\$(STEM).map, stack=0xFFFF
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) name $(EXEFILE)
	@%append $(LNK) file $(BINDIR)\wlanstat.obj
	@%append $(LNK) file $(BINDIR)\wlclient.obj
	@%append $(LNK) file $(BINDIR)\wlframe.obj
	@%append $(LNK) library $(COMMONLIB)
	@%append $(LNK) library $(DRVLIB)
	@%append $(LNK) library $(TCPCFGLIB)
	@%append $(LNK) library $(TRCAPILIB)
	@%append $(LNK) library $(WPACLILIB)
	@%append $(LNK) library $(DLTCPLIB)
	@%append $(LNK) library $(CPRFLIB)
	@%append $(LNK) library wpstk
	$(LINK) @$(LNK)
	$(WRC) $(RC_BIND_FLAGS) $(RES) $(EXEFILE)

nls: .SYMBOLIC
	@for %l in ($(NLSSUPPORTED)) do @wmake -h -f makefile.wat NLS=%l $(NLSARG)

clean: .SYMBOLIC
	@echo $(STEM) : cleaning
	-@del $(OBJS) $(BINDIR)\resource.obj $(EXEFILE) $(RES) $(BINDIR)\$(STEM).map $(NLSFILE) >NUL 2>&1
	@for %l in ($(NLSSUPPORTED)) do @wmake -h -f makefile.wat NLS=%l $(NLSARG) clean
!endif
