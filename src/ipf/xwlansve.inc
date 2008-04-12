.. ***************************** Module Header *******************************
..
.. Module Name: xwlansve.inc
..
.. Wireless LAN Monitor help source include file
.. Requires HyperText/2 package to compile
..
.. Copyright (c) WLan Project 2003
..
.. $Id: xwlansve.inc,v 1.57 2008-04-12 18:42:56 cla Exp $
..
.. ===========================================================================
..
.. This file is part of the WLan Project and is free software.  You can
.. redistribute it and/or modify it under the terms of the GNU General
.. Public License as published by the Free Software Foundation, in version 2
.. as it comes in the "COPYING" file of the WLan Project CVS tree.
.. This program is distributed in the hope that it will be useful, but WITHOUT
.. ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
.. FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
.. for more details.
..
.. ***************************************************************************
.an IDPNL_MAIN
.res 1
.
Detta „r online-hj„lpen f”r [=TITLE]. Detta program erbjuder f”ljande
funktioner:
.ul compact
- monitoring av status hos din Wireless LAN anslutning
- st”d f”r multipla anslutningsprofiler, vilka kan exporteras och importeras
- alternativ konfiguration av TCP/IP interfacet hos Wireless LAN device
- automatisk [.IDPNL_CONFIGURE_PROFILESCAN anslutningscanning] vid start
- st”d f”r WEP [.IDPNL_CONFIGURE_SECURITY kryptering]
- st”d f”r WPA och WPA2 [.IDPNL_CONFIGURE_SECURITY kryptering] anv„ndande
  [http://hostap.epitest.fi WPA Supplicant],
  f”r [.IDPNL_PREREQUISITES GenMac] kompatibla Wireless LAN devicer
- automatisk generering av WEP nycklar
- [.IDPNL_HOTSPOT uppt„ckt] av publika Wireless LAN
- exekvering av ett [.IDPNL_CONFIGURE_SCRIPT script] vid (ner)uppkoppling

[=TITLE] „r tillg„nglig b†de som en XCenter Widget s† v„l som ett frist†ende program.
Om antingen *XWorkplace* eller OEM-versionen *eWorkplace* (finns i *eComStation V1.1*
eller h”gre) „r installerad, rekommenderas anv„ndningen av XCenter Widget d„rf”r att
den ger en b„ttre integration i anv„ndarinterfacet.

[=TOPICS]
.su 1

.. ################
.include copyright.sve
.. ################

.. ----------------------------------------
.2 F”ruts„ttningar
.. ----------------------------------------
.an IDPNL_PREREQUISITES
.
F”ljande f”ruts„ttningar g„ller f”r den aktuella versionen av [=TITLE]
.ul
- *OS/2 Warp 4* eller b„ttre
- *XWorkplace* eller *eWorkplace* (OEM version inkluderad i *eComStation*)

F”ljande f”ruts„ttningar g„ller f”r anv„ndning av
[.IDPNL_CONFIGURE_SECURITY WPA- och WPA2 kryptering]
med [http://hostap.epitest.fi WPA Supplicant],
vilket „r en del av [=TITLE] paketet:
.ul
- GenMac [=__WPA_GENMAC_MINVERSION_LIT__]
- Runtime Library [=__WPA_REQUIRED_LIBC_VERSION__]
  f”r Innotek GCC compiler [=__WPA_REQUIRED_LIBC_GCCVER__]
.
  Detta bibliotek installeras automatiskt med eComStation
  [=__WPA_REQUIRED_LIBC_ECSINST__] eller b„ttre.
  F”r OS/2 eller „ldre versioner av eComStation, installera
  [http://download.innotek.de/gccos2/runtime/libc-0.5.1.exe runtime DLL]
  i en av katalogerna i LIBPATH milj”variabeln hos config.sys.

.. ----------------------------------------
.2 Installation
.. ----------------------------------------
.an IDPNL_INSTALL
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 Installera [=BASETITLE]
.. ----------------------------------------
.an IDPNL_INSTALL_WIDGET
.
Paketet kommer med f”ljande filer
.pl compact break=none tsize=15 bold
- instwgt.cmd
= installationsprogram f”r XCenter Widget
- instexe.cmd
= installationsprogram f”r den frist†ende exekverbara
- setlang.cmd
= program f”r att [.IDPNL_INSTALL_NLS best„mma spr†k som anv„nds]
- readme.cmd
= script f”r att starta l„sningen av hj„lpfilerna
- file__id.diz
= paketbeskrivningsfilen
- xcenter\**
= subkatalog med program, script och hj„lpfiler

G”r unzip av paketet till en tom katalog och
exekvera antingen *instwgt.cmd* eller *instexe.cmd*
f”r att installera [=TITLE] antingen som en eCenter Widget
eller som ett frist†ende program.

Om antingen *XWorkplace* eller OEM-versionen *eWorkplace*
(finns i *eComStation V1.1* eller b„ttre) „r installerad,
rekommenderas anv„ndningen av XCenter Widget beroende p†
b„ttre integration i anv„ndarinterfacet.

.at fc=red
[=NOTE]
.ul compact
- Det rekommenderas p† det best„mdaste att inte st„lla in n†gra v„rden hos TCP/IP interfacet
  f”r Wireless LAN devicer inom *TCP/IP konfigurationsprogrammet*, utan
  enbart anv„nda
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP anteckningboken med egenskaper hos en anslutningsprofil].
.at

.. ----------------------------------------
.3 Nationellt spr†kst”d
.. ----------------------------------------
.an IDPNL_INSTALL_NLS
.
Det aktuella paketet inneh†ller Nationellt spr†kst”d f”r de
Engelska, Tyska och Svenska spr†ken.

Det spr†k som v„ljs „r i ”verenst„mmelse med spr†ket hos ditt operativsystem.
Om spr†ket hos operativsystemet inte har st”d hos [=TITLE],
anv„nds Engelska som standardspr†k.

Om spr†ket hos operativsystemet antingen inte har st”d „nnu
hos [=TITLE] eller inte passar dig, kan du st„lla in spr†k som anv„nds
genom att exekvera programmet *setlang.cmd*. Exekvera med
f”ljande parametrar:
.pl bold tsize=3
- <ingen parameter>
= visas det spr†k som anv„nds
- **
=  s„tter upp [=TITLE] till att anv„nda standardspr†ket (engelska)
- #xxx#
= specificerar identifieraren hos det spr†k som skall anv„ndas.
.
 Giltiga identifierare „r: eng deu sve ita nld

.. ----------------------------------------
.2 Anv„ndning
.. ----------------------------------------
.an IDPNL_USAGE
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 Monitor statusvisning
.. ----------------------------------------
.an IDPNL_STATUS
.
Detta „r statussymbolerna som visas i [=TITLE]
(i enlighet med sk„rmuppl”sningen
kan de symboler som visas
skilja sig fr†n de som visas h„r). Symbolerna kan
[.IDPNL_CHANGEBITMAPS bytas ut] mot anv„ndar-definierade symboler.
.pl break=none tsize=5
-
.bi wlan-nocard.bmp
= inget WLAN kort insatt
-
.bi wlan-nodriver.bmp
= ingen WLAN devicedrivrutin installerad
-
.bi wlan-disabled.bmp
= radio „r deaktiverad
-
.bi wlan-ipdisabled.bmp
= TCP/IP interface „r deaktiverat
-
.bi wlan-nonet.bmp
= ansluten, men utom r„ckh†ll
-
.bi wlan-searching.bmp
= s”ker anslutning med den aktuella anslutningsprofilen
-
.bi wlan-scanning.bmp
= s”ker anslutning med den aktuella anslutningsprofilen, v„xlande
till n„sta anslutningprofil (inkluderad
i scanningen) efter en anv„ndar-definierad tidsperiod
-
.bi wlan-configuring.bmp
= konfigurerar IP interfacet
.
(detta kan ta l„ngre tid vid anv„nding av DHCP)
-
.bi wlan-script.bmp
= exekverar script vid (ner)uppkopping
-
.bi wlan-100.bmp
= ansluten, 81 till 100% signal
-
.bi wlan-80.bmp
= ansluten, 61 till 80% signal
-
.bi wlan-60.bmp
= ansluten, 41 till 60% signal
-
.bi wlan-40.bmp
= ansluten, 21 till 40% signal
-
.bi wlan-20.bmp
= ansluten, 1 till 20% signal
-
.bi wlan-nodataaccess.bmp
= access nekas, beroende p† att [=TITLE] redan „r aktiv

.. ----------------------------------------
.3 Musaktioner
.. ----------------------------------------
.an IDPNL_MOUSEACTIONS
.
[=TITLE] st”der f”ljande musaktioner:
.ul
- ett klick med musknapp 2 p† widgeten kommer
  att starta kontextmenyn
- ett dubbel-klick med musknapp 1 p† widgeten
- utan n†gra nedtrycka tangenter kommer att exekvera den aktion som definierats
  p† [.IDPNL_PROPERTIES_PAGEMOUSE] sidan hos
  [.IDPNL_PROPERTIES anteckningsboken med egenskaper].
- Alt-tangenten nedtryckt kommer att starta
  [.IDPNL_PROPERTIES anteckningsboken med egenskaper].
- Shift-tangenten nedtryckt kommer att starta
  [.IDPNL_PROFILE profildialogen]
- Ctrl-tangenten nedtryckt kommer att starta
  [.IDPNL_HOTSPOT_SCAN scanningsdialogen]. Den h„r dialogen „r
  inte tillg„nglig f”r GenPrism typen av drivrutiner.
- flytta muspekaren ”ver widgeten kommer att visa bubbelhj„lptext,
  inkluderande den aktuella statusen hos hos widgeten
  och det valda Wireless LAN devicet.
  Wireless LAN devicet kan v„ljas med sidan
  [.IDPNL_PROPERTIES_PAGEDEVSELECT] i [=TITLE]
  [.IDPNL_PROPERTIES anteckningboken med egenskaper]

Som till„gg till det kan f”nstret hos det [.IDPNL_EXEOPTIONS frist†ende programmet]
flyttas med musknapp 1.

.. ----------------------------------------
.3 Monitor egenskaper
.. ----------------------------------------
.an IDPNL_PROPERTIES
.res 100
.
Anteckningsboken med egenskaper hos [=TITLE]
inneh†ller f”ljande sidor:
.su 1 H50

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGERADIO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGERADIO
.res 99
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer radioinst„llningarna:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_RADIOSTARTUP]
= v„ljer den aktion som skall tas vid programstart
.. ------------------
.pl [=PARMLIST_PARMS]
  - [=IDT_IDSTR_RADIOPROFILE]
  = v„lj detta alternativ f”r att l†ta [=TITLE] aktivera radio endast om den
    var aktiv under senaste avst„ngningen hos programmet. En m”jlig deaktivering
    genom alternativet *[=IDT_IDCHB_RADIOSHUTDOWN]* ignoreras av detta.
  - [=IDT_IDSTR_RADIOON]
  = v„lj det h„r alternativet f”r att alltid l†ta [=TITLE] aktivera
    radio under start av programmet
  - [=IDT_IDSTR_RADIOOFF]
  = v„lj detta alternativ f”r att alltid l†ta [=TITLE] deaktivera radio
    under start av programmet
.el
.. ------------------
- [=IDT_IDCHB_RADIOSHUTDOWN]
= v„lj detta alternativ f”r att deaktivera radio vid programavslutning
.. ------------------
- [=IDT_IDCHB_RADIOSTOP]
= v„lj detta alternativ f”r att deaktivera radio om anslutningen upph”r
  eller inte kan uppn†s vid programstart
.. ------------------
- [=IDT_IDTXT_RADIOSTOPWAIT]
= den h„r egenskapen best„mmer den tid i minuter som skall v„ntas ut vid
  utebliven anslutning, innan radion skall deaktiveras

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGESCAN]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGESCAN
.res 101
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer f”ljande anslutningsegenskaper f”r alla
anslutningsprofiler:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_SCANONSTARTUP]
= v„lj detta alternativ, om du vill att [=TITLE] skall scanna
  anslutningprofilerna efter en anslutning vid start
- [=IDT_IDCHB_SCANONREINSERT]
= v„lj detta alternativ, om du vill att [=TITLE] skall scanna
  anslutningsprofilerna efter en fungerande anslutning, n„r du (†ter)ansluter
  ett Wireless LAN device till ditt system.
  Den h„r inst„llningen „r endast meningsfull med flyttbara Wireless LAN
  devicer som PCMCIA kort eller USB devicer.
- [=IDT_IDTXT_SCANINTERVAL]
= den h„r inst„llningen best„mmer antalet sekunder som
  [.IDPNL_CONFIGURE_PROFILESCAN anslutningsscanningen] skall v„nta
  p† att en anslutning etableras, innan n„sta
anslutningsprofil v„ljs
- [=IDT_IDTXT_SCANRETRIES]
= den h„r inst„llningen best„mmer antalet omf”rs”k vid scanning efter anslutningar.
  Vid varje f”rs”k, kommer [=TITLE] att testa varje profil som har attributet
  *[=IDT_IDCHB_INCLUDEINSCAN]* markerad.

.at fc=red
[=NOTE]
.ul compact
- F”r att kunna anv„nda scanningsfunktioner, inom †tminstone en profil
  m†ste attributet *[=IDT_IDCHB_INCLUDEINSCAN]* vara inst„llt.
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDEVSELECT]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDEVSELECT
.res 102
.
Den h„r sidan hos [=TITLE] anteckningsboken med
egenskaper best„mmer device som skall
anv„ndas och visar drivrutinsversion
 s† v„l som m”jligheter hos drivrutinen:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_DRVSELECT]
= v„ljer bland de installerade devicedrivrutiner som hanterar
  Wireless LAN devicer i systemet

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGETCPIP]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGETCPIP
.res 103
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer egenskaperna f”r konfiguration av TCP/IP interfacet
hos Wireless LAN device:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_TRIGGERWAN]
= v„lj detta alternativ [=TITLE], f”r att efter en wireless anslutning,
  omedelbart etablera en uppkoppling ”ver en WAN port (Internet)
  bakom en Wireless LAN router. Detta utf”rs genom att skicka en DNS beg„ran.
.
  D„rmed kan en uppringd/DSL uppkoppling etableras, vilken annars inte
  kunde etableras f”re en f”rsta TCP/IP beg„ran kom fr†n klientsidan.
  Detta rekommenderas endast om en uppringd/DSL uppkoppling bakom
  Wireless LAN routern inte orsakar on”diga kostnader, beroende p† att
  anslutning omedelbart kr„vs eller debiteras med flatrate.
- [=IDT_IDCHB_EXECSETUP]
= v„lj detta alternativ f”r att exekvera delar av *TCP/IP LAN konfiguration*
  (setup.cmd), n„r en Wireless LAN anslutning kopplas ner.
.
  Detta kommer att †terst„lla konfigurationen av TCP/IP interfacen och
  v„gvalen till den status de hade efter systemstart och „r speciellt v„rdefullt vid
  [.IDPNL_CONFIGURE_SWITCH v„xling mellan wireless och kabelanslutning].
