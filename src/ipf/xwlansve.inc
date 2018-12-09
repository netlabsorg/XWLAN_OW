.. ***************************** Module Header *******************************
..
.. Module Name: xwlansve.inc
..
.. Wireless LAN Monitor help source include file
.. Requires HyperText/2 package to compile
..
.. Copyright (c) WLan Project 2003
..
.. $Id: xwlansve.inc,v 1.65 2009-11-13 12:50:04 cla Exp $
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
Detta Ñr online-hjÑlpen fîr [=TITLE]. Detta program erbjuder fîljande
funktioner:
.ul compact
- monitoring av status hos din Wireless LAN anslutning
- stîd fîr multipla anslutningsprofiler, vilka kan exporteras och importeras
- alternativ konfiguration av TCP/IP interfacet hos Wireless LAN device
- automatisk [.IDPNL_CONFIGURE_PROFILESCAN anslutningscanning] vid start
- stîd fîr WEP [.IDPNL_CONFIGURE_SECURITY kryptering]
- stîd fîr WPA och WPA2 [.IDPNL_CONFIGURE_SECURITY kryptering] anvÑndande
  [http://hostap.epitest.fi WPA Supplicant],
  fîr [.IDPNL_PREREQUISITES GenMac] kompatibla Wireless LAN devicer
- automatisk generering av WEP nycklar
- [.IDPNL_HOTSPOT upptÑckt] av publika Wireless LAN
- exekvering av ett [.IDPNL_CONFIGURE_SCRIPT script] vid (ner)uppkoppling

[=TITLE] Ñr tillgÑnglig bÜde som en XCenter Widget sÜ vÑl som ett fristÜende program.
Om antingen *XWorkplace* eller OEM-versionen *eWorkplace* (finns i *eComStation V1.1*
eller hîgre) Ñr installerad, rekommenderas anvÑndningen av XCenter Widget dÑrfîr att
den ger en bÑttre integration i anvÑndarinterfacet.

[=TOPICS]
.su 1

.. ################
.include copyright.sve
.. ################

.. ----------------------------------------
.2 FîrutsÑttningar
.. ----------------------------------------
.an IDPNL_PREREQUISITES
.
Fîljande fîrutsÑttningar gÑller fîr den aktuella versionen av [=TITLE]
.ul
- *OS/2 Warp 4* eller bÑttre
- *XWorkplace* eller *eWorkplace* (OEM version inkluderad i *eComStation*)
- ISC DHCP client (dhclient.exe) in a directory which is in your PATH statement. Install with 'yum install dhclient' (http://rpm.netlabs.org/release/00/i386/i386/dhclient-3.1-2.oc00.i386.rpm.
  Maybe http://download.smedley.info/Dhcp-client-preview2.zip works too, but is not tested)

Fîljande fîrutsÑttningar gÑller fîr anvÑndning av
[.IDPNL_CONFIGURE_SECURITY WPA- och WPA2 kryptering]
med [http://hostap.epitest.fi WPA Supplicant],
vilket Ñr en del av [=TITLE] paketet:
.ul
- WPA Supplicant 2.0. The included version is from Paul Smedleys package - http://os2ports.smedley.id.au/index.php?page=wpa-supplicant
  wpa__supplicant.exe must reside in the directory where the xwlan **.dim files are installed. Usually
  \xworkplace\plugins\xcenter\xwlan\ respectively in the directory where wlanstat.exe is installed.
- GenMac [=__WPA_GENMAC_MINVERSION_LIT__]
- Runtime Library [=__WPA_REQUIRED_LIBC_VERSION__]
  fîr Innotek GCC compiler [=__WPA_REQUIRED_LIBC_GCCVER__]
.
  Detta bibliotek installeras automatiskt med eComStation
  [=__WPA_REQUIRED_LIBC_ECSINST__] eller bÑttre.
  Fîr OS/2 eller Ñldre versioner av eComStation, installera
  [ftp://ftp.netlabs.org/pub/libc/libc-0.6.5-csd5.zip runtime DLL]
  from Netlabs RPM repository 'yum install libc'
  i en av katalogerna i LIBPATH miljîvariabeln hos config.sys.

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
Paketet kommer med fîljande filer
.pl compact break=none tsize=15 bold
- instwgt.cmd
= installationsprogram fîr XCenter Widget
- instexe.cmd
= installationsprogram fîr den fristÜende exekverbara
- setlang.cmd
= program fîr att [.IDPNL_INSTALL_NLS bestÑmma sprÜk som anvÑnds]
- readme.cmd
= script fîr att starta lÑsningen av hjÑlpfilerna
- file__id.diz
= paketbeskrivningsfilen
- xcenter\**
= subkatalog med program, script och hjÑlpfiler

Gîr unzip av paketet till en tom katalog och
exekvera antingen *instwgt.cmd* eller *instexe.cmd*
fîr att installera [=TITLE] antingen som en eCenter Widget
eller som ett fristÜende program.

Om antingen *XWorkplace* eller OEM-versionen *eWorkplace*
(finns i *eComStation V1.1* eller bÑttre) Ñr installerad,
rekommenderas anvÑndningen av XCenter Widget beroende pÜ
bÑttre integration i anvÑndarinterfacet.

.at fc=red
[=NOTE]
.ul compact
- Det rekommenderas pÜ det bestÑmdaste att inte stÑlla in nÜgra vÑrden hos TCP/IP interfacet
  fîr Wireless LAN devicer inom *TCP/IP konfigurationsprogrammet*, utan
  enbart anvÑnda
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP anteckningboken med egenskaper hos en anslutningsprofil].
.at

.. ----------------------------------------
.3 Nationellt sprÜkstîd
.. ----------------------------------------
.an IDPNL_INSTALL_NLS
.
Det aktuella paketet innehÜller Nationellt sprÜkstîd fîr de
Engelska, Tyska och Svenska sprÜken.

Det sprÜk som vÑljs Ñr i îverenstÑmmelse med sprÜket hos ditt operativsystem.
Om sprÜket hos operativsystemet inte har stîd hos [=TITLE],
anvÑnds Engelska som standardsprÜk.

Om sprÜket hos operativsystemet antingen inte har stîd Ñnnu
hos [=TITLE] eller inte passar dig, kan du stÑlla in sprÜk som anvÑnds
genom att exekvera programmet *setlang.cmd*. Exekvera med
fîljande parametrar:
.pl bold tsize=3
- <ingen parameter>
= visas det sprÜk som anvÑnds
- **
=  sÑtter upp [=TITLE] till att anvÑnda standardsprÜket (engelska)
- #xxx#
= specificerar identifieraren hos det sprÜk som skall anvÑndas.
.
 Giltiga identifierare Ñr: eng deu sve ita nld esp

.. ----------------------------------------
.2 AnvÑndning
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
Detta Ñr statussymbolerna som visas i [=TITLE]
(i enlighet med skÑrmupplîsningen
kan de symboler som visas
skilja sig frÜn de som visas hÑr). Symbolerna kan
[.IDPNL_CHANGEBITMAPS bytas ut] mot anvÑndar-definierade symboler.
.pl break=none tsize=5
-
.bi wlan-nocard.bmp
= inget WLAN kort insatt
-
.bi wlan-nodriver.bmp
= ingen WLAN devicedrivrutin installerad
-
.bi wlan-disabled.bmp
= radio Ñr deaktiverad
-
.bi wlan-ipdisabled.bmp
= TCP/IP interface Ñr deaktiverat
-
.bi wlan-nonet.bmp
= ansluten, men utom rÑckhÜll
-
.bi wlan-searching.bmp
= sîker anslutning med den aktuella anslutningsprofilen
-
.bi wlan-scanning.bmp
= sîker anslutning med den aktuella anslutningsprofilen, vÑxlande
till nÑsta anslutningprofil (inkluderad
i scanningen) efter en anvÑndar-definierad tidsperiod
-
.bi wlan-configuring.bmp
= konfigurerar IP interfacet
.
(detta kan ta lÑngre tid vid anvÑnding av DHCP)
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
= access nekas, beroende pÜ att [=TITLE] redan Ñr aktiv

.. ----------------------------------------
.3 Musaktioner
.. ----------------------------------------
.an IDPNL_MOUSEACTIONS
.
.. ### TODO (remove this comment line after translation)
The [=TITLE] supports the following mouse actions:
.ul
- a click with mouse button two on the widget will
  launch the context menu
- a double-click with mouse button one on the widget
  will execute the action defined
  on the [.IDPNL_PROPERTIES_PAGEMOUSE] page of the
  [.IDPNL_PROPERTIES properties notebook].
- moving the mouse pointer over the widget will show
  a bubble help text, including the current status
  of the widget and selected Wireless LAN device.
  The Wireless LAN device can be selected within the
  [.IDPNL_PROPERTIES_PAGEDEVSELECT] page of the [=TITLE]
  [.IDPNL_PROPERTIES properties notebook]

In addition to that the window of the [.IDPNL_EXEOPTIONS standalone program]
can be moved with mouse button one.
............. previous translated section starts
............. (remove this paragraph after translation)
.. [=TITLE] stîder fîljande musaktioner:
.. .ul
.. - ett klick med musknapp 2 pÜ widgeten kommer
..   att starta kontextmenyn
.. - ett dubbel-klick med musknapp 1 pÜ widgeten
.. - utan nÜgra nedtrycka tangenter kommer att exekvera den aktion som definierats
..   pÜ [.IDPNL_PROPERTIES_PAGEMOUSE] sidan hos
..   [.IDPNL_PROPERTIES anteckningsboken med egenskaper].
.. - Alt-tangenten nedtryckt kommer att starta
..   [.IDPNL_PROPERTIES anteckningsboken med egenskaper].
.. - Shift-tangenten nedtryckt kommer att starta
..   [.IDPNL_PROFILE profildialogen]
.. - Ctrl-tangenten nedtryckt kommer att starta
..   [.IDPNL_HOTSPOT_SCAN scanningsdialogen]. Den hÑr dialogen Ñr
..   inte tillgÑnglig fîr GenPrism typen av drivrutiner.
.. - flytta muspekaren îver widgeten kommer att visa bubbelhjÑlptext,
..   inkluderande den aktuella statusen hos hos widgeten
..   och det valda Wireless LAN devicet.
..   Wireless LAN devicet kan vÑljas med sidan
..   [.IDPNL_PROPERTIES_PAGEDEVSELECT] i [=TITLE]
..   [.IDPNL_PROPERTIES anteckningboken med egenskaper]
..
.. Som tillÑgg till det kan fînstret hos det [.IDPNL_EXEOPTIONS fristÜende programmet]
.. flyttas med musknapp 1.
............. previous translated section ends

.. ----------------------------------------
.3 Monitor egenskaper
.. ----------------------------------------
.an IDPNL_PROPERTIES
.res 100
.
Anteckningsboken med egenskaper hos [=TITLE]
innehÜller fîljande sidor:
.su 1 H50

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGERADIO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGERADIO
.res 99
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer radioinstÑllningarna:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_RADIOSTARTUP]
= vÑljer den aktion som skall tas vid programstart
.. ------------------
.pl [=PARMLIST_PARMS]
  - [=IDT_IDSTR_RADIOPROFILE]
  = vÑlj detta alternativ fîr att lÜta [=TITLE] aktivera radio endast om den
    var aktiv under senaste avstÑngningen hos programmet. En mîjlig deaktivering
    genom alternativet *[=IDT_IDCHB_RADIOSHUTDOWN]* ignoreras av detta.
  - [=IDT_IDSTR_RADIOON]
  = vÑlj det hÑr alternativet fîr att alltid lÜta [=TITLE] aktivera
    radio under start av programmet
  - [=IDT_IDSTR_RADIOOFF]
  = vÑlj detta alternativ fîr att alltid lÜta [=TITLE] deaktivera radio
    under start av programmet
.el
.. ------------------
- [=IDT_IDCHB_RADIOSHUTDOWN]
= vÑlj detta alternativ fîr att deaktivera radio vid programavslutning
.. ------------------
- [=IDT_IDCHB_RADIOSTOP]
= vÑlj detta alternativ fîr att deaktivera radio om anslutningen upphîr
  eller inte kan uppnÜs vid programstart
.. ------------------
- [=IDT_IDTXT_RADIOSTOPWAIT]
= den hÑr egenskapen bestÑmmer den tid i minuter som skall vÑntas ut vid
  utebliven anslutning, innan radion skall deaktiveras

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGESCAN]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGESCAN
.res 101
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer fîljande anslutningsegenskaper fîr alla
anslutningsprofiler:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_SCANONSTARTUP]
= vÑlj detta alternativ, om du vill att [=TITLE] skall scanna
  anslutningprofilerna efter en anslutning vid start
- [=IDT_IDCHB_SCANONREINSERT]
= vÑlj detta alternativ, om du vill att [=TITLE] skall scanna
  anslutningsprofilerna efter en fungerande anslutning, nÑr du (Üter)ansluter
  ett Wireless LAN device till ditt system.
  Den hÑr instÑllningen Ñr endast meningsfull med flyttbara Wireless LAN
  devicer som PCMCIA kort eller USB devicer.
- [=IDT_IDTXT_SCANINTERVAL]
= den hÑr instÑllningen bestÑmmer antalet sekunder som
  [.IDPNL_CONFIGURE_PROFILESCAN anslutningsscanningen] skall vÑnta
  pÜ att en anslutning etableras, innan nÑsta
anslutningsprofil vÑljs
- [=IDT_IDTXT_SCANRETRIES]
= den hÑr instÑllningen bestÑmmer antalet omfîrsîk vid scanning efter anslutningar.
  Vid varje fîrsîk, kommer [=TITLE] att testa varje profil som har attributet
  *[=IDT_IDCHB_INCLUDEINSCAN]* markerad.

.at fc=red
[=NOTE]
.ul compact
- Fîr att kunna anvÑnda scanningsfunktioner, inom Ütminstone en profil
  mÜste attributet *[=IDT_IDCHB_INCLUDEINSCAN]* vara instÑllt.
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDEVSELECT]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDEVSELECT
.res 102
.
Den hÑr sidan hos [=TITLE] anteckningsboken med
egenskaper bestÑmmer device som skall
anvÑndas och visar drivrutinsversion
 sÜ vÑl som mîjligheter hos drivrutinen:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_DRVSELECT]
= vÑljer bland de installerade devicedrivrutiner som hanterar
  Wireless LAN devicer i systemet

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGETCPIP] 1/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGETCPIP
.res 103
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer egenskaperna fîr konfiguration av TCP/IP interfacet
hos Wireless LAN device:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_TRIGGERWAN]
= vÑlj detta alternativ [=TITLE], fîr att efter en wireless anslutning,
  omedelbart etablera en uppkoppling îver en WAN port (Internet)
  bakom en Wireless LAN router. Detta utfîrs genom att skicka en DNS begÑran.
.
  DÑrmed kan en uppringd/DSL uppkoppling etableras, vilken annars inte
  kunde etableras fîre en fîrsta TCP/IP begÑran kom frÜn klientsidan.
  Detta rekommenderas endast om en uppringd/DSL uppkoppling bakom
  Wireless LAN routern inte orsakar onîdiga kostnader, beroende pÜ att
  anslutning omedelbart krÑvs eller debiteras med flatrate.
- [=IDT_IDCHB_EXECSETUP]
= vÑlj detta alternativ fîr att exekvera delar av *TCP/IP LAN konfiguration*
  (setup.cmd), nÑr en Wireless LAN anslutning kopplas ner.
.
  Detta kommer att ÜterstÑlla konfigurationen av TCP/IP interfacen och
  vÑgvalen till den status de hade efter systemstart och Ñr speciellt vÑrdefullt vid
  [.IDPNL_CONFIGURE_SWITCH vÑxling mellan wireless och kabelanslutning].
.
.
  Eftersom LAN konfigurationscriptet normalt raderar standardvÑgval, kan
  detta krÑva omkonfiguration av TCP/IP interfacet vid Üteranslutning, Ñven
  om nerkopplingen endast orsakades av att radion stÑngdes av (normalt brukar
  detta endast temporÑrt deaktivera TCP/IP interfacet och dÑrmed inte krÑva
  nÜgon omkonfiguration).
..
- [=IDT_IDTXT_CONFLRESOLVE]
= vÑlj vad som skall gîras, nÑr en TCP/P adressomrÜdeskonflikt uppstÜr
  mellan Wireless och ett annat interface
