# ***************************** Module Header *******************************
#
# xwlan - Wireless LAN Monitor XCenter widget (OpenWatcom build)
#
# Original: makefile (nmake / icc / ilink / rc), MT=1, DLL=1.
#
#   wmake -f makefile.wat [DEBUG=1]            xwlan.dll + all language DLLs
#   wmake -f makefile.wat [DEBUG=1] dll        just xwlan.dll
#   wmake -f makefile.wat [DEBUG=1] nls        just the xwlan<lang>.nls DLLs
#   wmake -f makefile.wat [DEBUG=1] clean
#
# Two kinds of output, as in the original:
#   xwlan.dll        the widget (code + English resources)
#   xwlan<lang>.nls  resource-only DLLs, one per language in NLSSUPPORTED
#                    (re-invokes this makefile with NLS=<lang>)
#
# xwlan.def translated: LIBRARY/INITINSTANCE/TERMINSTANCE -> LNK_DLL, and the
# three exports below.  They are EXPENTRY (= _System), so the names are
# undecorated and the XCenter finds them by ordinal or name.
#
# ===========================================================================

BASEDIR       = ..\..\..
MT            = 1
DLL           = 1
RC_FLAGS_USER = -i=..\common -i=..\..\..\compile
!include $(BASEDIR)\config\watcom.in

STEM = xwlan

!ifdef DEBUG
NLSARG = DEBUG=1
!else
NLSARG =
!endif

# every .rc/.dlg/.men/.rch the widget's resources are built from
COMMONRES = ..\common\common.rc ..\common\common.rch ..\common\common.dlg &
            ..\common\common.men &
            ..\common\selectdlg.dlg ..\common\selectdlg.rch ..\common\selectdlg.rc &
            ..\common\propertiesdlg.dlg ..\common\propertiesdlg.rch ..\common\propertiesdlg.rc &
            ..\common\profiledlg.dlg ..\common\profiledlg.rch ..\common\profiledlg.rc &
            ..\common\status.rc ..\common\status.rch &
            ..\common\statusbmpcnr.dlg ..\common\statusbmpcnr.rch ..\common\statusbmpcnr.rc &
            ..\common\scandlg.dlg ..\common\scandlg.rch ..\common\scandlg.rc

# the per-language header the .rc includes as <commonnls.rch>
NLSFILE = $(CMPDIR)\commonnls.rch

!ifdef NLS
# ----------------------------------------------------------------------------
# resource-only language DLL  xwlan<lang>.nls
# ----------------------------------------------------------------------------

NLSSRCFILE = $(BASEDIR)\src\nls\common\common$(NLS).rch
RES        = $(CMPDIR)\$(STEM)$(NLS).res
NLSDLL     = $(BINDIR)\nls\$(STEM)$(NLS).nls
LNK        = $(CMPDIR)\$(STEM)$(NLS).lnk

all: $(NLSDLL) .SYMBOLIC
	@echo $(STEM)$(NLS).nls : done

$(RES): $(STEM).rc $(NLSSRCFILE) $(COMMONRES)
	@copy $(NLSSRCFILE) $(NLSFILE) >NUL 2>&1
	$(WRC) $(RC_FLAGS) -fo=$@ $(STEM).rc

# a resource-only DLL still needs one object to link; it has no code, no
# exports and no INITINSTANCE (xwlanres.def is just LIBRARY + DESCRIPTION)
$(NLSDLL): $(BINDIR)\resource.obj $(RES)
	-@mkdir $(BINDIR)\nls >NUL 2>&1
	@%create $(LNK)
	@%append $(LNK) system os2v2_dll
	@%append $(LNK) option quiet, map=$(BINDIR)\$(STEM)$(NLS).map
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) name $(NLSDLL)
	@%append $(LNK) file $(BINDIR)\resource.obj
	$(LINK) @$(LNK)
	$(WRC) $(RC_BIND_FLAGS) $(RES) $(NLSDLL)

clean: .SYMBOLIC
	@echo $(STEM)$(NLS).nls : cleaning
	-@del $(NLSDLL) $(RES) $(BINDIR)\$(STEM)$(NLS).map >NUL 2>&1

!else
# ----------------------------------------------------------------------------
# the widget  xwlan.dll
# ----------------------------------------------------------------------------

NLSSRCFILE = $(BASEDIR)\src\nls\common\commoneng.rch
RES        = $(CMPDIR)\$(STEM).res
OBJS       = $(BINDIR)\xwlan.obj $(BINDIR)\xwlproperties.obj
LIBS       = $(COMMONLIB) $(DRVLIB) $(TCPCFGLIB) $(TRCAPILIB) $(DLTCPLIB) $(WPACLILIB) $(CPRFLIB)
DLLFILE    = $(BINDIR)\$(STEM).dll
LNK        = $(CMPDIR)\$(STEM).lnk

all: dll nls .SYMBOLIC
	@echo $(STEM) : done

dll: $(DLLFILE) .SYMBOLIC

$(RES): $(STEM).rc $(NLSSRCFILE) $(COMMONRES)
	@copy $(NLSSRCFILE) $(NLSFILE) >NUL 2>&1
	$(WRC) $(RC_FLAGS) -fo=$@ $(STEM).rc

$(DLLFILE): $(OBJS) $(LIBS) $(RES)
	@%create $(LNK)
	@%append $(LNK) $(LNK_DLL)
	@%append $(LNK) $(LNK_DEBUG)
	@%append $(LNK) option quiet, map=$(BINDIR)\$(STEM).map
	@%append $(LNK) @$(CMPDIR)\bldlevel.lnk
	@%append $(LNK) export WgtInitModule.1, WgtUnInitModule.2, WgtQueryVersion.3
	@%append $(LNK) name $(DLLFILE)
	@%append $(LNK) file $(BINDIR)\xwlan.obj
	@%append $(LNK) file $(BINDIR)\xwlproperties.obj
	@%append $(LNK) library $(COMMONLIB)
	@%append $(LNK) library $(DRVLIB)
	@%append $(LNK) library $(TCPCFGLIB)
	@%append $(LNK) library $(TRCAPILIB)
	@%append $(LNK) library $(DLTCPLIB)
	@%append $(LNK) library $(WPACLILIB)
	@%append $(LNK) library $(CPRFLIB)
	@%append $(LNK) library wpstk
	$(LINK) @$(LNK)
	$(WRC) $(RC_BIND_FLAGS) $(RES) $(DLLFILE)

# one resource-only DLL per language: re-invoke ourselves with NLS=<lang>
nls: .SYMBOLIC
	@for %l in ($(NLSSUPPORTED)) do @wmake -h -f makefile.wat NLS=%l $(NLSARG)

clean: .SYMBOLIC
	@echo $(STEM) : cleaning
	-@del $(OBJS) $(BINDIR)\resource.obj $(DLLFILE) $(RES) $(BINDIR)\$(STEM).map $(NLSFILE) >NUL 2>&1
	@for %l in ($(NLSSUPPORTED)) do @wmake -h -f makefile.wat NLS=%l $(NLSARG) clean
!endif