.
.
  Eftersom LAN konfigurationscriptet normalt raderar standardv„gval, kan
  detta kr„va omkonfiguration av TCP/IP interfacet vid †teranslutning, „ven
  om nerkopplingen endast orsakades av att radion st„ngdes av (normalt brukar
  detta endast tempor„rt deaktivera TCP/IP interfacet och d„rmed inte kr„va
  n†gon omkonfiguration).
..
- [=IDT_IDTXT_CONFLRESOLVE]
= v„lj vad som skall g”ras, n„r en TCP/P adressomr†deskonflikt uppst†r
  mellan Wireless och ett annat interface
.ul compact
  - [=IDT_IDSTR_CONFLRESOLVE_PROMPT]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPWLAN]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]
  - [=IDT_IDSTR_CONFLRESOLVE_AUTO]
.el
..
- [=IDT_IDCHB_GATEWAYNAME]
= v„lj det h„r alternativet f”r att f† TCP/IP adressen hos Wireless LAN routern
  tillagd i %ETC%\hosts filen, n„r en anslutning „r etablerad.
- [=IDT_IDTXT_GATEWAYNAME]
= ange namnet som anv„nds f”r att l„gga till TCP/IP adressen hos Wireless
  LAN routern till %ETC%\hosts filen
  apre il menu contestuale
- [=IDT_IDCHB_SETLLAADDRESS]
= v„lj det h„r alternativet f”r att st„lla in LLA adress (169.254/16) f”r TCP/IP
  interfacet hos det tr†dl”sa n„tverksinterfacet, n„r en Wireless LAN anslutning
  kopplas ner.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEWPASUPP]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEWPASUPP
.res 104
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer egenskaperna f”r WPA Supplicant.
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_WPASHOW]
= v„lj det h„r alternativet f”r att l†ta [=TITLE] starta
  eller g”ra en f”r n„rvarande dold WPA Supplicant synlig
- [=IDT_IDTXT_WPADEBLEVEL]
= v„lj utniv† f”r debugging av WPA Supplicant
.ul compact
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_MSGDUMP]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_DEBUG]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_INFO]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_WARNING]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_ERROR]
.el

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGESCRIPT]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGESCRIPT
.res 105
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer scriptingegenskaperna f”r widgeten/f”nstret
hos [=TITLE]:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_ENABLESCRIPTS]
= v„lj detta alternativ f”r att l†ta [=TITLE] exekvera ett
  [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] eller
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX] typ av script vid anslutnings
  och nerkopplingsh„ndelser (efter konfiguration eller avl„gsnande av
  konfiguration hos TCP/IP interface). Scriptet m†ste
  namnges [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.cmd].
- [=IDT_IDTXT_SCRIPTPATH]
= specificera s”kv„g hos [.IDPNL_CONFIGURE_SCRIPT_FILES script, inmatning och loggfil(er)].
  Existensen hos den specificerade s”kv„gen kontrolleras inte, men den m†ste existera.
- [=IDT_IDPBS_BROWSE]
= till†ter val av scriptkatalog
- [=IDT_IDPBS_OPEN]
= ”ppnar scriptkatalogen
- [=IDT_IDCHB_WAITFORSCRIPTS]
= v„lj detta alternativ f”r att l†ta [=TITLE] exekvera scriptet, v„nta p† att det
  skall avslutas. Det rekommenderas p† det varmaste att inte avmarkera detta
  alternativ annat „n under v„ldigt [.IDPNL_CONFIGURE_SCRIPT_ASYNC specifika omst„ndigheter].
- [=IDT_IDPBS_EDITSCRIPT]
=  laddar scriptfilen i Systemredigeraren.
.
  Om scriptfilen inte existerar, „r den h„r tryckknappen deaktiverad.
- [=IDT_IDPBS_VIEWLOG]
= laddar loggfilen i Systemredigeraren.
.
  Om loggfilen inte existerar, „r den h„r tryckknappen deaktiverad.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEMOUSE]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEMOUSE
.res 106
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer musaktioner f”r widgeten:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_MB1DBLCLICK]
= v„lj vilken aktion som skall tas, om widgeten dubbel-klickas
  med musknapp 1:
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MB1DBL_NEXTPRFSCAN]
= detta l†ter widgeten antingen
.ul compact
 - v„xla till n„sta anslutningsprofil, om en anslutning „r aktiv eller
 - aktivera [.IDPNL_CONFIGURE_PROFILESCAN anslutningsscanning], om den aktuella
   profilen inte kunde anslutas
.el
- [=IDT_IDSTR_MB1DBL_NEXTPRF]
= v„xlar till n„sta anslutningsprofil.
- [=IDT_IDSTR_MB1DBL_ENABLERADIO]
= aktiverar eller deaktiverar radion
- [=IDT_IDSTR_MB1DBL_DISABLETCPIP]
= aktiverar eller deaktiverar TCP/IP interface
...
..  Detta „r anv„ndbart n„r du vill v„xla mellan wireless och ett
..  kabel n„tverksinterface.
.el
.. -----------------

.at fc=red
[=NOTE]
.ul compact
- Om radion „r deaktiverad, kan ingen v„xling av anslutningsprofil eller anslutningsscanning initieras med musen. Ett pip f”r att markera ett fel
  kommer att genereras ist„llet.
.at fc

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEERROR]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEERROR
.res 107
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer hur anv„ndaren skall under„ttas vid fel:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_BEEPPROFILEERR]
= v„lj detta alternativ f”r att l†ta [=TITLE]
  generera ett felpip, om en vald anslutningsprofil
  inte kan aktiveras.
- [=IDT_IDCHB_BEEPCONFIGERR]
= v„lj detta alternativ f”r att l†ta [=TITLE]
  generera ett felpip, om TCP/IP konfiguration „r vald
  f”r den aktuella anslutningsprofilen och
konfigurationen inte lyckades.
- [=IDT_IDCHB_BEEPRANGE]
= v„lj detta alternativ f”r att l†ta [=TITLE]
  generera ett felpip n„r man „r utom r„ckh†ll eller kommer inom r„ckh†ll igen.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDISPLAY] 1/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDISPLAY
.res 108
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer visningsegenskaperna hos widgeten:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_BITMAPSIZE]
= best„mmer storleken p† statussymbolerna.
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_DISPLAY_DEFAULT_16] eller
.
  *[=IDT_IDSTR_DISPLAY_DEFAULT_20]*
= l†ter statussymboler bli i storlek av mini-ikoner. Detta best„ms
  av sk„rmuppl”sningen och storleken hos standardfonten. Med vissa
  video-drivrutiner kan storleken hos standardfonten (och med den
  storleken p† ikonerna och mini-ikonerna) „ndras genom att v„xla
  mellan sm† och stora fonter.
- [=IDT_IDSTR_DISPLAY_FORCE_16]
= forcerar storleken p† statussymbolerna till 16 pixel
- [=IDT_IDSTR_DISPLAY_FORCE_20]
= forcerar storleken p† statussymbolerna till 20 pixel
.el
.. -----------------
- [=IDT_IDTXT_BITMAPROTATION]
= best„mmer rotationen hos statussymbolerna
.. -----------------
.sl compact
- *[=IDT_IDSTR_ROTATION_0]*
- *[=IDT_IDSTR_ROTATION_90]*
- *[=IDT_IDSTR_ROTATION_180]*
- *[=IDT_IDSTR_ROTATION_270]*
.el
.. -----------------

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDISPLAY] 2/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDISPLAY2
.res 109
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
best„mmer de statussymboler som skall anv„ndas av widgeten.

Inom den h„r dialogen kan
.ul
- nya statussymboler laddas genom att trycka knappen *[=IDT_IDPBS_LOADSET]*.
  F”r att g”ra detta i den f”ljande dialogen m†ste en mapp v„ljas,
  inneh†llande [.IDPNL_APPENDIXOWNBITMAPS respektive bitmappsfiler].
..
- alla statussymboler kan †terst„llas till sin standardvisning genom att
  trycka knappen *[=IDT_IDPBS_DEFAULT]*.

[=NOTE]
.ul compact
- en mapp med status bitmappsfiler kan ocks† laddas genom att
  [.IDPNL_CHANGEBITMAPS dra] den ovanp† [=TITLE] f”nstret

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEINFO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEINFO
.res 110
.
Den h„r sidan hos [=TITLE] anteckningsboken med egenskaper
visar programinformation.

.. ----------------------------------------
.3 [=IDT_IDDLG_SELECTPRF]
.. ----------------------------------------
.an IDPNL_PROFILE
.res 200
.
Den h„r dialogen till†ter dig att underh†lla de tillg„ngliga profilerna.

Tryck en av tryckknapparna f”r att utf”ra respektive aktion:
.pl compact break=none tsize=15
.
- *[=IDT_IDPBS_SELECTPROFILE]*
= aktivera den valda profilen.
  Om den valda profilen redan „r aktiv, „r den h„r tryckknappen avaktiverad.
.
- *[=IDT_IDPBS_CREATEPROFILE]*
= skapa en ny profil
.
- *[=IDT_IDPBS_COPYPROFILE]*
= skapa en ny profil fr†n den valda
.
- *[=IDT_IDPBS_EDITPROFILE]*
= redigera den valda profilen
.
- *[=IDT_IDPBS_DELETEPROFILE]*
= radera den valda profilen.
  Om den valda profilen „r aktiv, „r den h„r tryckknappen avaktiverad.
.
- *[=IDT_IDPBS_IMPORTPROFILE]*
= importera en profil tidigare exporterad med *[=IDT_IDPBS_EXPORTPROFILE]*
.
- *[=IDT_IDPBS_EXPORTPROFILE]*
= exportera den valda profilen

.. ----------------------------------------
.3 Profil egenskaper
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES
.res 300
.
Anteckningsboken med egenskaper f”r en anslutningsprofil
hos [=TITLE] inneh†ller f”ljande sidor:
.su H50 1

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION] 1/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION
.res 301
.
Den h„r sidan i anteckningsboken med egenskaper f”r en
anslutningsprofil hos [=TITLE]
best„mmer f”ljande anslutningsegenskaper:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_NAMECAPTION]
= den h„r egenskapen best„mmer namnet p† profilen
- [=IDT_IDTXT_MODECAPTION]
= den h„r egenskapen best„mmer anslutningstyp, i vilken
  ett Wireless LAN device skall ansluta till en partner:
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_STATIONMODE_BSS]
= detta l„ge l†ter ditt Wireless LAN device ansluta till
  andra devicer implementerande ett grundl„ggande eller ut”kat serviceset. Det „r f”r det mesta en s† kallad accesspunkt,
  erbjudande en gateway till ett konventionellt LAN baserat p†
  kablar (t.ex. en publik accesspunkt/hotspot).
- [=IDT_IDSTR_STATIONMODE_ADHOC]
= detta l„ge l†ter ditt Wireless LAN device ansluta andra Wireless
  LAN klienter, byggande ett mobilt Wireless LAN.
.el
.. -----------------
- [=IDT_IDTXT_SSIDCAPTION]
= specificera namnet hos Wireless LAN. Detta l†ter Wireless LAN devicet etablera
  anslutning endast till partners som anv„nder samma n„tverksnamn.
.
  Om du inte specificerar ett n„tverksnamn, kommer Wireless LAN devicet att ansluta till n†got
  som helst system som matchar anslutningstypen (antingen BSS/ESS eller ADHOC).
- [=IDT_IDCHB_CREATEIBSS]
= alternativet „r anv„ndbart om devicet k”rs i *peer-l„ge* och ingen redan har
  etablerat ett Wireless Peer LAN matchande den h„r anslutningsprofilen. Att
  v„lja det h„r alternativet kommer att l†ta Wireless LAN devicet hos det
  h„r systemet etablera det, direkt n„r anslutningsprofilen har aktiverats.
.
  Det h„r alternativet ignoreras f”r devicer som st”ds av GenMac drivrutinen,
  eftersom Windows drivrutiner alltid skapar ett peer-n„tverk om inget existerar.
- [=IDT_IDCHB_INCLUDEINSCAN]
= v„lj detta alternativ, om du vill att den h„r anslutningsprofilen
  skall inkluderas i [.IDPNL_CONFIGURE_PROFILESCAN anslutningsscanningen]

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION2] 2/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION2
.res 302
.
Den h„r sidan i anteckningsboken med egenskaper f”r
en anslutningprofil hos [=TITLE]
best„mmer f”ljande anslutningsegenskaper:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_SELNETWORK]
= best„mmer n„tverkstyp
.ul compact
  - [=IDT_IDSTR_NETWORK_ANY]
  - [=IDT_IDSTR_NETWORK_80211B_11MBIT]
  - [=IDT_IDSTR_NETWORK_80211G_54MBIT]
  - [=IDT_IDSTR_NETWORK_80211A_54MBIT]
.el
.
.at fc=red
  Den h„r egenskapen „r f”r n„rvarande
  experimentell och d„rf”r deaktiverad
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGESECURITY]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGESECURITY
.res 303
.
Den h„r sidan i anteckningsboken med egenskaper f”r en
anslutningsprofil hos [=TITLE] best„mmer
s„kerhetsegenskaperna:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WEPCAPTION]
  den h„r egenskapen best„mmer krypteringss„tt, i vilket
  Wireless LAN devicet skall ansluta till en partner. Protokollen i
  listan „r ordnade fr†n det minst till det mest s„kra.
.
  Partnern, antingen en accesspunkt eller ett annat Wireless LAN device i
  en annan dator, m†ste anv„nda samma inst„llning. Det rekommenderas att
  [.IDPNL_CONFIGURE_SECURITY anv„nda WPA eller WPA2 kryptering] n„r det „r m”jligt.
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_WEPMODE_DISABLED]
= detta deaktiverar kryptering. Anv„nd inte den h„r inst„llningen f”r privata
  Wireless LAN, annars kan ditt system missbrukas och dina privata data kan n†s
  fr†n utsidan. Att inte anv„nda kryptering „r vettigt enbart n„r ditt system tar del
  i ett [.IDPNL_CONFIGURE_SECURITY publikt Wireless LAN].
.
- [=IDT_IDSTR_WEPMODE_WEP64]
= l†ter ditt device kryptera alla data med en 64 bitars WEP-nyckel.
.
V„lj detta
  alternativ f”r privata Wireless LAN endast om ingen annan b„ttre krypteringsstandard finns tillg„nglig
  f”r alla noder som tar del i detta LAN, eftersom den h„r niv†n kan kn„ckas betydligt enklare „n en starkare.
  I vilket fall s† erbjuder den h„r krypteringsniv†n vid alla tillf„llen en b„ttre s„kerhet „n att inte alls anv„nda kryptering. F”r mer detaljer
  l„s sektionen [.IDPNL_CONFIGURE_SECURITY].