.ul compact
  - [=IDT_IDSTR_CONFLRESOLVE_PROMPT]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPWLAN]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]
  - [=IDT_IDSTR_CONFLRESOLVE_AUTO]
.el
..
- [=IDT_IDCHB_GATEWAYNAME]
= vÑlj det hÑr alternativet fîr att fÜ TCP/IP adressen hos Wireless LAN routern
  tillagd i %ETC%\hosts filen, nÑr en anslutning Ñr etablerad.
- [=IDT_IDTXT_GATEWAYNAME]
= ange namnet som anvÑnds fîr att lÑgga till TCP/IP adressen hos Wireless
  LAN routern till %ETC%\hosts filen
  apre il menu contestuale
- [=IDT_IDCHB_SETLLAADDRESS]
= vÑlj det hÑr alternativet fîr att stÑlla in LLA adress (169.254/16) fîr TCP/IP
  interfacet hos det trÜdlîsa nÑtverksinterfacet, nÑr en Wireless LAN anslutning
  kopplas ner.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGETCPIP2] 2/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGETCPIP2
.res 1031
.
.. ### TODO (remove this comment line after translation)
This page of the [=TITLE] properties notebook
determines the properties for the configuration
of the DHCP client:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_DHCPCONFIGURE]
= select this option to let the [=TITLE] configure the DHCP
  client. This rewrites the
  [.IDPNL_CONFIGURE_DHCP DHCP Client configuration file]
  before every DHCP lease request
- [=IDT_IDCHB_DHCPRESETCLIENTDB]
= select this option to reset the DHCP Client database before
  putting a DHCP lease request. In some cases this helps
  preventing from problems when a DHCP lease cannot be refreshed,
  and only a new request works
- [=IDT_IDCHB_DHCPLOG]
= select this option to let the DHCP client create a logfile. Usually you should set this option to
  let run the DHCP client in the background (detached). If you prefere to see messages from DHCP client
  in a sperate window instead creating a logfile, leave this option unchecked.
- [=IDT_IDTXT_DHCPLOGFILE]
= select this option to determine the logfile
- [=IDT_IDCHB_DHCPRESETLOG]
= select this option to reset the logfile before putting a new
  DHCP lease request
.an IDT_IDCHB_DHCLIENTBEEP
- [=IDT_IDCHB_DHCLIENTBEEP]
= select this option to get a beep when the connection is established
  and to activate audible feedback from DHCP client
.an IDT_IDCHB_DHIFOVERRIDE
- [=IDT_IDCHB_DHIFOVERRIDE]
= select this option to override the interface number dhclient should use. This maybe necessary when GENMAC returns a wrong number.
  For some configurations with Injoy Firewall and VirtualPC switch driver this GENMAC bug was observed. This option can work around this bug.
.an IDT_IDTXT_DHIFOVERRIDENR
- [=IDT_IDTXT_DHIFOVERRIDENR]
= select this option to override the interface number dhclient should use. This maybe necessary when GENMAC returns a wrong number.
  For some configurations with Injoy Firewall and VirtualPC switch driver this GENMAC bug was observed. This option can work around this bug.


.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEWPASUPP]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEWPASUPP
.res 104
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer egenskaperna fîr WPA Supplicant.
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_WPASHOW]
= vÑlj det hÑr alternativet fîr att lÜta [=TITLE] starta
  eller gîra en fîr nÑrvarande dold WPA Supplicant synlig
- [=IDT_IDTXT_WPADEBLEVEL]
= vÑlj utnivÜ fîr debugging av WPA Supplicant
.ul compact
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_MSGDUMP]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_DEBUG]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_INFO]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_WARNING]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_ERROR]
.el
- [=IDT_IDCHB_WPACONF]
= ATTENTION: Experimental Option. Only for participants of [=TITLE] future concept studie. WPA supplicant uses a config file instead options
from connection profiles.

Use this option only when you exactly know how WPA supplicant works together with [=TITLE].

Settings needed from config file are mainly used in large company networks. They overwrite settings from the connection profile so
use with care. Create a new profile with WPA or WPA security enabled to use this setting.

Using a  config file is another way to set parameters for connection profiles. If and how this method is implemented in future [=TITLE]
versions is not defined yet.

You can activate this option by setting the environment variable XWLAN__TECHNOLOGIE__PREVIEW.


.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGESCRIPT]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGESCRIPT
.res 105
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer scriptingegenskaperna fîr widgeten/fînstret
hos [=TITLE]:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_ENABLESCRIPTS]
= vÑlj detta alternativ fîr att lÜta [=TITLE] exekvera ett
  [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] eller
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX] typ av script vid anslutnings
  och nerkopplingshÑndelser (efter konfiguration eller avlÑgsnande av
  konfiguration hos TCP/IP interface). Scriptet mÜste
  namnges [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.cmd].
- [=IDT_IDTXT_SCRIPTPATH]
= specificera sîkvÑg hos [.IDPNL_CONFIGURE_SCRIPT_FILES script, inmatning och loggfil(er)].
  Existensen hos den specificerade sîkvÑgen kontrolleras inte, men den mÜste existera.
- [=IDT_IDPBS_BROWSE]
= tillÜter val av scriptkatalog
- [=IDT_IDPBS_OPEN]
= îppnar scriptkatalogen
- [=IDT_IDCHB_WAITFORSCRIPTS]
= vÑlj detta alternativ fîr att lÜta [=TITLE] exekvera scriptet, vÑnta pÜ att det
  skall avslutas. Det rekommenderas pÜ det varmaste att inte avmarkera detta
  alternativ annat Ñn under vÑldigt [.IDPNL_CONFIGURE_SCRIPT_ASYNC specifika omstÑndigheter].
- [=IDT_IDPBS_EDITSCRIPT]
=  laddar scriptfilen i Systemredigeraren.
.
  Om scriptfilen inte existerar, Ñr den hÑr tryckknappen deaktiverad.
- [=IDT_IDPBS_VIEWLOG]
= laddar loggfilen i Systemredigeraren.
.
  Om loggfilen inte existerar, Ñr den hÑr tryckknappen deaktiverad.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEMOUSE]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEMOUSE
.res 106
.
.. ### TODO (remove this comment line after translation)
This page of the [=TITLE] properties notebook
determines the action for the following mouse events:mouse actions for the widget:
.ul compact
- *[=IDT_IDTXT_MB1DBLCLICK]*
- *[=IDT_IDTXT_SMB1DBLCLICK]*
- *[=IDT_IDTXT_CMB1DBLCLICK]*
- *[=IDT_IDTXT_AMB1DBLCLICK]*

The following actions can be selected:
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MB1DBL_NEXTPRFSCAN]
= this lets the widget either
.ul compact
  - switch to the next connection profile, if a connection is active  or
  - activate the [.IDPNL_CONFIGURE_PROFILESCAN connection scan], if for the current
    profile a connection could not yet be established
.el
- [=IDT_IDSTR_MB1DBL_NEXTPRF]
= switch to the next connection profile.
- [=IDT_IDSTR_MB1DBL_ENABLERADIO]
= enable or disable the radio
- [=IDT_IDSTR_MB1DBL_DISABLETCPIP]
= disable or enable the TCP/IP interface
...
..  This is useful when you want to switch between the wireless and
..  a cabled network interface.
- [=IDT_IDSTR_MB1DBL_DLGPROPERTIES]
= launch the [.IDPNL_PROPERTIES properties notebook]
- [=IDT_IDSTR_MB1DBL_DLGHOTSPOTSCAN]
= launch the [.IDPNL_HOTSPOT_SCAN scan dialog]. This dialog is
  not available for GenPrism style drivers.
- [=IDT_IDSTR_MB1DBL_DLGEDITPROFILE]
= launch the [.IDPNL_PROFILE profile dialog]
.el
.at fc=red
[=NOTE]
.ul compact
- If radio is disabled, no connection profile switch or connection scan
  can be initiated with the mouse. An error beep is generated instead.
.at fc

............. previous translated section starts
............. (remove this paragraph after translation)
.. Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
.. bestÑmmer musaktioner fîr widgeten:
.. .pl [=PARMLIST_PARMS]
.. - [=IDT_IDTXT_MB1DBLCLICK]
.. = vÑlj vilken aktion som skall tas, om widgeten dubbel-klickas
..   med musknapp 1:
.. .. -----------------
.. .pl [=PARMLIST_PARMS]
.. - [=IDT_IDSTR_MB1DBL_NEXTPRFSCAN]
.. = detta lÜter widgeten antingen
.. .ul compact
..  - vÑxla till nÑsta anslutningsprofil, om en anslutning Ñr aktiv eller
..  - aktivera [.IDPNL_CONFIGURE_PROFILESCAN anslutningsscanning], om den aktuella
..    profilen inte kunde anslutas
.. .el
.. - [=IDT_IDSTR_MB1DBL_NEXTPRF]
.. = vÑxlar till nÑsta anslutningsprofil.
.. - [=IDT_IDSTR_MB1DBL_ENABLERADIO]
.. = aktiverar eller deaktiverar radion
.. - [=IDT_IDSTR_MB1DBL_DISABLETCPIP]
.. = aktiverar eller deaktiverar TCP/IP interface
.. ...
.. ..  Detta Ñr anvÑndbart nÑr du vill vÑxla mellan wireless och ett
.. ..  kabel nÑtverksinterface.
.. .el
.. .. -----------------
..
.. .at fc=red
.. [=NOTE]
.. .ul compact
.. - Om radion Ñr deaktiverad, kan ingen vÑxling av anslutningsprofil eller anslutningsscanning initieras med musen. Ett pip fîr att markera ett fel
..   kommer att genereras istÑllet.
.. .at fc
..
...... to be taken from  panel IDPNL_MOUSEACTIONS:
..
.. - Alt-tangenten nedtryckt kommer att starta
..   [.IDPNL_PROPERTIES anteckningsboken med egenskaper].
.. - Shift-tangenten nedtryckt kommer att starta
..   [.IDPNL_PROFILE profildialogen]
.. - Ctrl-tangenten nedtryckt kommer att starta
..   [.IDPNL_HOTSPOT_SCAN scanningsdialogen]. Den hÑr dialogen Ñr
..   inte tillgÑnglig fîr GenPrism typen av drivrutiner.
..
............. previous translated section ends

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEERROR]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEERROR
.res 107
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer hur anvÑndaren skall underÑttas vid fel:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_BEEPPROFILEERR]
= vÑlj detta alternativ fîr att lÜta [=TITLE]
  generera ett felpip, om en vald anslutningsprofil
  inte kan aktiveras.
- [=IDT_IDCHB_BEEPCONFIGERR]
= vÑlj detta alternativ fîr att lÜta [=TITLE]
  generera ett felpip, om TCP/IP konfiguration Ñr vald
  fîr den aktuella anslutningsprofilen och
konfigurationen inte lyckades.
- [=IDT_IDCHB_BEEPRANGE]
= vÑlj detta alternativ fîr att lÜta [=TITLE]
  generera ett felpip nÑr man Ñr utom rÑckhÜll eller kommer inom rÑckhÜll igen.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDISPLAY] 1/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDISPLAY
.res 108
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer visningsegenskaperna hos widgeten:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_BITMAPSIZE]
= bestÑmmer storleken pÜ statussymbolerna.
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_DISPLAY_DEFAULT_16] eller
.
  *[=IDT_IDSTR_DISPLAY_DEFAULT_20]*
= lÜter statussymboler bli i storlek av mini-ikoner. Detta bestÑms
  av skÑrmupplîsningen och storleken hos standardfonten. Med vissa
  video-drivrutiner kan storleken hos standardfonten (och med den
  storleken pÜ ikonerna och mini-ikonerna) Ñndras genom att vÑxla
  mellan smÜ och stora fonter.
- [=IDT_IDSTR_DISPLAY_FORCE_16]
= forcerar storleken pÜ statussymbolerna till 16 pixel
- [=IDT_IDSTR_DISPLAY_FORCE_20]
= forcerar storleken pÜ statussymbolerna till 20 pixel
.el
.. -----------------
- [=IDT_IDTXT_BITMAPROTATION]
= bestÑmmer rotationen hos statussymbolerna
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
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
bestÑmmer de statussymboler som skall anvÑndas av widgeten.

Inom den hÑr dialogen kan
.ul
- nya statussymboler laddas genom att trycka knappen *[=IDT_IDPBS_LOADSET]*.
  Fîr att gîra detta i den fîljande dialogen mÜste en mapp vÑljas,
  innehÜllande [.IDPNL_APPENDIXOWNBITMAPS respektive bitmappsfiler].
..
- alla statussymboler kan ÜterstÑllas till sin standardvisning genom att
  trycka knappen *[=IDT_IDPBS_DEFAULT]*.

[=NOTE]
.ul compact
- en mapp med status bitmappsfiler kan ocksÜ laddas genom att
  [.IDPNL_CHANGEBITMAPS dra] den ovanpÜ [=TITLE] fînstret

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEINFO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEINFO
.res 110
.
Den hÑr sidan hos [=TITLE] anteckningsboken med egenskaper
visar programinformation.

.. ----------------------------------------
.3 [=IDT_IDDLG_SELECTPRF]
.. ----------------------------------------
.an IDPNL_PROFILE
.res 200
.
Den hÑr dialogen tillÜter dig att underhÜlla de tillgÑngliga profilerna.

Tryck en av tryckknapparna fîr att utfîra respektive aktion:
.pl compact break=none tsize=15
.
- *[=IDT_IDPBS_SELECTPROFILE]*
= aktivera den valda profilen.
  Om den valda profilen redan Ñr aktiv, Ñr den hÑr tryckknappen avaktiverad.
.
- *[=IDT_IDPBS_CREATEPROFILE]*
= skapa en ny profil
.
- *[=IDT_IDPBS_COPYPROFILE]*
= skapa en ny profil frÜn den valda
.
- *[=IDT_IDPBS_EDITPROFILE]*
= redigera den valda profilen
.
- *[=IDT_IDPBS_DELETEPROFILE]*
= radera den valda profilen.
  Om den valda profilen Ñr aktiv, Ñr den hÑr tryckknappen avaktiverad.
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
Anteckningsboken med egenskaper fîr en anslutningsprofil
hos [=TITLE] innehÜller fîljande sidor:
.su H50 1

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION] 1/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION
.res 301
.
Den hÑr sidan i anteckningsboken med egenskaper fîr en
anslutningsprofil hos [=TITLE]
bestÑmmer fîljande anslutningsegenskaper:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_NAMECAPTION]
= den hÑr egenskapen bestÑmmer namnet pÜ profilen
- [=IDT_IDTXT_MODECAPTION]
= den hÑr egenskapen bestÑmmer anslutningstyp, i vilken
  ett Wireless LAN device skall ansluta till en partner:
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_STATIONMODE_BSS]
= detta lÑge lÜter ditt Wireless LAN device ansluta till
  andra devicer implementerande ett grundlÑggande eller utîkat serviceset. Det Ñr fîr det mesta en sÜ kallad accesspunkt,
  erbjudande en gateway till ett konventionellt LAN baserat pÜ
  kablar (t.ex. en publik accesspunkt/hotspot).
- [=IDT_IDSTR_STATIONMODE_ADHOC]
= detta lÑge lÜter ditt Wireless LAN device ansluta andra Wireless
  LAN klienter, byggande ett mobilt Wireless LAN.
.el
.. -----------------
- [=IDT_IDTXT_SSIDCAPTION]
= specificera namnet hos Wireless LAN. Detta lÜter Wireless LAN devicet etablera
  anslutning endast till partners som anvÑnder samma nÑtverksnamn.
.
  Om du inte specificerar ett nÑtverksnamn, kommer Wireless LAN devicet att ansluta till nÜgot
  som helst system som matchar anslutningstypen (antingen BSS/ESS eller ADHOC).
- [=IDT_IDCHB_CREATEIBSS]
= alternativet Ñr anvÑndbart om devicet kîrs i *peer-lÑge* och ingen redan har
  etablerat ett Wireless Peer LAN matchande den hÑr anslutningsprofilen. Att
  vÑlja det hÑr alternativet kommer att lÜta Wireless LAN devicet hos det
  hÑr systemet etablera det, direkt nÑr anslutningsprofilen har aktiverats.
.
  Det hÑr alternativet ignoreras fîr devicer som stîds av GenMac drivrutinen,
  eftersom Windows drivrutiner alltid skapar ett peer-nÑtverk om inget existerar.
- [=IDT_IDCHB_INCLUDEINSCAN]
= vÑlj detta alternativ, om du vill att den hÑr anslutningsprofilen
  skall inkluderas i [.IDPNL_CONFIGURE_PROFILESCAN anslutningsscanningen]

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION2] 2/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION2
.res 302
.
Den hÑr sidan i anteckningsboken med egenskaper fîr
en anslutningprofil hos [=TITLE]
bestÑmmer fîljande anslutningsegenskaper:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_SELNETWORK]
= bestÑmmer nÑtverkstyp
.ul compact
  - [=IDT_IDSTR_NETWORK_ANY]
  - [=IDT_IDSTR_NETWORK_80211B_11MBIT]
  - [=IDT_IDSTR_NETWORK_80211G_54MBIT]
  - [=IDT_IDSTR_NETWORK_80211A_54MBIT]
.el
.
.at fc=red
  Den hÑr egenskapen Ñr fîr nÑrvarande
  experimentell och dÑrfîr deaktiverad
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGESECURITY]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGESECURITY
.res 303
.
Den hÑr sidan i anteckningsboken med egenskaper fîr en
anslutningsprofil hos [=TITLE] bestÑmmer
sÑkerhetsegenskaperna:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WEPCAPTION]
  den hÑr egenskapen bestÑmmer krypteringssÑtt, i vilket
  Wireless LAN devicet skall ansluta till en partner. Protokollen i
  listan Ñr ordnade frÜn det minst till det mest sÑkra.
.
  Partnern, antingen en accesspunkt eller ett annat Wireless LAN device i
  en annan dator, mÜste anvÑnda samma instÑllning. Det rekommenderas att
  [.IDPNL_CONFIGURE_SECURITY anvÑnda WPA eller WPA2 kryptering] nÑr det Ñr mîjligt.
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_WEPMODE_DISABLED]
= detta deaktiverar kryptering. AnvÑnd inte den hÑr instÑllningen fîr privata
  Wireless LAN, annars kan ditt system missbrukas och dina privata data kan nÜs
  frÜn utsidan. Att inte anvÑnda kryptering Ñr vettigt enbart nÑr ditt system tar del
  i ett [.IDPNL_CONFIGURE_SECURITY publikt Wireless LAN].
.
- [=IDT_IDSTR_WEPMODE_WEP64]
= lÜter ditt device kryptera alla data med en 64 bitars WEP-nyckel.
.
VÑlj detta
  alternativ fîr privata Wireless LAN endast om ingen annan bÑttre krypteringsstandard finns tillgÑnglig
  fîr alla noder som tar del i detta LAN, eftersom den hÑr nivÜn kan knÑckas betydligt enklare Ñn en starkare.
  I vilket fall sÜ erbjuder den hÑr krypteringsnivÜn vid alla tillfÑllen en bÑttre sÑkerhet Ñn att inte alls anvÑnda kryptering. Fîr mer detaljer
  lÑs sektionen [.IDPNL_CONFIGURE_SECURITY].
- [=IDT_IDSTR_WEPMODE_WEP128]
= lÜter ditt device kryptera alla data med en 128 bitars WEP-nyckel.
.
  VÑlj detta alternativ fîr alla privata Wireless LAN, om mîjligt, fîr att kunna fîrhindra attacker och missbruk av ditt
  system eller data. Fîr mer detaljer lÑs sektionen [.IDPNL_CONFIGURE_SECURITY].
.
.
  *WEP kryptering* konfigureras med fîljande instÑllning:
.. ---------
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_TXKEYCAPTION]
= den hÑr egenskapen bestÑmmer nyckel som skall anvÑndas fîr kryptering av data som îverfîrs
  av ditt Wireless LAN device. Din partner mÜste ha samma nyckel konfigurerad i nÜgon av de
  fyra nyckelslotsen fîr att kunna dekryptera dina data. Om din partner har samma fyra nycklar
  konfigurerade som ditt device, kan du vÑlja vilken nyckel som helst fîr îverfîringar.
- ##1 till ##4
= WEP-nycklar antingen specificerade som
.ul compact
  - tecken och siffror eller
  - ett hexadecimalt vÑrde (vÑrdet mÜste inledas med en *0* tag)
.el
.el
  Fîr att [.IDPNL_KEYGEN skapa WEP-nycklar fîr kryptering automatiskt], tryck tryckknappen
  *[=IDT_IDPBS_GENERATE]*. Detta besparar dig att behîva trassla manuellt med lÜnga hexadicimala vÑrden.
.el
.
- [=IDT_IDSTR_WEPMODE_WPA_PSK]
.. = detta lÜter ett [.IDPNL_PREREQUISITES GenMac] kompatibelt Wireless LAN device
  kryptera allt data med WPA, anvÑndande RC4 stream cipher.
  Den tilldelade nyckeln anvÑnds fîr att berÑkna en masternyckel. Detta anvÑnds av TKIP protokollet
  fîr att skapa arbetande nycklar, vilka Ñndras efter en given tidsmÑngd.
.
  VÑlj detta alternativ fîr alla Wireless LAN, om ingen WPA2 kryptering Ñr tillgÑnglig.
  Fîr mer detaljer lÑs sektionen [.IDPNL_CONFIGURE_SECURITY].
- [=IDT_IDSTR_WEPMODE_WPA2_PSK]
.. = detta lÜter ett [.IDPNL_PREREQUISITES GenMac] kompatibelt Wireless LAN device
  kryptera alla data med WPA2, anvÑndande det sÑkrare AES block cipher.
  Den tilldelade nyckeln anvÑnds fîr att berÑkna en masternyckel. Detta anvÑnds av CCMP protokollet
  fîr att skapa arbetande nycklar, vilka Ñndras efter en given tidsmÑngd.
  VÑlj detta alternativ fîr alla privata Wireless LAN, dÑr WPA2 Ñr tillgÑngligt, eftersom det Ñr
  sÑkraste protokollet. Fîr mera detaljer lÑs sektionen [.IDPNL_CONFIGURE_SECURITY].
.el
.
.. ---------
  Fîr *WPA kryptering*, Ñr fîljande kontroller tillgÑngliga:
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WPAPSK]
= den hÑr egenskapen bestÑmmer den tilldelade nyckeln. Den kan ha en lÑngd av 8 till 63
  tecken.

.. ----------------------------------------
.5 Skapa WEP nycklar
.. ----------------------------------------
.an IDPNL_KEYGEN
.res 400
.
Den hÑr dialogen tillÜter dig att skapa WEP-nycklar fîr
[.IDPNL_PROFILEPROPERTIES_PAGESECURITY sÑkerhetsegenskaperna]
automatiskt och som krÑvs fîr kryptering av data sÑnt inom
Wireless LAN:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_KEYGENTYPE]
= vÑlj algoritm att anvÑndas fîr skapandet av WEP nycklar
- [=IDT_IDTXT_PASSPHRASE]
= Ange en strÑng av valfri lÑngd

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGETCPIP]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGETCPIP
.res 304
.
Den hÑr sidan i anteckningsboken med egenskaper fîr en
anslutningsprofil hos [=TITLE] bestÑmmer
TCP/IP konfigurationens egenskaper:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_CONFIGTYPE_NONE]
= vÑlj detta alternativ fîr att [=TITLE] inte skall
  konfigurera TCP/IP interfacet hos ditt Wireless LAN device.
- [=IDT_IDSTR_CONFIGTYPE_DHCP]
= vÑlj detta alternativ fîr att lÜta [=TITLE] konfigurera
  TCP/IP interfacet hos ditt Wireless LAN device automatiskt
  med DHCP. Fîr
  att klara det mÜste en DHCP server finnas tillgÑnglig via Wireless LAN.
.
  Om TCP/IP interfacet redan har samma adress som efter den senast
  lyckade DHCP konfigurationen, kommer detta konfigurationsteg att
  hoppas îver. DHCP konfiguration kan forceras genom att exekvera *ifconfig #lanx# down*
  i en kommandosession fîr respektive TCP/IP interface innan val av den
  anslutningsprofil som satts till DHCP konfiguration.
.
.
.. ### TODO (remove this comment line after translation)
  Select the following options in order to configure the respective
  [.IDPNL_CONFIGURE_DHCP_OPTIONS DHCP options]:
.. ---------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_OPTIONDNS]
= select to request selected DNS related values from the DHCP server.
  If this option is deselected, the returned DNS values are ignored.
- [=IDT_IDCHB_OPTIONSTATICROUTES]
= select to request the static routes provided by the DHCP server
  If this option is deselected, any returned static route will be ignored.
- [=IDT_IDCHB_OPTIONHOSTNAME]
= select to provide the DHCP server with the hostname of your system.
.el
.. ---------------
- [=IDT_IDSTR_CONFIGTYPE_MANUALLY]
= vÑlj detta alternativ fîr att bestÑmma TCP/IP adress och nÑtverksmask
  fîr TCP/IP interfacet hos ditt Wireless LAN device manuellt.
.. ---------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_TCPIPADDRESS]
= specificerar adress fîr TCP/IP interfacet hos ditt Wireless LAN device,
  om konfigurerat manuellt.
- [=IDT_IDTXT_NETMASK]
= specificerar nÑtverksmask fîr TCP/IP interface hos ditt Wireless LAN device, om
  konfigurerat manuellt. Om inget vÑrde Ñr specificerat, anvÑnds
  standardnÑtmask
  fîr den specificerade TCP/IP adressen.
- [=IDT_IDPBS_CONFIGMORETCPIP]
= tillÜter [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]
.el
.. ---------------

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGEAUTOSTART]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGEAUTOSTART
.res 305
.
.. ### TODO (remove these comment lines after translation)
.. ### NOTE see panel IDPNL_HOTSPOT for your naming of the "standard web browser"
This page of the properties notebook for a
connection profile of the [=TITLE]
determines the Autostart properties:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_LAUNCHBROWSER]
= select this option to let the [=TITLE] automatically
  start the standard web browser configured
  for your system.

.. ----------------------------------------
.5 Konfiguration av fler TCP/IP alternativ
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP
.res 401
.
Den hÑr dialogen mîjliggîr fler alternativ fîr TCP/IP
konfiguration hos en anslutningsprofil:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_GATEWAY]
= specificerar TCP/IP adress hos standard gateway
.
  Om ingen standard gateway-adress Ñr specificerad, kommer ett
  existerande standardvÑgval inte att raderas.
- [=IDT_IDCHB_CONFIGDNS]
= vÑlj det hÑr alternativet fîr att lÜta [=TITLE] konfigurera
  Domain Name Service fîr Wireless LAN.
- [=IDT_IDTXT_DOMAIN]
= specificerar namnet pÜ TCP/IP domÑn hos Wireless LAN.
- [=IDT_IDTXT_DNS]
= specificerar TCP/IP adress fîr Domain Name Server.
- [=IDT_IDTXT_MTU]
= bestÑmmer storleken hos Maximum Transmission Unit (MTU)
.. ------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MTUTYPE_ETHERNETMAX]
= vÑlj detta alternativ fîr att stÑlla in MTU till standardvÑrdet 1500 bytes fîr Ethernet nÑtverk
- [=IDT_IDSTR_MTUTYPE_DSL]
= vÑlj detta alternativ fîr att stÑlla in MTU till det optimerade vÑrdet 1492 bytes fîr
  nÑtverksprotokollet *PPP over Ethernet*, vilket anvÑnds fîr DSL anslutningar
- [=IDT_IDSTR_MTUTYPE_USERDEFINED]
= vÑlj detta alternativ fîr att stÑlla in ett anvÑndar-definierat vÑrde fîr MTU i omrÜdet 128 till 1500 bytes
.. ------------

.. ----------------------------------------
.3 UpptÑcka publika Wireless LAN
.. ----------------------------------------
.an IDPNL_HOTSPOT
.res 150
.
Fîr att kunna upptÑcka en publik Wireless LAN accesspunkt (hotspot),
vÑlj menyposten *[=IDT_IDMEN_HOTSPOT]*.

Beroende pÜ typ av devicedrivrutin (antingen GenPrism eller GenMac)
som hanterar ditt aktuellt valda Wireless LAN device, innehÜller
den hÑr menyn antingen en eller bÜda av fîljande menyposter:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_HOTSPOT_SCAN]
= GenMac drivrutinen stîder scanning efter alla hotspots inom rÑckhÜll. [=TITLE]
  startar en [.IDPNL_HOTSPOT_SCAN dialog], vilken visar alla publika
  (och alternativt ocksÜ alla privata) wireless nÑtverk inom rÑckhÜll och
  tillÜter anslutning till nÜgon publik accesspunkt/hotspot inom rÑckhÜll.
  Denna menypost Ñr inte tillgÑnglig fîr drivrutiner av GenPrism typ.
- [=IDT_IDMEN_HOTSPOT_CONNECT]
= GenPrism drivrutinen och vissa andra drivrutiner som Ñr kompatibla
  med den erbjuder ingen funktion att scanna efter hotspots, utan enbart
  fîr att ansluta till nÜgot publikt Wireless LAN inom rÑckhÜll.
.
  Om fler Ñn en hotspot finns inom rÑckhÜll, kan du inte pÜverka vilken
  hotspot en anslutning byggs upp emot. Det beror pÜ Wireless LAN devicet
  vilken hotspot som anvÑnds (antingen starkaste signalen eller pÜ vilken
  kanal som sÑnder). Denna menypost Ñr tillgÑnglig fîr bÜda drivrutinstyperna.

Fîr att komma underfund med vilket publikt Wireless LAN som du fîr nÑrvarande Ñr ansluten mot med den profilen, flytta musen îver
[=TITLE]. *SSID* hos det Wireless LAN som Ñr anslutet visas pÜ
den tredje raden i tooltipstexten.

Om [=TITLE] etablerar en anslutning till en publik accesspunkt/hotspot, kan
en ny [.IDPNL_HOTSPOT_NEWPROFILE anslutningsprofil skapas] frÜn denna anslutning
genom att vÑlja menyposten
*[=IDT_IDMEN_HOTSPOT]* - *[=IDT_IDMEN_HOTSPOT_COPYPRF]*.

Fîr att fîrenkla îppningen av en Web-browser som eventuellt behîvs
fîr registrering hos en publik accesspunkt/hotspot som Ñr avgiftsbelagd,
innehÜller den hÑr menyposten *[=IDT_IDMEN_HOTSPOT_BROWSER]*. Den startar den
web-browser vilken Ñr konfigurerad som standard fîr ditt system.

.. ----------------------------------------
.4 [=IDT_IDDLG_NEWPROFILE]
.. ----------------------------------------
.an IDPNL_HOTSPOT_NEWPROFILE
.res 151
.
Den hÑr dialogen tillÜter dig att ge ett namn pÜ den profil, vilken skapades
frÜn en aktuell anslutning till ett publikt Wireless LAN.

Den nya profilen kommer att aktiveras efter att ha skapats utan problem.

.. ----------------------------------------
.4 [=IDT_IDDLG_SCANHOTSPOT]
.. ----------------------------------------
.an IDPNL_HOTSPOT_SCAN
.res 152
.
Den hÑr dialogen visar alla publika och/eller privata accesspunkter
hos Wireless LAN inom rÑckhÜll och tillÜter anslutning till antingen
publika accesspunkter (ocksÜ kallade hotspots) eller kÑnda privata
accesspunkter. Fîr ett nÑtverk kan mer Ñn
en accesspunkt existera.

Fîr att kunna ansluta, vÑlj ett nÑtverk/en accesspunkt i listan
och anvÑnd tryckknappen *[=IDT_IDPBS_CONNECT]* eller dubbel-klicka pÜ
ett nÑtverk, om det Ñr
.ul compact
- ett publikt och dÑrmed oskyddat nÑtverk.
- ett privat och dÑrmed skyddat nÑtverk fîr vilket en eller flera matchande
  anslutningsprofiler existerar

Tryckknappen *[=IDT_IDPBS_CONNECT]* Ñr deaktiverad om du vÑljer
ett nÑtverk
.ul compact
- som ditt system redan Ñr ansluten till, inkluderande alla poster
  med samma nÑtverksnamn (samma SSID)
- vilket Ñr dolt