- [=IDT_IDSTR_WEPMODE_WEP128]
= l†ter ditt device kryptera alla data med en 128 bitars WEP-nyckel.
.
  V„lj detta alternativ f”r alla privata Wireless LAN, om m”jligt, f”r att kunna f”rhindra attacker och missbruk av ditt
  system eller data. F”r mer detaljer l„s sektionen [.IDPNL_CONFIGURE_SECURITY].
.
.
  *WEP kryptering* konfigureras med f”ljande inst„llning:
.. ---------
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_TXKEYCAPTION]
= den h„r egenskapen best„mmer nyckel som skall anv„ndas f”r kryptering av data som ”verf”rs
  av ditt Wireless LAN device. Din partner m†ste ha samma nyckel konfigurerad i n†gon av de
  fyra nyckelslotsen f”r att kunna dekryptera dina data. Om din partner har samma fyra nycklar
  konfigurerade som ditt device, kan du v„lja vilken nyckel som helst f”r ”verf”ringar.
- ##1 till ##4
= WEP-nycklar antingen specificerade som
.ul compact
  - tecken och siffror eller
  - ett hexadecimalt v„rde (v„rdet m†ste inledas med en *0* tag)
.el
.el
  F”r att [.IDPNL_KEYGEN skapa WEP-nycklar f”r kryptering automatiskt], tryck tryckknappen
  *[=IDT_IDPBS_GENERATE]*. Detta besparar dig att beh”va trassla manuellt med l†nga hexadicimala v„rden.
.el
.
- [=IDT_IDSTR_WEPMODE_WPA_PSK]
.. = detta l†ter ett [.IDPNL_PREREQUISITES GenMac] kompatibelt Wireless LAN device
  kryptera allt data med WPA, anv„ndande RC4 stream cipher.
  Den tilldelade nyckeln anv„nds f”r att ber„kna en masternyckel. Detta anv„nds av TKIP protokollet
  f”r att skapa arbetande nycklar, vilka „ndras efter en given tidsm„ngd.
.
  V„lj detta alternativ f”r alla Wireless LAN, om ingen WPA2 kryptering „r tillg„nglig.
  F”r mer detaljer l„s sektionen [.IDPNL_CONFIGURE_SECURITY].
- [=IDT_IDSTR_WEPMODE_WPA2_PSK]
.. = detta l†ter ett [.IDPNL_PREREQUISITES GenMac] kompatibelt Wireless LAN device
  kryptera alla data med WPA2, anv„ndande det s„krare AES block cipher.
  Den tilldelade nyckeln anv„nds f”r att ber„kna en masternyckel. Detta anv„nds av CCMP protokollet
  f”r att skapa arbetande nycklar, vilka „ndras efter en given tidsm„ngd.
  V„lj detta alternativ f”r alla privata Wireless LAN, d„r WPA2 „r tillg„ngligt, eftersom det „r
  s„kraste protokollet. F”r mera detaljer l„s sektionen [.IDPNL_CONFIGURE_SECURITY].
.el
.
.. ---------
  F”r *WPA kryptering*, „r f”ljande kontroller tillg„ngliga:
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WPAPSK]
= den h„r egenskapen best„mmer den tilldelade nyckeln. Den kan ha en l„ngd av 8 till 63
  tecken.

.. ----------------------------------------
.5 Skapa WEP nycklar
.. ----------------------------------------
.an IDPNL_KEYGEN
.res 400
.
Den h„r dialogen till†ter dig att skapa WEP-nycklar f”r
[.IDPNL_PROFILEPROPERTIES_PAGESECURITY s„kerhetsegenskaperna]
automatiskt och som kr„vs f”r kryptering av data s„nt inom
Wireless LAN:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_KEYGENTYPE]
= v„lj algoritm att anv„ndas f”r skapandet av WEP nycklar
- [=IDT_IDTXT_PASSPHRASE]
= Ange en str„ng av valfri l„ngd

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGETCPIP]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGETCPIP
.res 304
.
Den h„r sidan i anteckningsboken med egenskaper f”r en
anslutningsprofil hos [=TITLE] best„mmer
TCP/IP konfigurationens egenskaper:
.pl [=PARMLIST_PARMS]
- [=IDT_IDRBT_CONFIGNONE]
= v„lj detta alternativ f”r att [=TITLE] inte skall
  konfigurera TCP/IP interfacet hos ditt Wireless LAN device.
- [=IDT_IDRBT_CONFIGDHCP]
= v„lj detta alternativ f”r att l†ta [=TITLE] konfigurera
  TCP/IP interfacet hos ditt Wireless LAN device automatiskt
  med DHCP. F”r
  att klara det m†ste en DHCP server finnas tillg„nglig via Wireless LAN.
.
  Om TCP/IP interfacet redan har samma adress som efter den senast
  lyckade DHCP konfigurationen, kommer detta konfigurationsteg att
  hoppas ”ver. DHCP konfiguration kan forceras genom att exekvera *ifconfig #lanx# down*
  i en kommandosession f”r respektive TCP/IP interface innan val av den
  anslutningsprofil som satts till DHCP konfiguration.
- [=IDT_IDRBT_CONFIGMANUALLY]
= v„lj detta alternativ f”r att best„mma TCP/IP adress och n„tverksmask
  f”r TCP/IP interfacet hos ditt Wireless LAN device manuellt.
- [=IDT_IDTXT_TCPIPADDRESS]
= specificerar adress f”r TCP/IP interfacet hos ditt Wireless LAN device,
  om konfigurerat manuellt.
- [=IDT_IDTXT_NETMASK]
= specificerar n„tverksmask f”r TCP/IP interface hos ditt Wireless LAN device, om
  konfigurerat manuellt. Om inget v„rde „r specificerat, anv„nds
  standardn„tmask
  f”r den specificerade TCP/IP adressen.
- [=IDT_IDPBS_CONFIGMORETCPIP]
= till†ter [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]

.. ----------------------------------------
.5 Konfiguration av fler TCP/IP alternativ
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP
.res 401
.
Den h„r dialogen m”jligg”r fler alternativ f”r TCP/IP
konfiguration hos en anslutningsprofil:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_GATEWAY]
= specificerar TCP/IP adress hos standard gateway
.
  Om ingen standard gateway-adress „r specificerad, kommer ett
  existerande standardv„gval inte att raderas.
- [=IDT_IDCHB_CONFIGDNS]
= v„lj det h„r alternativet f”r att l†ta [=TITLE] konfigurera
  Domain Name Service f”r Wireless LAN.
- [=IDT_IDTXT_DOMAIN]
= specificerar namnet p† TCP/IP dom„n hos Wireless LAN.
- [=IDT_IDTXT_DNS]
= specificerar TCP/IP adress f”r Domain Name Server.
- [=IDT_IDTXT_MTU]
= best„mmer storleken hos Maximum Transmission Unit (MTU)
.. ------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MTUTYPE_ETHERNETMAX]
= v„lj detta alternativ f”r att st„lla in MTU till standardv„rdet 1500 bytes f”r Ethernet n„tverk
- [=IDT_IDSTR_MTUTYPE_DSL]
= v„lj detta alternativ f”r att st„lla in MTU till det optimerade v„rdet 1492 bytes f”r
  n„tverksprotokollet *PPP over Ethernet*, vilket anv„nds f”r DSL anslutningar
- [=IDT_IDSTR_MTUTYPE_USERDEFINED]
= v„lj detta alternativ f”r att st„lla in ett anv„ndar-definierat v„rde f”r MTU i omr†det 128 till 1500 bytes
.. ------------

.. ----------------------------------------
.3 Uppt„cka publika Wireless LAN
.. ----------------------------------------
.an IDPNL_HOTSPOT
.res 150
.
F”r att kunna uppt„cka en publik Wireless LAN accesspunkt (hotspot),
v„lj menyposten *[=IDT_IDMEN_HOTSPOT]*.

Beroende p† typ av devicedrivrutin (antingen GenPrism eller GenMac)
som hanterar ditt aktuellt valda Wireless LAN device, inneh†ller
den h„r menyn antingen en eller b†da av f”ljande menyposter:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_HOTSPOT_SCAN]
= GenMac drivrutinen st”der scanning efter alla hotspots inom r„ckh†ll. [=TITLE]
  startar en [.IDPNL_HOTSPOT_SCAN dialog], vilken visar alla publika
  (och alternativt ocks† alla privata) wireless n„tverk inom r„ckh†ll och
  till†ter anslutning till n†gon publik accesspunkt/hotspot inom r„ckh†ll.
  Denna menypost „r inte tillg„nglig f”r drivrutiner av GenPrism typ.
- [=IDT_IDMEN_HOTSPOT_CONNECT]
= GenPrism drivrutinen och vissa andra drivrutiner som „r kompatibla
  med den erbjuder ingen funktion att scanna efter hotspots, utan enbart
  f”r att ansluta till n†got publikt Wireless LAN inom r„ckh†ll.
.
  Om fler „n en hotspot finns inom r„ckh†ll, kan du inte p†verka vilken
  hotspot en anslutning byggs upp emot. Det beror p† Wireless LAN devicet
  vilken hotspot som anv„nds (antingen starkaste signalen eller p† vilken
  kanal som s„nder). Denna menypost „r tillg„nglig f”r b†da drivrutinstyperna.

F”r att komma underfund med vilket publikt Wireless LAN som du f”r n„rvarande „r ansluten mot med den profilen, flytta musen ”ver
[=TITLE]. *SSID* hos det Wireless LAN som „r anslutet visas p†
den tredje raden i tooltipstexten.

Om [=TITLE] etablerar en anslutning till en publik accesspunkt/hotspot, kan
en ny [.IDPNL_HOTSPOT_NEWPROFILE anslutningsprofil skapas] fr†n denna anslutning
genom att v„lja menyposten
*[=IDT_IDMEN_HOTSPOT]* - *[=IDT_IDMEN_HOTSPOT_COPYPRF]*.

F”r att f”renkla ”ppningen av en Web-browser som eventuellt beh”vs
f”r registrering hos en publik accesspunkt/hotspot som „r avgiftsbelagd,
inneh†ller den h„r menyposten *[=IDT_IDMEN_HOTSPOT_BROWSER]*. Den startar den
web-browser vilken „r konfigurerad som standard f”r ditt system.

.. ----------------------------------------
.4 [=IDT_IDDLG_NEWPROFILE]
.. ----------------------------------------
.an IDPNL_HOTSPOT_NEWPROFILE
.res 151
.
Den h„r dialogen till†ter dig att ge ett namn p† den profil, vilken skapades
fr†n en aktuell anslutning till ett publikt Wireless LAN.

Den nya profilen kommer att aktiveras efter att ha skapats utan problem.

.. ----------------------------------------
.4 [=IDT_IDDLG_SCANHOTSPOT]
.. ----------------------------------------
.an IDPNL_HOTSPOT_SCAN
.res 152
.
Den h„r dialogen visar alla publika och/eller privata accesspunkter
hos Wireless LAN inom r„ckh†ll och till†ter anslutning till antingen
publika accesspunkter (ocks† kallade hotspots) eller k„nda privata
accesspunkter. F”r ett n„tverk kan mer „n
en accesspunkt existera.

F”r att kunna ansluta, v„lj ett n„tverk/en accesspunkt i listan
och anv„nd tryckknappen *[=IDT_IDPBS_CONNECT]* eller dubbel-klicka p†
ett n„tverk, om det „r
.ul compact
- ett publikt och d„rmed oskyddat n„tverk.
- ett privat och d„rmed skyddat n„tverk f”r vilket en eller flera matchande
  anslutningsprofiler existerar

Tryckknappen *[=IDT_IDPBS_CONNECT]* „r deaktiverad om du v„ljer
ett n„tverk
.ul compact
- som ditt system redan „r ansluten till, inkluderande alla poster
  med samma n„tverksnamn (samma SSID)
- vilket „r dolt

Listan ”ver n„tverk erbjuder f”ljande data i kolumner:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_TITLE_TYPE]
=  Den h„r kolumnen visar en identifieringstyp f”r n„tverket:
.pl break=none tsize=3
..-
...bi 80211a11.bmp
..= 11 MBit n„tverk p† 5 Ghz i enlighet med IEEE 802.11a standarden
-
.bi 80211a54.bmp
= 54 MBit n„tverk p† 5 Ghz i enlighet med IEEE 802.11a standarden
-
.bi 80211b11.bmp
= 11 MBit n„tverk p† 2.4 Ghz i enlighet med IEEE 802.11b standarden
-
.bi 80211g54.bmp
= 54 MBit n„tverk p† 2.4 Ghz i enlighet med IEEE 802.11g standarden
.el
- [=IDT_IDSTR_TITLE_SSID]
= Namnet hos n„tverket (System Service Identifier/SSID).
.
  F”ljande typer av poster kan visas h„r (anv„ndande
  n„tverksnamnet *MyNetwork* som ett exempel h„r):
.pl [=PARMLIST_PARMS]
- *MyNetwork*
= Detta „r ett synligt n„tverk (SSID s„nds som broadcast). Om
  n„tverket inte „r skyddat, g†r det att ansluta till.
- *MyNetwork (**)*
= Detta „r den accesspunkt till vilken systemet „r anslutet.
- *MyNetwork <**>*
= Detta „r en accesspunkt som anv„nder samma SSID som accesspunkten till vilken systemet „r ansluten.
- *[=IDT_IDSTR_ITEM_HIDDEN]*
= Detta n„tverk „r dolt (SSID s„nds inte som broadcast). Eftersom systemet
  aldrig har varit uppkopplat till den h„r accesspunkten, kan [=TITLE]
  inte k„nna till n„tverksnamnet.
- *(MyNetwork)*
= Detta n„tverk „r dolt (SSID s„nds inte som broadcast). Eftersom
  namnet sparades fr†n din senaste anslutning till den h„r
  accesspunkten, kan det visas.
.el
- [=IDT_IDSTR_TITLE_PROFILES]
= visar alla anslutningsprofiler matchande SSID och s„kerhetsinst„llningarna hos n„tverket
- [=IDT_IDSTR_TITLE_ACCESSTYPE]
= visar accesstyp hos n„tverket, antingen
  *[=IDT_IDSTR_ITEM_PUBLIC]* eller *[=IDT_IDSTR_ITEM_PRIVATE]*
- [=IDT_IDSTR_TITLE_SIGNAL]
= visar signalstyrkan i procent
- [=IDT_IDSTR_TITLE_CHANNEL]
= visar kanal p† vilken accesspunkten i n„tverket s„nder
- [=IDT_IDSTR_TITLE_MACADDRESS]
= visar MAC-adress hos accesspunkten

.. ----------------------------------------
.5 Profilval
.. ----------------------------------------
.an IDPNL_HOSTPOT_SELPROFILE
.res 153
.
Den h„r dialogen till†ter dig att v„lja mellan anslutningsprofiler, vilka existerar f”r
det wireless n„tverk som valts i [.IDPNL_HOTSPOT_SCAN scanningsdialogen].