Listan îver nÑtverk erbjuder fîljande data i kolumner:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_TITLE_TYPE]
=  Den hÑr kolumnen visar en identifieringstyp fîr nÑtverket:
.pl break=none tsize=3
..-
...bi 80211a11.bmp
..= 11 MBit nÑtverk pÜ 5 Ghz i enlighet med IEEE 802.11a standarden
-
.bi 80211a54.bmp
= 54 MBit nÑtverk pÜ 5 Ghz i enlighet med IEEE 802.11a standarden
-
.bi 80211b11.bmp
= 11 MBit nÑtverk pÜ 2.4 Ghz i enlighet med IEEE 802.11b standarden
-
.bi 80211g54.bmp
= 54 MBit nÑtverk pÜ 2.4 Ghz i enlighet med IEEE 802.11g standarden
.el
- [=IDT_IDSTR_TITLE_SSID]
= Namnet hos nÑtverket (System Service Identifier/SSID).
.
  Fîljande typer av poster kan visas hÑr (anvÑndande
  nÑtverksnamnet *MyNetwork* som ett exempel hÑr):
.pl [=PARMLIST_PARMS]
- *MyNetwork*
= Detta Ñr ett synligt nÑtverk (SSID sÑnds som broadcast). Om
  nÑtverket inte Ñr skyddat, gÜr det att ansluta till.
- *MyNetwork (**)*
= Detta Ñr den accesspunkt till vilken systemet Ñr anslutet.
- *MyNetwork <**>*
= Detta Ñr en accesspunkt som anvÑnder samma SSID som accesspunkten till vilken systemet Ñr ansluten.
- *[=IDT_IDSTR_ITEM_HIDDEN]*
= Detta nÑtverk Ñr dolt (SSID sÑnds inte som broadcast). Eftersom systemet
  aldrig har varit uppkopplat till den hÑr accesspunkten, kan [=TITLE]
  inte kÑnna till nÑtverksnamnet.
- *(MyNetwork)*
= Detta nÑtverk Ñr dolt (SSID sÑnds inte som broadcast). Eftersom
  namnet sparades frÜn din senaste anslutning till den hÑr
  accesspunkten, kan det visas.
.el
- [=IDT_IDSTR_TITLE_PROFILES]
= visar alla anslutningsprofiler matchande SSID och sÑkerhetsinstÑllningarna hos nÑtverket
- [=IDT_IDSTR_TITLE_ACCESSTYPE]
= visar accesstyp hos nÑtverket, antingen
  *[=IDT_IDSTR_ITEM_PUBLIC]* eller *[=IDT_IDSTR_ITEM_PRIVATE]*
- [=IDT_IDSTR_TITLE_SIGNAL]
= visar signalstyrkan i procent
- [=IDT_IDSTR_TITLE_CHANNEL]
= visar kanal pÜ vilken accesspunkten i nÑtverket sÑnder
- [=IDT_IDSTR_TITLE_MACADDRESS]
= visar MAC-adress hos accesspunkten

.. ----------------------------------------
.5 Profilval
.. ----------------------------------------
.an IDPNL_HOSTPOT_SELPROFILE
.res 153
.
Den hÑr dialogen tillÜter dig att vÑlja mellan anslutningsprofiler, vilka existerar fîr
det wireless nÑtverk som valts i [.IDPNL_HOTSPOT_SCAN scanningsdialogen].

.. ----------------------------------------
.3 éndra statussymboler
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS
.
[=TITLE] tillÜter modifiering av bilderna hos [.IDPNL_STATUS statussymbolerna].

Fîr att gîra det behîver du placera en eller flera
[.IDPNL_APPENDIXOWNBITMAPS bitmappfiler med vissa filnamn]
i en mapp.

Fîr att kunna ladda bitmappsfiler inom mappen
.ul
- drag mappen till [=TITLE] fînstret
..
- ladda mappen via [.IDPNL_PROPERTIES_PAGEDISPLAY2 andra sidan med visningsegenskaper]

BÜda aktionerna îppnar [.IDPNL_CHANGEBITMAPS_DIALOG].

.. ----------------------------------------
.4 Statusbilder dialog
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS_DIALOG
.res 402
.
Dialogen Statusbilder innehÜller tvÜ containers, visande det set av
statussymboler som fîr nÑrvarande anvÑnds pÜ den vÑnsta sidan, och de
statussymboler som Ñr tillgÑngliga i den mapp som slÑppts pÜ [=TITLE]
fînstret pÜ hîger sida. Alla symboler pÜ den hîgra sidan som Ñnnu inte
Ñr aktiva, vÑljs automatiskt..

Fîljande aktioner kan utfîras:
.ul
- statussymbolerna pÜ den vÑnstra sidan blir aktiva nÑr dialogen stÑngs
- alla statussymboler som valts i den hîgra containern kan tillÑmpas pÜ
  den vÑnstra sidan genom att anvÑnda trycknappen *[=IDT_IDPBS_APPLY]*
- statussymboler pÜ den vÑnstra sidan kan ÜterstÑllas till standard
  inbyggda symboler genom att anvÑnda trycknappen *[=IDT_IDPBS_DEFAULT]*
- bÜda containrarna kan ÜterstÑllas till aktuell status av programmet
  genom att anvÑnda tryckknappen *[=IDT_IDPBS_UNDO]*

.. ----------------------------------------
.3 Ytterligare alternativ fîr den fristÜende [=BASETITLE]
.. ----------------------------------------
.an IDPNL_EXEOPTIONS
.in __standalone
.
[=TITLE] Ñr tillgÑnglig bÜde som en XCenter widget sÜ vÑl som ett
fristÜende program. Fîr det fristÜende programmet Ñr fîljande, ytterligare
alternativ tillgÑngliga via kontextmeny *[=IDT_IDMEN_WINDOWCFG]* som inte behîvs fîr XCenter widgeten:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_STAYONTOP]
= vÑlj detta alternativ, om fînstret hos [=TITLE] alltid skall stanna ovanpÜ
  alla andra, sÜ att det inte dîljs av nÜgra andra fînster
- [=IDT_IDMEN_HIDETLENTRY]
= vÑlj detta alternativ, om posten fîr [=TITLE] skall dîljas i listan îver aktiva sessioner
- [=IDT_IDMEN_LARGESIZE]
= vÑlj detta alternativ, om fînstret hos [=TITLE] skall visas i en stîrre storlek

Som tillÑgg till det kan fînstret hos det fristÜende programmet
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
Konfigurationen av [=TITLE] berîr tvÜ delar,
nÑmligen Wireless LAN anslutningen, erbjudande den fysiska
anslutningen (jÑmfîrbar med en nÑtverkskabel),
och TCP/IP interfacet hos Wireless LAN devicet, erbjudande
den logiska anslutningen.

_*Konfiguration av Wireless LAN anslutning*_

Fîrst av allt, kan du ansluta till icke-mobila Wireless LAN med
en accesspunkt och mobila *ad-hoc* eller *peer* nÑtverk.
Icke-mobila, kablade nÑtverk erbjuder access till sig sjÑlva fîr
Wireless LAN klienter genom en eller flera accesspunkter,
implementerande ett sÜ kallat utîkat Wireless LAN serviceset.
Ett mobilt *ad-hoc* nÑtverk bestÜr
istÑllet enbart av tvÜ eller flera Wireless LAN klienter och ansluter endast
dessa med varandra, utan att krÑva nÜgon accesspunkt.

En annan distinktion mÜste gîras mellan
.ul compact
- [.IDPNL_HOTSPOT publika] (och dÑrmed osÑkrade) nÑtverk, vilkas
  acesspunkter ocksÜ kallas fîr [.IDPNL_HOTSPOT hotspots]
- privata (och [.IDPNL_CONFIGURE_SECURITY sÑkrade]) nÑtverk

Inom detta program anvÑnds [.IDPNL_PROFILEPROPERTIES Anslutningprofiler] fîr
att sÑtta upp en Wireless LAN anslutning. Klicka pÜ [=TITLE]
widgeten/fînstret
med musknapp 2 eller vÑlj en av fîljande aktioner
.ul compact
- scanna efter eller anslut till en [.IDPNL_HOTSPOT publik accesspunkt/hotspot] med de
  aktioner som erbjuds i submenyn *[=IDT_IDMEN_HOTSPOT]*, anvÑndande en standard och
  inbyggd anslutningsprofil
- skapa och anvÑnd sÜ mÜnga [.IDPNL_PROFILEPROPERTIES anslutningsprofiler]
  som du vill, fîr att accessa specifika Wireless LAN, med en av fîljande aktioner
.ul compact
  - skapa eller modifiera en anslutningsprofil genom att vÑlja
    *[=IDT_IDMEN_EDITPROFILE]*
  - aktivera en anslutningsprofil med submenyn *[=IDT_IDMEN_SELECTPROFILE]*
  - alternativt inkludera sjÑlv-definierade anslutningsprofiler i
    [.IDPNL_CONFIGURE_PROFILESCAN]
.el

_*Konfigurera TCP/IP interface*_

Efter att en Wireless LAN anslutning har etablerats,
krÑvs en instÑllning av de erforderliga nÑtverksprotokollen.
Fîr nÑrvarande, stîder [=TITLE] konfiguration av
*TCP/IP* interface hos Wireless LAN device. NÜgon annan
setup kan inkluderas av
anvÑndaren genom att anvÑnda ett [.IDPNL_CONFIGURE_SCRIPT script],
vilket kommer att anropas vid (ner)uppkoppling.

Emedan NDIS drivrutinen fîr ditt Wireless LAN device erbjuder
ett *LAN* interface (Local Area Network), bîr det i vilket fall
konfigureras som ett *WAN* interface
(Wide Area Network), pÜ samma sÑtt som fîr en uppringd anslutning.

Det rekommenderas det pÜ det varmaste att inte konfigurera det
inom *TCP/IP konfigurationsprogrammet*, utan istÑllet endast anvÑnda det program
som etablerar eller stÑnger WAN-anslutningen
(hÑr: av [=TITLE])

Inom en eget skapad [.IDPNL_PROFILEPROPERTIES anslutningsprofil],
kan tre typer av [.IDPNL_PROFILEPROPERTIES_PAGETCPIP TCP/IP konfiguration]
vÑljas:
.ul compact
- [=IDT_IDSTR_CONFIGTYPE_NONE]
- [=IDT_IDSTR_CONFIGTYPE_DHCP]
- [=IDT_IDSTR_CONFIGTYPE_MANUALLY]

Vid anslutning till en hotspot, anvÑnds en inbyggd anslutningsprofil, utgÜende
ifrÜn att ingen sÑkerhet (ingen kryptering) och automatisk TCP/IP konfiguration
via DHCP erbjuds.

NÑr hemmanÑtverk utîkas med Wireless LAN accesspunkter, efterfrÜgas det
ofta hur man kan [.IDPNL_CONFIGURE_SWITCH vÑxla mellan wireless och kabelanslutningar
till samma nÑtverk].

.. ----------------------------------------
.3 AnvÑnda kryptering i Wireless LAN
.. ----------------------------------------
.an IDPNL_CONFIGURE_SECURITY
.
Vid deltagande i Wireless LAN, mÜste du vidtaga motÜtgÑrder fîr
attacker utifrÜn, eftersom ditt  system annars lÑtt kan bli accessat.

Detta Ñr speciellt viktigt, om du lÑgger till en Wireless LAN accesspunkt
till ditt eget nÑtverk, vilket har en anslutning till Internet
.at fc=red
Det Ñr en utbredd missuppfattning att tro att ett system som inte innehÜller
viktiga data inte behîver skyddas. NÜgot som helst system som har anslutning
till Internet kan utnyttjas fîr illegala aktioner inom Internet, lÑmnande din TCP/IP adress
som det enda synliga spÜret och med det fÜ dig misstÑnkt, att ha utfîrt den
illegala aktionen. Dessutom, om du inte har flatrate fîr din Internetaccess, kan det
orsaka dig onîdiga kostnader om nÜgon
anvÑnder din Internetanslutning.
.at

Bortsett frÜn det behîver klienter (notebooks) som tar del i ett Wireless LAN, extra skydd.
Beroende pÜ om Wireless LAN Ñr publikt eller inte, rekommenderas fîljade ÜtgÑrder:

_*Ta del i publika Wireless LAN*_

Publika Wireless LAN accessas via sÜ kallade hotspots, vilka inte Ñr nÜgot annat Ñn
publika och dÑrmed osÑkrade accesspunkter. Vid access av en hotspot, Ñr det uppenbart
inte vettigt att alls anvÑnda datakryptering, eftersom nÜgon krypteringsnyckel nîdvÑndigtvis
ÑndÜ mÜste vara publikt tillgÑnglig i alla fall.
.
I det fallet rekommenderas det pÜ det varmaste att anvÑnda en firewall-programvara
pÜ ditt system fîr att fîrhindra mîjliga attacker, konfigurerad fîr att fîrhindra nÜgon access till kîrande
.ul compact
- Fil- och Utskriftsservice via nÑtverksprotokollet *NetBIOS over TCP/IP*
- nÜgra TCP/IP service pÜ ditt system som Web-, Telnet eller FTP servrar.

Som ett alternativ till anvÑnda en firewall-programvara,
kan innan aktivering av Wireless LAN anslutning respektive service eller
program stoppas fîr att fîrhindras att utgîra mÜl fîr attacker.

_*Ta del i privata Wireless LAN*_

Vid etablering av ett privat Wireless LAN, oavsett om en accesspunkt anvÑnds
eller ett sÜ kallat adhoc-nÑtverk utan accesspunkt, rekommenderas det pÜ det
varmaste att anvÑnda den bÑsta tillgÑngliga krypteringsstandarden fîr alla
noder som deltar. Detta Ñr viktigt eftersom
.ul compact
- ett WPA eller bÑttre WPA2-sÑkrat Wireless LAN Ñr fîr nÑrvarande sÑkert mot kÑnda attacker
  som kan lyckas mot WEP-sÑkrade Wireless LAN.
  WPA/WPA2 kryptering stîds endast fîr Wireless LAN devicer som anvÑnds med
  [.IDPNL_PREREQUISITES GenMac driver].
- ett WEP-sÑkrat Wireless LAN Ñr Ütminstone ett mindre intressant mÜl fîr attacker jÑmfîrt
  med ett osÑkrat, speciellt fîr attackerare som bara vill ha snabb och fri
  access till Internet. I vilket fall som helst kan det bli hackat.
- i vissa lÑnder/stater Ñr det i vart fall illegalt att spionera pÜ Wireless LAN som Ñr sÑkrade med
  kryptering


.. ----------------------------------------
.3 Profil anslutningsscanning
.. ----------------------------------------
.an IDPNL_CONFIGURE_PROFILESCAN
.
SjÑlv-definierade [.IDPNL_PROFILEPROPERTIES anslutningsprofiler] kan inkluderas
i en profil anslutningsscanning. NÑr en sÜdan scanning startas, laddar
[=TITLE] en inkluderad profil efter en annan, och stoppar, sÜ
fort en anslutning kan etableras med en av profilerna.

Detta Ñr vettigt endast fîr privata nÑtverk, eftersom det fîr access av
publika nÑtverk Ñr mer anvÑndbart att scanna manuellt fîr en anslutning
till en [.IDPNL_HOTSPOT publik access point/hotspot] - av
[.IDPNL_CONFIGURE_SECURITY sÑkerhetsskÑl] skall man ansluta till en publik
hotspot endast om man Ñr medveten, och inte oavsiktligt/automatiskt.

Inom sidan [.IDPNL_PROPERTIES_PAGESCAN] i anteckningsboken med egenskaper kan
anslutningsscanningen konfigureras till att starta automatiskt vid programstart
och/eller vid ÜterinsÑttning av ett PCMCIA-kort.

Ett vanligt anvÑndningsfall fîr profil anslutningsscanning Ñr
att skapa Ütminstone tvÜ anslutningsprofiler, lÜt sÑga minst ett fîr
varje Wireless LAN nÑtverk pÜ kontoret och hemma.
NÑr [=TITLE] Ñr konfigurerad
fîr att scanna de inkluderade anslutningsprofilerna vid start, kommer den,
Ütminstone efter nÜgra sekunder, alltid att automatiskt etablera en anslutning till
ett av de privata nÑtverken i frÜga, om systemet Ñr startat inom
rÑckhÜll fîr ett av dessa.

.. ----------------------------------------
.3 AnvÑnda script fîr (ner)uppkopplingshÑndelser
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT
.
[=TITLE] kan exekvera script (rena CMD script eller REXX typer) vid uppkopplings
eller nedkopplingshÑndelser fîr att processa nÜgra anvÑndardefinierade kommandon
fîr dina Wireless LAN anslutningar.