.. ----------------------------------------
.3 ndra statussymboler
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS
.
[=TITLE] till†ter modifiering av bilderna hos [.IDPNL_STATUS statussymbolerna].

F”r att g”ra det beh”ver du placera en eller flera
[.IDPNL_APPENDIXOWNBITMAPS bitmappfiler med vissa filnamn]
i en mapp.

F”r att kunna ladda bitmappsfiler inom mappen
.ul
- drag mappen till [=TITLE] f”nstret
..
- ladda mappen via [.IDPNL_PROPERTIES_PAGEDISPLAY2 andra sidan med visningsegenskaper]

B†da aktionerna ”ppnar [.IDPNL_CHANGEBITMAPS_DIALOG].

.. ----------------------------------------
.4 Statusbilder dialog
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS_DIALOG
.res 402
.
Dialogen Statusbilder inneh†ller tv† containers, visande det set av
statussymboler som f”r n„rvarande anv„nds p† den v„nsta sidan, och de
statussymboler som „r tillg„ngliga i den mapp som sl„ppts p† [=TITLE]
f”nstret p† h”ger sida. Alla symboler p† den h”gra sidan som „nnu inte
„r aktiva, v„ljs automatiskt..

F”ljande aktioner kan utf”ras:
.ul
- statussymbolerna p† den v„nstra sidan blir aktiva n„r dialogen st„ngs
- alla statussymboler som valts i den h”gra containern kan till„mpas p†
  den v„nstra sidan genom att anv„nda trycknappen *[=IDT_IDPBS_APPLY]*
- statussymboler p† den v„nstra sidan kan †terst„llas till standard
  inbyggda symboler genom att anv„nda trycknappen *[=IDT_IDPBS_DEFAULT]*
- b†da containrarna kan †terst„llas till aktuell status av programmet
  genom att anv„nda tryckknappen *[=IDT_IDPBS_UNDO]*

.. ----------------------------------------
.3 Ytterligare alternativ f”r den frist†ende [=BASETITLE]
.. ----------------------------------------
.an IDPNL_EXEOPTIONS
.in __standalone
.
[=TITLE] „r tillg„nglig b†de som en XCenter widget s† v„l som ett
frist†ende program. F”r det frist†ende programmet „r f”ljande, ytterligare
alternativ tillg„ngliga via kontextmeny *[=IDT_IDMEN_WINDOWCFG]* som inte beh”vs f”r XCenter widgeten:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_STAYONTOP]
= v„lj detta alternativ, om f”nstret hos [=TITLE] alltid skall stanna ovanp†
  alla andra, s† att det inte d”ljs av n†gra andra f”nster
- [=IDT_IDMEN_HIDETLENTRY]
= v„lj detta alternativ, om posten f”r [=TITLE] skall d”ljas i listan ”ver aktiva sessioner
- [=IDT_IDMEN_LARGESIZE]
= v„lj detta alternativ, om f”nstret hos [=TITLE] skall visas i en st”rre storlek

Som till„gg till det kan f”nstret hos det frist†ende programmet
flyttas med musknapp 1.

.. ----------------------------------------
.2 Konfiguration
.. ----------------------------------------
.an IDPNL_CONFIG
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 Konfigurera [=BASETITLE]
.. ----------------------------------------
.an IDPNL_CONFIG_CONFIGURE
.
Konfigurationen av [=TITLE] ber”r tv† delar,
n„mligen Wireless LAN anslutningen, erbjudande den fysiska
anslutningen (j„mf”rbar med en n„tverkskabel),
och TCP/IP interfacet hos Wireless LAN devicet, erbjudande
den logiska anslutningen.

_*Konfiguration av Wireless LAN anslutning*_

F”rst av allt, kan du ansluta till icke-mobila Wireless LAN med
en accesspunkt och mobila *ad-hoc* eller *peer* n„tverk.
Icke-mobila, kablade n„tverk erbjuder access till sig sj„lva f”r
Wireless LAN klienter genom en eller flera accesspunkter,
implementerande ett s† kallat ut”kat Wireless LAN serviceset.
Ett mobilt *ad-hoc* n„tverk best†r
ist„llet enbart av tv† eller flera Wireless LAN klienter och ansluter endast
dessa med varandra, utan att kr„va n†gon accesspunkt.

En annan distinktion m†ste g”ras mellan
.ul compact
- [.IDPNL_HOTSPOT publika] (och d„rmed os„krade) n„tverk, vilkas
  acesspunkter ocks† kallas f”r [.IDPNL_HOTSPOT hotspots]
- privata (och [.IDPNL_CONFIGURE_SECURITY s„krade]) n„tverk

Inom detta program anv„nds [.IDPNL_PROFILEPROPERTIES Anslutningprofiler] f”r
att s„tta upp en Wireless LAN anslutning. Klicka p† [=TITLE]
widgeten/f”nstret
med musknapp 2 eller v„lj en av f”ljande aktioner
.ul compact
- scanna efter eller anslut till en [.IDPNL_HOTSPOT publik accesspunkt/hotspot] med de
  aktioner som erbjuds i submenyn *[=IDT_IDMEN_HOTSPOT]*, anv„ndande en standard och
  inbyggd anslutningsprofil
- skapa och anv„nd s† m†nga [.IDPNL_PROFILEPROPERTIES anslutningsprofiler]
  som du vill, f”r att accessa specifika Wireless LAN, med en av f”ljande aktioner
.ul compact
  - skapa eller modifiera en anslutningsprofil genom att v„lja
    *[=IDT_IDMEN_EDITPROFILE]*
  - aktivera en anslutningsprofil med submenyn *[=IDT_IDMEN_SELECTPROFILE]*
  - alternativt inkludera sj„lv-definierade anslutningsprofiler i
    [.IDPNL_CONFIGURE_PROFILESCAN]
.el

_*Konfigurera TCP/IP interface*_

Efter att en Wireless LAN anslutning har etablerats,
kr„vs en inst„llning av de erforderliga n„tverksprotokollen.
F”r n„rvarande, st”der [=TITLE] konfiguration av
*TCP/IP* interface hos Wireless LAN device. N†gon annan
setup kan inkluderas av
anv„ndaren genom att anv„nda ett [.IDPNL_CONFIGURE_SCRIPT script],
vilket kommer att anropas vid (ner)uppkoppling.

Emedan NDIS drivrutinen f”r ditt Wireless LAN device erbjuder
ett *LAN* interface (Local Area Network), b”r det i vilket fall
konfigureras som ett *WAN* interface
(Wide Area Network), p† samma s„tt som f”r en uppringd anslutning.

Det rekommenderas det p† det varmaste att inte konfigurera det
inom *TCP/IP konfigurationsprogrammet*, utan ist„llet endast anv„nda det program
som etablerar eller st„nger WAN-anslutningen
(h„r: av [=TITLE])

Inom en eget skapad [.IDPNL_PROFILEPROPERTIES anslutningsprofil],
kan tre typer av [.IDPNL_PROFILEPROPERTIES_PAGETCPIP TCP/IP konfiguration]
v„ljas:
.ul compact
- [=IDT_IDRBT_CONFIGNONE]
- [=IDT_IDRBT_CONFIGDHCP]
- [=IDT_IDRBT_CONFIGMANUALLY]

Vid anslutning till en hotspot, anv„nds en inbyggd anslutningsprofil, utg†ende
ifr†n att ingen s„kerhet (ingen kryptering) och automatisk TCP/IP konfiguration
via DHCP erbjuds.

N„r hemman„tverk ut”kas med Wireless LAN accesspunkter, efterfr†gas det
ofta hur man kan [.IDPNL_CONFIGURE_SWITCH v„xla mellan wireless och kabelanslutningar
till samma n„tverk].

.. ----------------------------------------
.3 Anv„nda kryptering i Wireless LAN
.. ----------------------------------------
.an IDPNL_CONFIGURE_SECURITY
.
Vid deltagande i Wireless LAN, m†ste du vidtaga mot†tg„rder f”r
attacker utifr†n, eftersom ditt  system annars l„tt kan bli accessat.

Detta „r speciellt viktigt, om du l„gger till en Wireless LAN accesspunkt
till ditt eget n„tverk, vilket har en anslutning till Internet
.at fc=red
Det „r en utbredd missuppfattning att tro att ett system som inte inneh†ller
viktiga data inte beh”ver skyddas. N†got som helst system som har anslutning
till Internet kan utnyttjas f”r illegala aktioner inom Internet, l„mnande din TCP/IP adress
som det enda synliga sp†ret och med det f† dig misst„nkt, att ha utf”rt den
illegala aktionen. Dessutom, om du inte har flatrate f”r din Internetaccess, kan det
orsaka dig on”diga kostnader om n†gon
anv„nder din Internetanslutning.
.at

Bortsett fr†n det beh”ver klienter (notebooks) som tar del i ett Wireless LAN, extra skydd.
Beroende p† om Wireless LAN „r publikt eller inte, rekommenderas f”ljade †tg„rder:

_*Ta del i publika Wireless LAN*_

Publika Wireless LAN accessas via s† kallade hotspots, vilka inte „r n†got annat „n
publika och d„rmed os„krade accesspunkter. Vid access av en hotspot, „r det uppenbart
inte vettigt att alls anv„nda datakryptering, eftersom n†gon krypteringsnyckel n”dv„ndigtvis
„nd† m†ste vara publikt tillg„nglig i alla fall.
.
I det fallet rekommenderas det p† det varmaste att anv„nda en firewall-programvara
p† ditt system f”r att f”rhindra m”jliga attacker, konfigurerad f”r att f”rhindra n†gon access till k”rande
.ul compact
- Fil- och Utskriftsservice via n„tverksprotokollet *NetBIOS over TCP/IP*
- n†gra TCP/IP service p† ditt system som Web-, Telnet eller FTP servrar.

Som ett alternativ till anv„nda en firewall-programvara,
kan innan aktivering av Wireless LAN anslutning respektive service eller
program stoppas f”r att f”rhindras att utg”ra m†l f”r attacker.

_*Ta del i privata Wireless LAN*_

Vid etablering av ett privat Wireless LAN, oavsett om en accesspunkt anv„nds
eller ett s† kallat adhoc-n„tverk utan accesspunkt, rekommenderas det p† det
varmaste att anv„nda den b„sta tillg„ngliga krypteringsstandarden f”r alla
noder som deltar. Detta „r viktigt eftersom
.ul compact
- ett WPA eller b„ttre WPA2-s„krat Wireless LAN „r f”r n„rvarande s„kert mot k„nda attacker
  som kan lyckas mot WEP-s„krade Wireless LAN.
  WPA/WPA2 kryptering st”ds endast f”r Wireless LAN devicer som anv„nds med
  [.IDPNL_PREREQUISITES GenMac driver].
- ett WEP-s„krat Wireless LAN „r †tminstone ett mindre intressant m†l f”r attacker j„mf”rt
  med ett os„krat, speciellt f”r attackerare som bara vill ha snabb och fri
  access till Internet. I vilket fall som helst kan det bli hackat.
- i vissa l„nder/stater „r det i vart fall illegalt att spionera p† Wireless LAN som „r s„krade med
  kryptering


.. ----------------------------------------
.3 Profil anslutningsscanning
.. ----------------------------------------
.an IDPNL_CONFIGURE_PROFILESCAN
.
Sj„lv-definierade [.IDPNL_PROFILEPROPERTIES anslutningsprofiler] kan inkluderas
i en profil anslutningsscanning. N„r en s†dan scanning startas, laddar
[=TITLE] en inkluderad profil efter en annan, och stoppar, s†
fort en anslutning kan etableras med en av profilerna.

Detta „r vettigt endast f”r privata n„tverk, eftersom det f”r access av
publika n„tverk „r mer anv„ndbart att scanna manuellt f”r en anslutning
till en [.IDPNL_HOTSPOT publik access point/hotspot] - av
[.IDPNL_CONFIGURE_SECURITY s„kerhetssk„l] skall man ansluta till en publik
hotspot endast om man „r medveten, och inte oavsiktligt/automatiskt.

Inom sidan [.IDPNL_PROPERTIES_PAGESCAN] i anteckningsboken med egenskaper kan
anslutningsscanningen konfigureras till att starta automatiskt vid programstart
och/eller vid †terins„ttning av ett PCMCIA-kort.

Ett vanligt anv„ndningsfall f”r profil anslutningsscanning „r
att skapa †tminstone tv† anslutningsprofiler, l†t s„ga minst ett f”r
varje Wireless LAN n„tverk p† kontoret och hemma.
N„r [=TITLE] „r konfigurerad
f”r att scanna de inkluderade anslutningsprofilerna vid start, kommer den,
†tminstone efter n†gra sekunder, alltid att automatiskt etablera en anslutning till
ett av de privata n„tverken i fr†ga, om systemet „r startat inom
r„ckh†ll f”r ett av dessa.

.. ----------------------------------------
.3 Anv„nda script f”r (ner)uppkopplingsh„ndelser
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT
.
[=TITLE] kan exekvera script (rena CMD script eller REXX typer) vid uppkopplings
eller nedkopplingsh„ndelser f”r att processa n†gra anv„ndardefinierade kommandon
f”r dina Wireless LAN anslutningar.

Detta script exekveras
.ul compact
- efter att TCP/IP interfacet har konfigureras eller
- innan det är okonfigurerat

[=TOPICS]
.su H50

.. ----------------------------------------
.4 Script och loggfilsnamn
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_FILES
.
F”ljande filer anv„nds av [=TITLE] n„r de
existerar inom
[.IDPNL_PROPERTIES_PAGESCRIPT scriptkatalogen]:
.pl [=PARMLIST_PARMS]
- xwlan.cmd
= antingen ett [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] eller
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX] typ av script
- xwlan.in
= textfil inneh†llande data f”r
  [.IDPNL_CONFIGURE_SCRIPT_REDIRINPUT tangentbordsinmatning omdirigering]

F”ljande filer skrivs av [=TITLE]
inom
[.IDPNL_PROPERTIES_PAGESCRIPT scriptkatalogen]:
.pl [=PARMLIST_PARMS]
- xwlan.log
= accumulerande loggfil med standard- och felutmatning
  av anrop till xwlan.cmd script.
- xwlan.#xxx#
= d„r #xxx# „r ett tresiffrors slumpm„ssigt nummer:
  tempor„r loggfil med utmatningen fr†n ett anrop till xwlan.cmd scriptet.
  I fall d„r en s†dan tempor„r loggfil inte kan sammanfogas med den
  accumulerade loggfilen, f”rblir den tempor„ra loggfilen i scriptkatalogen.

.. ----------------------------------------
.4 Anv„nda ett CMD script
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_CMD
.
Vid anv„ndning av ett rent [.IDPNL_APPENDIXSCRIPT_CMD CMD script]
f”r (ner)uppkopplingsh„ndelser, skickas f”ljande
milj”variabler till det f”r att till†ta scriptet att
utf”ra ”nskade aktioner:
.ul compact
- [.FN_VAR_EVENT WLAN__EVENT]
- [.FN_VAR_PROFILENAME WLAN__PROFILENAME]
- [.FN_VAR_SSID WLAN__SSID]
- [.FN_VAR_IPCONFIG WLAN__IPCONFIG]
- [.FN_VAR_IPINTERFACE WLAN__IPINTERFACE]
- [.FN_VAR_IPNETMASK WLAN__IPNETMASK]
- [.FN_VAR_DRIVERNAME WLAN__DRIVERNAME]
- [.FN_VAR_DRIVERTITLE WLAN__DRIVERTITLE]
- [.FN_VAR_SCRIPTDIR WLAN__SCRIPTDIR]

.. ----------------------------------------
.4 Anv„nda ett REXX script
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REXX
.
Vid anv„ndning av ett [.IDPNL_APPENDIXSCRIPT_REXX REXX script]
f”r (ner)uppkopplingsh„ndelser, skickas f”ljande
milj”variabler till det f”r att till†ta scriptet att
utf”ra ”nskade aktioner:
.ul compact
- [.FN_VAR_EVENT WLan.__EVENT]
- [.FN_VAR_PROFILENAME WLan.__PROFILENAME]
- [.FN_VAR_SSID WLan.__SSID]
- [.FN_VAR_IPCONFIG WLan.__IPCONFIG]
- [.FN_VAR_IPINTERFACE WLan.__IPINTERFACE]
- [.FN_VAR_IPNETMASK WLan.__IPNETMASK]
- [.FN_VAR_DRIVERNAME WLan.__DRIVERNAME]
- [.FN_VAR_DRIVERTITLE WLan.__DRIVERTITLE]
- [.FN_VAR_SCRIPTDIR WLan.__SCRIPTDIR]

.. ----------------------------------------
.4 K”ra script asynkront
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_ASYNC
.
Som standard, v„ntar [=TITLE] p† slutet av scriptexekveringen innan
ytterligare nedkopplings eller uppkopplingsprocedurer, s† att fler
aktioner endast kan „ga rum sedan scriptet har slutf”rts.

N„r ett script beh”ver mycket tid f”r att exekvera en h„ndelse och d„rmed blockerar
[=TITLE] f”r l„nge, kan man p† sidan egenskaper f”r [.IDPNL_PROPERTIES_PAGESCRIPT]
avmarkera alternativet *[=IDT_IDCHB_WAITFORSCRIPTS]*.

D† kommer exekveringen av en h„ndelse inte l„ngre att blockera [=TITLE].
I varje fall kommer endast ett script att exekveras vid en tidpunkt,
f”r att varje anrop till scriptet, startas i en separat tr†d, och v„ntar p†
avslutningen avde scriptanrop som f”r n„rvarande k”rs.

Det kommer dock att bli ett problem om p† grund av upprepad
anv„ndarinteraktion scriptet anropas multipla g†nger och dessa anrop v„ntar
tillsammans p† avslutningen av ett k”rande script - i ett s†dant fall
kan ordningen mellan anropen inte garanteras.

F”r att undvika detta problem:
.ul compact
- l†t [=TITLE] anropa script synkront igen
- flytta l†nga kommandon till ett separat script, vilket kommer
  att startas med [inf:cmdref START] kommandot inom
  [=TITLE] scriptet.

.. ----------------------------------------
.4 Anv„nda tangentbordsinmatning omdirigering
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REDIRINPUT
.
I fall d„r n†got kommando som exekveras inom scriptet beh”ver
tangentbordsinmatning, kan du anv„nda inneh†llet i
filen [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.in]
i [.IDPNL_PROPERTIES_PAGESCRIPT scriptkatalogen]
ist„llet f”r tangentbordsinmatning. Annars kanske scriptet kommer att
h„ngas och aldrig avslutas n„r exkverande kommandon f”rv„ntar sig tangentbordsinmatning.

.at fc=red
[=NOTE]
.ul compact
- detta kommer endast att fungera f”r kommandon som *inte rensar tangentbordsbufferten*
  innan de accepterar tangentbordsinmatning. Kommandon som rensar tangentbordsbufferten
  kan inte anv„ndas i xwlan.cmd script.
.at

.. ----------------------------------------
.4 Viktiga ”verv„ganden om arbetskataloger
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_WORKINGDIR
.
N„r widgeten hos [=TITLE] exekverar ett script,
„r rotkatalogen p† operativsystemets startenhet den
aktuella katalogen.

.at fc=red
[=NOTE]
.ul compact
- scriptet f†r inte „ndra den aktuella katalogen eller †tminstone
  †terst„lla den till den f”reg†ende katalogen innan avslutningen av ditt script,
  annars kommer du att „ndra arbetskatalogen f”r hela *Workplace Shell*, detta
  kan leda till of”ruts„gbara resultat.
- f”r att kunna †terst„lla den aktuella katalogen kan f”ljande metoder anv„ndas
.ul
  - i ett [.IDPNL_APPENDIXSCRIPT_CMD CMD script]
.ul compact
    - exekvera [inf:cmdref SETLOCAL] kommandot vid starten och
    - exekvera [inf:cmdref ENDLOCAL] kommandot vid slutet
.el
.
    Notera d„remot att dessa kommandon inte kan n„stlas.
  - i ett [.IDPNL_APPENDIXSCRIPT_REXX REXX script]
.ul compact
    - anropa [inf:rexx SETLOCAL] funktionen vid starten och
    - anropa [inf:rex ENDLOCAL] funktionen vid slutet
.el
.el
.at

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_EVENT
.
CMD script variabel: WLAN__EVENT
.
REXX script variabel: WLan.__EVENT

Den h„r variabeln specificerar den h„ndelse
som scriptet anropas av, och har ett av f”ljande v„rden:
.ul compact
- CONNECT
- DISCONNECT
.el

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_PROFILENAME
.
CMD script variabel: WLAN__PROFILENAME
.
REXX script variabel: WLan.__PROFILENAME

Den h„r variabeln specificerar namnet p† profilen,
som anges p† sidan
[.IDPNL_PROFILEPROPERTIES_PAGECONNECTION] i egenskaper f”r profiler.

Om en anslutning till en [.IDPNL_HOTSPOT hotspot]
„r aktiv, „r den h„r variabeln tom.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SSID
.
CMD script variabel: WLAN__SSID
.
REXX script variabel: WLan.__SSID

Den h„r variabeln specifierar [=IDT_IDTXT_SSIDCAPTION] hos den
accesspunkt som den „r ansluten till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPCONFIG
.
CMD script variabel: WLAN__IPCONFIG
.
REXX script variabel: WLan.__IPCONFIG

Den h„r variabeln specificerar typ av
TCP/IP konfiguration, som anges p†
sidan [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]
egenskaper profiler, och har ett av f”ljande v„rden:
.ul compact
- NONE
- MANUALLY
- DHCP
.el

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPINTERFACE
.
CMD script variabel: WLAN__IPINTERFACE
.
REXX script variabel: WLan.__IPINTERFACE

Den h„r variabeln specificerar TCP/IP interface
som Wireless LAN device „r bunden till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPADDRESS
.
CMD script variabel: WLAN__IPADDRESS
.
REXX script variabel: WLan.__IPADDRESS

Den h„r variabeln specificerar TCP/IP adress som
interfacet hos Wireless LAN device f”r n„rvarande „r konfigurerat till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPNETMASK
.
CMD script variabel: WLAN__IPNETMASK
.
REXX script variabel: WLan.__IPNETMASK

Den h„r variabeln specificerar n„tverksmask som
interfacet hos Wireless LAN devicet f”r n„rvarande „r konfigurerat till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERNAME
.
CMD script variabel: WLAN__DRIVERNAME
.
REXX script variabel: WLan.__DRIVERNAME
.
Script variabel: DRIVERNAME

Den h„r variabeln specificerar namnet p† din
Wireless LAN devicedrivrutin, som t.ex.: *PRISMC$*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERTITLE
.
CMD script variabel: WLAN__DRIVERTITLE
.
REXX script variabel: WLan.__DRIVERTITLE

Den h„r variabeln specificerar titeln p† din Wireless LAN devicedrivrutin,
som t.ex.: *Generic PRISM drivrutin f”r PCMCIA/PLX kort*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SCRIPTDIR
.
CMD script variabel: WLAN__SCRIPTDIR
.
REXX script variabel: WLan.__SCRIPTDIR

Den h„r variabeln specificerar scriptkatalogen som
scriptet finns i, som anges p†
sidan [.IDPNL_PROPERTIES_PAGESCRIPT]
egenskaper.

.. ----------------------------------------
.3 Wireless och kabelanslutningar till samma n„tverk
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID
.
Det har ofta fr†gats hur en anv„ndare kan ansluta fr†n en
notebook till samma (hemma)n„tverk tv† g†nger, b†de med wireless
och en kabelanslutning samtidigt. Det fanns ocks† f”rv„ntningar
p† att systemet p† egen hand skulle uppt„cka vilken av de tv†
anslutningarna som skulle
vara tillg„nglig, och i flykten kunna v„xla mellan de tv†.
Om b†da anslutningarna
skulle vara tillg„ngliga automatiskt v„lja den snabbare.

*Olyckligtvis „r detta inte m”jligt.*
.
[=TOPICS]
.su 1 H50

.. ----------------------------------------
.4 Exempel p† n„tverksscenario
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SCENARIO
.
L†t oss titta p† en ofta anv„nd n„tverksl”sning, best†ende av
.ul compact
- en (A)DSL router, ocks† tj„nstg”rande som en Wireless LAN accesspunkt och DHCP server
- en notebook med ett installerat och fungerande Wireless LAN device

F”ljande till„mpas p† scenariot:
.ul compact
- detta exempel skulle g„lla „ven om ingen DHCP server, utan ist„llet
  statiska TCP/IP adresser skulle anv„ndas
- Ist„llet f”r en DSL router eller som till„gg till den, kan en eller
  flera desktop PC's ta del i det h„r scenariot, ocks† i fall d„r
  problemet skulle vara att _n†gon_ av de andra n„tverkskomponenterna
  (det kan vara en router eller n†gon annan PC) skulle kunna n†s med
  kabel eller wireless vid varje tidpunkt.

I v†rt exempelscenario skulle TCP/IP konfigurationen vara:

_*router/accesspunkt/DHCP server*_
.fo off
lan0 192.168.1.1/255.255.255.0
.fo on

_*notebook*_
.fo off
  cabled lan0     192.168.1.2/255.255.255.0
wireless lan1     192.168.1.3/255.255.255.0
default route to  192.168.1.1/255.255.255.0
.fo on

[=NOTE]
.ul
- i anteckningsboken „r b†de ett kablat och ett wireless TCP/IP interface
  konfigurerat f”r samma TCP/IP subn„tverk (192.16.1), eftersom de f†r
  sin konfiguration fr†n samma DHCP server. Detta skulle ocks† vara fallet
  om dessa interface skulle vara konfigurerade med statiska TCP/IP adresser,
  eftersom b†da „r t„nkta att n† varje annan komponent i TCP/IP
  subn„tverket (h„r&colon. routern)
- emedan OS/2 och eComstation DHCP klienten „r begr„nsad till enbart
  ett DHCP konfigurerat LAN interface, „r det fortfarande m”jligt att konfigurera
  ett andra interface med DHCP. Detta kan utf”ras genom att stoppa dhcpcd.exe
  f”rst (dhcpmon /t eller kill) innan anrop av *dhcpstrt* f”r att beg„ra ett
  annat DHCP l†n.
.
  Detta „r exakt den †tg„rd som tas av [=TITLE].

.. ----------------------------------------
.4 TCP/IP adressomr†deskonflikt
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT
.
En begr„nsning hos n„tverksprotokollet TCP/IP „r att ett
system endast kan ha ett n„tverksinterface konfigurerat f”r ett
TCP/IP subn„tverk (i v†rt exempelscenario: 192.168.1).
Om det inte hade varit fallet, kan TCP/IP-stacken inte l„ngre
unikt best„mma med den givna konfiguration vilket interface som
skall anv„ndas f”r att skicka TCPIP-paket till system som tar del
i just det TCP/IP n„tverket (s†dana som routern, konfigurerad
till _192.168.1_.1).

Om fler „n ett interface „r konfigurerat f”r samma subn„tverk,
eller b„ttre, adressomr†det hos subn„tverket, „r dessa interface i
konflikt med varandra. I ett s†dant fall best„mmer TCP/IP-stacken sj„lv
vilket interface som skall anv„ndas f”r subn„tverket. Interfacet med
den l„gsta adressen f”redras, och alla interface i konflikt kommer att
ignoreras. Anslutningen till ett givet n„tverk kommer att fungera
eftersom det interface som f”redras har en fysisk anslutning.

I v†rt [.IDPNL_CONFIGURE_HYBRID_SCENARIO exempel] med notebook skulle
alla paket till n„tverket 192.168.1 skickas ”ver interfacet lan0,
emedan lan1 helt och h†llet skulle ignoreras. Om n†gon anv„ndare d†
drog ur n„tverkskabeln, skulle anslutningen helt d”. Det spelar inte
n†gon roll om wireless anslutningen fortfarande
vore tillg„nglig,
eftersom det korresponderande interface fortfarande ignoreras.

Samma problem skulle upptr„da om wireless interfacet konfigurerades
till den l„gre adressen. D† skulle anslutningen inte fungera l„ngre
om Wireless LAN anslutningen misslyckades, oavsett om kabelinterfacet
fortfarande vore tillg„ngligt eller inte.

.. ----------------------------------------
.4 Automatisk uppt„ckt av TCP/IP adressomr†deskonflikt
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_DETECTCONFLICT
.
En m”jlig existerande [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT adressomr†deskonflikt]
beskriven h„r kommer att uppt„ckas automatiskt, om konfigurationen
av TCP/IP interfacet hos Wireless LAN devicet har utf”rts av [=TITLE]
eller av DHCP. F”r att kunna l”sa konflikten, kommer anv„ndaren att
tillfr†gas om att ta tillbaka konfiguration hos n†gon av interfacen i konflikt,
Wireless LAN eller den kablade.

Detta anv„nds ocks† n„r [.IDPNL_CONFIGURE_HYBRID_SOLUTION] utf”rs p† anv„ndarens beg„ran.

.. ----------------------------------------
.4 V„xling mellan TCP/IP interface
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SOLUTION
.
F”r att kunna undvika [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT] och d„rmed
m”jliga d”da anslutningar, „r det n”dv„ndigt att direkt
kunna v„xla mellan
kablat och wireless interface.

N„r det g„ller TCP/IP-stacken skulle detta uppn†s genom att
radera ett interface och konfigurera det andra, s† att endast ett
interface „r konfigurerat f”r samma TCP/IP
subn„tverk vid samma tidpunkt