Detta script exekveras
.ul compact
- efter att TCP/IP interfacet har konfigureras eller
- innan det ‰r okonfigurerat

[=TOPICS]
.su H50

.. ----------------------------------------
.4 Script och loggfilsnamn
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_FILES
.
Fîljande filer anvÑnds av [=TITLE] nÑr de
existerar inom
[.IDPNL_PROPERTIES_PAGESCRIPT scriptkatalogen]:
.pl [=PARMLIST_PARMS]
- xwlan.cmd
= antingen ett [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] eller
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX] typ av script
- xwlan.in
= textfil innehÜllande data fîr
  [.IDPNL_CONFIGURE_SCRIPT_REDIRINPUT tangentbordsinmatning omdirigering]

Fîljande filer skrivs av [=TITLE]
inom
[.IDPNL_PROPERTIES_PAGESCRIPT scriptkatalogen]:
.pl [=PARMLIST_PARMS]
- xwlan.log
= accumulerande loggfil med standard- och felutmatning
  av anrop till xwlan.cmd script.
- xwlan.#xxx#
= dÑr #xxx# Ñr ett tresiffrors slumpmÑssigt nummer:
  temporÑr loggfil med utmatningen frÜn ett anrop till xwlan.cmd scriptet.
  I fall dÑr en sÜdan temporÑr loggfil inte kan sammanfogas med den
  accumulerade loggfilen, fîrblir den temporÑra loggfilen i scriptkatalogen.

.. ----------------------------------------
.4 AnvÑnda ett CMD script
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_CMD
.
Vid anvÑndning av ett rent [.IDPNL_APPENDIXSCRIPT_CMD CMD script]
fîr (ner)uppkopplingshÑndelser, skickas fîljande
miljîvariabler till det fîr att tillÜta scriptet att
utfîra înskade aktioner:
.ul compact
- [.FN_VAR_EVENT WLAN__EVENT]
- [.FN_VAR_PROFILENAME WLAN__PROFILENAME]
- [.FN_VAR_SSID WLAN__SSID]
- [.FN_VAR_IPCONFIG WLAN__IPCONFIG]
- [.FN_VAR_IPINTERFACE WLAN__IPINTERFACE]
- [.FN_VAR_IPADDRESS WLAN__IPADDRESS]
- [.FN_VAR_IPNETMASK WLAN__IPNETMASK]
- [.FN_VAR_DRIVERNAME WLAN__DRIVERNAME]
- [.FN_VAR_DRIVERTITLE WLAN__DRIVERTITLE]
- [.FN_VAR_SCRIPTDIR WLAN__SCRIPTDIR]

.. ----------------------------------------
.4 AnvÑnda ett REXX script
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REXX
.
Vid anvÑndning av ett [.IDPNL_APPENDIXSCRIPT_REXX REXX script]
fîr (ner)uppkopplingshÑndelser, skickas fîljande
miljîvariabler till det fîr att tillÜta scriptet att
utfîra înskade aktioner:
.ul compact
- [.FN_VAR_EVENT WLan.__EVENT]
- [.FN_VAR_PROFILENAME WLan.__PROFILENAME]
- [.FN_VAR_SSID WLan.__SSID]
- [.FN_VAR_IPCONFIG WLan.__IPCONFIG]
- [.FN_VAR_IPINTERFACE WLan.__IPINTERFACE]
- [.FN_VAR_IPADDRESS WLan.__IPADDRESS]
- [.FN_VAR_IPNETMASK WLan.__IPNETMASK]
- [.FN_VAR_DRIVERNAME WLan.__DRIVERNAME]
- [.FN_VAR_DRIVERTITLE WLan.__DRIVERTITLE]
- [.FN_VAR_SCRIPTDIR WLan.__SCRIPTDIR]

.. ----------------------------------------
.4 Kîra script asynkront
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_ASYNC
.
Som standard, vÑntar [=TITLE] pÜ slutet av scriptexekveringen innan
ytterligare nedkopplings eller uppkopplingsprocedurer, sÜ att fler
aktioner endast kan Ñga rum sedan scriptet har slutfîrts.

NÑr ett script behîver mycket tid fîr att exekvera en hÑndelse och dÑrmed blockerar
[=TITLE] fîr lÑnge, kan man pÜ sidan egenskaper fîr [.IDPNL_PROPERTIES_PAGESCRIPT]
avmarkera alternativet *[=IDT_IDCHB_WAITFORSCRIPTS]*.

DÜ kommer exekveringen av en hÑndelse inte lÑngre att blockera [=TITLE].
I varje fall kommer endast ett script att exekveras vid en tidpunkt,
fîr att varje anrop till scriptet, startas i en separat trÜd, och vÑntar pÜ
avslutningen avde scriptanrop som fîr nÑrvarande kîrs.

Det kommer dock att bli ett problem om pÜ grund av upprepad
anvÑndarinteraktion scriptet anropas multipla gÜnger och dessa anrop vÑntar
tillsammans pÜ avslutningen av ett kîrande script - i ett sÜdant fall
kan ordningen mellan anropen inte garanteras.

Fîr att undvika detta problem:
.ul compact
- lÜt [=TITLE] anropa script synkront igen
- flytta lÜnga kommandon till ett separat script, vilket kommer
  att startas med [inf:cmdref START] kommandot inom
  [=TITLE] scriptet.

.. ----------------------------------------
.4 AnvÑnda tangentbordsinmatning omdirigering
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REDIRINPUT
.
I fall dÑr nÜgot kommando som exekveras inom scriptet behîver
tangentbordsinmatning, kan du anvÑnda innehÜllet i
filen [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.in]
i [.IDPNL_PROPERTIES_PAGESCRIPT scriptkatalogen]
istÑllet fîr tangentbordsinmatning. Annars kanske scriptet kommer att
hÑngas och aldrig avslutas nÑr exkverande kommandon fîrvÑntar sig tangentbordsinmatning.

.at fc=red
[=NOTE]
.ul compact
- detta kommer endast att fungera fîr kommandon som *inte rensar tangentbordsbufferten*
  innan de accepterar tangentbordsinmatning. Kommandon som rensar tangentbordsbufferten
  kan inte anvÑndas i xwlan.cmd script.
.at

.. ----------------------------------------
.4 Viktiga îvervÑganden om arbetskataloger
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_WORKINGDIR
.
NÑr widgeten hos [=TITLE] exekverar ett script,
Ñr rotkatalogen pÜ operativsystemets startenhet den
aktuella katalogen.

.at fc=red
[=NOTE]
.ul compact
- scriptet fÜr inte Ñndra den aktuella katalogen eller Ütminstone
  ÜterstÑlla den till den fîregÜende katalogen innan avslutningen av ditt script,
  annars kommer du att Ñndra arbetskatalogen fîr hela *Workplace Shell*, detta
  kan leda till ofîrutsÑgbara resultat.
- fîr att kunna ÜterstÑlla den aktuella katalogen kan fîljande metoder anvÑndas
.ul
  - i ett [.IDPNL_APPENDIXSCRIPT_CMD CMD script]
.ul compact
    - exekvera [inf:cmdref SETLOCAL] kommandot vid starten och
    - exekvera [inf:cmdref ENDLOCAL] kommandot vid slutet
.el
.
    Notera dÑremot att dessa kommandon inte kan nÑstlas.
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

Den hÑr variabeln specificerar den hÑndelse
som scriptet anropas av, och har ett av fîljande vÑrden:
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

Den hÑr variabeln specificerar namnet pÜ profilen,
som anges pÜ sidan
[.IDPNL_PROFILEPROPERTIES_PAGECONNECTION] i egenskaper fîr profiler.

Om en anslutning till en [.IDPNL_HOTSPOT hotspot]
Ñr aktiv, Ñr den hÑr variabeln tom.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SSID
.
CMD script variabel: WLAN__SSID
.
REXX script variabel: WLan.__SSID

Den hÑr variabeln specifierar [=IDT_IDTXT_SSIDCAPTION] hos den
accesspunkt som den Ñr ansluten till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPCONFIG
.
CMD script variabel: WLAN__IPCONFIG
.
REXX script variabel: WLan.__IPCONFIG

Den hÑr variabeln specificerar typ av
TCP/IP konfiguration, som anges pÜ
sidan [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]
egenskaper profiler, och har ett av fîljande vÑrden:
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

Den hÑr variabeln specificerar TCP/IP interface
som Wireless LAN device Ñr bunden till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPADDRESS
.
CMD script variabel: WLAN__IPADDRESS
.
REXX script variabel: WLan.__IPADDRESS

Den hÑr variabeln specificerar TCP/IP adress som
interfacet hos Wireless LAN device fîr nÑrvarande Ñr konfigurerat till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPNETMASK
.
CMD script variabel: WLAN__IPNETMASK
.
REXX script variabel: WLan.__IPNETMASK

Den hÑr variabeln specificerar nÑtverksmask som
interfacet hos Wireless LAN devicet fîr nÑrvarande Ñr konfigurerat till.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERNAME
.
CMD script variabel: WLAN__DRIVERNAME
.
REXX script variabel: WLan.__DRIVERNAME
.
Script variabel: DRIVERNAME

Den hÑr variabeln specificerar namnet pÜ din
Wireless LAN devicedrivrutin, som t.ex.: *PRISMC$*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERTITLE
.
CMD script variabel: WLAN__DRIVERTITLE
.
REXX script variabel: WLan.__DRIVERTITLE

Den hÑr variabeln specificerar titeln pÜ din Wireless LAN devicedrivrutin,
som t.ex.: *Generic PRISM drivrutin fîr PCMCIA/PLX kort*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SCRIPTDIR
.
CMD script variabel: WLAN__SCRIPTDIR
.
REXX script variabel: WLan.__SCRIPTDIR

Den hÑr variabeln specificerar scriptkatalogen som
scriptet finns i, som anges pÜ
sidan [.IDPNL_PROPERTIES_PAGESCRIPT]
egenskaper.

.. ----------------------------------------
.3 Wireless och kabelanslutningar till samma nÑtverk
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID
.
Det har ofta frÜgats hur en anvÑndare kan ansluta frÜn en
notebook till samma (hemma)nÑtverk tvÜ gÜnger, bÜde med wireless
och en kabelanslutning samtidigt. Det fanns ocksÜ fîrvÑntningar
pÜ att systemet pÜ egen hand skulle upptÑcka vilken av de tvÜ
anslutningarna som skulle
vara tillgÑnglig, och i flykten kunna vÑxla mellan de tvÜ.
Om bÜda anslutningarna
skulle vara tillgÑngliga automatiskt vÑlja den snabbare.

*Olyckligtvis Ñr detta inte mîjligt.*
.
[=TOPICS]
.su 1 H50

.. ----------------------------------------
.4 Exempel pÜ nÑtverksscenario
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SCENARIO
.
LÜt oss titta pÜ en ofta anvÑnd nÑtverkslîsning, bestÜende av
.ul compact
- en (A)DSL router, ocksÜ tjÑnstgîrande som en Wireless LAN accesspunkt och DHCP server
- en notebook med ett installerat och fungerande Wireless LAN device

Fîljande tillÑmpas pÜ scenariot:
.ul compact
- detta exempel skulle gÑlla Ñven om ingen DHCP server, utan istÑllet
  statiska TCP/IP adresser skulle anvÑndas
- IstÑllet fîr en DSL router eller som tillÑgg till den, kan en eller
  flera desktop PC's ta del i det hÑr scenariot, ocksÜ i fall dÑr
  problemet skulle vara att _nÜgon_ av de andra nÑtverkskomponenterna
  (det kan vara en router eller nÜgon annan PC) skulle kunna nÜs med
  kabel eller wireless vid varje tidpunkt.

I vÜrt exempelscenario skulle TCP/IP konfigurationen vara:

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
- i anteckningsboken Ñr bÜde ett kablat och ett wireless TCP/IP interface
  konfigurerat fîr samma TCP/IP subnÑtverk (192.16.1), eftersom de fÜr
  sin konfiguration frÜn samma DHCP server. Detta skulle ocksÜ vara fallet
  om dessa interface skulle vara konfigurerade med statiska TCP/IP adresser,
  eftersom bÜda Ñr tÑnkta att nÜ varje annan komponent i TCP/IP
  subnÑtverket (hÑr&colon. routern)
- emedan OS/2 och eComstation DHCP klienten Ñr begrÑnsad till enbart
  ett DHCP konfigurerat LAN interface, Ñr det fortfarande mîjligt att konfigurera
  ett andra interface med DHCP. Detta kan utfîras genom att stoppa dhcpcd.exe
  fîrst (dhcpmon /t eller kill) innan anrop av *dhcpstrt* fîr att begÑra ett
  annat DHCP lÜn.
.
  Detta Ñr exakt den ÜtgÑrd som tas av [=TITLE].

.. ----------------------------------------
.4 TCP/IP adressomrÜdeskonflikt
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT
.
En begrÑnsning hos nÑtverksprotokollet TCP/IP Ñr att ett
system endast kan ha ett nÑtverksinterface konfigurerat fîr ett
TCP/IP subnÑtverk (i vÜrt exempelscenario: 192.168.1).
Om det inte hade varit fallet, kan TCP/IP-stacken inte lÑngre
unikt bestÑmma med den givna konfiguration vilket interface som
skall anvÑndas fîr att skicka TCPIP-paket till system som tar del
i just det TCP/IP nÑtverket (sÜdana som routern, konfigurerad
till _192.168.1_.1).

Om fler Ñn ett interface Ñr konfigurerat fîr samma subnÑtverk,
eller bÑttre, adressomrÜdet hos subnÑtverket, Ñr dessa interface i
konflikt med varandra. I ett sÜdant fall bestÑmmer TCP/IP-stacken sjÑlv
vilket interface som skall anvÑndas fîr subnÑtverket. Interfacet med
den lÑgsta adressen fîredras, och alla interface i konflikt kommer att
ignoreras. Anslutningen till ett givet nÑtverk kommer att fungera
eftersom det interface som fîredras har en fysisk anslutning.

I vÜrt [.IDPNL_CONFIGURE_HYBRID_SCENARIO exempel] med notebook skulle
alla paket till nÑtverket 192.168.1 skickas îver interfacet lan0,
emedan lan1 helt och hÜllet skulle ignoreras. Om nÜgon anvÑndare dÜ
drog ur nÑtverkskabeln, skulle anslutningen helt dî. Det spelar inte
nÜgon roll om wireless anslutningen fortfarande
vore tillgÑnglig,
eftersom det korresponderande interface fortfarande ignoreras.

Samma problem skulle upptrÑda om wireless interfacet konfigurerades
till den lÑgre adressen. DÜ skulle anslutningen inte fungera lÑngre
om Wireless LAN anslutningen misslyckades, oavsett om kabelinterfacet
fortfarande vore tillgÑngligt eller inte.

.. ----------------------------------------
.4 Automatisk upptÑckt av TCP/IP adressomrÜdeskonflikt
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_DETECTCONFLICT
.
En mîjlig existerande [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT adressomrÜdeskonflikt]
beskriven hÑr kommer att upptÑckas automatiskt, om konfigurationen
av TCP/IP interfacet hos Wireless LAN devicet har utfîrts av [=TITLE]
eller av DHCP. Fîr att kunna lîsa konflikten, kommer anvÑndaren att
tillfrÜgas om att ta tillbaka konfiguration hos nÜgon av interfacen i konflikt,
Wireless LAN eller den kablade.

Detta anvÑnds ocksÜ nÑr [.IDPNL_CONFIGURE_HYBRID_SOLUTION] utfîrs pÜ anvÑndarens begÑran.

.. ----------------------------------------
.4 VÑxling mellan TCP/IP interface
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SOLUTION
.
Fîr att kunna undvika [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT] och dÑrmed
mîjliga dîda anslutningar, Ñr det nîdvÑndigt att direkt
kunna vÑxla mellan
kablat och wireless interface.

NÑr det gÑller TCP/IP-stacken skulle detta uppnÜs genom att
radera ett interface och konfigurera det andra, sÜ att endast ett
interface Ñr konfigurerat fîr samma TCP/IP
subnÑtverk vid samma tidpunkt

Vid vÑxling, skulle det ocksÜ vara nîdvÑndigt att radera standard vÑgval
innan vÑxlingen, och att Üteretablera standard vÑgval efter vÑxlingen,
eftersom definitionen Ñr bunden till det fîr nÑrvarande aktiva interfacet.
éven innehÜllet i ARP cache mÜste tîmmas fîr att kunna Üteruppbygga all
anslutningsinformation, till att nu anvÑnda standard vÑgval îver det
nyligen konfigurerade interfacet.

Den hÑr vÑxlingsmekanismen Ñr till viss del stîdd av [=TITLE]. Om den
funktionen înskas, konfigurera programmet efter fîljande
instruktioner i:
.sl compact
- [.IDPNL_CONFIGURE_SWITCH]

.. ----------------------------------------
.3 VÑxling mellan wireless och kabelanslutning
.. ----------------------------------------
.an IDPNL_CONFIGURE_SWITCH
.
Utfîr fîljande konfigurationssteg fîr att kunna vÑxla
mellan wireless och kabelanslutning till ett
givet nÑtverk:
.ul
- inom *TCP/IP konfigurationsprogrammet*
.ul compact
  - konfigurera TCP/IP interfacet fîr det kabelanslutna nÑtverkskortet
  - konfigurera _inte_ TCP/IP interfacet fîr ditt Wireless LAN device
..
- skapa en anslutningsprofil fîr Wireless LAN nÑtverket
  (se [.IDPNL_CONFIG_CONFIGURE] fîr detaljer)
.ul compact
  - i anteckningsboken med egenskaper fîr [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]
    anslutningsprofilen vÑljs antingen:
    - *[=IDT_IDSTR_CONFIGTYPE_DHCP]* eller
    - *[=IDT_IDSTR_CONFIGTYPE_MANUALLY]*
    fîr TCP/IP interfacet hos Wireless LAN devicet. Om du vÑljer
    manuell konfiguration, glîm inte att konfigurera TCP/IP adressen hos
    routerkomponenten i ditt nÑtverk vilken ger Internetaccess som standard
    gatewayadress

- i anteckningsboken med egenskaper sidan [.IDPNL_PROPERTIES_PAGETCPIP]
 vÑlj alternativet *[=IDT_IDCHB_EXECSETUP]*, exekverande delar av
 *TCP/IP LAN konfiguration* (setup.cmd), nÑr en Wireless LAN anslutning
 kopplas ner. Detta kommer att ÜterstÑlla TCP/IP interfacen och vÑgvalen
 till statusen vid systemstart, sÜ att TCP/IP interfacet
hos det kabelanslutna
 nÑtverkskortet blir rÑtt omkonfigurerat.

NÑr ett system Ñr konfigurerat pÜ detta sÑtt, kommer det vid starten
att fîrst konfigurera kabelanslutningen. VÑxlingen mellan kabel och
wireless interfacet sker pÜ fîljande sÑtt:

_*VÑxling till Wireless LAN anslutning*_

NÑr [=TITLE] etablerar en anslutning till accesspunkten i ditt
Wireless LAN, kommer den automatiskt att konfigurera TCP/IP interfacet
hos ditt Wireless LAN device. Den kommer sedan
att upptÑcka [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT] och ta upp
en frÜga till anvÑndaren. HÑr kan man vÑlja om konfigurationen hos
TCP/IP interfacet eller det kabelanslutna nÑtverkskortet skall
behÜllas. Svara *Ja* fîr att behÜlla konfigurationen hos wireless
interfacet, och fîr att kasta bort konfigurationen av det kabelanslutna
nÑtverkskortet. I och med detta har vÑxlingen till
wireless interfacet avslutats.

[=NOTE]
.ul
- fîr att fîrsÑkra sig om att [=TITLE] inte oavsiktligt
konfigurerar Wireless LAN interfacet, och med det eventuellt stîra
en pÜgÜende TCP/IP dataîverfîring (som en FTP nerladdning etc.), kanske
du vill deaktivera radion genom att avmarkera *[=IDT_IDMEN_ENABLERADIO]*
inom kontextmenyn hos [=TITLE] widgeten/fînstret.
.
  Du kan ocksÜ stÑlla in programmet fîr att stÑnga av radion
  vid starten, vÑlj alternativet i anteckningsboken med egenskaper
  sidan [.IDPNL_PROPERTIES_PAGERADIO], vÑlj alternativet *[=IDT_IDRBT_RADIOOFF]*.
..
- fîr att fîrhindra [=TITLE] frÜn att frÜga dig varje gÜng
  om vÑxling av Wireless LAN device, i anteckningsboken med egenskaper
  sidan [.IDPNL_PROPERTIES_PAGETCPIP],  stÑll in vÑrdet fîr
  alternativet *[=IDT_IDTXT_CONFLRESOLVE]* till
  *[=IDT_IDSTR_CONFLRESOLVE_AUTO]*.

_*VÑxla till kabelanslutning*_

Fîr att kunna vÑxla tillbaka till kabelanslutning, frÜn
kontextmenyn hos [=TITLE] widgeten/fînstret antingen:
.ul compact
- vÑlj *[=IDT_IDMEN_ENABLERADIO]* fîr att slÜ pÜ radion
- vÑlj *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_UNCONFIG]*

Om du efter detta vill vÑxla tillbaka till wireless anslutning, vÑlj:
.ul compact
- avmarkera *[=IDT_IDMEN_ENABLERADIO]* fîr att slÜ av radion
- *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_CONFIG]*

Fîr att fîrenkla detta steg, inom anteckningsboken med egenskaper
sidan [.IDPNL_PROPERTIES_PAGEMOUSE] stÑll in vÑrdet fîr alternativ *[=IDT_IDTXT_MB1DBLCLICK]* att antingen
.ul compact
- *[=IDT_IDSTR_MB1DBL_ENABLERADIO]*
- *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*

Efter detta kommer ett enkelt dubbelklick pÜ [=TITLE] widgeten/fînstret
att vÑxla mellan kabel och wireless interface.

[=NOTE]
.ul compact
- Se till att hÜlla sig till en metod, antingen (de)aktivera radio
  eller deaktivera och omkonfigurera TCP/IP interface. Om du mixar
  mellan metoderna, kommer vÑxling fram och tillbaka inte att fungera i alla fall..

.. ### TODO (remove this comment line after translation)
.. ----------------------------------------
.3 Configuring the DHCP Client
.. ----------------------------------------
.an IDPNL_CONFIGURE_DHCP
.
The DHCP client is configured by the [=TITLE],
when
.ol compact
- configuration of the DHCP client is activated
  in the [.IDPNL_PROPERTIES_PAGETCPIP2 properties] of the program and
- the corresponding options are selected within the
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP connection profile]

[=TOPICS]
.su H50

.. ----------------------------------------
.4 DHCP Options
.. ----------------------------------------
.an IDPNL_CONFIGURE_DHCP_OPTIONS
.
.. NOTE: Please DO NOT translate the comments for the DHCP options!
The following DHCP options are configured by
the [=TITLE], when the configuration of the
DHCP Client is activated in the
[.IDPNL_PROPERTIES_PAGETCPIP2 TCP/IP Properties].

Always requested are the following options:
.fo off
option 1          ## request Subnet Mask
option 3          ## request Router (Gateway)
option 26         ## request MTU size
option 28         ## request Broadcast Address
.fo on

The following options are either requested with
the statement *option*, or rejected witht the statement
*reject*, depending on the value of the respective
TCP/IP property of the
[.IDPNL_PROFILEPROPERTIES_PAGETCPIP connection profile]:

*[=IDT_IDCHB_OPTIONDNS]*
.fo off
option 6          ## request Domain Name Server
option 15         ## request Domain Name
.fo on
..
*[=IDT_IDCHB_OPTIONSTATICROUTES]*
.fo off
option 33         ## request Static Routes
.fo on

*[=IDT_IDCHB_OPTIONHOSTNAME]*
.fo off
option 12 "hostname" ## provide hostname
.fo on
where #hostname# is replaced with the value of the
evironment variable HOSTNAME. As this option is only
provided to the DHCP Server, and never returned to the
client, it is either requested, or does not appear at all
in the configuration file.

.. ----------------------------------------
.4 writing the DHCP client configuration file
.. ----------------------------------------
.an IDPNL_CONFIGURE_DHCP_WRITE
.
Before every request of a DHCP lease, the [=TITLE] restarts
the DHCP Client Deamon.

Before that, and if the configuration of the DHCP client is
enabled in the properties of the [=TITLE], the DHCP client
configuration file *%etc%\dhcpcd.cfg* is being checked,
and, if not containing the exact required content,
gets overwritten. All changes that may have been applied
before manually, get lost by that.

When writing the file, the [=TITLE] attaches an extended attribute
named *XWLAN.DHCPCFG* to it. Therfore it can determine, if creating
a backup is required before overwriting it.
.
On the first write of the file, the file will not carry the extended
attribute. Then a backup copy is stored under the name of
*%etc%\dhcpcd.bak*, overwriting an existing file with that name.

.at fc=red
[=NOTE]
.ul compact
- if the configuration of the DHCP client is not enabled,
  the DHCP client is used with the currently existing
  configuration file.
- the backup file is not restored automatically, if the
  configuration by the [=TITLE] was activated and then
  is deactivated.
.at

.... ----------------------------------------
...2 BegrÑnsningar
.... ----------------------------------------
...an IDPNL_LIMITATIONS
...
..Den aktuella versionen av [=TITLE] har fîljande begrÑnsningar:
...ul

.. ################
.include history.sve
.. ################


.. ################
.. #.. ----------------------------------------
.. #.3 Outgiven version
.. #.. ----------------------------------------
.. #.an IDPNL_REVISION_UNRELEASED
.. #.
.. ################

.. ----------------------------------------
.3 Version 3.14
.. ----------------------------------------
.an IDPNL_REVISION_314
.
_*New:*_
.ul
- Added Exceptq support
- Added Spanish translation, thanks Alfredo
- Safer strcpy in many places
- New wpa__supplicant included with fix for KRACK
- Setting for wpa__supplicant window size
- Experimental feature - using wpa__supplicant.conf file

_*Changed:*_
.ul
- PmPrintf logging via standard pmprintf.dll instead own printf.c code. Check for dll at runtime and load functions dynamically if available.

_*Fixed:*_
.ul
- Ticket ##47, ##49, ##50
- Ticket ##

.. ----------------------------------------
.3 Version 3.13
.. ----------------------------------------
.an IDPNL_REVISION_313
.
_*New:*_
.ul

_*Fixed:*_
.ul
- Ticket ##46, ##37, ##34
- Ticket ##31

.. ----------------------------------------
.3 Version 3.12
.. ----------------------------------------
.an IDPNL_REVISION_312
.
_*New:*_
.ul
- Now uses 'Internet Systems Consortium DHCP Distribution Version 3.1-ESV-R3' dhcp client
  instead OS/2 dhcp daemon (yum install dhclient)
- Tested with WPA supplicant v2.0 and v2.2 (wpa__supplicant v2.2 (eCS-v1) included)
- Check for installed version of dhclient.exe and wpa__supplicant.exe. This are also shown at the
  corresponding pages in the settings dialog
- Beep when connection is established and with DHCP problems can be suppressed ([.IDT_IDCHB_DHCLIENTBEEP Audible alerts from DHCLIENT])
- dhclient.exe can write to log file if selected instead VIO window only ([.IDPNL_PROPERTIES_PAGETCPIP2])
- Unlock files during installation (fixed unlock.exe included)
- Readme.txt und ifc2.cmd script added
- Path info for wpa__supplicant is shown in property dialog now (##23)
- Option to override lan interface number for dhclient (Genmac bug when fxwrap.sys and switch.os2 are installed)
- 'wpa__supplicant reassociate' after connection drop (experimental feature)

_*Fixed:*_
.ul
- Empty connection listbox when too many connections are available
- Deleting routes and adding afterwards when switching between WLAN and LAN works reliable now and
  is independant from dhcp daemon timing
- Sporadic crash when deleting routes
- Crash with damaged profile data (Name of damaged profile will be marked as 'damaged')
- DHCP now works even with more than on DHCP server (thanks ISC dhclient)
- Blocking xcenter/WPS in some situations by dhclient.exe process
- Locked files are automatically unlocked during installation
- Logging setting for dhclient not saved (##14)
- Various dialogs are made bigger to prevent text cropping with systems using big default fonts
- wpa__supplicant starts now in wider window

.. ----------------------------------------
.3 Version 3.11 (limited user group)
.. ----------------------------------------
.an IDPNL_REVISION_311
.
_*Nytt:*_
.ul
.. ### TODO (remove this comment line after translation)
- modified code to not check for a TCP/IP address range conflict,
  while the TCP/IP interface of the Wireless LAN device is set to
  a LLA compliant address (169.254/16)
- added [.IDPNL_MOUSEACTIONS mouse actions] for opening the
  properties notebook, the scan or the profile dialog.
- added [.IDPNL_PROPERTIES_PAGEMOUSE mouse properties], determining
  the mouse actions for double-click events when Shift-, Ctrl- or
  Alt-Key is pressed
- added new [.IDPNL_PROPERTIES_PAGETCPIP2 global] and
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP profile] properties for
  configuration of the [.IDPNL_CONFIGURE_DHCP DHCP client]
- fixed error in GenMac module preventing from using WPA encryption
  with certain drivers
- added new [.IDPNL_PROFILEPROPERTIES_PAGEAUTOSTART] page for the
  connection profile
- fixed bug that took a lot of time to add the router name to long
  host files

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEMOUSE]: added information on new mouse properties and actions
- [.IDPNL_PROPERTIES_PAGETCPIP2]: added new panel for DHCP properties
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: added new panel for DHCP properties
- [.IDPNL_CONFIGURE_DHCP]: added panel on DHCP configuration
- [.IDPNL_PROFILEPROPERTIES_PAGEAUTOSTART]: added panel for new autostart properties of the
  connection profile
- [.IDPNL_CONFIGURE_SCRIPT_CMD]: added missing link to [.FN_VAR_IPADDRESS WLAN__IPADDRESS]
- [.IDPNL_CONFIGURE_SCRIPT_REXX]: added missing link to [.FN_VAR_IPADDRESS WLan.__IPADDRESS]

.. ----------------------------------------
.3 Version 3.10
.. ----------------------------------------
.an IDPNL_REVISION_310
.
_*Nytt:*_
.ul
- lade till kod fîr att stÑlla in en LLA kompliant adress (169.254/16) fîr TCP/IP
  interfacet hos det trÜdlîsa nÑtverksinterfacet, nÑr en Wireless LAN
  anslutning kopplas ner. Detta fîrhindrar problem vid
  anvÑndning av nÑtverksprotokollet *NetBIOS îver TCP/IP*. Funktionen kan
  avaktiveras pÜ sidan [.IDPNL_PROPERTIES_PAGETCPIP]-instÑllningar.
- lade till nya [.IDPNL_MOUSEACTIONS], att hÜlla en eller flera shift-tangenter
  under dubbelklick pÜ widgeten med musknapp 1 startar vissa
  dialoger eller utfîr vissa aktioner
- lade till ny sida med egenskaper [.IDPNL_PROPERTIES_PAGEWPASUPP] och en korresponderande
  submeny *[=IDT_IDMEN_WPASUPP]*, vilken gîr det mîjligt att fÜ en WPA Supplicant synlig
  och att bestÑmma utnivÜ fîr debugging av den.
- Prioriteten hos WPA Supplicant Ñr upphîjd till "Fîrgrundsserver", sÜ att det
  periodiska WPA nyckelutbytet fungerar i de flesta Ñven nÑr CPU-intensiva
  applikationer Ñr aktiva.
  Posten *[=IDT_IDMEN_WPASUPP_RECFG]* pÜ *[=IDT_IDMEN_WPASUPP]* menyn
  tillÜter att Üteransluta till WPA Supplicant, i fall dÑr nyckelutbytet fortfarande
  ligger nere.
- lade till posten *[=IDT_IDMEN_IPCFG_PING]* pÜ menyn *[=IDT_IDMEN_IPCFG]*
- lade till [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP egenskaper]
  *[=IDT_IDCHB_GATEWAYNAME]* och *[=IDT_IDTXT_GATEWAYNAME]*
  fîr att kunna addera en Wireless LAN router till %ETC%\hosts filen,
  sÜ att den alltid kan nÜs under samma namn.
- bytte namn pÜ och omarbetade dialogen [.IDPNL_PROFILE], nu kan en anslutningsprofil
  vÑljas inifrÜn dialogen.
- utîkade [.IDPNL_HOTSPOT_SCAN Scanningsdialogen] sÜ att den kan stÑngas
  med Escape-tangenten