Vid v„xling, skulle det ocks† vara n”dv„ndigt att radera standard v„gval
innan v„xlingen, och att †teretablera standard v„gval efter v„xlingen,
eftersom definitionen „r bunden till det f”r n„rvarande aktiva interfacet.
ven inneh†llet i ARP cache m†ste t”mmas f”r att kunna †teruppbygga all
anslutningsinformation, till att nu anv„nda standard v„gval ”ver det
nyligen konfigurerade interfacet.

Den h„r v„xlingsmekanismen „r till viss del st”dd av [=TITLE]. Om den
funktionen ”nskas, konfigurera programmet efter f”ljande
instruktioner i:
.sl compact
- [.IDPNL_CONFIGURE_SWITCH]

.. ----------------------------------------
.3 V„xling mellan wireless och kabelanslutning
.. ----------------------------------------
.an IDPNL_CONFIGURE_SWITCH
.
Utf”r f”ljande konfigurationssteg f”r att kunna v„xla
mellan wireless och kabelanslutning till ett
givet n„tverk:
.ul
- inom *TCP/IP konfigurationsprogrammet*
.ul compact
  - konfigurera TCP/IP interfacet f”r det kabelanslutna n„tverkskortet
  - konfigurera _inte_ TCP/IP interfacet f”r ditt Wireless LAN device
..
- skapa en anslutningsprofil f”r Wireless LAN n„tverket
  (se [.IDPNL_CONFIG_CONFIGURE] f”r detaljer)
.ul compact
  - i anteckningsboken med egenskaper f”r [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]
    anslutningsprofilen v„ljs antingen:
    - *[=IDT_IDRBT_CONFIGDHCP]* eller
    - *[=IDT_IDRBT_CONFIGMANUALLY]*
    f”r TCP/IP interfacet hos Wireless LAN devicet. Om du v„ljer
    manuell konfiguration, gl”m inte att konfigurera TCP/IP adressen hos
    routerkomponenten i ditt n„tverk vilken ger Internetaccess som standard
    gatewayadress

- i anteckningsboken med egenskaper sidan [.IDPNL_PROPERTIES_PAGETCPIP]
 v„lj alternativet *[=IDT_IDCHB_EXECSETUP]*, exekverande delar av
 *TCP/IP LAN konfiguration* (setup.cmd), n„r en Wireless LAN anslutning
 kopplas ner. Detta kommer att †terst„lla TCP/IP interfacen och v„gvalen
 till statusen vid systemstart, s† att TCP/IP interfacet
hos det kabelanslutna
 n„tverkskortet blir r„tt omkonfigurerat.

N„r ett system „r konfigurerat p† detta s„tt, kommer det vid starten
att f”rst konfigurera kabelanslutningen. V„xlingen mellan kabel och
wireless interfacet sker p† f”ljande s„tt:

_*V„xling till Wireless LAN anslutning*_

N„r [=TITLE] etablerar en anslutning till accesspunkten i ditt
Wireless LAN, kommer den automatiskt att konfigurera TCP/IP interfacet
hos ditt Wireless LAN device. Den kommer sedan
att uppt„cka [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT] och ta upp
en fr†ga till anv„ndaren. H„r kan man v„lja om konfigurationen hos
TCP/IP interfacet eller det kabelanslutna n„tverkskortet skall
beh†llas. Svara *Ja* f”r att beh†lla konfigurationen hos wireless
interfacet, och f”r att kasta bort konfigurationen av det kabelanslutna
n„tverkskortet. I och med detta har v„xlingen till
wireless interfacet avslutats.

[=NOTE]
.ul
- f”r att f”rs„kra sig om att [=TITLE] inte oavsiktligt
konfigurerar Wireless LAN interfacet, och med det eventuellt st”ra
en p†g†ende TCP/IP data”verf”ring (som en FTP nerladdning etc.), kanske
du vill deaktivera radion genom att avmarkera *[=IDT_IDMEN_ENABLERADIO]*
inom kontextmenyn hos [=TITLE] widgeten/f”nstret.
.
  Du kan ocks† st„lla in programmet f”r att st„nga av radion
  vid starten, v„lj alternativet i anteckningsboken med egenskaper
  sidan [.IDPNL_PROPERTIES_PAGERADIO], v„lj alternativet *[=IDT_IDRBT_RADIOOFF]*.
..
- f”r att f”rhindra [=TITLE] fr†n att fr†ga dig varje g†ng
  om v„xling av Wireless LAN device, i anteckningsboken med egenskaper
  sidan [.IDPNL_PROPERTIES_PAGETCPIP],  st„ll in v„rdet f”r
  alternativet *[=IDT_IDTXT_CONFLRESOLVE]* till
  *[=IDT_IDSTR_CONFLRESOLVE_AUTO]*.

_*V„xla till kabelanslutning*_

F”r att kunna v„xla tillbaka till kabelanslutning, fr†n
kontextmenyn hos [=TITLE] widgeten/f”nstret antingen:
.ul compact
- v„lj *[=IDT_IDMEN_ENABLERADIO]* f”r att sl† p† radion
- v„lj *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_UNCONFIG]*

Om du efter detta vill v„xla tillbaka till wireless anslutning, v„lj:
.ul compact
- avmarkera *[=IDT_IDMEN_ENABLERADIO]* f”r att sl† av radion
- *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_CONFIG]*

F”r att f”renkla detta steg, inom anteckningsboken med egenskaper
sidan [.IDPNL_PROPERTIES_PAGEMOUSE] st„ll in v„rdet f”r alternativ *[=IDT_IDTXT_MB1DBLCLICK]* att antingen
.ul compact
- *[=IDT_IDSTR_MB1DBL_ENABLERADIO]*
- *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*

Efter detta kommer ett enkelt dubbelklick p† [=TITLE] widgeten/f”nstret
att v„xla mellan kabel och wireless interface.

[=NOTE]
.ul compact
- Se till att h†lla sig till en metod, antingen (de)aktivera radio
  eller deaktivera och omkonfigurera TCP/IP interface. Om du mixar
  mellan metoderna, kommer v„xling fram och tillbaka inte att fungera i alla fall..

.... ----------------------------------------
...2 Begr„nsningar
.... ----------------------------------------
...an IDPNL_LIMITATIONS
...
..Den aktuella versionen av [=TITLE] har f”ljande begr„nsningar:
...ul

.. ################
.include history.sve
.. ################

.. ----------------------------------------
.3 Outgiven version
.. ----------------------------------------
.an IDPNL_REVISION_UNRELEASED
.
_*Nytt:*_
.ul
.. ### TODO (remove this comment line after translation)
- modified code to not check for a TCP/IP address range conflict,
  while the TCP/IP interface of the Wireless LAN device is set to
  a LLA compliant address (169.254/16)

.. ----------------------------------------
.3 Version 3.10
.. ----------------------------------------
.an IDPNL_REVISION_310
.
_*Nytt:*_
.ul
- lade till kod f”r att st„lla in en LLA kompliant adress (169.254/16) f”r TCP/IP
  interfacet hos det tr†dl”sa n„tverksinterfacet, n„r en Wireless LAN
  anslutning kopplas ner. Detta f”rhindrar problem vid
  anv„ndning av n„tverksprotokollet *NetBIOS ”ver TCP/IP*. Funktionen kan
  avaktiveras p† sidan [.IDPNL_PROPERTIES_PAGETCPIP]-inst„llningar.
- lade till nya [.IDPNL_MOUSEACTIONS], att h†lla en eller flera shift-tangenter
  under dubbelklick p† widgeten med musknapp 1 startar vissa
  dialoger eller utf”r vissa aktioner
- lade till ny sida med egenskaper [.IDPNL_PROPERTIES_PAGEWPASUPP] och en korresponderande
  submeny *[=IDT_IDMEN_WPASUPP]*, vilken g”r det m”jligt att f† en WPA Supplicant synlig
  och att best„mma utniv† f”r debugging av den.
- Prioriteten hos WPA Supplicant „r upph”jd till "F”rgrundsserver", s† att det
  periodiska WPA nyckelutbytet fungerar i de flesta „ven n„r CPU-intensiva
  applikationer „r aktiva.
  Posten *[=IDT_IDMEN_WPASUPP_RECFG]* p† *[=IDT_IDMEN_WPASUPP]* menyn
  till†ter att †teransluta till WPA Supplicant, i fall d„r nyckelutbytet fortfarande
  ligger nere.
- lade till posten *[=IDT_IDMEN_IPCFG_PING]* p† menyn *[=IDT_IDMEN_IPCFG]*
- lade till [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP egenskaper]
  *[=IDT_IDCHB_GATEWAYNAME]* och *[=IDT_IDTXT_GATEWAYNAME]*
  f”r att kunna addera en Wireless LAN router till %ETC%\hosts filen,
  s† att den alltid kan n†s under samma namn.
- bytte namn p† och omarbetade dialogen [.IDPNL_PROFILE], nu kan en anslutningsprofil
  v„ljas inifr†n dialogen.
- ut”kade [.IDPNL_HOTSPOT_SCAN Scanningsdialogen] s† att den kan st„ngas
  med Escape-tangenten

_*tg„rdat:*_
.ul
- †tg„rdade ett fel i GenMac Driver Interface Module, som ibland rapporterade mer
  „n 100% signalstyrka
- †tg„rdade ett fel i WPA Supplicant som f”rdr”jde
  anslutning till en accesspunkt, vid anv„ndning av vissa GenMac drivrutiner
- †tg„rdade ett fel som f”rhindrar att ansluta till en accesspunkt med GenPrism drivrutinen,
  n„r ingen kryptering anv„nds
- DHCP klient-deamon stoppas nu n„r radion st„ngs av
  och TCP/IP interfacet hos Wireless LAN devicet
  konfigurerades av DHCP. Detta m”jligg”r riktig [.IDPNL_CONFIGURE_SWITCH].
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY WEP nycklar] angivna i hexadecimalt format
  kan nu ocks† inledas med *0X* (versalt x tecken)
- [=TITLE] kommer inte att avbrytas l„ngre om egenskapen [=IDT_IDTXT_WPAPSK]
  specificerad p† [.IDPNL_PROFILEPROPERTIES_PAGESECURITY] sidan
  f”r *[=IDT_IDSTR_WEPMODE_WPA_PSK]* eller *[=IDT_IDSTR_WEPMODE_WPA2_PSK]*
  „r l„ngre „n 43 tecken (maximalt till†tet „r 63 tecken)
- omarbetad DHCP hantering, f”rhindrande att skicka DHCP beg„ran tv† g†nger
- †tg„rdade ett fel som f”rhindrar att ansluta till en accesspunkt utan kryptering med anv„ndning
  av GenPrism drivrutinsinterface under vissa omst„ndigheter

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_MOUSEACTIONS]: lagt till information om nya musaktioner
- [.IDPNL_PROPERTIES_PAGETCPIP]: lagt till information om nya egenskaper
  *[=IDT_IDCHB_GATEWAYNAME]* och *[=IDT_IDTXT_GATEWAYNAME]*
- [.IDPNL_PROPERTIES_PAGEWPASUPP]: lagt till nya sida med egenskaper
- [.IDPNL_PROFILE]: omarbetat panel och lagt till information om nya
  tryckknappar *[=IDT_IDPBS_SELECTPROFILE]*

.. ----------------------------------------
.3 Version 3.00
.. ----------------------------------------
.an IDPNL_REVISION_300
.
_*Nytt:*_
.ul
- WPA- och WPA2 kryptering har nu st”d f”r [.IDPNL_PREREQUISITES GenMac]
  kompatibla Wireless LAN devicer
- TCP/IP interfacet hos WLAN device „r nu okonfigurerat vid starten
  n„r radion „r deaktiverad automatiskt vid starten och TCP/IP
  interfacet „r konfigurerat vid den tidpunkten
- n„r TCP/IP interfacet hos Wireless LAN device best„ms
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manuellt], inom dialogen f”r
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP fler TCP/IP alternativ] kan
  storleken hos MTU konfigureras, speciellt f”r DSL anslutningar
- ny [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP egenskap] *[=IDT_IDCHB_TRIGGERWAN]* har lagts till
- nytt v„rde *[=IDT_IDSTR_CONFLRESOLVE_AUTO]* lades till f”r
  [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP egenskapen] *[=IDT_IDTXT_CONFLRESOLVE]*.
  Detta kr„vdes f”r [.IDPNL_CONFIGURE_SWITCH]

_*tg„rdat:*_
.ul
- TCP/IP interfacet hos WLAN devicet blir nu riktigt †terskapat f”r statisk
  konfiguration n„r radion †teraktiveras
- [.IDPNL_CONFIGURE_SCRIPT scriptanrop vid uppkopplingsh„ndelse]
  anropas nu efter att TCP/IP interfacet „r tillg„ngligt
- ber„kningsschemat f”r signalstyrka i procent
  i GenMac Driver Interface Module (DIM) har korrigerats
- n„r en TCP/IP adressomr†deskonflikt upptr„der under en
  [.IDPNL_CONFIGURE_HYBRID v„xling fr†n wireless till kabelanslutning i samma n„tverk eller vice versa],
  kommer de existerande v„gvalen f”r TCP/IP interfacen som skall omkonfigureras
  nu att raderas och efter†t bli omkonfigurerade f”r det
  †terst†ende TCP/IP interfacet.

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_MAIN]: lade till notering om WPA supplicant
- [.IDPNL_PREREQUISITES]: lade till information om krav f”r WPA kryptering
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY]: lade till information om WPA kryptering
- [.IDPNL_PROPERTIES_PAGETCPIP]: lade till information om ny egenskap *[=IDT_IDCHB_TRIGGERWAN]*
- [.IDPNL_PROPERTIES_PAGETCPIP]: lade till information om egenskap *[=IDT_IDTXT_CONFLRESOLVE]*
- [.IDPNL_CONFIGURE_SECURITY]: lade till information om WPA kryptering
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: lade till information om konfiguration av MTU
- [.IDPNL_CONFIGURE_SCRIPT]: korrigerade information om exekvering av script
- [.IDPNL_CONFIGURE_SWITCH]: „ndrade rekommendation f”r inst„llning av egenskapen *[=IDT_IDTXT_CONFLRESOLVE]*
  fr†n *[=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]* till *[=IDT_IDSTR_CONFLRESOLVE_AUTO]*
- [.IDPNL_LIMITATIONS]: omarbetad
- [.IDPNL_CREDITS_GENERAL]: lade till †tskilliga erk„nnanden

.. ----------------------------------------
.3 Version 2.14
.. ----------------------------------------
.an IDPNL_REVISION_214
.
_*Nytt:*_
.ul
- lade till [.IDPNL_CREDITS_TRANSLATORS spr†kst”d] f”r Svenska
- [.IDPNL_HOTSPOT_SCAN hotspot scanningsdialogen] kan nu storleksf”r„ndras och
  lagras position och storlek.
- den nya inst„llningen *[=IDT_IDCHB_RADIOSTOP]* p† sidan egenskaper
  [.IDPNL_PROPERTIES_PAGERADIO] deaktiverar radion automatiskt,
  om anslutningen upph”r eller inte kan uppn†s vid programstart