_*ètgÑrdat:*_
.ul
- ÜtgÑrdade ett fel i GenMac Driver Interface Module, som ibland rapporterade mer
  Ñn 100% signalstyrka
- ÜtgÑrdade ett fel i WPA Supplicant som fîrdrîjde
  anslutning till en accesspunkt, vid anvÑndning av vissa GenMac drivrutiner
- ÜtgÑrdade ett fel som fîrhindrar att ansluta till en accesspunkt med GenPrism drivrutinen,
  nÑr ingen kryptering anvÑnds
- DHCP klient-deamon stoppas nu nÑr radion stÑngs av
  och TCP/IP interfacet hos Wireless LAN devicet
  konfigurerades av DHCP. Detta mîjliggîr riktig [.IDPNL_CONFIGURE_SWITCH].
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY WEP nycklar] angivna i hexadecimalt format
  kan nu ocksÜ inledas med *0X* (versalt x tecken)
- [=TITLE] kommer inte att avbrytas lÑngre om egenskapen [=IDT_IDTXT_WPAPSK]
  specificerad pÜ [.IDPNL_PROFILEPROPERTIES_PAGESECURITY] sidan
  fîr *[=IDT_IDSTR_WEPMODE_WPA_PSK]* eller *[=IDT_IDSTR_WEPMODE_WPA2_PSK]*
  Ñr lÑngre Ñn 43 tecken (maximalt tillÜtet Ñr 63 tecken)
- omarbetad DHCP hantering, fîrhindrande att skicka DHCP begÑran tvÜ gÜnger
- ÜtgÑrdade ett fel som fîrhindrar att ansluta till en accesspunkt utan kryptering med anvÑndning
  av GenPrism drivrutinsinterface under vissa omstÑndigheter

_*OnlinehjÑlp:*_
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
- WPA- och WPA2 kryptering har nu stîd fîr [.IDPNL_PREREQUISITES GenMac]
  kompatibla Wireless LAN devicer
- TCP/IP interfacet hos WLAN device Ñr nu okonfigurerat vid starten
  nÑr radion Ñr deaktiverad automatiskt vid starten och TCP/IP
  interfacet Ñr konfigurerat vid den tidpunkten
- nÑr TCP/IP interfacet hos Wireless LAN device bestÑms
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manuellt], inom dialogen fîr
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP fler TCP/IP alternativ] kan
  storleken hos MTU konfigureras, speciellt fîr DSL anslutningar
- ny [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP egenskap] *[=IDT_IDCHB_TRIGGERWAN]* har lagts till
- nytt vÑrde *[=IDT_IDSTR_CONFLRESOLVE_AUTO]* lades till fîr
  [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP egenskapen] *[=IDT_IDTXT_CONFLRESOLVE]*.
  Detta krÑvdes fîr [.IDPNL_CONFIGURE_SWITCH]

_*ètgÑrdat:*_
.ul
- TCP/IP interfacet hos WLAN devicet blir nu riktigt Üterskapat fîr statisk
  konfiguration nÑr radion Üteraktiveras
- [.IDPNL_CONFIGURE_SCRIPT scriptanrop vid uppkopplingshÑndelse]
  anropas nu efter att TCP/IP interfacet Ñr tillgÑngligt
- berÑkningsschemat fîr signalstyrka i procent
  i GenMac Driver Interface Module (DIM) har korrigerats
- nÑr en TCP/IP adressomrÜdeskonflikt upptrÑder under en
  [.IDPNL_CONFIGURE_HYBRID vÑxling frÜn wireless till kabelanslutning i samma nÑtverk eller vice versa],
  kommer de existerande vÑgvalen fîr TCP/IP interfacen som skall omkonfigureras
  nu att raderas och efterÜt bli omkonfigurerade fîr det
  ÜterstÜende TCP/IP interfacet.

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_MAIN]: lade till notering om WPA supplicant
- [.IDPNL_PREREQUISITES]: lade till information om krav fîr WPA kryptering
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY]: lade till information om WPA kryptering
- [.IDPNL_PROPERTIES_PAGETCPIP]: lade till information om ny egenskap *[=IDT_IDCHB_TRIGGERWAN]*
- [.IDPNL_PROPERTIES_PAGETCPIP]: lade till information om egenskap *[=IDT_IDTXT_CONFLRESOLVE]*
- [.IDPNL_CONFIGURE_SECURITY]: lade till information om WPA kryptering
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: lade till information om konfiguration av MTU
- [.IDPNL_CONFIGURE_SCRIPT]: korrigerade information om exekvering av script
- [.IDPNL_CONFIGURE_SWITCH]: Ñndrade rekommendation fîr instÑllning av egenskapen *[=IDT_IDTXT_CONFLRESOLVE]*
  frÜn *[=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]* till *[=IDT_IDSTR_CONFLRESOLVE_AUTO]*
- [.IDPNL_LIMITATIONS]: omarbetad
- [.IDPNL_CREDITS_GENERAL]: lade till Ütskilliga erkÑnnanden

.. ----------------------------------------
.3 Version 2.14
.. ----------------------------------------
.an IDPNL_REVISION_214
.
_*Nytt:*_
.ul
- lade till [.IDPNL_CREDITS_TRANSLATORS sprÜkstîd] fîr Svenska
- [.IDPNL_HOTSPOT_SCAN hotspot scanningsdialogen] kan nu storleksfîrÑndras och
  lagras position och storlek.
- den nya instÑllningen *[=IDT_IDCHB_RADIOSTOP]* pÜ sidan egenskaper
  [.IDPNL_PROPERTIES_PAGERADIO] deaktiverar radion automatiskt,
  om anslutningen upphîr eller inte kan uppnÜs vid programstart
- lade till *setlang.cmd* i [.IDPNL_INSTALL_WIDGET installationspaketet],
  fîr [.IDPNL_INSTALL_NLS att kunna bestÑmma sprÜk som anvÑnds]

_*OnlinehjÑlp:*_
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
  egenskapen fîr (de)aktivering av radio vid programstart Ñr
  nu valbar genom en combobox istÑllet fîr med radioknappar.
- implementerade ny egenskap [.IDPNL_PROPERTIES_PAGERADIO] *[=IDT_IDCHB_RADIOSHUTDOWN]*
- lade till stîd fîr MPTS konfigurationshack
fîr installationsprogrammet
  hos Injoy Firewall

_*ètgÑrdat:*_
.ul
- implementerade saknad kod fîr att lagra egenskapen
  *[=IDT_IDCHB_BEEPRANGE]* hos sidan [.IDPNL_PROPERTIES_PAGEERROR]
  i [=TITLE] anteckningsboken med egenskaper
- ÜtgÑrdade fel i GenMac-modul som hindrade anvÑndning om en WLAN drivrutin inte
  var den fîrsta och enda
- ÜtgÑrdade drivrutin i *[=IDT_IDMEN_HOTSPOT_SCAN]* dialogen fîrhindrade
  aktivering av publik hotspot utan en korresponderande anslutningsprofil.

.. ----------------------------------------
.3 Version 2.12
.. ----------------------------------------
.an IDPNL_REVISION_212
.
_*ètgÑrdat:*_
.ul
- ÜtgÑrdade fel vilket sporadiskt fîrhindrade programmet frÜn att
  fîrfrÜga TCP/IP interface och ledde till statusen
  *[=IDT_IDSTR_STATUS_IPDISABLED]*
- lade till kod fîr att omkonfigurera TP/IP interface med DHCP nÑr
  radio slÜs pÜ igen och inget standard vÑgval Ñr instÑllt fîr det
  givna interfacet.
.
.
  Detta kunde hÑnda om alternativet *[=IDT_IDCHB_EXECSETUP]*
  Ñr valt pÜ sidan [.IDPNL_PROPERTIES_PAGETCPIP] egenskaper,
  och radion slogs av fîre och dÑrmed utfîrs en DISCONNECT hÑndelse.
  LAN konfigurationsscriptet anropas sedan normalt och raderar
  standard vÑgval.

.... ----------------------------------------
.3 Version 2.11
.. ----------------------------------------
.an IDPNL_REVISION_211
.
_*Nytt:*_
.ul
- skapade om sidan [.IDPNL_PROPERTIES_PAGETCPIP] egenskaper
  med nya egenskaper

_*ètgÑrdat:*_
.ul
- ÜtgÑrdade ett fel hos V2.10
.ul compact
  - ledde till îverskrivning av existerande profiler vid
    kopiering eller namnbyte av anslutningprofiler
  - fîrhindrade anslutningsscanning frÜn att starta

_*OnlinehjÑlp:*_
.ul compact
- nya hjÑlppaneler:
  - [.IDPNL_CONFIG]
    - [.IDPNL_CONFIG_CONFIGURE]
    - [.IDPNL_CONFIGURE_PROFILESCAN]
    - [.IDPNL_CONFIGURE_HYBRID]
    - [.IDPNL_CONFIGURE_SWITCH]
- [.IDPNL_PROPERTIES_PAGETCPIP]: adderad hjÑlppanel fîr sidan egenskaper

.. ----------------------------------------
.3 Version 2.10
.. ----------------------------------------
.an IDPNL_REVISION_210
.
_*Nytt:*_
.ul
- ny [.IDPNL_PROPERTIES_PAGEMOUSE aktion] *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  tillagt fîr mus dubbel-klick
- tog bort kod fîr att importera anslutningsprofiler i ett Ñldre format,
  tidigare exporterade av [=TITLE] V1.02.
- lagt till ytterligare strîmningsformat fîr lagring av anslutningsprofiler
  som kan utîkas med fler profilegenskaper i framtiden, emedan en sÜdan
  lagrad strîm fîrblir bakÜtkompatibel.
.
  Det tidigare formatet kommer fortfarande att ha stîd i kommande versioner
  och profiler kommer dessutom att sparas Ñven i den formatet, sÜ att Ñldre
  versioner fortfarande kan lÑsa profiler lagrade av den hÑr eller nyare versioner.
- Modifiering av TCP/IP konfiguration sÜ att med statisk konfiguration hos
  TCP/IP interfacet ett existerande standard vÑgval inte raderas nÑr inom dialogen
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP] ingen standard gatewayadress Ñr specificerad.
- utîkade sidan [.IDPNL_PROPERTIES_PAGESCRIPT] egenskaper med tryckknapparna
.ul compact
  - [=IDT_IDPBS_OPEN] - îppnar scriptkatalogen
  - [=IDT_IDPBS_EDITSCRIPT] - laddar scriptfilen i Systemredigeraren.
  - [=IDT_IDPBS_VIEWLOG] - laddar loggfilen i Systemredigeraren.
.el
- implementerade andra profilsida fîr
  [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2 anslutningsegenskaper]

_*ètgÑrdat:*_
.ul
- vid deaktivering av en anslutningsprofil med manuell TCP/IP konfiguration
  blir TCP/IP interface okonfigurerat innan en annan profil blir aktiverad
- lade till kod fîr rÑtt anrop av [.IDPNL_PROPERTIES_PAGESCRIPT script]
  fîr CONNECT hÑndelsen nÑr radion Üteraktiveras
- ÜtgÑrdade fel, vilket ibland lÑmnade [.FN_VAR_SSID SSID variabeln] tom, nÑr
  [.IDPNL_PROPERTIES_PAGESCRIPT scriptet] anropades vid en [.FN_VAR_EVENT CONNECT hÑndelse].
- ÜtgÑrdade fîljande fel pÜ sidan [.IDPNL_PROPERTIES_PAGESCRIPT scriptegenskaper]
  nÑr en ny katalog Ñr vald via tryckknappen *[=IDT_IDPBS_BROWSE]*:
.ul compact
  - sidan blir uppdaterad korrekt
  - [=TITLE] hoppar inte till status [.IDPNL_STATUS "inget WLAN kort insatt"]
- ÜtgÑrdade fel i GenMac Driver Interfacemodul hindrande frÜn att ansluta till adhoc nÑtverk
- ÜtgÑrdade fel i GenPrism Driver Interfacemodul hindrande frÜn att sÑtta upp en
  anslutning med drivrutinen *IBM miniPCI Prism V2.5 Wireless Card*
- ÜtgÑrdade fel i [.IDPNL_HOTSPOT_SCAN Scanningsdialogen]
.ul compact
  - publika accesspunkter/hotspots kunde inte vÑljas
  - nÑtverk med matchande anslutningsprofiler kunde inte vÑljas ordentligt
  - vid fîrnyelse av en lista med multipla poster hoppade valet till fîrsta posten
  - under vissa omstÑndigheter kunde den aktuella profilen inte ÜterstÑllas till
    *[=IDT_IDSTR_HOTSPOT_PRFNAME]* nÑr dialogen avslutades
.el
- ÜtgÑrdat fel i [.IDPNL_CONFIGURE_SCRIPT_ASYNC asynkront anrop] hos [=TITLE] script,
  ledande till fîrlust av loggdata.
  FrÜn och med nu exekveras endast ett anrop till scriptet i taget. Alla
  fîljande anrop vÑntar i en separat trÜd fîr avslutningen pÜ det fîr nÑrvarande
  exekverande anropet. I dag Ñr inte ordningen hos processningen fîr anrop
  vÑntande i bakgrunden inte garanterad.
- modifierade mnemonics i kontextmenyn fîr att undvika konflikter

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEMOUSE]: lade till information om ny aktion *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  fîr mus dubbel-klick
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
- utîkade installationsprogram *instwgt.cmd* och *instexe.cmd*, sÜ att
TCP/IP bindningsinformation kontrolleras om den Ñr lagrad tidigare
- utîkad [.IDPNL_HOTSPOT_SCAN scanningsdialog]
.ul compact
  - kolumn *Skyddad*
    - Ñndrade rubrik till *Accesstyp*
    - Ñndrade posterna frÜn *0* eller *1* till *privat* och *publik*
  - lade till kolumn fîr *Matchande profiler*
  - om ett nÑtverk Ñr valt, vilket matchar en existerande
    anslutningsprofil med dess SSID och accesstyp, blir profilen aktiverad.
    Om mer Ñn en matchande anslutningsprofil existerar, kommer en
    dialog upp fîr att vÑlja profil som skall anvÑndas
- fîr GenMac drivrutinen Ñr posten *[=IDT_IDMEN_HOTSPOT_CONNECT]* Üter tillagd pÜ menyn *[=IDT_IDMEN_HOTSPOT]*

_*ètgÑrdat:*_
.ul
- fixade trap i [.IDPNL_HOTSPOT_SCAN scanningsdialogen]

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_HOTSPOT_SCAN]: till information om Ñndringar fîr scanningsdialogen
- [.IDPNL_HOTSPOT]: lade till information om Üterplacerad menypost *[=IDT_IDMEN_HOTSPOT_CONNECT]*
- [.IDPNL_HOTSPOT]: lade till information om menypost *[=IDT_IDMEN_HOTSPOT_BROWSER]* tillagt i V2.01

.. ----------------------------------------
.3 Version 2.01
.. ----------------------------------------
.an IDPNL_REVISION_201
.
_*Nytt:*_
.ul
- tillagd post *[=IDT_IDMEN_HOTSPOT_LAUNCHBROWSER]* till menyn *[=IDT_IDMEN_HOTSPOT]*
- modifierade [.IDPNL_HOTSPOT_SCAN scanningsdialogen] fîr att visa alla SSID hos det
  nÑtverk som Ñr anslutet med en tag

_*ètgÑrdat:*_
.ul
- korrigerade felhantering i GenMac Driver Interfacemodul sÜ
  att Intel-kort kan anvÑndas
- fixade fel i huvudmodul och DIM moduler, som fîrhindrade
  konfiguration av TCP/IP interface

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGESCRIPT]: lade till lÑnk till [.IDPNL_CONFIGURE_SCRIPT_FILES]
- [.IDPNL_HOTSPOT_SCAN]: lade till information om Ñndringar hos scanningsdialogen

.. ----------------------------------------
.3 Version 2.00
.. ----------------------------------------
.an IDPNL_REVISION_200
.
_*Nytt:*_
.ul
- Implementation av drivrutinsaccess med ny Driver Interface Modules (DIM),
  och integration av GenMac drivrutin av Willibald Meyer
- vid nedkoppling raderas vÑg till standard gateway
- konfiguration av TCP/IP interface per drivrutin Ñr inte lÑngre nîdvÑndig