- lade till *setlang.cmd* i [.IDPNL_INSTALL_WIDGET installationspaketet],
  f”r [.IDPNL_INSTALL_NLS att kunna best„mma spr†k som anv„nds]

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGERADIO]: lade till ny egenskap *[=IDT_IDCHB_RADIOSTOP]*

.. ----------------------------------------
.3 Version 2.13
.. ----------------------------------------
.an IDPNL_REVISION_213
.
_*Nytt:*_
.ul
- modifierad sida [.IDPNL_PROPERTIES_PAGERADIO] egenskaper:
  egenskapen f”r (de)aktivering av radio vid programstart „r
  nu valbar genom en combobox ist„llet f”r med radioknappar.
- implementerade ny egenskap [.IDPNL_PROPERTIES_PAGERADIO] *[=IDT_IDCHB_RADIOSHUTDOWN]*
- lade till st”d f”r MPTS konfigurationshack
f”r installationsprogrammet
  hos Injoy Firewall

_*tg„rdat:*_
.ul
- implementerade saknad kod f”r att lagra egenskapen
  *[=IDT_IDCHB_BEEPRANGE]* hos sidan [.IDPNL_PROPERTIES_PAGEERROR]
  i [=TITLE] anteckningsboken med egenskaper
- †tg„rdade fel i GenMac-modul som hindrade anv„ndning om en WLAN drivrutin inte
  var den f”rsta och enda
- †tg„rdade drivrutin i *[=IDT_IDMEN_HOTSPOT_SCAN]* dialogen f”rhindrade
  aktivering av publik hotspot utan en korresponderande anslutningsprofil.

.. ----------------------------------------
.3 Version 2.12
.. ----------------------------------------
.an IDPNL_REVISION_212
.
_*tg„rdat:*_
.ul
- †tg„rdade fel vilket sporadiskt f”rhindrade programmet fr†n att
  f”rfr†ga TCP/IP interface och ledde till statusen
  *[=IDT_IDSTR_STATUS_IPDISABLED]*
- lade till kod f”r att omkonfigurera TP/IP interface med DHCP n„r
  radio sl†s p† igen och inget standard v„gval „r inst„llt f”r det
  givna interfacet.
.
.
  Detta kunde h„nda om alternativet *[=IDT_IDCHB_EXECSETUP]*
  „r valt p† sidan [.IDPNL_PROPERTIES_PAGETCPIP] egenskaper,
  och radion slogs av f”re och d„rmed utf”rs en DISCONNECT h„ndelse.
  LAN konfigurationsscriptet anropas sedan normalt och raderar
  standard v„gval.

.... ----------------------------------------
.3 Version 2.11
.. ----------------------------------------
.an IDPNL_REVISION_211
.
_*Nytt:*_
.ul
- skapade om sidan [.IDPNL_PROPERTIES_PAGETCPIP] egenskaper
  med nya egenskaper

_*tg„rdat:*_
.ul
- †tg„rdade ett fel hos V2.10
.ul compact
  - ledde till ”verskrivning av existerande profiler vid
    kopiering eller namnbyte av anslutningprofiler
  - f”rhindrade anslutningsscanning fr†n att starta

_*Onlinehj„lp:*_
.ul compact
- nya hj„lppaneler:
  - [.IDPNL_CONFIG]
    - [.IDPNL_CONFIG_CONFIGURE]
    - [.IDPNL_CONFIGURE_PROFILESCAN]
    - [.IDPNL_CONFIGURE_HYBRID]
    - [.IDPNL_CONFIGURE_SWITCH]
- [.IDPNL_PROPERTIES_PAGETCPIP]: adderad hj„lppanel f”r sidan egenskaper

.. ----------------------------------------
.3 Version 2.10
.. ----------------------------------------
.an IDPNL_REVISION_210
.
_*Nytt:*_
.ul
- ny [.IDPNL_PROPERTIES_PAGEMOUSE aktion] *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  tillagt f”r mus dubbel-klick
- tog bort kod f”r att importera anslutningsprofiler i ett „ldre format,
  tidigare exporterade av [=TITLE] V1.02.
- lagt till ytterligare str”mningsformat f”r lagring av anslutningsprofiler
  som kan ut”kas med fler profilegenskaper i framtiden, emedan en s†dan
  lagrad str”m f”rblir bak†tkompatibel.
.
  Det tidigare formatet kommer fortfarande att ha st”d i kommande versioner
  och profiler kommer dessutom att sparas „ven i den formatet, s† att „ldre
  versioner fortfarande kan l„sa profiler lagrade av den h„r eller nyare versioner.
- Modifiering av TCP/IP konfiguration s† att med statisk konfiguration hos
  TCP/IP interfacet ett existerande standard v„gval inte raderas n„r inom dialogen
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP] ingen standard gatewayadress „r specificerad.
- ut”kade sidan [.IDPNL_PROPERTIES_PAGESCRIPT] egenskaper med tryckknapparna
.ul compact
  - [=IDT_IDPBS_OPEN] - ”ppnar scriptkatalogen
  - [=IDT_IDPBS_EDITSCRIPT] - laddar scriptfilen i Systemredigeraren.
  - [=IDT_IDPBS_VIEWLOG] - laddar loggfilen i Systemredigeraren.
.el
- implementerade andra profilsida f”r
  [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2 anslutningsegenskaper]

_*tg„rdat:*_
.ul
- vid deaktivering av en anslutningsprofil med manuell TCP/IP konfiguration
  blir TCP/IP interface okonfigurerat innan en annan profil blir aktiverad
- lade till kod f”r r„tt anrop av [.IDPNL_PROPERTIES_PAGESCRIPT script]
  f”r CONNECT h„ndelsen n„r radion †teraktiveras
- †tg„rdade fel, vilket ibland l„mnade [.FN_VAR_SSID SSID variabeln] tom, n„r
  [.IDPNL_PROPERTIES_PAGESCRIPT scriptet] anropades vid en [.FN_VAR_EVENT CONNECT h„ndelse].
- †tg„rdade f”ljande fel p† sidan [.IDPNL_PROPERTIES_PAGESCRIPT scriptegenskaper]
  n„r en ny katalog „r vald via tryckknappen *[=IDT_IDPBS_BROWSE]*:
.ul compact
  - sidan blir uppdaterad korrekt
  - [=TITLE] hoppar inte till status [.IDPNL_STATUS "inget WLAN kort insatt"]
- †tg„rdade fel i GenMac Driver Interfacemodul hindrande fr†n att ansluta till adhoc n„tverk
- †tg„rdade fel i GenPrism Driver Interfacemodul hindrande fr†n att s„tta upp en
  anslutning med drivrutinen *IBM miniPCI Prism V2.5 Wireless Card*
- †tg„rdade fel i [.IDPNL_HOTSPOT_SCAN Scanningsdialogen]
.ul compact
  - publika accesspunkter/hotspots kunde inte v„ljas
  - n„tverk med matchande anslutningsprofiler kunde inte v„ljas ordentligt
  - vid f”rnyelse av en lista med multipla poster hoppade valet till f”rsta posten
  - under vissa omst„ndigheter kunde den aktuella profilen inte †terst„llas till
    *[=IDT_IDSTR_HOTSPOT_PRFNAME]* n„r dialogen avslutades
.el
- †tg„rdat fel i [.IDPNL_CONFIGURE_SCRIPT_ASYNC asynkront anrop] hos [=TITLE] script,
  ledande till f”rlust av loggdata.
  Fr†n och med nu exekveras endast ett anrop till scriptet i taget. Alla
  f”ljande anrop v„ntar i en separat tr†d f”r avslutningen p† det f”r n„rvarande
  exekverande anropet. I dag „r inte ordningen hos processningen f”r anrop
  v„ntande i bakgrunden inte garanterad.
- modifierade mnemonics i kontextmenyn f”r att undvika konflikter

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEMOUSE]: lade till information om ny aktion *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  f”r mus dubbel-klick
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: lade till information om ej radering av standard gateway
- [.IDPNL_PROPERTIES_PAGESCRIPT]: lade till information om tillagda tryckknappar
- [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2]: lade till information om ny sida med profilegenskaper
- [.IDPNL_CONFIGURE_SCRIPT_ASYNC]: antog ett nytt beteende vid anrop av script asynkronkt

.. ----------------------------------------
.3 Version 2.02
.. ----------------------------------------
.an IDPNL_REVISION_202
.
_*Nytt:*_
.ul
- ut”kade installationsprogram *instwgt.cmd* och *instexe.cmd*, s† att
TCP/IP bindningsinformation kontrolleras om den „r lagrad tidigare
- ut”kad [.IDPNL_HOTSPOT_SCAN scanningsdialog]
.ul compact
  - kolumn *Skyddad*
    - „ndrade rubrik till *Accesstyp*
    - „ndrade posterna fr†n *0* eller *1* till *privat* och *publik*
  - lade till kolumn f”r *Matchande profiler*
  - om ett n„tverk „r valt, vilket matchar en existerande
    anslutningsprofil med dess SSID och accesstyp, blir profilen aktiverad.
    Om mer „n en matchande anslutningsprofil existerar, kommer en
    dialog upp f”r att v„lja profil som skall anv„ndas
- f”r GenMac drivrutinen „r posten *[=IDT_IDMEN_HOTSPOT_CONNECT]* †ter tillagd p† menyn *[=IDT_IDMEN_HOTSPOT]*

_*tg„rdat:*_
.ul
- fixade trap i [.IDPNL_HOTSPOT_SCAN scanningsdialogen]

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_HOTSPOT_SCAN]: till information om „ndringar f”r scanningsdialogen
- [.IDPNL_HOTSPOT]: lade till information om †terplacerad menypost *[=IDT_IDMEN_HOTSPOT_CONNECT]*
- [.IDPNL_HOTSPOT]: lade till information om menypost *[=IDT_IDMEN_HOTSPOT_BROWSER]* tillagt i V2.01

.. ----------------------------------------
.3 Version 2.01
.. ----------------------------------------
.an IDPNL_REVISION_201
.
_*Nytt:*_
.ul
- tillagd post *[=IDT_IDMEN_HOTSPOT_LAUNCHBROWSER]* till menyn *[=IDT_IDMEN_HOTSPOT]*
- modifierade [.IDPNL_HOTSPOT_SCAN scanningsdialogen] f”r att visa alla SSID hos det
  n„tverk som „r anslutet med en tag

_*tg„rdat:*_
.ul
- korrigerade felhantering i GenMac Driver Interfacemodul s†
  att Intel-kort kan anv„ndas
- fixade fel i huvudmodul och DIM moduler, som f”rhindrade
  konfiguration av TCP/IP interface

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGESCRIPT]: lade till l„nk till [.IDPNL_CONFIGURE_SCRIPT_FILES]
- [.IDPNL_HOTSPOT_SCAN]: lade till information om „ndringar hos scanningsdialogen

.. ----------------------------------------
.3 Version 2.00
.. ----------------------------------------
.an IDPNL_REVISION_200
.
_*Nytt:*_
.ul
- Implementation av drivrutinsaccess med ny Driver Interface Modules (DIM),
  och integration av GenMac drivrutin av Willibald Meyer
- vid nedkoppling raderas v„g till standard gateway
- konfiguration av TCP/IP interface per drivrutin „r inte l„ngre n”dv„ndig

_*tg„rdat:*_
.ul
- anpassade storlek p† text i v„lkomstdialog
- vid start av profilvalsdialog, avmarkeras den profil som f”r n„rvarande „r aktiv
- hotspotmenyn blir deaktiverad n„r radion deaktiveras
- vid val av menyposten *[=IDT_IDMEN_SCANCONNECTION]* efter att hotspot mode
  aktiverades med *[=IDT_IDMEN_HOTSPOT_CONNECT]*, f”ll [=TITLE] i en „ndl”s loop
  anv„ndande 100% CPU, om ingen
anslutningsprofil var aktiverad f”r
  [.IDPNL_CONFIGURE_PROFILESCAN connection scan]. Detta har †tg„rdats.

_*Onlinehj„lp:*_
.ul compact
- TCP/IP: lade till kommentarer om automatiskt TCP/IP interfaceval

.. ----------------------------------------
.3 Version 1.20
.. ----------------------------------------
.an IDPNL_REVISION_120
.
_*Nytt:*_
.ul
- grundl„ggande st”d f”r skins
  - lade till sidan [.IDPNL_PROPERTIES_PAGEDISPLAY2 visning] egenskaper,
    vilken visar de aktuellt anv„nda statussymbolerna och till†ter laddning av ett nytt set bitmappar
  - lade till st”d f”r Drag&Sl„pp f”r att [.IDPNL_CHANGEBITMAPS byta ut statussymboler] med
    anv„ndarens egna. F”r „ndam†let kan en mapp inneh†llande bitmappsfilerna sl„ppas p† f”nstret hos [=TITLE]
- ut”kningar f”r statussymbolhantering
  - n„r en anv„ndares bitmappsfil f”r en statussymbol inte inneh†ller en bitmapp i
    [.IDPNL_PROPERTIES_PAGEDISPLAY konfigurerad storlek] (16x16 eller 20x20 pixel), kommer
    den existerande bitmappen att bli skalad till konfigurerad storlek.
  - statussymbolerna kan nu roteras genom att best„mma rotationen p† den
    f”rsta sidan med [.IDPNL_PROPERTIES_PAGEDISPLAY visning] egenskaper.
- TCP/IP konfiguration
  - modifierad hantering f”r TCP/IP interface konfigurerade via DHCP. N„r radio „r
    deaktiverad eller Wireless LAN devicet urpluggat, deaktiveras enbart TCP/IP interfacet
    ist„llet f”r att tappa sin konfiguration. Detta undviker on”diga och tidskr„vande omkonfiguationer
    av TCP/IP interface via DHCP n„r radio aktiveras eller Wireless LAN devicet pluggas in igen.
- tillagd tryckknapp *[=IDT_IDPBS_BROWSE]* p† sidan [.IDPNL_PROPERTIES_PAGESCRIPT Script]
  egenskaper f”r val av scriptkatalog
- nu visas vid f”rsta start av en ny version hos det frist†ende exekverbara programmet
  en v„lkomstdialog. Tidigare, gjordes detta bara vid den allra f”rsta starten av programmet p† ett givet system.
- [.IDPNL_INSTALL_WIDGET installationsscriptet] *instexe.cmd*
  f”r det frist†ende exekverbara programmet skapar nu en undermapp inom
  WPS mappen hos [=TITLE], inneh†llande en skugga av det medf”ljande
  statussymbolsetet *Smiley*. En ytterligare hj„lpikon refererar till onlinehj„lpen f”r att
  kunna konfigurera statussymboler med Drag&Sl„pp.

_*tg„rdat:*_
.ul
- den modifierade storleken hos [.IDPNL_STATUS status symbols]
  l„stes inte korrekt vid en omstart