_*ètgÑrdat:*_
.ul
- anpassade storlek pÜ text i vÑlkomstdialog
- vid start av profilvalsdialog, avmarkeras den profil som fîr nÑrvarande Ñr aktiv
- hotspotmenyn blir deaktiverad nÑr radion deaktiveras
- vid val av menyposten *[=IDT_IDMEN_SCANCONNECTION]* efter att hotspot mode
  aktiverades med *[=IDT_IDMEN_HOTSPOT_CONNECT]*, fîll [=TITLE] i en Ñndlîs loop
  anvÑndande 100% CPU, om ingen
anslutningsprofil var aktiverad fîr
  [.IDPNL_CONFIGURE_PROFILESCAN connection scan]. Detta har ÜtgÑrdats.

_*OnlinehjÑlp:*_
.ul compact
- TCP/IP: lade till kommentarer om automatiskt TCP/IP interfaceval

.. ----------------------------------------
.3 Version 1.20
.. ----------------------------------------
.an IDPNL_REVISION_120
.
_*Nytt:*_
.ul
- grundlÑggande stîd fîr skins
  - lade till sidan [.IDPNL_PROPERTIES_PAGEDISPLAY2 visning] egenskaper,
    vilken visar de aktuellt anvÑnda statussymbolerna och tillÜter laddning av ett nytt set bitmappar
  - lade till stîd fîr Drag&SlÑpp fîr att [.IDPNL_CHANGEBITMAPS byta ut statussymboler] med
    anvÑndarens egna. Fîr ÑndamÜlet kan en mapp innehÜllande bitmappsfilerna slÑppas pÜ fînstret hos [=TITLE]
- utîkningar fîr statussymbolhantering
  - nÑr en anvÑndares bitmappsfil fîr en statussymbol inte innehÜller en bitmapp i
    [.IDPNL_PROPERTIES_PAGEDISPLAY konfigurerad storlek] (16x16 eller 20x20 pixel), kommer
    den existerande bitmappen att bli skalad till konfigurerad storlek.
  - statussymbolerna kan nu roteras genom att bestÑmma rotationen pÜ den
    fîrsta sidan med [.IDPNL_PROPERTIES_PAGEDISPLAY visning] egenskaper.
- TCP/IP konfiguration
  - modifierad hantering fîr TCP/IP interface konfigurerade via DHCP. NÑr radio Ñr
    deaktiverad eller Wireless LAN devicet urpluggat, deaktiveras enbart TCP/IP interfacet
    istÑllet fîr att tappa sin konfiguration. Detta undviker onîdiga och tidskrÑvande omkonfiguationer
    av TCP/IP interface via DHCP nÑr radio aktiveras eller Wireless LAN devicet pluggas in igen.
- tillagd tryckknapp *[=IDT_IDPBS_BROWSE]* pÜ sidan [.IDPNL_PROPERTIES_PAGESCRIPT Script]
  egenskaper fîr val av scriptkatalog
- nu visas vid fîrsta start av en ny version hos det fristÜende exekverbara programmet
  en vÑlkomstdialog. Tidigare, gjordes detta bara vid den allra fîrsta starten av programmet pÜ ett givet system.
- [.IDPNL_INSTALL_WIDGET installationsscriptet] *instexe.cmd*
  fîr det fristÜende exekverbara programmet skapar nu en undermapp inom
  WPS mappen hos [=TITLE], innehÜllande en skugga av det medfîljande
  statussymbolsetet *Smiley*. En ytterligare hjÑlpikon refererar till onlinehjÑlpen fîr att
  kunna konfigurera statussymboler med Drag&SlÑpp.

_*ètgÑrdat:*_
.ul
- den modifierade storleken hos [.IDPNL_STATUS status symbols]
  lÑstes inte korrekt vid en omstart
- implementerade en lîsning fîr en mîjlig trap i Script-motorn, orsakad av
  en skadad miljîvariabel C1, som modifierats antingen av Scitech Display Doctor,
  Scitech Snap drivrutinen eller nÜgon annan installerad GRADD modul i original
  CONFIG.SYS miljîn (det Ñr inte riktigt klart Ñnnu vilken drivrutin som Ñr skyldig).
  Detta kunde endast hÑnda om mer Ñn en standard GRADD modul var installerad,
  som t.ex. en ytterligare WarpOverlay.
.
  I CONFIG.SYS separeras fortfarande multipla GRADD modulnamn i vÑrdet hos
  C1 variabel med komman, men i det kîrande systemet separerar dom av
  ogiltiga (!) zero bytes. Detta har en oînskad inverkan pÜ kodmanipuleringen
  hos miljîvarablerna fîr scriptmotorn.

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: lade till rotation av statussymboler
- [.IDPNL_PROPERTIES_PAGEDISPLAY2]: ny hjÑlppanel pÜ ny sida med egenskaper
- [.IDPNL_CHANGEBITMAPS]: ny panel om Drag&SlÑppfunktion
- [.IDPNL_CHANGEBITMAPS_DIALOG]: hjÑlppanel fîr ny dialog
- [.IDPNL_PROPERTIES_PAGESCRIPT]: lade till notering fîr tryckknapp *[=IDT_IDPBS_BROWSE]*

.. ----------------------------------------
.3 Version 1.12
.. ----------------------------------------
.an IDPNL_REVISION_112
.
_*Nytt:*_
.ul
- fîr [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manuell TCP/IP konfiguration]
  inom en anslutningsprofil kan [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP fler TCP/IP alternativ]
  stÑllas in fîr standard gateway och Domain Name service
- [.IDPNL_STATUS statussymboler] Ñr nu
  - visade i storlek av mini-ikoner/systemikoner av 16x16 eller 20x20 pixels,
    i enlighet med skÑrmupplîsningen (96dpi eller 120 dpi), det kan ocksÜ
    [.IDPNL_PROPERTIES_PAGEDISPLAY îverskridas] av anvÑndaren.
  - (vertikalt centerad ocksÜ inom XCenter widget
- vid fîrsta starten hos det fristÜende exekverbara programmet visas en
  vÑlkomstdialog, och programfînstret blinkar tills man klickar pÜ det med musen.
  Detta fîrenklar fîr nybîrjare att hitta det lilla programfînstret.

_*OnlinehjÑlp:*_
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
- Nu upptÑcks ocksÜ IP adressomrÜdeskonflikter, nÑr nÜgra andra
  interface Ñr konfigurerade till en TCP/IP adress med samma omrÜde som
  interface hos Wireless LAN device
.
  (innan omrÜdet kontrollerades endast vid tidpunkten nÑr TCP/IP
  interfacet hos Wireless LAN device blev konfigurerat)

_*ètgÑrdat:*_
.ul
- Konfigurationen via DHCP fungerade inte om nÜgot annat TCP/IP interface
  var tidigare konfigurerat med ett *dhcpstrt* kommando. I sÜdana fall
  fîrblev TCP/IP interfacet hos Wireless LAN device deaktiverat.


.. ----------------------------------------
.3 Version 1.10
.. ----------------------------------------
.an IDPNL_REVISION_110
.
_*Nytt:*_
.ul
- lade till [.IDPNL_HOTSPOT hotspot mode] och en funktion fîr att skapa en
  [.IDPNL_HOTSPOT_NEWPROFILE ny profil] frÜn en anslutning till en hotspot
- lade till funktion fîr av- eller omkonfiguration av TCP/IP interface
- lade till funktion fîr att anropa ett script vid nerkopplings och uppkopplingshÑndelser
- lade till upptÑckt av TCP/IP adressomrÜdeskonflikter fîr fall, dÑr
  TCP/IP interface hos Wireless LAN device skall konfigureras fîr samma adressomrÜde
  som nÜgra andra TCP/IP interface i systemet
- lade till ny instÑllningar fîr egenskaper:
.ul compact
  - ny sida fîr [.IDPNL_PROPERTIES_PAGERADIO] instÑllningar
  - ny sida fîr [.IDPNL_PROPERTIES_PAGESCRIPT] instÑllningar
  - ny egenskap *[=IDT_IDCHB_BEEPRANGE]* pÜ sidan [.IDPNL_PROPERTIES_PAGEERROR]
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
- [=TITLE] lÑgger nu till standard Ñndelse ***.wlp* fîr namn pÜ filer, till
  vilka anslutningsprofiler Ñr [.IDPNL_PROFILE exporterade], om ingen filnamnsÑndelse
  har specificerats. Fîr att kunna lagra till en fil utan en filnamnÑndelse,
  specificera en punkt i slutet av filnamnet.
- lÑgger till Wireless LAN drivrutinstiteln hos tooltipstexten om inget kort Ñr upptÑckt

_*ètgÑrdat:*_
.ul
- fîr att kunna byta ut XCenter Widget DLL Ñr det nu tillrÑckligt att stÑnga alla
  XCenter instanser. Tidigare, krÑvdes det en omstart av Workplace Shell.
- krypteringsdata skickas nu till Wireless LAN drivrutinen enbart om den
  rapporterats stîdja kryptering. Om den skickades ivÑg tidigare, lÑmnade
  detta [=TITLE] i ett obestÑmt tillstÜnd
- vÑxling mellan Wireless LAN drivrutinen fungerar nu korrekt
- ÜtgÑrdade fel vid Üngra pÜ sidan med egenskaper [.IDPNL_PROPERTIES_PAGEDEVSELECT]
- vid konfiguration av TCP/IP interface hos Wireless LAN device, tîms nu ocksÜ ARP cache
- [.IDPNL_PROFILE anslutningsprofil dialog med val] tillÜter inte lÑngre
  att radera den fîr nÑrvarande aktiva anslutningsprofilen
- tooltiptexten kommer inte lÑngre att modifieras om muspekaren inte befinner sig îver widgeten
- hantering av DHCP konfiguration och ÜterlÑmning av DHCP lÜn omarbetat och optimerat
- lagring av data med egenskaper omdesignat, fîrhindrande
  inkompatibiliteter mellan
  framtida versioner
- [=TITLE] kommer nu ocksÜ att ladda statusstrÑngar i andra sprÜk Ñn engelska
- omarbetade notifieringspip vid hÑndelserna komma inom och utom rÑckhÜll

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_STATUS]: lade till information om nya statussymboler
- [.IDPNL_PROPERTIES_PAGERADIO]: ny sida med egenskaper
- [.IDPNL_PROPERTIES_PAGEERROR]: lade till nya egenskaper fîr pip vid rÑckhÜllsÑndringar
- [.IDPNL_PROPERTIES_PAGESCRIPT]: ny sida med egenskaper
- [.IDPNL_HOTSPOT]: ny sida fîr hotspot mode
- [.IDPNL_MOUSEACTIONS] och
.
  [.IDPNL_EXEOPTIONS]: lade till information om flyttning av fristÜende program med musknapp 1
- [.IDPNL_LIMITATIONS]: tog bort information angÜende problem vid utbyte
av XCenter Widget DLL

.. ----------------------------------------
.3 Version 1.03
.. ----------------------------------------
.an IDPNL_REVISION_103
.
_*Nytt:*_
.ul
- [=TITLE] kan nu hantera fler Ñn fyra anslutningsprofiler.
.at fc=red
  Anslutningsprofiler lÑsta och lagrade med [=TITLE] Ñr dÑrfîr inte lÑngre
  bakÜtkompatibla med de hos den Ñldre applikationen *WifiState*,
  som Ñr en del av vissa Wireless LAN drivrutinspaketeringar.
.at
- [=TITLE] exekverar DHCP konfiguration endast om TCP/IP interfacet inte
  har samma IP adress som efter den senast lyckade DHCP konfigurationen.
- Den fristÜende versionen av [=TITLE] kan nu visas [.IDPNL_EXEOPTIONS i stîrre storlek]
- Tooltiptext har arbtetats om inkluderar nu ocksÜ
  System Service Identifier (SSID) hos WLAN partner sÜ vÑl som îverfîringhastighet
- DCHP hanteringsbegÑran har arbetats om, sÜ ingen DHCP begÑran utfîrs om den
  senast begÑrda adressen fortfarande Ñr konfigurerad fîr TCP/IP interface

_*ètgÑrdat:*_
.ul
- [.IDPNL_INSTALL_WIDGET Installationsscripten]
  instwgt.cmd och instexe.cmd laddar nu REXXUTIL funktionerna korrekt

_*OnlinehjÑlp:*_
.ul compact
- [.IDPNL_PROFILE]: modifierat fîr att Üterspegla den nya hanteringen av anslutningsprofiler
- [.IDPNL_STATUS]: lade till statussymbol fîr redan aktiv [=TITLE]
- [.IDPNL_INSTALL_WIDGET]: Lade till not om TCP/IP konfiguration anvÑndande [=TITLE]
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: Lade till ny villkorad DHCP konfiguration
- [.IDPNL_EXEOPTIONS]:  Lade till not om ny funktion att visa [=TITLE] i stîrre storlek
- [.IDPNL_HOTSPOT]:  Lade till information om upptÑckt av publika Wireless LAN

.. ----------------------------------------
.3 Version 1.02
.. ----------------------------------------
.an IDPNL_REVISION_102
.
Fîrsta publika utgÜvan


.. ################
.include trademarks.sve
.. ################

.. =============================================================================
.2 ErkÑnnanden
.. =============================================================================
.an IDPNL_CREDITS
.
[=TOPICS]
.su V30

.. ----------------------------------------
.3 AllmÑnna erkÑnnanden
.. ----------------------------------------
.an IDPNL_CREDITS_GENERAL
.
ErkÑnnande gÜr till:
.ul
- Jouni Malinen [mailto:jkmaline@cc.hut.fi] fîr skapandet av
.sl
- [http://hostap.epitest.fi WPA Supplicant]
.el
- Jonas Buys fîr produkttestning av [=TITLE]
- Robert Lalla fîr hjÑlp med att korrigera berÑkningsschemat
  fîr signalstyrka i procent hos GenMac Driver Interface Module (DIM)
- Hermann Ulrichskîtter fîr test av GenMac Driver Interface Modulen
  och ÜtgÑrdat en bugg i den, sÜ vÑl som fîrslag till utîkning av
  onlinehjÑlpen
- Thorolf Godawa fîr test av GenMac Driver Interface Modulen och
  buggrapporter

.. ----------------------------------------
.3 ErkÑnnanden till îversÑttare
.. ----------------------------------------
.an IDPNL_CREDITS_TRANSLATORS
.
Fîljande personer stîder [=TITLE] genom att îversÑtta kÑllorna
till respektive sprÜk:

.pl tsize=15 break=none
- *SprÜk*
= *ôversÑttare*
- Tyska
= Christian Langanke [mailto:cla@clanganke.de]
- Svenska
= Bjîrn Sîderstrîm [mailto:bjorso@bjorso.com]
.. - Franska
.. = Guillaume Gay [mailto:guillaume.gay@bigfoot.com]
- Italienska
= Gabriele Gamba [mailto:ggamba@tiscali.it]
- HollÑndska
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
.2 Appendix: AnvÑnda sjÑlv-definierade statussymboler
.. =============================================================================
.an IDPNL_APPENDIXOWNBITMAPS
.in __dragdrop
.
AnvÑndar-definierade statusbitmappar mÜste finnas i bitmappsfiler i en mapp
dÑr dessa filer mÜste fîlja ett visst namnschema. Sedan kan den
mappen [.IDPNL_CHANGEBITMAPS laddas] i [=TITLE].

Det Ñr inte absolut nîdvÑndigt att erbjuda en bitmappfil fîr alla statussymboler
i en sÜdan katalog. I det fallet kommer de symboler som korresponderar till de
saknade filerna inte att modiferas.

Filerna i mappen mÜste inkludera bitmappar i 16x16 och/eller 20x20 pixels,
den bitmapp som anvÑnds fîr visning av en symbol bestÑms av
.ul compact
- bitmapp(ar) som finns i filen och
- den [.IDPNL_PROPERTIES_PAGEDISPLAY konfigurerade storleken] (16x16 eller 20x20 pixel)

NÑr den anvÑndar-erbjudna bitmappsfilen fîr en statussymbol inte innehÜller nÜgon
bitmapp i den konfigurerade storleken, kommer (en av) de existerande bitmapp(arna)
att skalas till konfigurerad storlek. Eftersom den inbyggda Presentation Manager funktionen
anvÑnds fîr det, kan det se fult ut, sÜ det Ñr troligtvis ett bÑttre alternativ att erbjuda en bitmapp i înskad storlek.

Dessutom, mÜste bitmappsfilerna ha fîljande filnamn fîr att kunna anvÑndas
.
(fîr bÑttre orientering visas standardsymbolerna hÑr):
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
= Script.bmp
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