- implementerade en l”sning f”r en m”jlig trap i Script-motorn, orsakad av
  en skadad milj”variabel C1, som modifierats antingen av Scitech Display Doctor,
  Scitech Snap drivrutinen eller n†gon annan installerad GRADD modul i original
  CONFIG.SYS milj”n (det „r inte riktigt klart „nnu vilken drivrutin som „r skyldig).
  Detta kunde endast h„nda om mer „n en standard GRADD modul var installerad,
  som t.ex. en ytterligare WarpOverlay.
.
  I CONFIG.SYS separeras fortfarande multipla GRADD modulnamn i v„rdet hos
  C1 variabel med komman, men i det k”rande systemet separerar dom av
  ogiltiga (!) zero bytes. Detta har en o”nskad inverkan p† kodmanipuleringen
  hos milj”varablerna f”r scriptmotorn.

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: lade till rotation av statussymboler
- [.IDPNL_PROPERTIES_PAGEDISPLAY2]: ny hj„lppanel p† ny sida med egenskaper
- [.IDPNL_CHANGEBITMAPS]: ny panel om Drag&Sl„ppfunktion
- [.IDPNL_CHANGEBITMAPS_DIALOG]: hj„lppanel f”r ny dialog
- [.IDPNL_PROPERTIES_PAGESCRIPT]: lade till notering f”r tryckknapp *[=IDT_IDPBS_BROWSE]*

.. ----------------------------------------
.3 Version 1.12
.. ----------------------------------------
.an IDPNL_REVISION_112
.
_*Nytt:*_
.ul
- f”r [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manuell TCP/IP konfiguration]
  inom en anslutningsprofil kan [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP fler TCP/IP alternativ]
  st„llas in f”r standard gateway och Domain Name service
- [.IDPNL_STATUS statussymboler] „r nu
  - visade i storlek av mini-ikoner/systemikoner av 16x16 eller 20x20 pixels,
    i enlighet med sk„rmuppl”sningen (96dpi eller 120 dpi), det kan ocks†
    [.IDPNL_PROPERTIES_PAGEDISPLAY ”verskridas] av anv„ndaren.
  - (vertikalt centerad ocks† inom XCenter widget
- vid f”rsta starten hos det frist†ende exekverbara programmet visas en
  v„lkomstdialog, och programf”nstret blinkar tills man klickar p† det med musen.
  Detta f”renklar f”r nyb”rjare att hitta det lilla programf”nstret.

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: ny konfigurationsdialog
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: ny sida med egenskaper

.. ----------------------------------------
.3 Version 1.11
.. ----------------------------------------
.an IDPNL_REVISION_111
.
_*Nytt:*_
.ul
- Nu uppt„cks ocks† IP adressomr†deskonflikter, n„r n†gra andra
  interface „r konfigurerade till en TCP/IP adress med samma omr†de som
  interface hos Wireless LAN device
.
  (innan omr†det kontrollerades endast vid tidpunkten n„r TCP/IP
  interfacet hos Wireless LAN device blev konfigurerat)

_*tg„rdat:*_
.ul
- Konfigurationen via DHCP fungerade inte om n†got annat TCP/IP interface
  var tidigare konfigurerat med ett *dhcpstrt* kommando. I s†dana fall
  f”rblev TCP/IP interfacet hos Wireless LAN device deaktiverat.


.. ----------------------------------------
.3 Version 1.10
.. ----------------------------------------
.an IDPNL_REVISION_110
.
_*Nytt:*_
.ul
- lade till [.IDPNL_HOTSPOT hotspot mode] och en funktion f”r att skapa en
  [.IDPNL_HOTSPOT_NEWPROFILE ny profil] fr†n en anslutning till en hotspot
- lade till funktion f”r av- eller omkonfiguration av TCP/IP interface
- lade till funktion f”r att anropa ett script vid nerkopplings och uppkopplingsh„ndelser
- lade till uppt„ckt av TCP/IP adressomr†deskonflikter f”r fall, d„r
  TCP/IP interface hos Wireless LAN device skall konfigureras f”r samma adressomr†de
  som n†gra andra TCP/IP interface i systemet
- lade till ny inst„llningar f”r egenskaper:
.ul compact
  - ny sida f”r [.IDPNL_PROPERTIES_PAGERADIO] inst„llningar
  - ny sida f”r [.IDPNL_PROPERTIES_PAGESCRIPT] inst„llningar
  - ny egenskap *[=IDT_IDCHB_BEEPRANGE]* p† sidan [.IDPNL_PROPERTIES_PAGEERROR]
- lade till nya [.IDPNL_STATUS statuskoder]
.ul compact
  -
.bi wlan-ipdisabled.bmp
  TCP/IP interface deaktiverat
  -
.bi wlan-script.bmp
  script exekverar
- lade till nya menyposter
.ul compact
  - [=IDT_IDMEN_HOTSPOT]
  - [=IDT_IDMEN_IPCFG]
  - [=IDT_IDMEN_SELECTDEVICE]
- anslutningsprofiler kan nu [.IDPNL_PROFILE kopieras]
- [=TITLE] l„gger nu till standard „ndelse ***.wlp* f”r namn p† filer, till
  vilka anslutningsprofiler „r [.IDPNL_PROFILE exporterade], om ingen filnamns„ndelse
  har specificerats. F”r att kunna lagra till en fil utan en filnamn„ndelse,
  specificera en punkt i slutet av filnamnet.
- l„gger till Wireless LAN drivrutinstiteln hos tooltipstexten om inget kort „r uppt„ckt

_*tg„rdat:*_
.ul
- f”r att kunna byta ut XCenter Widget DLL „r det nu tillr„ckligt att st„nga alla
  XCenter instanser. Tidigare, kr„vdes det en omstart av Workplace Shell.
- krypteringsdata skickas nu till Wireless LAN drivrutinen enbart om den
  rapporterats st”dja kryptering. Om den skickades iv„g tidigare, l„mnade
  detta [=TITLE] i ett obest„mt tillst†nd
- v„xling mellan Wireless LAN drivrutinen fungerar nu korrekt
- †tg„rdade fel vid †ngra p† sidan med egenskaper [.IDPNL_PROPERTIES_PAGEDEVSELECT]
- vid konfiguration av TCP/IP interface hos Wireless LAN device, t”ms nu ocks† ARP cache
- [.IDPNL_PROFILE anslutningsprofil dialog med val] till†ter inte l„ngre
  att radera den f”r n„rvarande aktiva anslutningsprofilen
- tooltiptexten kommer inte l„ngre att modifieras om muspekaren inte befinner sig ”ver widgeten
- hantering av DHCP konfiguration och †terl„mning av DHCP l†n omarbetat och optimerat
- lagring av data med egenskaper omdesignat, f”rhindrande
  inkompatibiliteter mellan
  framtida versioner
- [=TITLE] kommer nu ocks† att ladda statusstr„ngar i andra spr†k „n engelska
- omarbetade notifieringspip vid h„ndelserna komma inom och utom r„ckh†ll

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_STATUS]: lade till information om nya statussymboler
- [.IDPNL_PROPERTIES_PAGERADIO]: ny sida med egenskaper
- [.IDPNL_PROPERTIES_PAGEERROR]: lade till nya egenskaper f”r pip vid r„ckh†lls„ndringar
- [.IDPNL_PROPERTIES_PAGESCRIPT]: ny sida med egenskaper
- [.IDPNL_HOTSPOT]: ny sida f”r hotspot mode
- [.IDPNL_MOUSEACTIONS] och
.
  [.IDPNL_EXEOPTIONS]: lade till information om flyttning av frist†ende program med musknapp 1
- [.IDPNL_LIMITATIONS]: tog bort information ang†ende problem vid utbyte
av XCenter Widget DLL

.. ----------------------------------------
.3 Version 1.03
.. ----------------------------------------
.an IDPNL_REVISION_103
.
_*Nytt:*_
.ul
- [=TITLE] kan nu hantera fler „n fyra anslutningsprofiler.
.at fc=red
  Anslutningsprofiler l„sta och lagrade med [=TITLE] „r d„rf”r inte l„ngre
  bak†tkompatibla med de hos den „ldre applikationen *WifiState*,
  som „r en del av vissa Wireless LAN drivrutinspaketeringar.
.at
- [=TITLE] exekverar DHCP konfiguration endast om TCP/IP interfacet inte
  har samma IP adress som efter den senast lyckade DHCP konfigurationen.
- Den frist†ende versionen av [=TITLE] kan nu visas [.IDPNL_EXEOPTIONS i st”rre storlek]
- Tooltiptext har arbtetats om inkluderar nu ocks†
  System Service Identifier (SSID) hos WLAN partner s† v„l som ”verf”ringhastighet
- DCHP hanteringsbeg„ran har arbetats om, s† ingen DHCP beg„ran utf”rs om den
  senast beg„rda adressen fortfarande „r konfigurerad f”r TCP/IP interface

_*tg„rdat:*_
.ul
- [.IDPNL_INSTALL_WIDGET Installationsscripten]
  instwgt.cmd och instexe.cmd laddar nu REXXUTIL funktionerna korrekt

_*Onlinehj„lp:*_
.ul compact
- [.IDPNL_PROFILE]: modifierat f”r att †terspegla den nya hanteringen av anslutningsprofiler
- [.IDPNL_STATUS]: lade till statussymbol f”r redan aktiv [=TITLE]
- [.IDPNL_INSTALL_WIDGET]: Lade till not om TCP/IP konfiguration anv„ndande [=TITLE]
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: Lade till ny villkorad DHCP konfiguration
- [.IDPNL_EXEOPTIONS]:  Lade till not om ny funktion att visa [=TITLE] i st”rre storlek
- [.IDPNL_HOTSPOT]:  Lade till information om uppt„ckt av publika Wireless LAN

.. ----------------------------------------
.3 Version 1.02
.. ----------------------------------------
.an IDPNL_REVISION_102
.
F”rsta publika utg†van


.. ################
.include trademarks.sve
.. ################

.. =============================================================================
.2 Erk„nnanden
.. =============================================================================
.an IDPNL_CREDITS
.
[=TOPICS]
.su V30

.. ----------------------------------------
.3 Allm„nna erk„nnanden
.. ----------------------------------------
.an IDPNL_CREDITS_GENERAL
.
Erk„nnande g†r till:
.ul
- Jouni Malinen [mailto:jkmaline@cc.hut.fi] f”r skapandet av
.sl
- [http://hostap.epitest.fi WPA Supplicant]
.el
- Jonas Buys f”r produkttestning av [=TITLE]
- Robert Lalla f”r hj„lp med att korrigera ber„kningsschemat
  f”r signalstyrka i procent hos GenMac Driver Interface Module (DIM)
- Hermann Ulrichsk”tter f”r test av GenMac Driver Interface Modulen
  och †tg„rdat en bugg i den, s† v„l som f”rslag till ut”kning av
  onlinehj„lpen
- Thorolf Godawa f”r test av GenMac Driver Interface Modulen och
  buggrapporter

.. ----------------------------------------
.3 Erk„nnanden till ”vers„ttare
.. ----------------------------------------
.an IDPNL_CREDITS_TRANSLATORS
.
F”ljande personer st”der [=TITLE] genom att ”vers„tta k„llorna
till respektive spr†k:

.pl tsize=15 break=none
- *Spr†k*
= *™vers„ttare*
- Tyska
= Christian Langanke [mailto:cla@clanganke.de]
- Svenska
= Bj”rn S”derstr”m [mailto:bjorso@bjorso.com]
.. - Franska
.. = Guillaume Gay [mailto:guillaume.gay@bigfoot.com]
- Italienska
= Gabriele Gamba [mailto:ggamba@tiscali.it]
- Holl„ndska
= Jan van der Heide [mailto:j.van.der.heide@hccnet.nl]

.. =============================================================================
.2 Appendix: Exempelscript
.. =============================================================================
.an IDPNL_APPENDIXSCRIPT
.
[=TOPICS]
.su V30

.. ----------------------------------------
.3 Exempel CMD script
.. ----------------------------------------
.an IDPNL_APPENDIXSCRIPT_CMD
.fo off
.textinclude xwlancmd.cmd
.fo on


.. ----------------------------------------
.3 Exempel REXX script
.. ----------------------------------------
.an IDPNL_APPENDIXSCRIPT_REXX
.fo off
.textinclude xwlanrx.cmd
.fo on

.. =============================================================================
.2 Appendix: Anv„nda sj„lv-definierade statussymboler
.. =============================================================================
.an IDPNL_APPENDIXOWNBITMAPS
.in __dragdrop
.
Anv„ndar-definierade statusbitmappar m†ste finnas i bitmappsfiler i en mapp
d„r dessa filer m†ste f”lja ett visst namnschema. Sedan kan den
mappen [.IDPNL_CHANGEBITMAPS laddas] i [=TITLE].

Det „r inte absolut n”dv„ndigt att erbjuda en bitmappfil f”r alla statussymboler
i en s†dan katalog. I det fallet kommer de symboler som korresponderar till de
saknade filerna inte att modiferas.

Filerna i mappen m†ste inkludera bitmappar i 16x16 och/eller 20x20 pixels,
den bitmapp som anv„nds f”r visning av en symbol best„ms av
.ul compact
- bitmapp(ar) som finns i filen och
- den [.IDPNL_PROPERTIES_PAGEDISPLAY konfigurerade storleken] (16x16 eller 20x20 pixel)

N„r den anv„ndar-erbjudna bitmappsfilen f”r en statussymbol inte inneh†ller n†gon
bitmapp i den konfigurerade storleken, kommer (en av) de existerande bitmapp(arna)
att skalas till konfigurerad storlek. Eftersom den inbyggda Presentation Manager funktionen
anv„nds f”r det, kan det se fult ut, s† det „r troligtvis ett b„ttre alternativ att erbjuda en bitmapp i ”nskad storlek.

Dessutom, m†ste bitmappsfilerna ha f”ljande filnamn f”r att kunna anv„ndas
.
(f”r b„ttre orientering visas standardsymbolerna h„r):
.pl break=none tsize=5
-
.bi wlan-nocard.bmp
= NoCard.bmp
-
.bi wlan-nodriver.bmp
= NoDriver.bmp
-
.bi wlan-disabled.bmp
= Disabled.bmp
-
.bi wlan-ipdisabled.bmp
= IpDisabled.bmp
-
.bi wlan-nonet.bmp
= NotConnected.bmp
-
.bi wlan-searching.bmp
= Searching.bmp
-
.bi wlan-scanning.bmp
= Scanning.bmp
-
.bi wlan-configuring.bmp
= Configuring.bmp
-
.bi wlan-script.bmp
= Scanning.bmp
-
.bi wlan-100.bmp
= Connected100.bmp
-
.bi wlan-80.bmp
= Connected80.bmp
-
.bi wlan-60.bmp
= Connected60.bmp
-
.bi wlan-40.bmp
= Connected40.bmp
-
.bi wlan-20.bmp
= Connected20.bmp
-
.bi wlan-nodataaccess.bmp
= NoDataAccess.bmp

