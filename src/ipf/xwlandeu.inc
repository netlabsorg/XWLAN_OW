.. ***************************** Module Header *******************************
..
.. Module Name: xwlandeu.inc
..
.. Wireless LAN Monitor help source include file
.. Requires HyperText/2 package to compile
..
.. Copyright (c) WLan Project 2003
..
.. $Id: xwlandeu.inc,v 1.185 2009-11-13 12:50:03 cla Exp $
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
Dies ist die Onlinehilfe fÅr den [=TITLE]. Dieses Programm bietet die folgenden
Funktionen:
.ul compact
- öberwachung des Status Ihrer Wireless LAN-Verbindung
- mehrere Verbindungsprofile, die jeweils exportiert und importiert werden kînnen
- optionale Konfiguration der TCP/IP-Schnittstelle der Wireless LAN-Einheit
- automatische Verbindungssuche beim Start
- WEP-[.IDPNL_CONFIGURE_SECURITY VerschlÅsselung]
- WPA und WPA2 [.IDPNL_CONFIGURE_SECURITY VerschlÅsselung] mit dem
  [http://hostap.epitest.fi WPA Supplicant] fÅr
  [.IDPNL_PREREQUISITES GenMac]-kompatible Wireless LAN-GerÑte
- automatische Generierung von WEP-SchlÅsseln
- [.IDPNL_HOTSPOT AufspÅren] von îffentlichen Wireless LANs
- AusfÅhren eines [.IDPNL_CONFIGURE_SCRIPT Scripts] bei Verbindungsauf- und abbau

Der [=TITLE] ist sowohl als XCenter Widget als auch als alleinstehendes Programm
verfÅgbar. Wenn entweder *XWorkplace* oder die in in *eComStation* V1.1 oder hîher
enthaltene OEM-Version namens *EWorkplace* installiert ist, wird wegen der besseren
Integration des Monitors in die BenutzeroberflÑche die Verwendung des XCenter Widgets
empfohlen.

[=TOPICS]
.su 1

.. ################
.include copyright.deu
.. ################

.. ----------------------------------------
.2 Voraussetzungen
.. ----------------------------------------
.an IDPNL_PREREQUISITES
.
Die folgenden Voraussetzungen gelten fÅr die aktuelle Version des [=TITLE]:
.ul
- *OS/2 Warp 4* oder besser
- installiertes *XWorkplace* oder *EWorkplace* (in *eComStation* V1.1 oder hîher
  enthaltene OEM-Version) fÅr das xwlan widget
- ISC DHCP client (dhclient.exe) in einem Verzeichnis welches im PATH enthalten ist. Installieren sie diesen mit
  "yum install dhclient" (http://rp.netlabs.org/release/00/ix86/ix86/dhclient-3.1-2.oc00.ix86.rpm.
  Mîglicherweise funktioniert auch http://download.smedley.info/Dhcp-client-preview2.zip. Dieses Paket wurde jedoch nicht getestet)

Die folgenden Voraussetzungen gelten fÅr die Benutzung der
[.IDPNL_CONFIGURE_SECURITY WPA- und WPA2-VerschlÅsselung]
mit dem [http://hostap.epitest.fi WPA Supplicant], der Teil des
[=TITLE]-Pakets ist:
.ul
- WPA Supplicant 2.0. Die mitgelieferte Version ist aus dem Paket von Paul Smedley - http://os2ports.smedley.id.au/index.php?page=wpa-supplicant
  wpa__supplicant.exe mu· im Verzeichnis sein in dem auch die xwlan **.dim Dateien installiert sind. öblicherweise ist dies
  \xworkplace\plugins\xcenter\xwlan\ bzw. im Verzeichnis in dem wlanstat.exe installiert ist.
- GenMac [=__WPA_GENMAC_MINVERSION_LIT__]
- Runtime Bibliothek [=__WPA_REQUIRED_LIBC_VERSION__]
.
  Diese Bibliothek wird durch eComStation [=__WPA_REQUIRED_LIBC_ECSINST__]
  oder hîher automatisch mitinstalliert.
  Installieren Sie fÅr OS/2 oder Ñltere Versionen von eComStation die
  [ftp://ftp.netlabs.org/pub/libc/libc-0.6.5-csd5.zip runtime DLL]
  vom Netlabs RPM repository 'yum install libc'
  in einem der Verzeichnisse der LIBPATH-Anweisung der config.sys.

.. ----------------------------------------
.2 Installation
.. ----------------------------------------
.an IDPNL_INSTALL
.
[=TOPICS]
.su V30 u

.. ----------------------------------------
.3 [=BASETITLE] installieren
.. ----------------------------------------
.an IDPNL_INSTALL_WIDGET
.
Das Paket wird mit den folgenden Dateien ausgeliefert:
.pl compact break=none tsize=15 bold
- instwgt.cmd
= Installationsprogramm fÅr das XCenter Widget
- instexe.cmd
= Installationsprogramm fÅr das alleinstehende Programm
- setlang.cmd
= Programm zum [.IDPNL_INSTALL_NLS Festlegen der verwendeten Sprache]
- readme.cmd
= Startscript fÅr Online-Hilfedateien
- file__id.diz
= Beschreibungsdatei fÅr das Paket in englischer Sprache
- xcenter\**
= Unterverzeichnis mit Programm-, Script und Hilfedateien

Entpacken Sie das Paket in ein leeres Verzeichnis und fÅhren
Sie entweder *instwgt.cmd* oder *instexe.cmd* aus, um den [=TITLE]
als XCenter Widget oder als alleinstehendes Programm zu installieren.

Wenn entweder *XWorkplace* oder die in in *eComStation* V1.1 oder
hîher enthaltene OEM-Version namens *EWorkplace* installiert ist,
wird wegen der besseren Integration des Monitors in die
BenutzeroberflÑche die Verwendung des XCenter Widgets empfohlen.

.at fc=red
[=NOTE]
.ul compact
- Es wird dringend emfpohlen, fÅr die TCP/IP-Schnittstelle, die von der
  Wireless LAN-Einheit verwendet wird, keine Einstellungen innerhalb des
  *TCP/IP-Konfigurationsprogramms* vorzunehmen, sondern hierfÅr ausschliesslich das
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP Eigenschaften-Notizbuch eines Verbindungsprofils]
  zu verwenden.
.at

.. ----------------------------------------
.3 Nationale SprachunterstÅtzung (NLS)
.. ----------------------------------------
.an IDPNL_INSTALL_NLS
.
Dieses Paket enthÑlt Nationale SprachunterstÅtzung (NLS)
fÅr die englische, deutsche und schwedische Sprache.

Die Sprache wird entsprechend der Sprache Ihres Betriebssystems
gewÑhlt. Wenn die Sprache Ihres Betriebssystems nicht von
[=TITLE] unterstÅtzt wird, wird die englische Sprache als
Standardsprache verwendet.

Wenn die Sprache Ihres Betriebssystems noch nicht vom [=TITLE]
unterstÅtzt wird oder nicht fÅr Sie geeignet ist, kînnen Sie die
verwendete Sprache festlegen, indem Sie das Programm *setlang.cmd*
ausfÅhren. FÅhren Sie es mit den folgenden Parametern aus:
.pl bold tsize=3
- <kein Prarameter>
= zeigt die gegenwÑrtig verwendete Sprache an
- **
= lÑsst den [=TITLE] die Standard-Sprache verwenden
- #xxx#
= gibt den Sprachkode fÅr die zu verwendende Sprache an
.
 GÅltige Kodes sind: eng deu sve ita nld esp

.. ----------------------------------------
.2 Benutzung
.. ----------------------------------------
.an IDPNL_USAGE
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 Monitor Statusanzeige
.. ----------------------------------------
.an IDPNL_STATUS
.
Dies sind die Statussymbole, die im
[=TITLE] angezeigt werden (die tatsÑchlich
angezeigten Symbole kînnen im Aussehen je nach
Bildschirmauflîsung hiervon abweichen).
Diese Symbole kînnen durch benutzerdefinierte
Symbole [.IDPNL_CHANGEBITMAPS ersetzt] werden.
.pl break=none tsize=5
-
.bi wlan-nocard.bmp
= Keine WLAN-Karte eingesteckt
-
.bi wlan-nodriver.bmp
= kein WLAN-Einheitentreiber installiert
-
.bi wlan-disabled.bmp
= Funk ist deaktiviert
-
.bi wlan-ipdisabled.bmp
= TCP/IP-Schnittstelle ist deaktiviert
-
.bi wlan-nonet.bmp
= verbunden, aber ausser Reichweite
-
.bi wlan-searching.bmp
= Verbindungssuche mit dem aktiven Verbindungsprofil
-
.bi wlan-scanning.bmp
= Verbindungssuche mit dem aktiven Verbindungsprofil, wobei nach
  einer vom Benutzer bestimmten Zeitdauer zum nÑchsten Verbindungsprofil
  umgeschaltet wird (welches in die Verbindungssuche mit aufgenommen wurde)
-
.bi wlan-configuring.bmp
= Konfiguration der IP-Schnittstelle
.
 (das kann bei Verwendung von DHCP lÑnger dauern)
-
.bi wlan-script.bmp
= AusfÅhren des Scripts bei Erstellen/Abbauen der Verbindung
-
.bi wlan-100.bmp
= Verbunden, 81 bis 100% SignalstÑrke
-
.bi wlan-80.bmp
= Verbunden, 61 bis 80% SignalstÑrke
-
.bi wlan-60.bmp
= Verbunden, 41 bis 60% SignalstÑrke
-
.bi wlan-40.bmp
= Verbunden, 21 bis 40% SignalstÑrke
-
.bi wlan-20.bmp
= Verbunden, 1 bis 20% SignalstÑrke
-
.bi wlan-nodataaccess.bmp
= Zugriff werweigert, da der [=TITLE] bereits aktiv ist

.. ----------------------------------------
.3 Mausaktionen
.. ----------------------------------------
.an IDPNL_MOUSEACTIONS
.
Der [=TITLE] unterstÅtzt die folgenden Mausaktionen:
.ul
- ein Klick mit Mausknopf Mausknopf Zwei auf das Widget
  startet das KontextmenÅ
- ein Doppelklick mit Mausknopf Eins auf das Widget
  fÅhrt die Aktion aus, die auf der [.IDPNL_PROPERTIES_PAGEMOUSE]
  Seite des [.IDPNL_PROPERTIES Eigenschaften-Notizbuchs] definiert ist.
- wenn der Mauszeiger Åber das Widget bewegt wird, erscheint eine
  Anzeige mit dem gegenwÑrtigen Status des Widgets bzw. der
  ausgewÑhlten Wireless LAN-Einheit. Die Wireless LAN-Einheit
  kan auf der [.IDPNL_PROPERTIES_PAGEDEVSELECT] Seite des
  [.IDPNL_PROPERTIES Eigenschaften-Notizbuchs] ausgewÑhlt werden.

ZusÑzlich kann das Fenster des [.IDPNL_EXEOPTIONS alleinstehenden Programms]
mit Mausknopf Eins verschoben werden.

.. ----------------------------------------
.3 Monitor-Eigenschaften
.. ----------------------------------------
.an IDPNL_PROPERTIES
.res 100
.
Das Eigenschaften-Notizbuch des [=TITLE]s
enthÑlt die folgenden Seiten:
.su 1 H50

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGERADIO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGERADIO
.res 99
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die Funkeigenschaften fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_RADIOSTARTUP]
= wÑhlt die Aktion aus, die bei Programmstart
  ausgefÅhrt wird
.. ------------------
.pl [=PARMLIST_PARMS]
  - [=IDT_IDSTR_RADIOPROFILE]
  = wÑhlen Sie diese Option, damit [=TITLE] den Funk bei Programmstart nur dann aktiviert,
    wenn er zum Zeitpunkt des letzten Programmendes aktiviert war. Eine Deaktivierung
    durch die Option *[=IDT_IDCHB_RADIOSHUTDOWN]* wird hierbei nicht berÅcksichtigt
  - [=IDT_IDSTR_RADIOON]
  = wÑhlen Sie diese Option, damit [=TITLE] den Funk bei Programmstart
    immer aktiviert
  - [=IDT_IDSTR_RADIOOFF]
  = wÑhlen Sie diese Option, damit [=TITLE] den Funk bei Programmstart
    immer deaktiviert
.el
.. ------------------
- [=IDT_IDCHB_RADIOSHUTDOWN]
= wÑhlen Sie diese Option, wenn bei Programmende der Funk aktiviert werden soll
.. ------------------
- [=IDT_IDCHB_RADIOSTOP]
= wÑhlen Sie diese Option, wenn der Funk aktiviert werden soll,
  sobald eine Verbindung verloren geht, oder nach Programmstart
  keine Verbindung aufgebaut werden kann
.. ------------------
- [=IDT_IDTXT_RADIOSTOPWAIT]
= diese Einstellung legt die Anzahl von Minuten fest, die
  ohne Verbindung abgewartet werden soll, bevor der Funk automatisch
  deaktiviert wird

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGESCAN]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGESCAN
.res 101
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die folgenden Verbindungseigenschaften fÅr alle Profile fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_SCANONSTARTUP]
= wÑhlen Sie diese Option, wenn Sie den [=TITLE] veranlassen mîchten,
  beim Start alle Profile zu durchsuchen, um eine Verbindung zu erhalten
- [=IDT_IDCHB_SCANONREINSERT]
= wÑhlen Sie diese Option, wenn Sie den [=TITLE] veranlassen mîchten,
  alle Profile zu durchsuchen, um eine Verbindung zu erhalten,
  sobald eine Wireless LAN-Einheit mit dem System verbunden wird.
  Diese Einstellung macht nur Sinn fÅr entfernbare Wireless LAN-Einheiten
  wie z.B. PCMCIA-Karten oder USB-Einheiten.
- [=IDT_IDTXT_SCANINTERVAL]
= diese Einstellung legt die Anzahl von Sekunden fest, die bei der
  Verbindungssuche abgewartet werden soll, bevor das nÑchste
  Verbindungsprofile ausgewÑhlt wird
- [=IDT_IDTXT_SCANRETRIES]
= diese Einstellung legt die Anzahl von Wiederholungen beim Suchen von
  Verbindungen fest. Bei jeder Wiederholung testet der [=TITLE] jedes
  Profil, welches das Attribut *[=IDT_IDCHB_INCLUDEINSCAN]* gesetzt hat.

.at fc=red
[=NOTE]
.ul compact
- um die Funktion zur Verbindungssuche verwenden zu kînnen, mu· mindestens
  fÅr ein Verbindungsprofil das Attribut *[=IDT_IDCHB_INCLUDEINSCAN]* gesetzt sein.
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDEVSELECT]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDEVSELECT
.res 102
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die zu verwendende Wireless LAN Einheit fest
und zeigt ausserdem Treiberversion und FÑhigkeiten
des Treibers an:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_DRVSELECT]
= wÑhlt zwischen den installierten Einheitentreibern aus,
  die die vorhandenen Wireless LAN Einheiten steuern.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGETCPIP] 1/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGETCPIP
.res 103
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die Eigenschaften fÅr die Konfiguration der
TCP/IP-Schnittstelle fÅr die Wireless LAN-Einheit fest.
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_TRIGGERWAN]
= wÑhlen Sie diese Option, damit [=TITLE] nach dem kabellosen Verbindungsaufbau
  sofort eine Verbindung mittels einem am Wireless LAN Router angeschlossenen
  WAN-Anschluss (Internet) aufbaut. Dies geschieht mittels eines DNS-Requests.
.
  Hiermit kann ggfs. eine WÑhl- bzw. DSL-Verbindung geîffnet werden, die
  sonst erst nach der ersten TCP/IP-Andorderung durch den Client aufgebaut
  wird. Dies ist nur sinnvoll, wenn eine hinter dem Wireless LAN Router
  existierende WÑhl-/DSL-Verbindung keine unnîtigen Kosten verursacht,
  weil diese Verbindung entweder wirklich sofort benîtigt wird oder
  per Flatrate abgerechnet wird.
- [=IDT_IDCHB_EXECSETUP]
= wÑhlen Sie diese Option, damit [=TITLE] Teile der *LAN Konfiguration*
  (setup.cmd) ausfÅhrt, wenn eine Wireless LAN-Verbindung beendet wird.
.
  Dies setzt die Konfiguration der TCP/IP-Schnittstellen und Routen
  auf den Zustand nach dem Systemstart zurÅck, und ist insbesondere
  nÅtzlich bei der [.IDPNL_CONFIGURE_SWITCH Umschaltung
  zwischen kabelloser und kabelgebundener Verbindung zum selben Netzwerk].
.
.
  Da das Skript zur LAN Konfiguration normalerweise den Standardleitweg
  lîscht, kann bei erneuten Verbindungsaufbau die Rekonfiguration
  der TCP/IP-Schnittstelle notwendig werden, selbst wenn das
  DISCONECT-Ereignis nur durch Ausschalten des Funks generiert wurde
  (dies wÅrde sonst nur zur temporÑren Deaktivierung der
  TCP/IP-Schnittstelle fÅhren, und deshalb keine Rekonfiguration erfordern)
..
- [=IDT_IDTXT_CONFLRESOLVE]
= wÑhlt die Aktion aus, die bei einem TCP/IP-Addressraumkonflikt
  zwischen der Wireless LAN und einer anderen LAN-Schnittstelle
  ausgefÅhrt werden soll
.ul compact
  - [=IDT_IDSTR_CONFLRESOLVE_PROMPT]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPWLAN]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]
  - [=IDT_IDSTR_CONFLRESOLVE_AUTO]
.el
..
- [=IDT_IDCHB_GATEWAYNAME]
= wÑhlen Sie diese Option, damit die TCP/IP-Adresse des Wireless LAN Routers
  zur Datei %ETC%\hosts hinzugefÅgt wird, wenn die Verbindung aufgebaut wurde
- [=IDT_IDTXT_GATEWAYNAME]
= Gegen Sie den Namen ein, der verwendet wird, um die TCP/IP-Adresse des
  Wireless LAN Routers zur Datei %ETC%\hosts hinzuzufÅgen
- [=IDT_IDCHB_SETLLAADDRESS]
= wÑhlen Sie diese Option, damit fÅr die TCP/IP-Schnittstelle des
  kabellosen Netzwerkadapters eine LLA-Adresse (169.254/16) gesetzt wird,
  wenn eine Wireless LAN-Verbindung beendet wird.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGETCPIP2] 2/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGETCPIP2
.res 1031
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die Eigenschaften fÅr die Konfiguration des
DHCP-Clients fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_DHCPCONFIGURE]
= wÑhlen Sie diese Option, damit der [=TITLE] den DHCP Client konfiguriert.
  Damit wird  die [.IDPNL_CONFIGURE_DHCP DHCP Client Konfigurationsdatei]
  vor jeder Anforderung eines DHCP-Lease neu geschrieben
- [=IDT_IDCHB_DHCPRESETCLIENTDB]
= wÑhlen Sie diese Option, um die DHCP Client Datenbank vor jeder
  Anforderung eines DHCP-Lease zurÅckzusetzen. Dies kann bei Problemen helfen,
  wenn der DPCH-Lease nicht erneuert werden kann, und nur eine Neuanforderung
  funktioniert
- [=IDT_IDCHB_DHCPLOG]
= wÑhlen Sie diese Option, damit der DHCP Client eine Logdatei anlegt. öblicherweise sollte diese Option gewÑhlt werden
  damit der DHCP client im Hintergrund (detached) gestartet wird. Wenn sie die Meldungen des DHCP clients lieber in einem
  eigenen Fenster verfolgen wollen anstatt die Logdatei zu erstellen, deaktivieren sie diese Option.
- [=IDT_IDTXT_DHCPLOGFILE]
= wÑhlen Sie diese Option, um die Logdatei festzulegen
- [=IDT_IDCHB_DHCPRESETLOG]
= wÑhlen Sie diese Option, um die Logdatei vor jeder Anforderung eines
  DHCP-Lease zurÅckzusetzen
.an IDT_IDCHB_DHCLIENTBEEP
- [=IDT_IDCHB_DHCLIENTBEEP]
= wÑhlen Sie diese Option, um einen Signalton bei erfolgreichem Verbindungsaufbau zu
  erhalten und die Warntîne vom dhclient einzuschalten
.an IDT_IDCHB_DHIFOVERRIDE
- [=IDT_IDCHB_DHIFOVERRIDE]
= wÑhlen Sie diese Option, um fÅr den DHCP Client eine alternative Schnittstelle zu verwenden. Dies kann notwendig sein, wenn GENMAC
  eine falsche Schnittstellennummer meldet. Bei Konfigurationen zusammen mit der Injoy Firewall und dem virtuellen switch Treiber von
  Virtual PC, wurde ein solcher GENMAC Fehler beobachtet.
.an IDT_IDTXT_DHIFOVERRIDENR
- [=IDT_IDTXT_DHIFOVERRIDENR]
= wÑhlen Sie diese Option, um fÅr den DHCP Client eine alternative Schnittstelle zu verwenden. Dies kann notwendig sein, wenn GENMAC
  eine falsche Schnittstellennummer meldet. Bei Konfigurationen zusammen mit der Injoy Firewall und dem virtuellen switch Treiber von
  Virtual PC, wurde ein solcher GENMAC Fehler beobachtet.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEWPASUPP]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEWPASUPP
.res 104
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die Eigenschaften fÅr den WPA Supplicant fest.
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_WPASHOW]
= wÑhlen Sie diese Option, damit [=TITLE] den WPA Supplicant
  sichtbar startet oder sichtbar macht
- [=IDT_IDTXT_WPADEBLEVEL]
= wÑhlen Sie den Debug-Ausgabelevel des WPA Supplicant
.ul compact
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_MSGDUMP]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_DEBUG]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_INFO]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_WARNING]
  - [=IDT_IDSTR_WPA_DEBUGLEVEL_ERROR]
.el
- [=IDT_IDCHB_WPACONF]
= ACHTUNG: Experimentelle Funktion nur fÅr Benutzer welche am zukÅnftigen [=TITLE] Erweiterungskonzept teilnehmen wollen. Der WPA Supplicant
nutzt die Einstellungen der Konfigurationsdatei anstatt das Verbindungsprofil.

WÑhlen Sie diese Option nur, wenn sie genau Bescheid wissen Åber die Funktionsweise des WPA Supplicants und dessen Zusammenspiel
mit dem [=TITLE].

Die speziellen Einstellungen in der Konfigurationsdatei werden Åblicherweise nur in gro·en Unternehmensnetzwerken benîtigt. Sie
Åberschreiben viele Einstellungen welche Åblicherweise im Verbindungsprofil festgelegt sind. Sie sollten deshalb ein neues
Verbindungsprofil mit WPA bzw. WPA2 VerschlÅsselung anlegen.

Die Nutzung einer WPA Supplicant Konfigurationsdatei ist eine andere Art die Parameter eines Verbindungsprofils einzustellen. Ob und wie
diese Funktion zukÅnftig im [=TITLE] verwendet wird, ist noch nicht entschieden.

Diese Einstellung kann nur aktiviert werden, wenn die Umgebungsvariable XWLAN__TECHNOLOGIE__PREVIEW gesetzt ist.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGESCRIPT]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGESCRIPT
.res 105
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die Scriptingeigenschaften fÅr das
Widget/Fenster des [=TITLE] fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_ENABLESCRIPTS]
= wÑhlen Sie diese Option, damit [=TITLE] bei Verbindungsaufbau
  und Verbindungsabbau ein [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] oder
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX] Skript ausfÅhrt
  (nach der Konfiguration oder Dekonfiguration der
  TCP/IP-Schnittstelle).
  Das Script muss [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.cmd] heissen.
- [=IDT_IDTXT_SCRIPTPATH]
= gibt den Pfad fÅr [.IDPNL_CONFIGURE_SCRIPT_FILES Script-, Eingabe- und Logdateien] an.
  Die Existenz des angegebenen Verzeichnisses wird nicht ÅberprÅft, es muss aber existieren.
- [=IDT_IDPBS_BROWSE]
= erlaubt die Auswahl des Script-Verzeichnisses
- [=IDT_IDPBS_OPEN]
= îffnet das Script-Verzeichnisses
- [=IDT_IDCHB_WAITFORSCRIPTS]
= wÑhlen Sie diese Option, damit [=TITLE] auf die Beendigung von Skripts wartet.
  Es wird dringend empfohlen, diese Option nur unter
  [.IDPNL_CONFIGURE_SCRIPT_ASYNC bestimmten UmstÑnden] auszuschalten.
- [=IDT_IDPBS_EDITSCRIPT]
= lÑdt das Skript in den System-Editor.
.
  Wenn die Skriptdatei nicht existiert, ist diese SchaltflÑche
  deaktiviert.
- [=IDT_IDPBS_VIEWLOG]
= lÑdt die Logdatei in den System-Editor.
.
  Wenn die Logdatei nicht existiert, ist diese SchaltflÑche
  deaktiviert.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEMOUSE]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEMOUSE
.res 106
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die Aktionen fÅr die folgenden Mausereignisse fest:
.ul compact
- *[=IDT_IDTXT_MB1DBLCLICK]*
- *[=IDT_IDTXT_SMB1DBLCLICK]*
- *[=IDT_IDTXT_CMB1DBLCLICK]*
- *[=IDT_IDTXT_AMB1DBLCLICK]*

De folgenden Aktionen kînnen ausgewÑhlt werden:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MB1DBL_NEXTPRFSCAN]
= dies lÑsst das Widget entweder
.ul compact
  - zum nÑchsten Verbindungsprofil wechseln, wenn eine Verbindung aktiv ist  oder
  - die Verbindungssuche aktivieren, wenn fÅr das aktuelle Profil eine Verbindung
    noch nicht hergestellt werden konnte
.el
- [=IDT_IDSTR_MB1DBL_NEXTPRF]
= wechselt zum nÑchsten Verbindungsprofil
- [=IDT_IDSTR_MB1DBL_ENABLERADIO]
= aktiviert oder deaktiviert den Funk
- [=IDT_IDSTR_MB1DBL_DISABLETCPIP]
= deaktiviert oder aktiviert die TCP/IP-Schnittstelle
...
..  Dies ist hilfreich, wenn Sie zwischen der kabellosen und einer
..  kabelgebundenen Netzwerkschnittstelle umschalten mîchten.
- [=IDT_IDSTR_MB1DBL_DLGPROPERTIES]
= îffnet das [.IDPNL_PROPERTIES Eigenschaften-Notizbuch]
- [=IDT_IDSTR_MB1DBL_DLGHOTSPOTSCAN]
= îffnet den [.IDPNL_HOTSPOT_SCAN Scan-Dialog]. Dieser Dialog
  ist nicht fÅr GenPrism-kompatible Treiber verfÅgbar.
- [=IDT_IDSTR_MB1DBL_DLGEDITPROFILE]
= îffnet den [.IDPNL_PROFILE Profildialog]
.el
.. -----------------

.at fc=red
[=NOTE]
.ul compact
- Wenn der Funk deaktiviert ist, kann per Mausklick weder das Verbindungsprofil gewechselt
  noch die Verbindungssuche gestartet werden. Stattdessen wird ein Warnton
  generiert.
.at fc

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEERROR]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEERROR
.res 107
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt fest, wie der Anwender Åber Fehler benachrichtigt wird:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_BEEPPROFILEERR]
= wÑhlen Sie diese Option, wenn der [=TITLE] einen Warton generieren
  soll, sobald ein ausgewÑhltes Verbindungsprofil nicht aktiviert
  werden kann.
- [=IDT_IDCHB_BEEPCONFIGERR]
= wÑhlen Sie diese Option, wenn der [=TITLE] einen Warton generieren
  soll, sobald fÅr das gegenwÑrtige Verbindungsprofil die TCP/IP-Konfiguration
  eingestellt ist und diese Konfiguration fehlgeschlagen ist
- [=IDT_IDCHB_BEEPRANGE]
= wÑhlen Sie diese Option, wenn der [=TITLE] einen Warton generieren
  soll, sobald die Reichweite der gegenwÑrtigen Verbindung verlassen
  oder wieder erreicht wird.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDISPLAY] 1/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDISPLAY
.res 108
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt Anzeigeeigenschaften fÅr das Widget fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_BITMAPSIZE]
= wÑhlt aus, wie die Grîsse der Statussymbole
festgelegt wird
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_DISPLAY_DEFAULT_16] oder
.
  *[=IDT_IDSTR_DISPLAY_DEFAULT_20]*
= legt fest, dass Grîsse des Statussymbols der Grîsse
  der Mini-Symbole entspricht. Dies wird durch die
  Bildschirmauflîsung und die Standardschriftgrîsse festgelegt
  (96 dpi oder 120 dpi). Bei manchen Videotreibern kann fÅr
  bestimmte Bildschirmauflîsungen zwischen grossen und kleinen
  Schriften umgeschaltet werden, wodurch sich auch die Grîsse der
  Symbole und Mini-Symbole mitÑndert.
- [=IDT_IDSTR_DISPLAY_FORCE_16]
= legt die Grîsse des Statussymbols auf 16 Punkte fest
- [=IDT_IDSTR_DISPLAY_FORCE_20]
= legt die Grîsse des Statussymbols auf 20 Punkte fest
.el
.. -----------------
- [=IDT_IDTXT_BITMAPROTATION]
= legt die Rotation der Statussymbole fest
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
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
legt die Statussymbole fÅr das Widget fest.

In diesem Dialog kînnen
.ul
- mit der SchaltflÑche *[=IDT_IDPBS_LOADSET]* neue Statussymbole geladen werden.
  Hierzu wird im folgenden Dialog ein Ordner ausgewÑhlt, der die
  [.IDPNL_APPENDIXOWNBITMAPS entsprechenden Bitmapdateien] enthÑlt.
..
- mit der SchaltflÑche *[=IDT_IDPBS_DEFAULT]* alle Statussymbole auf ihr
  Standardaussehen zurÅckgesetzt werden.

[=NOTE]
.ul compact
- Ein Ordner mit Status-Bitmapdateien kann auch dadurch geladen werden,
  indem er auf das Fenster des [=TITLE] [.IDPNL_CHANGEBITMAPS gezogen] wird.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEINFO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEINFO
.res 110
.
Diese Seite des [=TITLE] Eigenschaften-Notizbuchs
zeigt Informationen zum Programm an.

.. ----------------------------------------
.3 [=IDT_IDDLG_SELECTPRF]
.. ----------------------------------------
.an IDPNL_PROFILE
.res 200
.
Dieser Dialog ermîglicht es, Verbindungsprofile zu pflegen.

DrÅcken sie einer der SchaltflÑchen, um die entsprechende Aktion durchzufÅhren:
.pl compact break=none tsize=15
.
- *[=IDT_IDPBS_SELECTPROFILE]*
= aktiviert das ausgewÑhlte Profil.
  Wenn das ausgewÑhlte Profil aktiv ist, so ist diese SchaltflÑche deaktiviert,
.
- *[=IDT_IDPBS_CREATEPROFILE]*
= erstellt ein neues Profil
.
- *[=IDT_IDPBS_COPYPROFILE]*
= erstellt ein neues Profil aus dem ausgewÑhlten Profil
.
- *[=IDT_IDPBS_EDITPROFILE]*
= editiert das ausgewÑhlte Profil
.
- *[=IDT_IDPBS_DELETEPROFILE]*
= lîscht das ausgewÑhlte Profil.
  Wenn das ausgewÑhlte Profil aktiv ist, so ist diese SchaltflÑche deaktiviert,
.
- *[=IDT_IDPBS_IMPORTPROFILE]*
= importiert ein Profil, das zuvor mit *[=IDT_IDPBS_EXPORTPROFILE]* exportiert wurde.
.
- *[=IDT_IDPBS_EXPORTPROFILE]*
= exportiert das ausgewÑhlte Profil

.. ----------------------------------------
.3 Profil-Eigenschaften
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES
.res 300
.
Das Eigenschaften-Notizbuch
fÅr Verbindungsprofile des [=TITLE]s
enthÑlt die folgenden Seiten:
.su H50 1

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION] 1/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION
.res 301
.
Diese Seite des Eigenschaften-Notizbuchs
fÅr Verbindungsprofile des [=TITLE]s
legt die folgenden Verbindungseigenschaften fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_NAMECAPTION]
= diese Eigenschaft legt den Namen des Profils fest
- [=IDT_IDTXT_MODECAPTION]
= diese Eigenschaft legt den Verbindungsmodus fest, in dem die
  Wireless LAN Einheit mit einem Partner in Verbindung treten soll:
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_STATIONMODE_BSS]
= dieser Modus verbindet Ihre Wireless LAN-Einheit mit anderen Einheiten, die
  entweder einen Basis- oder erweiterten Funktionssatz (basic or extended service set)
  implementieren. Dies ist ein sogenannter Zugangspunkt (access point),
  der einen Zugang zum konventionellen, kabelgebundenen LAN bietet
  (z.B. îffentlicher Zugangspunkt/hotspot).
- [=IDT_IDSTR_STATIONMODE_ADHOC]
= dieser Modus verbindet Ihre Wireless LAN-Einheit mit anderen
  Wireless LAN Clients in einem mobilen kabellosen Netzwerk.
.el
.. -----------------
- [=IDT_IDTXT_SSIDCAPTION]
= gibt den Namen des Wireless LAN an. Dies lÑsst die Wireless LAN-Einheit nur zu Partnern
  mit demselben Netzwerknamen Verbindung aufnehmen.
.
  Wenn Sie keinen Netzwerknamen angeben, wird die Wireless LAN-Einheit mit beliebigen Einheiten
  Verbindung aufnehmen, die dem eingestellten Verbindungsmodus entsprechen (entweder BSS/ESS
  oder ADHOC)
- [=IDT_IDCHB_CREATEIBSS]
= diese Option ist hilfreich, wenn die Wireless LAN-Einheit im *Peer*- oder *ADHOC*-Modus
  lÑuft und noch niemand ein Wireless Peer LAN etabliert hat, welches dem Verbindungsprofil
  entspricht. Wenn diese Option ausgewÑhlt ist, wird die Wireless LAN-Einheit in diesem Fall
  ein Adhoc-Netz etablieren, wenn das Verbindungsprofil ausgewÑhlt wird.
.
  Diese Option wird fÅr GerÑte ignoriert, die vom GenMac-Treiber unterstÅtzt werden, da
  Windows-Treiber immer ein Peer-Netzwerk etablieren, wenn es noch nicht existiert.
- [=IDT_IDCHB_INCLUDEINSCAN]
= wÑhlen Sie diese Option, wenn das Verbindungsprofil in die
  [.IDPNL_PROPERTIES_CONNECTIONS Verbindungssuche] aufgenommen werden soll.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION2] 2/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION2
.res 302
.
Diese Seite des Eigenschaften-Notizbuchs
fÅr Verbindungsprofile des [=TITLE]s
legt die folgenden Verbindungseigenschaften fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_SELNETWORK]
= EinschrÑnkung auf ein Netzwerktyp
.ul compact
  - [=IDT_IDSTR_NETWORK_ANY]
  - [=IDT_IDSTR_NETWORK_80211B_11MBIT]
  - [=IDT_IDSTR_NETWORK_80211G_54MBIT]
  - [=IDT_IDSTR_NETWORK_80211A_54MBIT]
.el
.
.at fc=red
  Diese Eigenschaft ist gegewÑrtig experimentell
  und deshalb deaktiviert.
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGESECURITY]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGESECURITY
.res 303
.
Diese Seite des Eigenschaften-Notizbuchs
fÅr Verbindungsprofile des [=TITLE]s
legt die Sicherheitseigenschaften fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WEPCAPTION]
= diese Eingenschaft legt die VerschlÅsselungsstufe fest, mit
  dem die Wireless LAN-Einheit Verbindung mit einem Partner
  aufnehmen soll. Die Protokolle sind in der Liste sortiert vom
  unichersten bis zum sichersten Protokoll.
.
  Der Partner, entweder ein richtiger Zugangspunkt oder
  ein weiterer PC mit Wireless LAN-Einheit, muss dieselbe Einstellung verwenden.
  Es wird empfohlen, die [.IDPNL_CONFIGURE_SECURITY WPA oder WPA2-VerschlÅsselung] einzusetzen,
  wo immer dies mîglich ist.
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_WEPMODE_DISABLED]
= dies schaltet die VerschlÅsselung aus. Benutzen Sie diese Einstellung nicht fÅr
  Ihr privates Wireless LAN, denn sonst ist Ihr System nicht vor Missbrauch geschÅtzt
  und Ihre privaten Daten sind von aussen einsehbar.
  Keine VerschlÅsselung zu benutzen macht nur Sinn, wenn Ihr System an einem
  [.IDPNL_CONFIGURE_SECURITY îffentlichen Wireless LAN] teilnehmen soll
- [=IDT_IDSTR_WEPMODE_WEP64]
= dies lÑsst die Einheit alle Daten mit einem 64-bit WEP-SchlÅssel verschlÅsseln.
.
  WÑhlen Sie diese Option fÅr private Wireless LANs nur dann, wenn keine hîhere
  VerschlÅsselungsstufe fÅr alle teilnehmenden Stationen verfÅgbar ist, da diese
  Stufe einfacher zu knacken ist als stÑrkere.
  Dennoch gilt unbedingt, dass diese VerschlÅsselungsstufe immerhin einen wesentlich
  besseren Schutz bietet, als gar keine VerschlÅsselung zu verwenden.
  Lesen Sie auch den Abschnitt [.IDPNL_CONFIGURE_SECURITY], um weitere Details zu erfahren.
- [=IDT_IDSTR_WEPMODE_WEP128]
= dies lÑsst die Einheit alle Daten mit einem 128-bit WEP-SchlÅssel verschlÅsseln.
.
  WÑhlen Sie diese Option fÅr private Wireless LANs nur dann, wenn keine WPA-VerschlÅsslung
  verfÅgbar ist.
  Lesen Sie auch den Abschnitt [.IDPNL_CONFIGURE_SECURITY], um weitere Details zu erfahren.
.
.
  Die *WEP-VerschlÅsselung* wird Åber die folgenden Eigenschaften konfiguriert:
.. ---------
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_TXKEYCAPTION]
= diese Eigenschaft legt denjenigen der vier SchlÅssel fest, der fÅr das Senden
  von Daten verwendet wird. Ihr Partner muss denselben SchlÅssel in einer seiner
  vier SchlÅssel-SpeicherplÑtze konfiguriert haben, um Ihre Daten wieder entschlÅsseln
  zu kînnen. Wenn Ihr Partner dieselben vier SchlÅssel konfiguriert hat wie fÅr Ihre Einheit,
  kînnen Sie einen beliebigen der SchlÅssel zum Senden auswÑhlen.
- ##1 to ##4
= SchlÅssel, angegeben entweder als
.ul compact
  - Buchstaben und Zahlen  oder
  - als hexadezimaler Wert (mit vorangestelltem *0x*)
.el
.el
  Um die [.IDPNL_KEYGEN WEP-SchlÅssel zur VerschlÅsselung automatisch generieren] zu kînnen,
  drÅcken Sie die SchaltflÑche *[=IDT_IDPBS_GENERATE]*. Damit lÑsst sich eine mÅhsame
  manuelle Eingabe von langen Hexadezimalwerten vermeiden.
.el
.
- [=IDT_IDSTR_WEPMODE_WPA_PSK]
= dies lÑsst ein [.IDPNL_PREREQUISITES GenMac]-kompatibles Wireless LAN-GerÑt
  alle Daten mit WPA verschlÅsseln, hierzu wird die RC4
  DatenstromverschlÅsselung verwendet.
  Mit dem Preshared Key (SchlÅssel) wird ein HauptschlÅssel errechnet.
  Dieser wird mit mit dem TKIP-Protokoll dazu verwendet, ArbeitsschlÅssel zu errechnen,
  die nach einer bestimmten Zeit ausgetauscht werden.
.
  WÑhlen Sie diese Option fÅr private Wireless LANs nur dann, wenn keine
  WPA2-VerschlÅsselung verfÅgbar ist.
  Lesen Sie auch den Abschnitt [.IDPNL_CONFIGURE_SECURITY], um weitere Details zu erfahren.
- [=IDT_IDSTR_WEPMODE_WPA2_PSK]
= dies lÑsst ein [.IDPNL_PREREQUISITES GenMac]-kompatibles Wireless LAN-GerÑt
  alle Daten mit WPA2 verschlÅsseln, hierzu wird die AES-
  BlockverschlÅsselung verwendet.
  Mit dem Preshared Key (SchlÅssel) wird ein HauptschlÅssel errechnet.
  Dieser wird mit mit dem CCMP-Protokoll dazu verwendet, ArbeitsschlÅssel zu errechnen,
  die nach einer bestimmten Zeit ausgetauscht werden.
.
  WÑhlen Sie diese Option fÅr private Wireless LANs, wo immer WPA2 verfÅgbar ist,
  da es das sicherste Protokoll ist.
  Lesen Sie auch den Abschnitt [.IDPNL_CONFIGURE_SECURITY], um weitere Details zu erfahren.
.el
.
.. ---------
  Die *WPA-VerschlÅsselung* wird Åber die folgenden Eigenschaften konfiguriert:
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WPAPSK]
= diese Eigenschaft legt den Preshared Key (SchlÅssel) fest. Er kann eine LÑnge vom 8 bis
  63 Zeichen haben.

.. ----------------------------------------
.5 Generieren von WEP-SchlÅsseln
.. ----------------------------------------
.an IDPNL_KEYGEN
.res 400
.
Dieser Dialog ermîglicht es, die fÅr die auf der
[.IDPNL_PROFILEPROPERTIES_PAGESECURITY Sicherheitseigenschaften]
benîtigten WEP-SchlÅssel zu generieren, um den Datenverkehr
im Wireless LAN verschlÅsseln zu kînnen:

.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_KEYGENTYPE]
= wÑhlen Sie den zur Generierung der WEP-SchlÅssel zu verwendenden
  Algorithmus aus.
- [=IDT_IDTXT_PASSPHRASE]
= Geben Sie hier eine Zeichenkette von beliebiger LÑnge ein.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGETCPIP]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGETCPIP
.res 304
.
Diese Seite des Eigenschaften-Notizbuchs
fÅr Verbindungsprofile des [=TITLE]s
legt die TCP/IP-Konfigurationseigenschaften fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_CONFIGTYPE_NONE]
= wÑhlen Sie diese Option, damit der [=TITLE] die
  TCP/IP-Schnittstelle Ihrer Wireless LAN-Einheit
  nicht konfiguriert.
- [=IDT_IDSTR_CONFIGTYPE_DHCP]
= wÑhlen Sie diese Option, damit der [=TITLE] die
  TCP/IP-Schnittstelle Ihrer Wireless LAN-Einheit automatisch
  mittels DHCP konfiguriert.
  HierfÅr mu· ein DHCP-Server Åber das Wireless LAN erreichbar sein.
.
  Wenn die TCP/IP-Schnittstelle bereits dieselbe Adresse hat wie nach der
  letzten erfolgreichen DHCP-Konfiguration, wird die Konfiguration Åbersprungen.
  Die DHCP-Konfiguration kann erzwungen werden, indem vor der Auswahl des
  Verbindungsprofiles, welches auf DHCP-Konfiguration gesetzt ist, auf der
  Kommandozeile der Befehl *ifconfig #lanx# down* fÅr die entsprechende
  TCP/IP-Schnittstelle ausgefÅhrt wird.
.
.
  WÑhlen Sie die folgenden Optionen, um die jeweils
  notwendigen [.IDPNL_CONFIGURE_DHCP_OPTIONS DHCP Optionen] zu konfigurieren:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_OPTIONDNS]
= wÑhlen Sie diese Option, um DNS-bezogene Werte vom DHCP-Server abzufragen.
  Wenn  diese Option dekativiert ist, werden die zurÅckgegebenen DNS-Werte
  ignoriert.
- [=IDT_IDCHB_OPTIONSTATICROUTES]
= wÑhlen Sie diese Option, um statische Routen vom DHCP-Server abzufragen.
  Wenn  diese Option dekativiert ist, werden alle zurÅckgegebenen statischen Routen
  ignoriert.
- [=IDT_IDCHB_OPTIONHOSTNAME]
= wÑhlen Sie diese Option, um den Hostnamen des Systems an den DHCP Server zu geben
.el
.. ---------------
- [=IDT_IDSTR_CONFIGTYPE_MANUALLY]
= wÑhlen Sie diese Option, um die Werte zur Konfiguration der
  TCP/IP-Schnittstelle Ihrer Wireless LAN-Einheit manuell vorgeben zu kînnen
.. ---------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_TCPIPADDRESS]
= legt die Adresse fÅr die
  TCP/IP-Schnittstelle Ihrer Wireless LAN-Einheit fest, wenn diese
  manuell konfiguriert wird.
- [=IDT_IDTXT_NETMASK]
= legt die Netzwerkmaske fÅr die TCP/IP-Schnittstelle
  Ihrer Wireless LAN-Einheit fest, wenn diese manuell konfiguriert wird.
  Wenn dieser Wert frei gelassen wird, wird die zur konfigurierten TCP/IP-Adresse
  passende Standard-Netzwerkmaske verwendet.
- [=IDT_IDPBS_CONFIGMORETCPIP]
= erlaubt die [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]
.el
.. ---------------

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGEAUTOSTART]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGEAUTOSTART
.res 305
.
Diese Seite des Eigenschaften-Notizbuchs
fÅr Verbindungsprofile des [=TITLE]s
legt die Autostart-Eigenschaften fest:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_LAUNCHBROWSER]
= wÑhlen Sie diese Option, damit der [=TITLE] den
  Standard-Web-Browser des Systems startet

.. ----------------------------------------
.5 Konfiguration von weiteren TCP/IP-Optionen
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP
.res 401
.
Diser Dialog erlaubt die Konfiguration von weiteren TCP/IP-Optionen
eines Verbindungsprofils:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_GATEWAY]
= gibt die TCP/IP-Zieladresse des Standardleitwegs an
.
  Wenn fÅr den Standardleitweg keine Adresse angegeben wird, wird
  ein ggfs. existierender Standardleitweg nicht gelîscht.
- [=IDT_IDCHB_CONFIGDNS]
= wÑhlen Sie diese Option, damit [=TITLE] den
  DomÑnen-Namensdienst fÅr das Wireless LAN konfiguriert
- [=IDT_IDTXT_DOMAIN]
= gibt den Namen der TCP/IP-DomÑne des Wireless LAN an
- [=IDT_IDTXT_DNS]
= gibt die TCP/IP-Adresse des DomÑnen-Namensservers an
- [=IDT_IDTXT_MTU]
= legt die Grî·e der Maximum Transmission Unit (MTU) fest
.. ------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MTUTYPE_ETHERNETMAX]
= wÑhlen Sie diese Option, um die MTU auf den Standardwert von 1500 Bytes fÅr Ethernet Netzwerke
  festzulegen.
- [=IDT_IDSTR_MTUTYPE_DSL]
= wÑhlen Sie diese Option, um die MTU auf den optimierten Wert von 1492 Bytes fÅr das
  Netzwerkprotokoll *PPP over Ethernet* festzulegen, welches fÅr DSL-Verbindungen verwendet wird.
- [=IDT_IDSTR_MTUTYPE_USERDEFINED]
= wÑhlen Sie diese Option, um die MTU auf einen benutzerdefinierten Wert von 128 bis 1500 Bytes
  fetzulegen
.. ------------

.. ----------------------------------------
.3 ôffentlichen Zugang verwenden
.. ----------------------------------------
.an IDPNL_HOTSPOT
.res 150
.
Um îffentliche Wireless LAN-ZugÑnge (hotspots) aufzufinden,
wÑhlen Sie den MenÅeintrag *[=IDT_IDMEN_HOTSPOT]*.

AnhÑngig vom Typ des Einheitentreibers (GenPrism oder GenMac), der die gegenwÑrtig ausgewÑhlte
Wireless LAN-Einheit steuert, enthÑlt dieses MenÅ einen oder beide
der folgenden EintrÑge:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_HOTSPOT_SCAN]
= Der GenMac Treiber ermîglicht es, nach allen îffentlichen Wireless LANs
  in Reichweite zu suchen. Der [=TITLE] startet einen [.IDPNL_HOTSPOT_SCAN Dialog],
  der alle îffentlichen und/oder privaten Wireless LANs anzeigt, und es erlaubt,
  zu jeden der îffentlichen ZugÑnge/hotspots Verbindung aufzunehmen. Dieser MenÅeintrag
  ist nicht fÅr GenPrism-kompaible Treiber verfÅgbar.
- [=IDT_IDMEN_HOTSPOT_CONNECT]
= Der GenPrism sowie einige andere dazu kompatible Treiber bieten keine
  Suchfunktion fÅr Wireless LANs an, sondern ermîglichen es lediglich,
  zu einem beliebigen îffentlichen Wireless LAN Verbindung aufzunehmen,
  das in Reichweite sind.
.
  Wenn mehr als ein îffentlicher Zugang in Reichweite ist, kann allerdings
  kein Einfluss darauf genommen werden, zu welchem Zugang eine Verbindung
  aufgenommen wird. Es hÑngt von Ihrer Wireless LAN-Einheit ab, welcher
  Zugang verwendet wird (abhÑngig entweder von der SignalstÑrke oder
  des verwendeten Funkkanals). Dieser MenÅeintrag ist fÅr beide Treibertypen
  verfÅgbar.

Um zu erfahren, mit welchem îffentlichen Wireless LAN Sie verbunden sind, bewegen
Sie den Mauszeiger Åber den [=TITLE]. Die *SSID* des Wireless LAN, mit dem Sie
Verbindung haben, wird in der dritten Zeile des Tooltip-Texts angezeigt.

Wenn der [=TITLE] eine Verbindung zu einem îffentlichen Zugangspunkt/hotspot
aufgebaut hat, kann aus dieser Verbindung Åber den MenÅeintrag
*[=IDT_IDMEN_HOTSPOT]* - *[=IDT_IDMEN_HOTSPOT_COPYPRF]*
ein [.IDPNL_HOTSPOT_NEWPROFILE neues Verbindungsprofil erstellt] werden.

Um das ôffnen des Web-Browsers zu erleichtern, der gffs. beim Zugriff eines
kostenpflichtigen îffentlichen Wireless LANs zur Registrierung notwendig sein
kann, enthÑlt das MenÅ ausserdem den Eintrag *[=IDT_IDMEN_HOTSPOT_BROWSER]*.
Dieser Eintrag startet den fÅr Ihr System konfiguierten Standard-Web-Browser.

.. ----------------------------------------
.4 [=IDT_IDDLG_NEWPROFILE]
.. ----------------------------------------
.an IDPNL_HOTSPOT_NEWPROFILE
.res 151
.
Dieser Dialog ermîglicht es, einen Namen fÅr das Profil zu vergeben,
welches aus der aktuellen Verbindung zu einem îffentlichen
Wireless LAN-Zugang erstellt wird.

Nach erfolgreicher Erstellung des Profils wird dieses aktiviert.

.. ----------------------------------------
.4 [=IDT_IDDLG_SCANHOTSPOT]
.. ----------------------------------------
.an IDPNL_HOTSPOT_SCAN
.res 152
.
Dieser Dialog zeigt ZugÑnge zu îffentlichen und/oder privaten
Wireless LANs an, die sich in Reichweite befinden,
und erlaubt es, zu îffentlichen Zugangspunkten (auch hostpots genannt)
oder zu bekannten privaten Zugangspunkten Verbindung aufzunehmen.
Hierbei kînnen fÅr ein Netzwerk auch mehrere Zugangspunkte angezeigt werden.

Um Verbindung aufzunehmen, wÑhlen Sie ein Netzwerk bzw. Zugangspunkt
in der Liste aus und drÅcken
Sie die SchaltflÑche *[=IDT_IDPBS_CONNECT]*
oder klicken Sie doppelt auf einen Eintrag, wenn es sich um
.ul compact
- ein îffentliches bzw. ungeschÅtztes Netzwerk handelt
- ein privates Netzwerk handelt und eins oder mehrere
  passende Verbindungsprofile existieren

Die SchaltflÑche *[=IDT_IDPBS_CONNECT]* ist deaktiviert, wenn
Sie ein Netzwerk auswÑhlen
.ul compact
- zu dem Ihr System bereits verbunden ist, inklusive aller EintrÑge
  mit dem gleichen Netzwerknamen (gleiche SSID)
- welches verborgen ist

Die Liste der Wireless LANs zeigt die folgenden Daten in Spalten
an:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_TITLE_TYPE]
= Diese Spalte zeigt den Typ des Netwerks an:
.pl break=none tsize=3
..-
...bi 80211a11.bmp
..= 11 MBit Netzwerk auf 5 Ghz gemÑ· dem IEEE 802.11a Standard
-
.bi 80211a54.bmp
= 54 MBit Netzwerk auf 5 Ghz gemÑ· dem IEEE 802.11a Standard
-
.bi 80211b11.bmp
= 11 MBit Netzwerk auf 2.4 Ghz gemÑ· dem IEEE 802.11b Standard
-
.bi 80211g54.bmp
= 54 MBit Netzwerk auf 2.4 Ghz gemÑ· dem IEEE 802.11g Standard
.el
- [=IDT_IDSTR_TITLE_SSID]
= Name des Netzwerks (System Service Identifier/SSID).
.
  Die folgenden Arten von EintrÑge kînnen hier angezeigt werden (der
  Netzwerkname *MyNetwork* wird hier als Beispiel vewendet):
.pl [=PARMLIST_PARMS]
- *MyNetwork*
= Dies ist ein sichtbares Netzwerk (die SSID wird gesendet).
  Wenn das Netzwerk nicht geschÅtzt ist, kann eine Verbindung
  dazu aufgebaut werden.
- *MyNetwork (**)*
= Dies ist der Zugangspunkt, mit dem das System verbunden ist.
- *MyNetwork <**>*
= Dies ist ein Zugangspunkt, der die gleiche SSID wie der Zugangspunkt verwendet,
  mit dem das System verbunden ist.
- *[=IDT_IDSTR_ITEM_HIDDEN]*
= Dieses Netzwerk ist verborgen (die SSID wird nicht gesendet).
  Da das System niemals mit diesem Zugangspunkt verbunden war,
  wei· der [=TITLE] den Namen nicht.
- *(MyNetwork)*
= Dieses Netzwerk ist verborgen (die SSID wird nicht gesendet).
  Weil der Name des Netzwerkes wÑhrend der letzten Verbindung
  mit diesem Zugangspunkt gespeichert wurde, kann er hier angezeigt werden.
.el
- [=IDT_IDSTR_TITLE_PROFILES]
= zeigt alle Verbindungsprofile an, die dem SSID und der Schutzeinstellung
  des Netzwerks entsprechen
- [=IDT_IDSTR_TITLE_ACCESSTYPE]
= zeigt den Zugangstyp des Netzwerkes an, entweder
  *[=IDT_IDSTR_ITEM_PUBLIC]* oder *[=IDT_IDSTR_ITEM_PRIVATE]*
- [=IDT_IDSTR_TITLE_SIGNAL]
= zeigt die SignalstÑrke in Prozent an
- [=IDT_IDSTR_TITLE_CHANNEL]
= zeigt den Kanal an, auf em der Zugangspunk des Netzwerks sendet.
- [=IDT_IDSTR_TITLE_MACADDRESS]
= zeigt die MAC-Adresse des Zugangspunktes an

.. ----------------------------------------
.5 Profil-Auswahl
.. ----------------------------------------
.an IDPNL_HOSTPOT_SELPROFILE
.res 153
.
Dieser Dialog ermîglicht es, eines der Verbindungsprofile auszuwÑhlen, welche
fÅr das ausgewÑhlte Netzwerk im [.IDPNL_HOTSPOT_SCAN Scan-Dialog] existieren

.. ----------------------------------------
.3 Statussymbole Ñndern
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS
.
Der [=TITLE] emîglicht es, die [.IDPNL_STATUS Statussymbole] zu Ñndern.

Stellen Sie hierfÅr eine oder mehrere
[.IDPNL_APPENDIXOWNBITMAPS Bitmapdateien mit entsprechenden Dateinamen]
in einen Ordner.

Um die Bitmapdateien aus diesem Ordner zu laden
.ul
- ziehen Sie diesen Ordner auf das Fenster des [=TITLE]
..
- laden Sie diesen Ordner Åber die
[.IDPNL_PROPERTIES_PAGEDISPLAY2 zweite Anzeige-Eigenschaftenseite]

Beide Aktionen îfnen den [.IDPNL_CHANGEBITMAPS_DIALOG].

.. ----------------------------------------
.4 Statussymbol-Dialog
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS_DIALOG
.res 402
.
Der Statussymbol-Dialog beinhaltet zwei Container, die auf der linken Seite die aktuell
verwendeten Statussymbole anzeigen, und auf der rechten Seite die Statussymbole aus
dem Ordner, der auf das Fenster des [=TITLE] fallengelassen wurde. Alle Symbole der
rechten Seite, die noch nicht verwendet werden, sind automatisch ausgewÑhlt.

Die folgenden Aktionen kînnen ausgefÅhrt werden:
.ul
- die Statussymbole der linken Seite werden aktiv, wenn der Dialog beendet wird
- alle Statussymbole, die im rechten Container ausgewÑhlt sind, kînnen auf die
  linke Seite Åbernommen werden, indem die SchaltflÑche *[=IDT_IDPBS_APPLY]*
  gedrÅckt wird
- die Symbole der linken Seite kînnen auf die eingebauten Standardsymbole
  zurÅckgesetzt werden, indem die SchaltflÑche *[=IDT_IDPBS_DEFAULT]* gedrÅckt wird
- beide Container kînnen auf den aktuellen Status des Programms
  zurÅckgesetzt werden, indem die SchaltflÑche *[=IDT_IDPBS_UNDO]* gedrÅckt wird

.. ----------------------------------------
.3 ZusÑtzliche Optionen fÅr den alleinstehenden [=BASETITLE]
.. ----------------------------------------
.an IDPNL_EXEOPTIONS
.in __standalone
.
Der [=TITLE] ist sowohl als XCenter Widget als auch als alleinstehendes Programm
verfÅgbar. FÅr das alleinstehende Programm sind folgende, zusÑtzliche Optionen
Åber das KontextmenÅ *[=IDT_IDMEN_WINDOWCFG]* verfÅgbar, die bei der Verwendung
des XCenter Widgets nicht benîtigt werden:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_STAYONTOP]
= wÑhlen Sie diese Option, wenn das Fenster des [=TITLE]s immer an oberster Stelle
  stehen und von keinem anderen Fenster verdeckt werden soll.
- [=IDT_IDMEN_HIDETLENTRY]
= wÑhlen Sie diese Option, wenn der Eintrag des [=TITLE]s aus der Fensterliste
  ausgeblendet werden soll
- [=IDT_IDMEN_LARGESIZE]
= wÑhlen Sie diese Option, wenn das Fenster des [=TITLE]s vergrîssert
  angezeigt werden soll.

ZusÑzlich kann das Fenster des alleinstehenden Programms
mit Mausknopf Eins verschoben werden.

.. ----------------------------------------
.2 Konfiguration
.. ----------------------------------------
.an IDPNL_CONFIG
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 [=BASETITLE] konfigurieren
.. ----------------------------------------
.an IDPNL_CONFIG_CONFIGURE
.
Die Konfiguration des [=TITLE] betrifft zwei Teile, nÑmlich
die der Wireless LAN-Verbindung, die die physische Verbindung
(analog zum Netzwerkkabel) herstellt, und die der TCP/IP-Schnittstelle
der Wireless LAN-Einheit, die die logische Verbindung herstellt.

_*Konfiguration der Wireless LAN-Verbindung*_

ZunÑchst wird zwischen immobilen Wireless LAN-Netzwerken mit
Zugangspunkt (Access Point) und mobilen *adhoc* oder *peer*
Netzwerken unterschieden.
Immobile, kabelgebundene Netzwerke bieten Wireless LAN Clients
Zugriff auf sich Åber einen oder mehrere Zugangspunkte, die
den sogenannten Basis- oder erweiterten Wireless LAN-Funktionssatz
(basic or extended service set) implementieren.
Ein mobiles *adhoc* Netzwerk hingegen besteht nur aus zwei oder
mehr Wireless LAN-Clients und verbindet diese miteinander, ohne einen
Zugangspunkt zu benîtigen.

Ausserdem kann eine Verbindung aufgebaut werden zu
.ul compact
- [.IDPNL_HOTSPOT îffentlichen ] (und damit ungesicherten)
  Netzwerken, deren Zugangspunkte auch [.IDPNL_HOTSPOT hotspots]
  genannt werden
- privaten (und damit [.IDPNL_CONFIGURE_SECURITY gesicherten]) Netzerken

In diesem Programm werden [.IDPNL_PROFILEPROPERTIES Connection Verbindungsproile]
verwendet, um die Wireless LAN Verbibdung zu konfigurieren. Klicken sie
mit Mausknopf zwei auf das Widget/Fenster des [=TITLE] und wÑhlen Sie
eine der folgenden Aktionen:
.ul compact
- scannen Sie nach oder verbinden Sie zu einem [.IDPNL_HOTSPOT îffentlichen Zugang/hotspot]
  mit den Aktionen des UntermennÅs *[=IDT_IDMEN_HOTSPOT]*, wobei ein
  eingebautes Standard-Verbindungsprofil verwendet wird.
- erstellen und verwenden Sie beliebig viele
  [.IDPNL_PROFILEPROPERTIES Verbindungsprofile], um zu bestimmten
  Wireless LANs Verbindung herzustellen, durch folgende Schritte
.ul compact
  - Erstellen oder Ñndern Sie ein Verbindungsprofil durch Auswahl von
    *[=IDT_IDMEN_EDITPROFILE]*
  - aktivieren Sie ein Verbindungsprofil durch das UntermenÅ
    *[=IDT_IDMEN_SELECTPROFILE]*
  - nehmen Sie ggfs. Verbindungsprofile in die
    [.IDPNL_CONFIGURE_PROFILESCAN] auf
.el

_*Konfiguration der TCP/IP-Schnittstelle*_

Nachdem eine Wireless LAN Verbindung hergestellt ist,
mÅssen noch die benîtigten Netzwerkprotokolle eingestellt
werden. GegenwÑrtig unterstÅtzt [=TITLE] die Konfiguration
der *TCP/IP*-Schnittstelle der Wireless LAN-Einheit.
Jede ausserdem benîtigte Konfiguration kann vom Benutzer
Åber ein [.IDPNL_CONFIGURE_SCRIPT Skript] eingebunden werden,
welches bei (DIS)CONNECT-Ereignissen aufgerufen wird.

Obwohl der NDIS-Treiber fÅr Ihre Wireless LAN-Einheit eine
*LAN*-Schnittstelle (Local Area Network) zur VerfÅgung stellt,
sollte es dennoch wie eine *WAN*-Schnittstelle (Wide Area Network)
konfiguriert werden, also wie bei einer WÑhlverbindung.

Deshalb wird dringend empfohlen, diese LAN-Schnittstelle
nicht im *TCP/IP Konfigurationsprogramm* zu konfigurieren.
Sie sollte stattdessen nur durch das Programm konfiguriert
werden, das die WAN-Verbindung herstellt oder beendet
(hier: durch den [=TITLE])

In einem selbsterstellen [.IDPNL_PROFILEPROPERTIES Verbindungspofil]
kînnen drei Arten der [.IDPNL_PROFILEPROPERTIES_PAGETCPIP TCP/IP-Konfiguration]
ausgewÑhlt werden:
.ul compact
- [=IDT_IDSTR_CONFIGTYPE_NONE]
- [=IDT_IDSTR_CONFIGTYPE_DHCP]
- [=IDT_IDSTR_CONFIGTYPE_MANUALLY]

Wenn eine Verbindung zu einem [.IDPNL_HOTSPOT îffentlichen Zugang/hotspot]
hergestellt wird, kommt ein eingebautes Standardprofil zum Einsatz,
dies setzt voraus, dass keine VerschlÅsselung und eine automatische
TCP/IP-Konfiguration via DHCP stattfindet.

Wen Heimnetzwerke mit Wireless LAN-Zugangspunkten erweitert werden, tritt oft
die Frage auf, wie man
[.IDPNL_CONFIGURE_SWITCH zwischen kabeloser und kabelgebundener Verbindung
zu demselben Netzwerk umschalten] kann.

.. ----------------------------------------
.3 Verwendung von VerschlÅsselung in Wireless LANs
.. ----------------------------------------
.an IDPNL_CONFIGURE_SECURITY
.
Bei der Teilnahme an einem Wireless LAN mÅssen Sie Massnahmen
gegen Angriffe von aussen treffen, da andernfalls sehr einfach
auf Ihr System zugegriffen werden kann.

Dies gilt auch insbesondere dann, wenn Sie Ihr eigenes Netzwerk,
welches eine Internetverbindung hat, mit einem Wireless LAN Access
Point ausstatten.
.at fc=red
Es ist ein weit verbreiteter Irrtum, zu glauben, dass ein System, welches
keine wichtigen Daten hÑlt, nicht schÅtzenswÅrdig ist. Jedes System, welches
einen Zugang zum Internet hat, kann fÅr illegale Aktionen missbraucht werden,
wobei nur Ihre TCP/P-Adresse als sichtbare Spur zurÅckbleibt, und Sie unter Verdacht
setzt, die illegale Aktion vorgenommen zu haben. Wenn Sie ausserdem keine Flatrate
fÅr die Verbinbdung zum Internet haben, kann es zusÑtzliche Kosten fÅr Sie verusachen,
wenn jemand Ihre Internetverbindung mitbenutzt.
.at

Aber auch die teilnehmenden Wireless LAN Clients (Notebooks) benîtigen darÅber hinaus
Schutz. In AbhÑngigkeit davon, ob es sich um ein îffentliches Wireless LAN handelt
oder nicht, werden die folgenden Aktionen empfohlen:

_*Teilnahme in einem îffentlichen Wireless LAN*_

Auf ôffentliche Wireless LANs wird Åber sogenannte HotSpots zugegriffen, die nichts
anderes sind als îffentliche und damit ungesicherte Zugangspunkte. Bei einem Zugriff
auf einen Hotspot macht es offnsichtlich keinen Sinn, DatenverschlÅsselung zu
verwenden, da dann jeglicher SchlÅssel hierfÅr wieder ohnehin îffentlich zugÑnglich
gemacht werden wÅrde.
.
In diesem Fall wird es dringend empfohlen, eine Firewall-Software auf dem
System laufen zu lassen, die darauf konfiguriert ist, folgende Zugriffe abzuwehren auf
ggfs. laufende:
.ul compact
- Datei- und Druckdienste Åber das Netzwerkprotokoll *NetBIOS Åber TCP/IP*
- jegliche TCP/IP-Dienste, die auf Ihrem System zur VerfÅgung gestellt
  werden, wie z.B. Web-, Telnet or FTP Server.

Alternativ zur Verwendung einer Firewallsoftware kînnen vor der Herstellung
einer Wireless LAN-Verbindung die entsprechenden Dienste bzw. Programme gestoppt werden,
um mîgliche Angriffspunkte auszuschalten.

_*Teilnahme in einem privaten Wireless LAN*_

Wenn ein privates Wireless LAN etabliert wird, gleichgÅltig ob ein Zugangspunkt verwendet
oder es sich um ein sogenanntes Ad-Hoc Netzwerk ohne Zugangspunkt handelt, wird dringend
empfohlen, die hîchste VerschlÅsselungsstufe einzustellen, die alle am Wireless LAN
teilnehmenden Systeme unterstÅtzen. Dies ist wichig, da
.ul compact
- ein WPA oder besser WPA2 gesichertes Wireless LAN gegenwÑrtig sicher gegen Angriffe ist,
  die gegen ein nur WEP gesichertes Wireless LAN erfolgreich wÑren.
  WPA/WPA2-VerschlÅsselung wird nur mit Wireless LAN-GerÑten unterstÅtzt, die mit dem
  [.IDPNL_PREREQUISITES GenMac-Treiber] betrieben werden.
- ein zumindest WEP-gesichertes Netzwerk immerhin ein weniger interessantes Ziel darstellt
  im Vergleich zu einem ungesicherten, besonders fÅr Angreifer, die lediglich eine schnelle und
  kostenlose Verbindung zum Internet suchen. Dennoch kann die WEP-VerschlÅsselung Åberwunden werden.
- es in einigen LÑndern/Staaten zumindest illegal ist, ein Wireless LAN auszuspionieren,
  welches mittels VerschlÅsselung geschÅtzt ist

.. ----------------------------------------
.3 Profil-Verbindungssuche
.. ----------------------------------------
.an IDPNL_CONFIGURE_PROFILESCAN
.
Benutzerdefinierte [.IDPNL_PROFILEPROPERTIES Verbindungsprofile] kînnen in eine
Profil-Verbindungssuche aufgenommen werden. Wenn eine solche Suche gestartet
wird, lÑdt der [=TITLE] nacheinander die entsprechenden Profile, und stoppt,
sobald mit einem der Profile eine Verbindung aufgebaut werden konnte.

Dies ist nur fÅr private Netzwerke sinvoll, da es fÅr îffentliche Netzwerke
sinvoller ist, zu [.IDPNL_HOTSPOT îffentlichen ZugÑngen/hotspots] manuell Verbindung
aufzunehmen bzw. diese zu suchen, denn aus [.IDPNL_CONFIGURE_SECURITY SicherheitsgrÅnden]
sollte eine Verbindung zu einem îffentlichen Zugang nur mit Absicht aufgebaut werden,
und nicht etwa beilÑufig bzw. automatisch.

Auf der [.IDPNL_PROPERTIES_PAGESCAN]-Seite des
Eigenschaften-Notizbuchs kann die Verbindungssuche so konfiguriert werden,
dass sie bei Programmstart und/oder bei Wiedereinstecken einer PCMCIA-Karte
automatisch startet.

Ein weit verbreiteter Anwendungsfall fÅr die Verbindungssuche ist,
wenn man mindestens zwei Verbindungsprofile erstellt, so z.B. fÅr
je ein Wireless LAN im BÅro und Zuhause. Wenn der [=TITLE] konfiguriert
wurde, dass die Profil-Verbindungssuche bei Programmstart aktiviert wird,
wird das System, nach einigen Sekunden, automatisch eine Verbindung
zu einem der betreffenden privaten Netzwerke aufbauen, wenn das System
in deren NÑhe gestartet wird.

.. ----------------------------------------
.3 Verwendung von Skripts fÅr Verbindungsauf- und abbau
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT
.
[=TITLE] kann ein Skript (einfaches CMD Skripts oderr REXX) bei erfolgtem
Verbindungsaufbau oder -abbau ausfÅhren, um benutzerdefinierte Aktionen
fÅr Ihre Wireless LAN-Verbindungen zu verarbeiten.

Dieses Skript wird ausgefÅhrt
.ul compact
- nachdem die TCP/IP-Schnittstelle konfiguriert  oder
- bevor sie dekonfiguriert wurde.

[=TOPICS]
.su H50

.. ----------------------------------------
.4 Skript- und Logdateinamen
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_FILES
.
Die folgenden Dateien werden von [=TITLE] verwendet, wenn
sie im
[.IDPNL_PROPERTIES_PAGESCRIPT Skriptverzeichnis] vorhanden sind:
.pl [=PARMLIST_PARMS]
- xwlan.cmd
= entweder ein [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] oder
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX] Skript
- xwlan.in
= Textdatei, die die Daten fÅr
  [.IDPNL_CONFIGURE_SCRIPT_REDIRINPUT Tastatureingabe-Umleitung]
  enthalten

Die folgenden Dateien werden von [=TITLE] im
[.IDPNL_PROPERTIES_PAGESCRIPT Skriptverzeichnis] geschrieben:
.pl [=PARMLIST_PARMS]
- xwlan.log
= kummulierte Logdatei mit der Standardausgabe und Fehlerausgabe der
  Aufrufe des xwlan.cmd Skripts.
- xwlan.#xxx#
= wobei #xxx# eine dreistellige Zufallszahl: temporÑre Logdatei
  mit der Ausgabe eines Aufrufs des xwlan.cmd Skripts. Im Falle, dass
  eine solche temporÑre Logdatei nicht an die kummulierte Logdatei
  angehÑngt werden kann, verbleibt die temporÑre Datei im Skriptverzeichnis.

.. ----------------------------------------
.4 Verwendung eines CMD-Skripts
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_CMD
.
Wenn ein einfaches [.IDPNL_APPENDIXSCRIPT_CMD CMD-Skript]
fÅr Verbindungsaufbau und -abbau verwendet wird, werden folgende
Umgebungsvariablen an dieses Åbergeben, sodass das Skript die
entsprechenden Akionen ausfÅhren kann:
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
.4 Verwendung eines REXX-Skripts
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REXX
.
Wenn ein [.IDPNL_APPENDIXSCRIPT_REXX REXXSkript]
fÅr Verbindungsaufbau und -abbau verwendet wird, werden folgende
Variablen an dieses Åbergeben, sodass das Skript die
entsprechenden Akionen ausfÅhren kann:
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
.4 asynchrone AusfÅhrung des Skripts
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_ASYNC
.
Nornmalerweise wartet [=TITLE] auf das Ende der AusfÅhrung des Skripts,
bevor die Prozedur zum Verbindungsauf- oder abbau weiter ausgefÅhrt wird,
sodass weitere Aktionen erst mîglich sind, nachdem ein Skript abgearbeitet wurde.

Wenn ein das Skript zur AusfÅhrung eines Ereignisses viel Zeit benîtigt
und damit den [=TITLE] zu lange blockiert, kann man auf der
[.IDPNL_PROPERTIES_PAGESCRIPT] Einstellungsseite die Option
*[=IDT_IDCHB_WAITFORSCRIPTS]* ausschalten.

Dann wird der [=TITLE] durch die AusfÅhrung des Skripts fÅr ein Ereignis
nicht mehr blockiert. In jedem Falle wird zu jedem Zeitpunkt
das Skript nur einmal zu gleichen Zeit ausgefÅhrt, hierfÅr wartet jeder
in einem separaten Thread gestartete Aufruf des Skripts auf die Beendigung
des zur Zeit laufenden Aufrufs.

Problematisch wird es, wenn durch wiederholte Interaktion des Benutzers
mehrere Aufrufe des Skripts in schneller Folge nacheinander gestartet
werden und dann gleichzeitig auf die Beendigung des gegenwÑrtig laufenden
Aufrufs warten - die Einhaltung der Reihenfolge ist in diesem Fall
nicht sichergestellt.

Um dieses Problem zu vermeiden, wird empfohlen:
.ul compact
- das Skript wieder synchron aufzurufen
- lÑnger dauernde Kommandos in ein getrenntes Skript auszulagern
  und dieses vom [=TITLE]-Skript aus per [inf:cmdref START]-Kommando
  aufzurufen.

.. ----------------------------------------
.4 Verwendung von Tastatur-Eingabeumleitung
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REDIRINPUT
.
Im Falle, dass Kommandos des Skripts Tastatureingabe benîtigt,
kann der Inhalt der Datei [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.in] im
[.IDPNL_PROPERTIES_PAGESCRIPT Skriptverzeichnis]
anstelle von Tastatureingaben verwendet werden. Andernfalls
wird das Skript bei der AusfÅhrung von Kommandos, die
Tastatureingaben erwarten, hÑngen bleiben und nicht beendet werden.

.at fc=red
[=NOTE]
.ul compact
- Eingabeumleitung wird nur mit Kommandos funktionieren, die
  *nicht den Inhalt des Tastaturpuffers lîschen*, bevor sie
  weitere TastendrÅcke akzeptieren. Befehle, die den Tastaturpuffer
  lîschen, kînnen im xwlan.cmd Skript nicht verwendet weren
.at

.. ----------------------------------------
.4 Wichtige Betrachtungen zum Arbeitsverzeichnis
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_WORKINGDIR
.
Wenn die Widget-Version des [=TITLE] ein Skript ausfÅhrt,
ist das Wurzelverzeichnis des Startlaufwerkes des Betriebssystems
das aktuelle Verzeichnis.

.at fc=red
[=NOTE]
.ul compact
- Das Skript darf das aktuelle Verzeichnis nicht verÑndern oder muss dieses
  wenigstens bei Beendigung des Skripts wieder auf den vorherigen Wert setzen,
  sonst wird das Arbeitsverzeichnis der gesamten *Workplace Shell* verÑnbdert,
  und das kann zu unvorhergesehenen Ereignissen fÅhren.
- zum ZurÅcksetzen des aktuellen Verzeichnisses kann wie folgt vorgegangen werden:
.ul
  - im [.IDPNL_APPENDIXSCRIPT_CMD CMD-Skript]
.ul compact
    - zu Beginn AusfÅhren des [inf:cmdref SETLOCAL]-Befehls und
    - zu Ende AusfÅhren des [inf:cmdref ENDLOCAL]-Befehls
.el
.
    Beachten Sie aber, dass diese Befehle nicht verschachtelt werden kînnen.
  - im [.IDPNL_APPENDIXSCRIPT_REXX REXX-Skript]
.ul compact
    - zu Beginn AusfÅhren der [inf:rexx SETLOCAL]-Funktion und
    - zum Ende AusfÅhren der [inf:rexx ENDLOCAL]-Funktion
.el
.el
.at

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_EVENT
.
CMD Skriptvariable: WLAN__EVENT
.
REXX Skriptvariable: WLan.__EVENT

Diese Variable gibt das Ereignis an, wegen dem das Skript aufgerufen wurde,
und hat einen der folgenden Werte:
.ul compact
- CONNECT
- DISCONNECT
.el

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_PROFILENAME
.
CMD Skriptvariable: WLAN__PROFILENAME
.
REXX Skriptvariable: WLan.__PROFILENAME

Diese Variable gibt den Namen des aktuellen Profils an,
wie er auf der [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION]
Profil-Eigenschaftenseite eingegeben wurde.

Wenn hingengen eine Verbindung zu einem
[.IDPNL_HOTSPOT îffentlichen Zugang] besteht,
ist diese Variable leer.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SSID
.
CMD Skriptvariable: WLAN__SSID
.
REXX Skriptvariable: WLan.__SSID

Diese Variable gibt den [=IDT_IDTXT_SSIDCAPTION] des Zugangspunktes an,
zu dem eine Verbindung besteht.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPCONFIG
.
CMD Skriptvariable: WLAN__IPCONFIG
.
REXX Skriptvariable: WLan.__IPCONFIG

Diese Variable gibt den Typ der TCP/IP-Konfiguration an,
wie dies auf der [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]
Profil-Eigenschaftenseite eingegeben wurde,
und hat einen der folgenden Werte:
.ul compact
- NONE
- MANUALLY
- DHCP
.el

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPINTERFACE
.
CMD Skriptvariable: WLAN__IPINTERFACE
.
REXX Skriptvariable: WLan.__IPINTERFACE

Diese Variable gibt die TCP/IP-Schnittstelle an, an die die
Wireless LAN-Einheit gebunden ist.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPADDRESS
.
CMD Skriptvariable: WLAN__IPADDRESS
.
REXX Skriptvariable: WLan.__IPADDRESS

Diese Variable gibt die TCP/IP-Adresse an, auf die die
TCP/IP-Schnittstelle der Wireless LAN-Einheit gegenwÑrtig
konfiguriert ist.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPNETMASK
.
CMD Skriptvariable: WLAN__IPNETMASK
.
REXX Skriptvariable: WLan.__IPNETMASK

Diese Variable gibt die Netzwerkmaske an, auf die die
TCP/IP-Schnittstelle der Wireless LAN-Einheit gegenwÑrtig
konfiguriert ist.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERNAME
.
CMD Skriptvariable: WLAN__DRIVERNAME
.
REXX Skriptvariable: WLan.__DRIVERNAME

Diese Variable gibt den Namen des Treibers fÅr
die Wireless LAN-Einheit an,wie z.B.: *PRISMC$*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERTITLE
.
CMD Skriptvariable: WLAN__DRIVERTITLE
.
REXX Skriptvariable: WLan.__DRIVERTITLE

Diese Variable gibt den Titel des Treibers fÅr
die Wireless LAN-Einheit an,wie z.B.:
*Generic PRISM driver for PCMCIA/PLX cards*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SCRIPTDIR
.
CMD Skriptvariable: WLAN__SCRIPTDIR
.
REXX Skriptvariable: WLan.__SCRIPTDIR

Diese Variable gibt das Skriptverzeichnis an,
wie dies auf der [.IDPNL_PROPERTIES_PAGESCRIPT]
Eigenschaftenseite eingegeben wurde.

.. ----------------------------------------
.3 Kabellose und kabelgebundene Verbindungen zu demselben Netzwerk
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID
.
Es wurde immer wieder gefragt, wie ein Benutzer mit seinem
Notebook zweifach Verbindung zu demselben Netzwerk zur gleichen Zeit
aufnehmen kann, sowohl kablellos als auch kabelgebunden.
Ausserdem kam die Erwartung auf, dass das System selbststÑndig
ermitteln wÅrde, welche der beiden Verbindungen verfÅgbar ist,
und automatisch zur verfÅgbaren Verbindung umschalten wÅrde. Wenn
beide Verbindungen verfÅgbar wÑren, wÅrde das System automatisch
die schnellere Verbindung wÑhlen.

*UnglÅcklicherweise ist das nicht mîglich.*
.
[=TOPICS]
.su 1 H50

.. ----------------------------------------
.4 Netzwerk Beispielsszenario
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SCENARIO
.
Gehen wir von einer weitverbreiteter Netzwerkkonfiguration aus, bestehend aus
.ul compact
- einem (A)DSL-Router, der auch als Wireless LAN zugangspunkt und als DHCP Server dient
- einem Notebook mit installierter und funtionsfÑhiger Wireless LAN Hardware

HierfÅr gilt:
.ul compact
- das Beispiel ist ebenfalls gÅltig, falls kein DHCP-Server, sondern statische
  TCP/IP-Adressen verwendet werden.
- anstelle eines DSL-Routers oder zusÑtzlich hierzu kînnen ebenfalls ein
  oder mehrere Desktop-PCs in die Konfiguration aufgenommen werden.
  auch in diesem Fall besteht das Problem darin, dass _irgendeine_
  Netzwerkkomponente (egal, ob Router oder Desktop-PC) sowohl
  kabellos und Åber Kabel zu jeder Zeit erreichbar sein soll.

In unserem Beispiel sieht die TCPIP-Konfiguration unter anderem wie folgt aus:

_*Router/Zugangspunkt/DHCP-Server*_
.fo off
lan0 192.168.1.1/255.255.255.0
.fo on

_*Notebook*_
.fo off
kabel    lan0     192.168.1.2/255.255.255.0
kabellos lan1     192.168.1.3/255.255.255.0
Standardleitweg   192.168.1.1/255.255.255.0
.fo on

[=NOTE]
.ul
- Augf dem Notebook sind die TCP/IP-Schnittstellen sowohl fÅr die
  kabelgebundene und kabellose Verbindung fÅr das selbe TCP/IP
  Subnetzwerk (192.168.1) konfiguriert, da sie ihre Adresse vom selben
  DHCP-Server beziehen. Dies wÑre notwendigerweise auch der Fall,
  wenn diese Schnittstellen mit statischen TCP/IP-Adressen konfiguriert
  wÅrden, da sie beide alle Komonenten desselben TCP/IP Subnetzwerks
  erreichen sollen (hier: den Router)
- wÑhrend der DHCP Client von OS/2 und ecomStation auf die Konfiguration
  von maximal einer LAN-Schnittstelle beschrÑnkt ist, ist es dennoch mîglich,
  eine zweite Schnittstelle mit DHCP zu konfigurieren. Dies kann erreicht werden,
  indem dhcpcd.exe abgebrochen wird (dhcpmon /t oder kill), bevor ein weiterer
  DHCP Lease mittels *dhcpstrt* angefordert wird.
.
  Genau so geht der [=TITLE] vor.
.. ----------------------------------------
.4 TCP/IP Adressbereichskonflikt
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT
.
Ein EinschrÑnkung des TCP/IP Netzwerkprotokolls ist,
dass ein System nur eine Netzwerkschnittstelle fÅr ein
TCP/IP-Subnetzwerk konfigurieren darf (in unserem Beispiel:
192.168.1).
Andernfalls kann der TCP/IP-Stack nicht lÑnger anhand der
Konfiguration eindeutig entscheiden, welche Schnittstelle
dafÅr verwendet werden soll, um Pakete an Systeme zu senden,
die Teil dies entsprechenden TCP/IP Subnetzwerkes sind
(so wie z.B. der Router, auf _192.168.1_.1 konfiguriert).

Wenn mehr als eine Schnittstelle auf dasselbe Subnetzwerk,
also auf den Adressbereich des Subnetzwerkes konfiguiert ist,
stehen diese Schnittstellen in einem Konflikt zueinander. In
diesem Fall entscheidet der TCP/IP-Stack selbststÑndig,
welche der beiden Schnittstellen fÅr das Subnetzwerk zustÑndig
sein soll. Hierbei wird die Schnittstelle mit der niedrigsten Adresse
bevorzugt, und alle hierzu im Konflikt stehenden Schnittstellen
werden gÑnzlich ignoriert.
Die Verbindung zum entsprechenden Subnetzwerk funktioniert
solange, wie die die bevorzugte Schnittstelle eine physische
Verbindung hat.

In unserem [.IDPNL_CONFIGURE_HYBRID_SCENARIO Beispiel] werden auf
dem Notebook alle Pakete an das
Subnetzwerk 192.168.1 Åber die Schnittstelle lan0 versendet,
wÑhrenddessen lan1 ignoriert wird. Wenn der Benutzer das Netzwerkkabel
zieht, wird die Verbindung ausfallen. Es wÅrde nichts nÅtzen, dass
die kabellose Verbindung verfÅgbar ist, weil deren Schnittstelle
immer noch ignoriert wÅrde.

Dasselbe Problem wÅrde auch umgekehrt auftreten, wenn die kabellose
Schnittstelle auf die niedrigere Adresse konfiguriert wÅrde.
Dann wÅrde die Verbindung ausfallen, wenn die kabellose Verbindung
nicht mehr existiert, ganz gleich, ob die kabelgebundene Verbindung
noch verfÅgbar wÑre, oder nicht.

.. ----------------------------------------
.4 Automatische Erkennung eines TCP/IP-Adressbereichskonflikts
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_DETECTCONFLICT
.
Ein mîglicher
[.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT Addressbereichskonflikt],
wie hier beschrieben, wird automatisch erkannt, wenn eine Konfiguration der
TCP/IP-Schnittstelle der Wireless LAN-Einheit entweder durch
[=TITLE] oder per DHCP durchgefÅhrt wurde. Um den Konflikt
aufzulîsen, wird eine Anfrage beim Benutzer gestellt, um die
Konfiguration fÅr eine der beiden Schnittstellen zurÅckzunehmen.

Dies wird auch bei der halbautomatischen
[.IDPNL_CONFIGURE_HYBRID_SOLUTION] eingesetzt.

.. ----------------------------------------
.4 Umschaltung zwischen TCP/IP-Schnittstellen
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SOLUTION
.
Um einen [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT] und damit
eine mîglicherweise tote Verbindung zu vermeiden, ist es notwendig,
explzit zwischen der kabelgebundenen und kabellosen Schnittstelle
hin- und herzuschalten.

In Bezug auf den TCP/IP Stack  kann dies erreicht werden, wenn
eine Schnittstelle gelîscht und die andere konfiguriert wird,
sodass nur eine Schnittstelle zu einer Zeit fÅr dasselbe Subnetzwerk
aktiv ist.

Wenn ummgeschaltet wird, ist es vorher auch notwendig,
den Standardleitweg zu lîschen, und nach der Umschaltung wieder
einzurichten, da diese Definition mit der gerade aktiven Schnittstelle
verknÅpft ist. Ebenso muss der Inhalt des ARP Cache gelîscht werden,
um alle Verbindungdaten neu ermitteln zu lassen, mittels des
Standardleitwegs Åber die nun neu konfigurierte Schnittstelle.

Dieser Umschaltemechanismus wird bis zu einem gewissen Teil von
[=TITLE] unterstÅtzt. Wenn dieses Feature benîtigt wird, konfigurieren
Sie dieses Programm wie im folgenden Abschnitt beschrieben:
.sl compact
- [.IDPNL_CONFIGURE_SWITCH]

.. ----------------------------------------
.3 Umschaltung zwischen kabelloser und kabelgebundener Verbindung
.. ----------------------------------------
.an IDPNL_CONFIGURE_SWITCH
.
FÅhren Sie die folgenden Schritte durch, um mit Hilfe
des [=TITLE] zwischen kabelloser und kabelgebundener
Verbindung zu einem bestimmten Netzwerk umschalten zu kînen:
.ul
- Im *TCP/IP Konfigurationsprogramm*
.ul compact
  - konfigurieren Sie die TCP/IP-Schnittstelle der kabelgebundenen
    Netwerkkarte
  - konfigurieren Sie _nicht_ die TCP/IP-Schnittstelle der
    Wireless LAN-Einheit.
..
- erstellen Sie ein Verbindungsprofil fÅr das betreffende
  Wireless LAN-Netzwerk
  (sehen Sie [.IDPNL_CONFIG_CONFIGURE], um Details zu erfahren)
.ul compact
  - wÑhlen Sie auf der Eigenschaften-Notizbuchseite
    [.IDPNL_PROFILEPROPERTIES_PAGETCPIP] fÅr dieses Verbindungsprofil
    entweder
    - *[=IDT_IDSTR_CONFIGTYPE_DHCP]* oder
    - *[=IDT_IDSTR_CONFIGTYPE_MANUALLY]*
.el
    fÅr die TCP/IP-Schnittstelle der Wireless LAN-Einheit.
    Wenn Sie manuelle Konfiguration wÑhlen, vergessen Sie nicht,
    die TCP/IP-Addresse der Routerkomponente mit Internetzugriff als
    Standardleitweg zu konfigurieren
..
- wÑhlen Sie auf der
  Eigenschaften-Notizbuchseite [.IDPNL_PROPERTIES_PAGETCPIP] die Option
  *[=IDT_IDCHB_EXECSETUP]* aus. Hiermit werden Teile der *LAN Konfiguration*
  (setup.cmd) ausfÅhrt, wenn eine Wireless LAN-Verbindung beendet wird.
  Dies setzt die Konfiguration der TCP/IP-Schnittstellen und Routen
  auf den Zustand nach dem Systemstart zurÅck, und rekonfiguriert damit
  auch die Schnittstelle fÅr die kabelgebundene Netzwerkkarte.

Wenn das System auf diese Weise konfiguriert wurde, wird es beim Start
zunÑchst eine kabelgebundene Verbindung konfigurieren. Die Umschaltung
zwischen kabelgebundener und kabelloser Schnittstelle geht wie folgt:

_*Umschalten zu kabelloser Verbindung*_

Wenn der [=TITLE] eine Verbindung zu Ihrem Wireless LAN Zugangspunkt
aufbaut, wird er automatisch die TCP/IP-Schnittstelle Ihrer
Wireless LAN-Einheit konfigurieren. Daraufhin wird er ggfs.
einen [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT] feststellen und eine
Benutzerabfrage bringen. Hierbei kann gewÑhlt werden, ob die Konfiguration
fÅr die TCP/IP-Schnitstelle entweder der kabellosen oder kabelgebunden
Netwerkkarte beibehalten werden soll. DrÅcken Sie *Ja*, um die
Konfiguration der kabellosen Schnitstelle beizubehalten und die
der kabelgebundenen Schnittstele zu verwerfen. Damit ist die Umschaltung
auf die kabellose Verbindung vollzogen.

[=NOTE]
.ul
- um sicherzustellen, dass der [=TITLE] nicht versehentlich die
  Wireless LAN-Schnittstelle konfiguriert und damit vielleicht
  eine laufende DatenÅbertragung via TCP/IP unterbricht (wie z.B.
  einen FTP-Download usw.), kînnen Sie den Funk deaktivieren, indem Sie
  aus dem KontextmenÅ des [=TITLE] Widgets/Fensters den Eintrag
  *[=IDT_IDMEN_ENABLERADIO]* deselektieren.
.
  Ausserdem kann das Programm so konfiguriert werden, dass der Funk
  beim Start immer deaktiviert ist, indem auf der
  Eigenschaften-Notizbuchseite [.IDPNL_PROPERTIES_PAGERADIO] die Option
  *[=IDT_IDRBT_RADIOOFF]* ausgewÑhlt wird.
..
- Um zu verhindern, dass Sie der [=TITLE] jedesmal fragt, wenn zur
  Wireless LAN-Einheit gewechselt werden soll, kînnen Sie auf der
  Eigenschaften-Notizbuchseite [.IDPNL_PROPERTIES_PAGETCPIP] den Wert
  fÅr die Option *[=IDT_IDTXT_CONFLRESOLVE]* auf
  *[=IDT_IDSTR_CONFLRESOLVE_AUTO]* setzen.

_*Umschalten zu kabelgebundener Verbindung*_

Um zur kabelgebundenen Verbindung zurÅckzuschalten, wÑhlen Sie aus
dem KontextmenÅ des [=TITLE] Widgets/Fensters entweder:
.ul compact
- *[=IDT_IDMEN_ENABLERADIO]*, um den Funk einzuschalten
- *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_UNCONFIG]*

Um daraufhin wieder zur kabellosen Verbindung zurÅckzuschalten
.ul compact
- deselektieren Sie *[=IDT_IDMEN_ENABLERADIO]*, um den Funk auszuschalten
- *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_CONFIG]*

Um diesen Schritt zu vereinfachen setzen Sie auf der Eigenschaften-Notizbuchseite
[.IDPNL_PROPERTIES_PAGEMOUSE] den Wert fÅr die Option *[=IDT_IDTXT_MB1DBLCLICK]*
entweder auf:
.ul compact
- *[=IDT_IDSTR_MB1DBL_ENABLERADIO]*
- *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*

Daraufhin kann man mit einem Doppelklick auf das [=TITLE] Widget/Fenster
zwischen kabelgebundener und kabelloser Verbindung umschalten.

[=NOTE]
.ul compact
- Stellen Sie sicher, dass Sie bei einer Methode bleiben, also entweder
  (De)Aktivierung des Funks oder Deaktivierung und Rekonfiguration der
  TCP/IP-Schnittstelle. Wenn Sie die Methoden mischen, funktioniert
  das Wechselspiel nicht in allen FÑllen.

.. ----------------------------------------
.3 Konfiguration des DHCP Clients
.. ----------------------------------------
.an IDPNL_CONFIGURE_DHCP
.
Der DHCP Client wird durch den [=TITLE] konfiguriert, wenn
.ol compact
- die Konfiguration des DHCP Client in den
  [.IDPNL_PROPERTIES_PAGETCPIP2 Eigenschaften] des Programms
  aktiviert ist und
- die entsprechenden Optionen im
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP Verbindungsprofil]
  ausgewÑhlt sind

[=TOPICS]
.su H50

.. ----------------------------------------
.4 DHCP Optionen
.. ----------------------------------------
.an IDPNL_CONFIGURE_DHCP_OPTIONS
.
Die folgenden DHCP Optionen werden durch den
[=TITLE] konfiguriert, wenn die Konfiguration
des DHCP Clients in den
[.IDPNL_PROPERTIES_PAGETCPIP2 TCP/IP-Eigenschaften].
aktiviert ist.

Folgende Optionen werden immer abgefragt:
.fo off
option 1          ## request Subnet Mask
option 3          ## request Router (Gateway)
option 26         ## request MTU size
option 28         ## request Broadcast Address
.fo on

Die folgenden Optionen werden entweder mit der Anweisung
*option* abgefragt, oder mit der Anweisung *reject* zurÅckgewiesen,
je nachdem, wie der Wert der entsprechenden TCP/IP-Eigenschaft
in dem [.IDPNL_PROFILEPROPERTIES_PAGETCPIP Verbindungsprofil]
lautet:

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
..
*[=IDT_IDCHB_OPTIONHOSTNAME]*
.fo off
option 12 "hostname" ## provide hostname
.fo on
wobei #hostname# durch den Wert der Umgebungsvariable
HOSTNAME ersetzt wird. Da diese Option dem DHCP Server
lediglich zur VerfÅgung gestellt wird, und nicht von dort
zurÅchgegeben wird, so wird sie entweder abgefragt,
oder erscheint gar nicht in der Konfigurarionsdatei.

.. ----------------------------------------
.4 Schreiben der DHCP Client Konfigurationsdatei
.. ----------------------------------------
.an IDPNL_CONFIGURE_DHCP_WRITE
.
Vor jeder Anforderung eines DHCP-Lease startet der
[=TITLE] den DHCP Client Deamon neu.

Davor, und wenn die Konfiguration des DHCP Clients
in den Einstellungen des [=TITLE] aktiviert ist,
so wird die DHCP Client-Konfigurationsdatei
*%etc%\dhcpcd.cfg* ÅberprÅft. Falls sie nicht dem
benîtigten Inhalt entspricht, wird sie Åberschrieben.
Dabei gehen alle ggf. manuell zuvor gemachten énderungen
verloren.

Wenn die Datei geschrieben wird, hÑngt der [=TITLE] ein
erweitertes Attribut namens *XWLAN.DHCPCFG* an. Damit kann
entschieden werden, ob eine Sicherheitskopie benîtigt wird,
bevor die Datei Åberschrieben wird.
.
Beim ersten Schreiben der Datei trÑgt damit die Datei das
erweiterte Attribute nicht. Dann wird eine Sicherungskopie mit
dem Namen *%etc%\dhcpcd.bak* erstellt, wobei eine bereits
mit diesem Namen existierende Datei Åberschrieben wird.

.at fc=red
[=NOTE]
.ul compact
- wenn die Konfiguration des DHCP Clients nicht aktiviert ist,
  so wird der DHCP Client mit der gegenwÑrtig vorhandenen
  Konfigurationsdatei verwendet.
- die Sicherungsdatei wird nicht zurÅckgesichert, wenn die
  Konfiguration durch den [=TITLE] zuvor aktiviert wurde und dann
  deaktiviert wird.
.at

.... ----------------------------------------
...2 EinschÑnkungen
.... ----------------------------------------
...an IDPNL_LIMITATIONS
...
..Die aktuelle Version des [=TITLE]s hat die folgenden EinschrÑnkungen:
...ul

.. ################
.include history.deu
.. ################

.. ################
.. #.. ----------------------------------------
.. #.3 Unverîffentlichte Version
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
- Exceptq zur Fehlereingrenzung
- Spanisch öbersetzung dank Alfredo
- Sicheres strcpy an vielen Stellen
- Neuer wpa__supplicant mit Fix fÅr KRACK und pmprintf UnterstÅtzung
- Fenstergrî·e wpa__supplicant einstellbar
- Experimentelle Funktion - wpa__supplicant.conf Datei

_*GeÑndert:*_
.ul
- PmPrintf Ausgaben Åber Standard pmprintf.dll anstatt eignem printf.c Modul. PrÅfung wÑhrend der Laufzeit ob diese DLL am System vorhanden ist und dynamisches Laden der pmprintf Functionen.

_*Behobene Fehler:*_
.ul
- Ticket ##47, ##49, ##50
- Ticket ##

.. ----------------------------------------
.3 Version 3.13
.. ----------------------------------------
.an IDPNL_REVISION_313
.
_*Neu:*_
.ul

_*Behobene Fehler:*_
.ul
- Ticket ##46, ##37, ##34
- Ticket ##31

.. ----------------------------------------
.3 Version 3.12
.. ----------------------------------------
.an IDPNL_REVISION_312
.
_*Neu:*_
.ul
- "Internet Systems Consortium DHCP Distribution Version 3.1-ESV-R3" dhcp client wird
  verwendet anstatt des OS/2 dhcp DÑmons (yum install dhclient)
- Getestet mit WPA supplicant v2.0 und v2.2 (wpa__supplicant v2.2 (eCS-v1) inkludiert)
- Test auf installierte dhclient.exe und wpa__supplicant.exe Version und Anzeige dieser auf den entsprechenden
  Seiten des Eigenschaften Dialogs
- Beep beim Erstellen einer Verbindung und bei DHCP Problemen kann nun deaktiviert werden ([.IDT_IDCHB_DHCLIENTBEEP KlÑnge vom DHCLIENT])
- Meldungen von dhclient.exe kînnen nun auch in eine Log Datei geschrieben werden ([.IDPNL_PROPERTIES_PAGETCPIP2])
- Unlock von gesperrten Dateien wÑhrend der Installation (gefixtes unlock.exe inkludiert)
- Readme.txt und ifc2.cmd script zugefÅgt
- Pfad Information fÅr wpa__supplicant wird nun im Dialog angezeigt (##23)
- Einstellung zum öberschreiben der LAN Schnittstellennummer welche dhclient verwenden soll (Genmac bug wenn fxwrap.sys und switch.os2 installiert sind)
- "wpa__supplicant reassociate" nach Verbindungsabbruch (experimentielles Feature)

_*Behobene Fehler:*_
.ul
- Leere Verbindungsliste wenn zu viele Hotspots empfangen werden
- Lîschen und wieder setzen der Leitwege beim Umschalten zwischen WLAN und LAN funktioniert
  nun zuverlÑssig und ist nicht mehr vom Timing des dhcp DÑmons abhÑngig
- Sporadischer Absturz beim Lîschen von Routen behoben
- Absturz bei defekten Profildaten behoben (Profilname wird als damaged gekennzeichnet)
- DHCP funktioniert nun auch wenn mehrere DHCP Server im Netz verfÅgbar sind (Dank ISC dhclient)
- Blockieren des xcenters/ der WPS durch dhclient Prozess
- Gesperrte Dateien werden nun entsperrt wÑhrend der Installation
- Logging Einstellung fÅr dhclient wird nun gespeichert (##14)
- Diverse Felder in Dialogen sind nun grî·er damit Text auf Systemen mit gro·er Standardschrift nicht beschnitten wird
- wpa__supplicant wird nun in mit grî·erem Fenster gestartet

.. ----------------------------------------
.3 Version 3.11 (nur eingeschrÑnkt verîffentlicht)
.. ----------------------------------------
.an IDPNL_REVISION_311
.
_*Neu:*_
.ul
- die PrÅfung auf Konflikte zwischen TCP/IP-Adressbereichen werden nicht mehr
  durchgefÅhrt, solange die TCP/IP-Schnittstelle des kabellosen Netzwerkadapters
  auf eine LLA-Adresse (169.254/16) konfiguriert ist.
- [.IDPNL_MOUSEACTIONS Mausaktionen] zum ôffnen
  des Eigenschaften-Notizbuchs sowie der Dialoge zur Zugangssuche
  und zum Erstellen bzw. éndern von Profilen hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGEMOUSE Mauseigenschaften] hinzugefÅgt,
  um die Aktionen fÅr das Doppelklicken bei gehaltener Shift, Steuerungs- oder
  Alt-Taste zu definieren
- [.IDPNL_PROPERTIES_PAGETCPIP2 globale] und
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP Profil-]Eigenschaften zur Konfiguration
  des [.IDPNL_CONFIGURE_DHCP DHCP Clients]
- Fehler im GenMac Driver Interface Module behoben, der mit bestimmten Treibern
  die Benutzung von WPA-VerschlÅsselung verhindert
- neue Eigenschaften-Seite [.IDPNL_PROFILEPROPERTIES_PAGEAUTOSTART] fÅr Verbindungsprofil
  hinzugefÅgt
- Fehler behoben, der fÅr das Eintragen des Routernamens in gro·e hosts-Dateien
  sher viel Zeit benîtigte

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEMOUSE]: Informationen Åber neue Mauseigenschaften und -aktionen hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGETCPIP2]: neue Seite fÅr DHCP-Eigenschaften hinzugefÅgt
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: neue Seite fÅr DHCP-Eigenschaften hinzugefÅgt
- [.IDPNL_CONFIGURE_DHCP]: neue Seite Åber DHCP-Konfiguration hinzugefÅgt
- [.IDPNL_PROFILEPROPERTIES_PAGEAUTOSTART]: neue Seite fÅr Autostart-Eigenschaften des Verbindungsprofils
  hinzugefÅgt
- [.IDPNL_CONFIGURE_SCRIPT_CMD]: fehlende VerknÅpfung zu [.FN_VAR_IPADDRESS WLAN__IPADDRESS] hinzugefÅgt
- [.IDPNL_CONFIGURE_SCRIPT_REXX]: fehlende VerknÅpfung zu [.FN_VAR_IPADDRESS WLan.__IPADDRESS] hinzugefÅgt

.. ----------------------------------------
.3 Version 3.10
.. ----------------------------------------
.an IDPNL_REVISION_310
.
_*Neu:*_
.ul
- nach Verbindungsabbau wird die TCP/IP-Schnittstelle des kabellosen
  Netzwerkadapters auf eine LLA-Adresse (169.254/16) gesetzt, dies
  behebt Probleme bei der Verwendung des Netzwerkprotokolls *NetBIOS
  Åber TCP/IP*. Dies kann in den [.IDPNL_PROPERTIES_PAGETCPIP]-Eigenschaften
  abgeschaltet werden.
- neue [.IDPNL_MOUSEACTIONS] hinzugefÅgt, das DrÅcken von Shift-Tasten
  wÑhrend Doppelklick auf das Widget mit Mausknopf Eins startet bestimmte
  Dialoge oder fÅhrt bestimmte Aktionen durch
- neue Eigenschaftenseite [.IDPNL_PROPERTIES_PAGEWPASUPP] und ein entsprechendes
  UntermenÅ *[=IDT_IDMEN_WPASUPP]* hinzugefÅgt, um den WPA Supplicant sichtbar
  machen und dessen Debug-Ausgabe festzulegen zu kînnen.
- Die PrioritÑt des WPA Supplicant wurde auf "Foreground Server" angehoben, sodass
  der periodische WPA SchlÅsselaustausch auch dann funktioniert, wÑhrend CPU-intensive
  Anwendungen laufen.
  Der Eintrag *[=IDT_IDMEN_WPASUPP_RECFG]* im MenÅ *[=IDT_IDMEN_WPASUPP]* ermîglicht
  es, die Verbindung zum WPA Supplicant zu erneuern, wenn der SchlÅsselaustausch
  dennoch zusammenbricht.
- Eintrag *[=IDT_IDMEN_IPCFG_PING]* zum MenÅ *[=IDT_IDMEN_IPCFG]* hinzugefÅgt.
- [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP Eigenschaften]
  *[=IDT_IDCHB_GATEWAYNAME]* und *[=IDT_IDTXT_GATEWAYNAME]*
  hinzugefÅgt, um den Wireless LAN Router in die Datei %ETC%\hosts einzutragen,
  sodass er immer unter demselben Namen erreichbar ist
- Dialog [.IDPNL_PROFILE] umbenannt und erweitert, nun kann ein Verbindungsprofil
  aus diesem Dialog heraus aktiviert werden.
- [.IDPNL_HOTSPOT_SCAN Scan-Dialog] erweitert, sodass er nun mit der Escape-Taste
  beendet werden kann

_*Behobene Fehler:*_
.ul
- Fehler im GenMac Driver Interface Module behoben, der unter UmstÑnden
  mehr als 100% SignalstÑrke ermittelte
- Fehler im WPA Supplicant behoben, der bei Verwendung von bestimmten GenMac-Treibern
  den Verbindungsaufbau zu Zugangspunkten (Access Points) erheblich verzîgerte
- Fehlerbehebung fÅr Verbindungsprobleme zum Zugangspunkt (Access-Point) mittels
  GenPrism-Treiber, wenn keine VerschlÅsselung verwendet wurde.
- Der DHCP Client-Deamon wird nun beendet, wenn Radio deaktiviert wird und
  die TCP/IP-Schnittstelle der Wireless LAN Einheit mit DHCP konfiguriert wurde.
  Die ermîglicht eine saubere [.IDPNL_CONFIGURE_SWITCH].
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY WEP-SchlÅssel], die im hexadezimaler
  Schreibweise eingegeben werden, kînnen nun auch mit *0X* (also mit grossem X)
  beginnen
- das Programm bricht nun nicht mehr ab, wenn die Eigenschaft [=IDT_IDTXT_WPAPSK]
  auf der Seite [.IDPNL_PROFILEPROPERTIES_PAGESECURITY] fÅr *[=IDT_IDSTR_WEPMODE_WPA_PSK]*
  oder *[=IDT_IDSTR_WEPMODE_WPA2_PSK]* lÑnger als 43 Zeichen ist (mîglich sind 63 Zeichen)
- Eintrag *[=IDT_IDMEN_IPCFG_PING]* zum MenÅ *[=IDT_IDMEN_IPCFG]* hinzugefÅgt.
- DHCP Behandlung Åberarbeitet, um das mehrmalige Versenden von DHCP-Anfrage zu verhindern
- Fehlerbehebung fÅr seltene FÑlle, wo eine Verbindung ohne VerschlÅsselung Åber das
  GenPrism-Treiberinterface nicht mîglich war

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_MOUSEACTIONS]: Informationen Åber neue Mausaktionen hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGETCPIP]: Informationen zu neuen Eigenschaften
  *[=IDT_IDCHB_GATEWAYNAME]* und *[=IDT_IDTXT_GATEWAYNAME]* hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGEWPASUPP]: neue Eigenschaftenseite hinzugefÅgt
- [.IDPNL_PROFILE]: Abschnitt Åberarbeitet und Information Åber neue SchaltflÑche
  *[=IDT_IDPBS_SELECTPROFILE]* hinzugefÅgt

.. ----------------------------------------
.3 Version 3.00
.. ----------------------------------------
.an IDPNL_REVISION_300
.
_*Neu:*_
.ul
- WPA- und WPA2 VerschlÅsselung wird nunmehr fÅr
  [.IDPNL_PREREQUISITES GenMac]-kompatible Wireless LAN-GerÑte unterstÅtzt
- Die TCP/IP-Schnittstelle der WLAN-Einheit wird beim Start dekonfiguriert, wenn
  der Funk beim Start automatisch ausgeschaltet wird, und zu diesem Zeitpunkt
  diese TCP/IP-Schnittstelle konfiguriert ist
- wenn die TCP/IP-Schnittstelle fÅr die Wireless LAN Einheit
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manuell] festgelegt wird, kann im Dialog fÅr
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP weitere TCP/IP-Optionen] die
  Grî·e der MTU, isbesondere fÅr DSL-Verbindungen, konfiguriert werden.
- neue [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP Eigenschaft] *[=IDT_IDCHB_TRIGGERWAN]* hinzugefÅgt
- neuer Wert *[=IDT_IDSTR_CONFLRESOLVE_AUTO]* wurde fÅr die
  [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP Eigenschaft] *[=IDT_IDTXT_CONFLRESOLVE]* hinzugefÅgt.
  Dies wird benîtigt fÅr das [.IDPNL_CONFIGURE_SWITCH]

_*Behobene Fehler:*_
.ul
- Die TCP/IP-Schnittstelle der WLAN-Einheit wird nun auch fÅr statische Konfiguration
  korrekt wieder aktiviert, wenn der Funk wieder eingeschaltet wird
- der [.IDPNL_CONFIGURE_SCRIPT Aufruf des Skripts bei Verbindungsaufbau]
  erfolgt nun erst, nachdem die Wireless TCP/IP-Schnittstelle verfÅgbar ist
- Die Berechnung der gemeldeten SignalstÑrke in Prozent im
  im GenMac Driver Interface Module (DIM) wurde korrigiert.
- Bei Addressbereichskonflikten, die bei
  [.IDPNL_CONFIGURE_HYBRID Wechsel zwischen kabellosen und kabelgebundenen Verbindungen zu demselben Netzwerk]
  auftreten kînnen, werden nunmehr existierende Routen fÅr die zu dekonfigurierende
  TCP/IP-Schnittstelle gelîscht und fÅr die verbleibende TCP/IP-Schnittstelle neu gesetzt.

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_MAIN]: Hinweis auf WPA supplicant hinzugefÅgt
- [.IDPNL_PREREQUISITES]: Voraussetzungen fÅr WPA-VerschlÅsselung hinzugefÅgt
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY]: Informationen Åber WPA-VerschlÅsselung hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGETCPIP]: Information zur neuen Eigenschaft *[=IDT_IDCHB_TRIGGERWAN]* hinzugefÅgt
  [.IDPNL_PROPERTIES_PAGETCPIP]: Informationen zur Eigenschaft *[=IDT_IDTXT_CONFLRESOLVE]* hinzugefÅgt
- [.IDPNL_CONFIGURE_SECURITY]: Informationen Åber WPA-VerschlÅsselung hinzugefÅgt
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: Informationen Åber Konfiguration der MTU hinzugefÅgt
- [.IDPNL_CONFIGURE_SWITCH]: Empfehlung zum Setzen der Eigenschaft *[=IDT_IDTXT_CONFLRESOLVE]*
  von *[=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]* auf *[=IDT_IDSTR_CONFLRESOLVE_AUTO]* geÑndert
- [.IDPNL_CONFIGURE_SCRIPT]: Details bzgl. Aufrufzeitpunkt der Scripte korrigiert
- [.IDPNL_LIMITATIONS]: Åberarbeitet
- [.IDPNL_CREDITS_GENERAL]: verschiedene Danksagungen hinzugefÅgt

.. ----------------------------------------
.3 Version 2.14
.. ----------------------------------------
.an IDPNL_REVISION_214
.
_*Neu:*_
.ul
- [.IDPNL_CREDITS_TRANSLATORS SprachunterstÅtzung] fÅr Schwedisch hinzugefÅgt
- der [.IDPNL_HOTSPOT_SCAN ZugÑnge suchen-Dialog] kann jetzt in der Grîsse verÑndert
  werden und speichert Position und Grîsse.
- die neue Einstellung *[=IDT_IDCHB_RADIOSTOP]* auf der Einstellungseite
  [.IDPNL_PROPERTIES_PAGERADIO] erlaubt es, den Funk automatisch zu deaktivieren,
  wenn eine Verbindung veloren geht oder nach Programmstart nicht aufgebaut werden kann.
- Programm *setlang.cmd* zum [.IDPNL_INSTALL_WIDGET Installations-Paket] hinzugefÅgt,
  mit dem die [.IDPNL_INSTALL_NLS verwendete Sprache festgelegt] werden kann.

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGERADIO]: neue Eigenschaft *[=IDT_IDCHB_RADIOSTOP]* hinzugefÅgt

.. ----------------------------------------
.3 Version 2.13
.. ----------------------------------------
.an IDPNL_REVISION_213
.
_*Neu:*_
.ul
- [.IDPNL_PROPERTIES_PAGERADIO]-Eigenschaftenseite verÑndert:
  die Eigenschaft zur (De-)Aktivierung des Funks bei Programmstart
  wird nunmehr Åber eine Combobox anstatt durch Radioknîpfe eingestellt.
- neue [.IDPNL_PROPERTIES_PAGERADIO]-Eigenschaft
  *[=IDT_IDCHB_RADIOSHUTDOWN]* implementiert
- UnterstÅtzung fÅr MPTS-Konfigurationshack des Installationsprogramms
  der Injoy Firewall hinzugefÅgt

_*Behobene Fehler:*_
.ul
- Fehlendes Speichern der Eigenschaft *[=IDT_IDCHB_BEEPRANGE]*
  von der [.IDPNL_PROPERTIES_PAGEERROR] Seite des [=TITLE]
  Eigenschaften-Notizbuchs implementiert
- Fehler im GenMac-Modul gefixt, der die Verwendung eines WLAN-Treibers
  verhindert, wenn es nicht der erste und einzige GenMac-Treiber ist
- Fehler im [.IDPNL_HOTSPOT_SCAN  ZugÑnge suchen-Dialog] gefixt, der die Aktivierung
  eines Hotspots ohne zugehîriges Verbindungsprofil verhindert

.. ----------------------------------------
.3 Version 2.12
.. ----------------------------------------
.an IDPNL_REVISION_212
.
_*Behobene Fehler:*_
.ul
- Fehler bereinigt, der sporadisch die Ermittlung der TCP/IP-Schnittstelle
  verhinderte und zu dem Status *[=IDT_IDSTR_STATUS_IPDISABLED]* fÅhrt
- Code hinzugefÅgt, der die TCP/IP-Schnittstelle via DHCP rekonfiguriert,
  wenn Funk reaktiviert wird und kein Standardleitweg fÅr die
  richtige Schnittstelle mehr gesetzt ist.
.
.
  Dies kann passieren, wenn die Option *[=IDT_IDCHB_EXECSETUP]*
  auf der [.IDPNL_PROPERTIES_PAGETCPIP] Einstellungsseite
  ausgewÑhlt ist, und zuvor der Funk deaktiviert und damit ein
  DISCONECT Ereignis ausgelîst wurde. Das LAN-Konfigurationsskript
  wird dann aufgerufen und lîscht in der Regel unter anderem
  den Standard-Leitweg.

.. ----------------------------------------
.3 Version 2.11
.. ----------------------------------------
.an IDPNL_REVISION_211
.
_*Neu:*_
.ul
- [.IDPNL_PROPERTIES_PAGETCPIP] Eigenschaftenseite mit neuen Eigenschaften
  wieder eingefÅhrt

_*Behobene Fehler:*_
.ul
- Fehler aus V2.10 behoben, der
.ul compact
  - beim Kopieren oder Umbenennen von Verbindungsprofilen dazu fÅhrt,
    dass ggfs. vorhandene Profile mit identischem Namen Åberschrieben wurden
  - die Verbindungssuche verhinderte

_*Online-Hilfe:*_
.ul compact
- neue Hilfeseiten:
  - [.IDPNL_CONFIG]
    - [.IDPNL_CONFIG_CONFIGURE]
    - [.IDPNL_CONFIGURE_PROFILESCAN]
    - [.IDPNL_CONFIGURE_HYBRID]
    - [.IDPNL_CONFIGURE_SWITCH]
- [.IDPNL_PROPERTIES_PAGETCPIP]: Hilfeseite fÅr Eigenschaftenseite wieder eingefÅhrt

.. ----------------------------------------
.3 Version 2.10
.. ----------------------------------------
.an IDPNL_REVISION_210
.
_*Neu:*_
.ul
- neue [.IDPNL_PROPERTIES_PAGEMOUSE Aktion] *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  fÅr Maus-Doppelklick hinzugefÅgt
- Code entfernt, um Verbindungsprofile alten Formats importieren zu kînnen, die von
  [=TITLE] V1.02 exportiert wurden.
- neues Stream-Format zum Speichern von Verbindungsprofilen eingefÅhrt,
  welches in Zukunft beliebig mit weiteren Profil-Eigenschaften erweitert werden kann,
  wÑhrend ein gespeichertes Stream-Profil abwÑrtskompatibel bleibt.
.
  Das bisherige Format wird noch fÅr die nÑchsten Versionen zusÑtzlich
  unterstÅtzt und Profile auch in diesem Format geschrieben, sodass Ñltere
  Versionen solange weiterhin die Profile lesen kînnen, die von dieser oder
  neueren Versionen geschrieben werden.
- énderung der TCP/IP-Konfiguration, sodass bei statischer Konfiguration der
  TCP/IP-Schnittstelle ein existierender Standardleitweg nur dann gelîscht
  wird, wenn im Dialog [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP] keine Adresse fÅr den
  Standardleitweg angegeben wird.
- Erweiterung der [.IDPNL_PROPERTIES_PAGESCRIPT]-Eigenschaftenseite mit den SchaltflÑchen
.ul compact
  - [=IDT_IDPBS_OPEN] - îffnet das Script-Verzeichnisses
  - [=IDT_IDPBS_EDITSCRIPT] - lÑdt das Skript in den System-Editor.
  - [=IDT_IDPBS_VIEWLOG] - lÑdt die Logdatei in den System-Editor.
.el
- zweite Profilseite fÅr
  [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2 Verbindungseigenschaften] implementiert

_*Behobene Fehler:*_
.ul
- bei Deaktivierung eines Verbindungsprofils mit manueller TCP/IP-Konfiguration
  wird die Konfiguration der TCP/IP-Schnittstelle zurÅckgenommen, bevor z.B.
  ein anderes Profil aktiviert wird.
- Code hinzugefÅgt, damit bei Reaktivieren des Funks das [.IDPNL_PROPERTIES_PAGESCRIPT Skript]
  fÅr das CONNECT-Ereignis aufgerufen wird.
- Fehler berichtigt, der dazu fÅhrte, dass bei Aufruf des
  [.IDPNL_PROPERTIES_PAGESCRIPT Skripts] fÅr das [.FN_VAR_EVENT CONNECT-Ereignis].
  die [.FN_VAR_SSID SSID Variable] SSID manchmal leer blieb
- folgende Fehler auf der [.IDPNL_PROPERTIES_PAGESCRIPT Skriptseite] berichtigt,
  die auftreten, wenn Åber die *[=IDT_IDPBS_BROWSE]*-SchaltflÑche ein neues Verzeichnis
  ausgewÑhlt wird:
.ul compact
  - die Seite wird korrekt aktualisiert
  - der [=TITLE] geht nicht fehlerhafterweise auf den Status
    [.IDPNL_STATUS "Keine WLAN-Karte eingesteckt"].
- Fehler in GenMac Driver Interface Module behoben, der die Verbindung zu
  adhoc-Netzwerken verhindert.
- Fehler in GenPrism Driver Interface Module behoben, der den Verbindungsaufbau  mit
  dem Treiber *IBM miniPCI Prism V2.5 Wireless Card* verhinderte
- Fehler im [.IDPNL_HOTSPOT_SCAN Scan-Dialog] berichtigt
.ul compact
  - îffentliche ZugÑnge/Hotspots konnten nicht ausgewÑhlt werden
  - Netzwerke mit passenden Verbindungsprofilen konnten nicht ordnungsgemÑss ausgewÑhlt werden
  - bei Aktualisierung der Anzeige mit mehreren EintrÑgen in der Liste sprang
    die Auswahl zurÅck auf das erste Element
  - bei Abbruch des Dialogs wurde unter UmstÑnden das Profil auf
    *[=IDT_IDSTR_HOTSPOT_PRFNAME]* zurÅckgesetzt
.el
- Fehler bei [.IDPNL_CONFIGURE_SCRIPT_ASYNC asynchronem Aufruf] des [=TITLE]-Skripts behoben,
  der dazu fÅhrte, dass die Logausgaben verloren gingen.
  Ab sofort wird nur ein Aufruf des Skripts gleichzeitig abgearbeitet.
  Alle weiteren Aufrufe warten in separatem Thread auf die Beendigung
  des gerade laufenden Aufrufs. Die Reihenfolge der wartenden Aufrufe
  in der Abarbeitung ist jedoch gegenwÑrtig nicht sichergestellt.
- Mnemonics im KontextmenÅ geÑndert, um Mehrfachbelegungen zu vermeiden

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEMOUSE]: énderung bezgl. neuer Aktion
  *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]* fÅr Maus-Doppelklick
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: Hinweis auf Nicht-Lîschung des Standardleitwegs hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGESCRIPT]: Informationen Åber zusÑtzliche SchaltflÑchen hinzugefÅgt
- [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2]: Informationen Åber neue Profilseite hinzugefÅgt
- [.IDPNL_CONFIGURE_SCRIPT_ASYNC]: Anpassung an neues Verhalten bei asynchronem Aufruf des Skripts

.. ----------------------------------------
.3 Version 2.02
.. ----------------------------------------
.an IDPNL_REVISION_202
.
_*Neu:*_
.ul
- Installationsprogramme *instwgt.cmd* und *instexe.cmd* erweitert, sodass
  bei Installation geprÅft wird, ob ggfs. vorhandene Informationen zu TCP/IP
  Bindungen veraltet sind
- [.IDPNL_HOTSPOT_SCAN Scan-Dialog] erweitert
.ul compact
  - Spalte *VeschlÅsselt*
    - Titel in *Zugangstyp* geÑndert
    - Werte von *0* oder *1* zu *privat* oder *îffentlich* geÑndert
  - Spalte *Passende Profile*
  - wenn ein Netzwerk ausgewÑhlt wird, zu dem ein passendes Verbindungsprofil
    bezgl. SSID und Zugangstyp existiert, wird dieses Profil ausgewÑhlt.
    Wenn mehrere passende Profile, existieren, erscheint ein Dialog, in
    dem das gewÅnsche Profil ausgewÑhlt werden kann.
- fÅr GenMac-Treiber Eintrag *[=IDT_IDMEN_HOTSPOT_CONNECT]* wieder zu MenÅ
  *[=IDT_IDMEN_HOTSPOT]* hinzugefÅgt

_*Behobene Fehler:*_
.ul
- Absturz in [.IDPNL_HOTSPOT_SCAN Scan-Dialog] behoben

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_HOTSPOT_SCAN]: énderungen bzgl. Scan-Dialog hinzugefÅgt
- [.IDPNL_HOTSPOT]: énderungen bzgl. MenÅeintrÑge *[=IDT_IDMEN_HOTSPOT_CONNECT]* hinzugefÅgt
- [.IDPNL_HOTSPOT]: énderungen bzgl. MenÅeintrag *[=IDT_IDMEN_HOTSPOT_BROWSER]* hinzugefÅgt
  (hinzugefÅgt in V2.01)

.. ----------------------------------------
.3 Version 2.01
.. ----------------------------------------
.an IDPNL_REVISION_201
.
_*Neu:*_
.ul
- Eintrag *[=IDT_IDMEN_HOTSPOT_LAUNCHBROWSER]* zum MenÅ *[=IDT_IDMEN_HOTSPOT]*
  hinzugefÅgt.
- [.IDPNL_HOTSPOT_SCAN Scan-Dialog] erweitert, um alle SSIDs,
  die dem verbundenen Netzwerk angehîren, mit einem Zusatz anzuzeigen

_*Behobene Fehler:*_
.ul
- Fehlerbehandlung in GenMac Driver Interface Modul korrigiert,
  sodass Intel-Karten angesprochen werden kînnen
- Fehler im Hauptmodule und in DIM-Modulen behoben, der die Konfiguration
  der TCP/IP -Schnittstelle verhindert hat

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGESCRIPT]: VerknÅpfung zu [.IDPNL_CONFIGURE_SCRIPT_FILES] hinzugefÅgt.
- [.IDPNL_HOTSPOT_SCAN]: énderungen bzgl. Scan-Dialog hinzugefÅgt.

.. ----------------------------------------
.3 Version 2.00
.. ----------------------------------------
.an IDPNL_REVISION_200
.
_*Neu:*_
.ul
- Implementation der Treiberanbindung mit Driver Interface Modules (DIM),
  damit Integration des GenMac-Treibers von Willibald Meyer
- bei Verbindungsabbau wird nunmehr der Standardleitweg gelîscht
- die Konfiguration der TCP/IP-Schnittstelle je Treiber ist nicht
  mehr erforderlich.

_*Behobene Fehler:*_
.ul
- Grî·e der Textfelder im Willkommensdialog angepasst
- beim Start des Auswahldialogs fÅr Profile wird das aktuelle Profil
  vorausgewÑhlt
- Das MenÅ fÅr Verbindung zu îffentlichen ZugÑngen wird dekativiert, wenn
  der Funk deaktiviert ist
- Wenn der MenÅeintrag *[=IDT_IDMEN_SCANCONNECTION]* ausgewÑhlt wird, nachdem
  der Hotspotmodus mit *[=IDT_IDMEN_HOTSPOT_CONNECT]* aktiviert wurde, fiel
  der [=TITLE] in eine Endlosschleife mit 100% CPU, wenn kein Verbindungsprofil
  fÅr die Verbindungssuche aktiviert war. Dies wurde behoben.

_*Online-Hilfe:*_
.ul compact
- TCP/IP: Kommentare Åber automatische Ermittlung
  der TCP/IP-Schnittstelle hinzugefÅgt

.. ----------------------------------------
.3 Version 1.20
.. ----------------------------------------
.an IDPNL_REVISION_120
.
_*Neu:*_
.ul
- grundlegende Skin-UnterstÅzung
  - zweite [.IDPNL_PROPERTIES_PAGEDISPLAY2 Anzeige] Eigenschaften-Seite hinzugefÅgt,
    die die aktuell verwendeten Statussymbole anzeigt, und Åber die andere Symbol
    geladen werden kînnen
  - Ziehen&öbergeben-Funktion (Drag&Drop) zur [.IDPNL_CHANGEBITMAPS Ersetzung der
    verwendeten Statussymbole] durch benutzerdefinierte Symbole hinzugefÅgt.
    HierfÅr kann ein Ordner auf das Fenster des [=TITLE] fallen gelassen werden ,
    der die Bitmap-Dateien beinhaltet
- Verbesserung der Handhabung von Statussymbolen
  - wenn eine vom Benutzer aktivierte Bitmap-Datei keine Bitmap in der
    [.IDPNL_PROPERTIES_PAGEDISPLAY gegenwÑrtig eingestellten Grîsse]
    beinhaltet (16x16 oder 20x20 Pixel), wird das vorhandene Symbol bei Anzeige
    auf die eingestellte Grîsse verkleinert bzw. vergîssert.
  - die Statussymbole kînnen nun gedreht werden, dies wird auf der ersten
    [.IDPNL_PROPERTIES_PAGEDISPLAY Anzeige] Eigenschaften-Seite eingestellt.
- TCP/IP-Konfiguration
  - die Handhabung von TCP/IP-Schnittstellen, die Åber DHCP konfiguriert werden, wude
    geÑndert. Wenn der Funk abgeschaltet oder die Wireless LAN-Einheit entfernt wird,
    so wird die TCP/IP-Schnittstelle nur deaktiviert, anstatt deren Konfiguration komplett
    zurÅckzusetzen. Damit entfÑllt eine unnîtige und zeitaufwÑndige Rekonfiguration
    der TCP/IP-Schnittstelle per DHCP, wenn der Funk wieder aktiviert bzw. die
    Wireless LAN-Einheit wieder zugesteckt wird.
- SchaltflÑche *[=IDT_IDPBS_BROWSE]* zur [.IDPNL_PROPERTIES_PAGESCRIPT Script]
  Eigenschaften-Seite zur Auswahl eines Skriptverzeichnisses hinzugefÅgt
- beim ersten Start einer neuen Version des alleinstehenden Programm von
  [=TITLE] wird nun ebenfalls der Willkommens-Dialog angezeigt. Zuvor war dies nur der Fall,
  wenn das Programm zum allerersten Mal auf einem System gestartet wurde.
- das [.IDPNL_INSTALL_WIDGET Installationskript] *instexe.cmd* fÅr
  das alleinstehende Programm legt im WPS-Ordner fÅr den [=TITLE]
  nun einen Unterordner an, der eine Referenz auf den mitgelieferten Symbolsatz
  *Smiley* enthÑlt. Ein zusÑtzliches Hilfeobjekt in diesem Unterordner verweist
  auf die Hilfe fÅr die Konfiguration der Statussymbole mittels Ziehen&öbergeben
  (Drag&Drop).

_*Behobene Fehler:*_
.ul
- die verÑnderte Grîsse der [.IDPNL_STATUS Statussymbole] wurde bei Neustart nicht
  korrekt eingelesen
- Workaround implementiert fÅr einen Trap in Script-Engine, der durch das Kapputtschreiben
  der Umgebungsvariable C1 in der original CONFIG.SYS-Umgebung durch entweder
  Scitech Display Doctor, Scitech Snap oder durch ein anderes GRADD-Modul entsteht
  (es ist noch nicht klar, welcher Treiber schuld ist). Der Fehler konnte nur auftreten,
  wenn zusÑtzlich zum Standard-GRADD-Modul noch mindestens ein weiteres installiert war,
  wie z.B. WarpOverlay.
.
  In der CONFIG.SYS sind die Namen der GRADD Module im Wert der Variable C1 noch
  durch Kommas getrennt, im laufenden System hingegen durch ungÅltige (!) Nullbytes.
  Dies beeintrÑchtigte die Manipulation der Umgebungsvariablen fÅr die Script-Engine.

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: Drehung der Statussymbole hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGEDISPLAY2]: Neue Seite Åber die neue Eigenschaften-Seite
- [.IDPNL_CHANGEBITMAPS]: Neue Seite Åber die neue Drag&Drop-Funktion
- [.IDPNL_CHANGEBITMAPS_DIALOG]: Hilfeseite fÅr neuen Dialog
- [.IDPNL_PROPERTIES_PAGESCRIPT]: Information Åber SchaltflÑche *[=IDT_IDPBS_BROWSE]* hinzugefÅgt

.. ----------------------------------------
.3 Version 1.12
.. ----------------------------------------
.an IDPNL_REVISION_112
.
_*Neu:*_
.ul
- fÅr die [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manuelle TCP/IP-Konfiguration]
  in einem Verbindungsprofil kînnen jetzt [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP weitere TCP/IP-Optionen]
  zur Konfiguration des Standardleitwegs und des DomÑnen-Namensdienstes gesetzt werden
- die [.IDPNL_STATUS Statussymbole]
  - werden nun je nach Bildschirmauflîsung (96dpi oder 120 dpi) in der Grîsse der Mini-Icons,
    also mit 16x16 oder 20x20 Pixels angezeigt, dies kann aber auch
    [.IDPNL_PROPERTIES_PAGEDISPLAY fest eingestellt werden]
  - wird nun auch im XCenter Widget (vertikal) zentriert angezeigt
- beim ersten Start des alleinstehenden Programm von [=TITLE] wird nun ein Willkommens-Dialog
  angezeigt, und das Programmfenster blinkt, bis es mit der Maus angeklickt wird.
  Hierdurch wird das Auffinden des kleinen Programmfensters fÅr Neulinge erleichtert.

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: neuer Konfigurations-Dialog
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: neue Eigenschaften-Seite

.. ----------------------------------------
.3 Version 1.11
.. ----------------------------------------
.an IDPNL_REVISION_111
.
_*Neu:*_
.ul
- Konflikte zwischen TCP/IP-Adressbereichen werden jetzt auch dann erkannt,
  wenn irgend eine andere Schnittstelle auf eine TCP/IP-Addresse desselben Bereiches
  der Schnittstelle der Wireless LAN-Einheit konfiguriert wird
.
  (zuvor wurden Konflikte nur zu dem Zeitpunkt erkannt, wenn die TCP/IP-Schnittstelle
  der Wireless LAN-Einheit neu konfiguriert wurde)

_*Behobene Fehler:*_
.ul
- Die DHCP-Konfiguration funktionierte nicht, wenn zuvor auf einer anderen TCP/IP-Schnittstelle
  ein *dhcpstrt*-Kommando ausgefÅhrt wurde. Die TCP/IP-Schnittstelle der Wireless LAN-Einheit
  blieb in diesem Fall immer deaktiviert.

.. ----------------------------------------
.3 Version 1.10
.. ----------------------------------------
.an IDPNL_REVISION_110
.
_*Neu:*_
.ul
- [.IDPNL_HOTSPOT Modus fÅr îffentlichen Zugang] implementiert nebst Funktion
  zum Erstellen eines [.IDPNL_HOTSPOT_NEWPROFILE neuen Profils] aus einer Verbindung zu einem
  îffentlichen Zugang
- Funktion zur De- oder Rekonfiguration der TCP/IP Schnittstelle hinzugefÅgt
- Aufruf eines Skripts bei Verbindungsauf- oder abbau implementiert
- Funktion zur Erkennung von Konflikten zwischen TCP/IP-Adressbereichen hinzugefÅgt
  fÅr FÑlle, wo die TCP/IP-Schnittstelle der Wireless LAN-Einheit auf den gleichen
  Addressbereich konfiguriert werden soll wie eine andere TCP/IP-Schnittstelle im System
- Neue Einstellungseiten fÅr Eigenschaften hinzugefÅgt:
.ul compact
  - neue Seite fÅr [.IDPNL_PROPERTIES_PAGERADIO] Eigenschaften
  - neue Seite fÅr [.IDPNL_PROPERTIES_PAGESCRIPT] Eigenschaften
  - neue Einstellung *[=IDT_IDCHB_BEEPRANGE]* fÅr die Seite [.IDPNL_PROPERTIES_PAGEERROR]
- neue [.IDPNL_STATUS Statussymbole] hinzugefÅgt
.ul compact
  -
.bi wlan-ipdisabled.bmp
  TCP/IP-Schnittstelle deaktiviert
  -
.bi wlan-script.bmp
  Skript wird ausgefÅhrt
- neue MenÅeintrÑge hinzugefÅgt
.ul compact
  - [=IDT_IDMEN_HOTSPOT]
  - [=IDT_IDMEN_IPCFG]
  - [=IDT_IDMEN_SELECTDEVICE]
- Verbindungsprofile kînnen nunmehr [.IDPNL_PROFILE kopiert] werden
- [=TITLE] versieht nunmehr die Namen der Dateien, in die ein Verbindungsprofil
  [.IDPNL_PROFILE exportiert] wird, mit der Standardwerweiterung ***.wlp*, sofern
  keine Dateinamenserweiterung angegeben wurde. Um eine Datei ohne Namenserweiterung
  zu speichern, ist am Ende des Dateinamens ein Punkt anzugeben.
- Der Titel des Wireless LAN-Treibers wird zum Tooltip-Text hinzugefÅgt, wen keine
  Karte erkannt wird

_*Behobene Fehler:*_
.ul
- um die XCenter Widget DLL zu Åberschreiben (z.b. bei Update auf eine neue Version),
  ist es nun ausreichend, alle Instanzen des XCenter zu deaktivieren. Zuvor musste
  hierfÅr die Workplace Shell neu gestartet werden.
- VerschlÅsselungsdaten werden nur noch dann an den Wireless LAN-Treiber gesendet, wenn
  dieser mitteilt, dass VerschlÅsselung unterstÅtzt wird. Wenn dies zupor geschah, obwohl
  VerschlÅsselung nicht unterstÅtzt wurde, fÅhrte dies dazu, dass [=TITLE] in einem
  undefinierten Zustand verblieb
- das Umschalten zwischen verschiedenen Wireless LAN-Treibern funktioniert nunmehr
- Undo-Fehler auf der Einstellungsseite fÅr [.IDPNL_PROPERTIES_PAGEDEVSELECT] behoben
- bei der Konfiguration der TCP/IP-Schnittstelle der Wireless LAN-Einheit wird
  nunmehr der ARP Cache zurÅckgesetzt
- der [.IDPNL_PROFILE Dialog zur Auswahl eines Verbindungsprofils] erlaubt nicht mehr
  das Lîschen des aktiven Verbindungsprofils
- Tooltip-Text wird nicht mehr modifiziert, wenn der Mauszeiger nicht Åber dem Widget steht
- DHCP-Konfiguration und DHCP-Freigabe Åberarbeitet und optimiert
- Speichern der Eigenschaften-Daten Åberarbeitet, um InkompatibilitÑten zwischen
  zukÅnfigen Versionen zu vermeiden
- [=TITLE] lÑdt nun Statusbschreibungen auch in anderen Sprachen als Englisch
- Alarmtîne bei Verlassen oder Erreichen der Reichweite Åberarbeitet

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_STATUS]: Informationen zu neuen Statussymbolen hinzugefÅgt
- [.IDPNL_PROPERTIES_PAGERADIO]: neue Eigenschaftenseite
- [.IDPNL_PROPERTIES_PAGEERROR]: neue Eigenschaft fÅr Alarmtîne bzgl. Reichweite
- [.IDPNL_PROPERTIES_PAGESCRIPT]: neue Eigenschaftenseite
- [.IDPNL_HOTSPOT]: neue Seite Åber den Modus fÅr îffentlichen Zugang
- [.IDPNL_MOUSEACTIONS] und
.
  [.IDPNL_EXEOPTIONS]: Information zum Verschieben des alleinstehenden Programms
  mit Mausknopf Eins hinzugefÅgt
- [.IDPNL_LIMITATIONS]: Information bezgl. Problem mit öberschreibung der
  XCenter Widget DLL enfernt

.. ----------------------------------------
.3 Version 1.03
.. ----------------------------------------
.an IDPNL_REVISION_103
.
_*Neu:*_
.ul
- der [=TITLE] kann nun mehr als vier Verbindungsprofile speichern.
.at fc=red
  Die von [=TITLE] gelesenen und gespeicherten Verbindungsprofile sind damit nicht mehr
  abwÑrtskompatibel zu denen der Ñlteren Anwendung *WifiState*,
  das Teil von einigen Einheitentreiberpaketen fÅr Wireless LAN ist.
.at
- der [=TITLE] fÅhrt DHCP-Konfigurationen nur dann aus, wenn die TCP/IP-Schnittstelle
  nicht bereits dieselbe IP-Adresse wie nach der letzen erfolgreichen DHCP-Konfiguration hat.
- die alleinstehende Version des [=TITLE]s kann nun
  [.IDPNL_EXEOPTIONS vergrîssert angezeigt] werden
- der Tooltip-Text wurde grundlegend Åberabeitet und beinhaltet nunmehr auch die System
  Service ID (SSID) des WLAN-Partners sowie die öbertragungsgeschwindigkeit
- die DCHP-Anforderungen wurden Åberabeitet. Es wird keine neue DHCP-Anforderung
  gesendet, wenn die zuletzt angeforderte Adresse fÅr die TCP/IP-Schnittstelle noch
  konfiguriert ist

_*Behobene Fehler:*_
.ul
- die [.IDPNL_INSTALL_WIDGET Installationskripte]
  instwgt.cmd und instexe.cmd laden nunmehr die REXXUTIL-Funktionen

_*Online-Hilfe:*_
.ul compact
- [.IDPNL_PROFILE]: geÑndert bezgl. der neuen Handhabung der Verbindungsprofile
- [.IDPNL_STATUS]: Statussymbol hinzugefÅgt fÅr den Fall, dass [=TITLE] bereits aktiv ist
- [.IDPNL_INSTALL_WIDGET]: Hinweis auf TCP/IP-Konfiguration Åber den [=TITLE] hinzugefÅgt
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: Hinweis auf die neue bedingte DHCP-Konfiguration hinzugefÅgt
- [.IDPNL_EXEOPTIONS]: Hinweis auf die neue Funktion zur vergrîsserten Anzeige des [=TITLE] hinzugefÅgt
- [.IDPNL_HOTSPOT]: Information Åber das AufspÅren von îffentlichen Wireless LANs hinzugefÅgt

.. ----------------------------------------
.3 Version 1.02
.. ----------------------------------------
.an IDPNL_REVISION_102
.
Erste verîffentlichte Version

.. ################
.include trademarks.deu
.. ################

.. =============================================================================
.2 Danksagungen
.. =============================================================================
.an IDPNL_CREDITS
.
[=TOPICS]
.su V30

.. ----------------------------------------
.3 Generelle Danksagungen
.. ----------------------------------------
.an IDPNL_CREDITS_GENERAL
.
Danksagungen gehen an:
.ul
- Jouni Malinen [mailto:jkmaline@cc.hut.fi] fÅr die Erstellung des
.sl
  - [http://hostap.epitest.fi WPA Supplicant]
.el
- Jonas Buys fÅr Test des [=TITLE]s
- Robert Lalla fÅr Hilfe bei der Korrektur der Berechnung der SignalstÑrke
  im GenMac Driver Interface Module (DIM)
- Hermann Ulrichskîtter fÅr Test des GenMac Driver Interface Module
  und Behebung eines Fehlers sowie VorschlÑge zur Erweiterung der Online-Hilfe
- Thorolf Godawa fÅr Testen des GenMac Driver Interface Module und
  Fehlerberichte

.. ----------------------------------------
.3 Danksagungen an öbersetzer
.. ----------------------------------------
.an IDPNL_CREDITS_TRANSLATORS
.
Die folgenden Personen haben [=TITLE] durch die öbersetzung der
Quellen in die jeweiligen Sprachen unterstÅtzt:

.pl tsize=15 break=none
- *Sprache*
= *öbersetzer*
- Deutsch
= Christian Langanke [mailto:cla@clanganke.de]
- Schwedisch
= Bjîrn Sîderstrîm [mailto:bjorso@bjorso.com]
.. - French
.. = Guillaume Gay [mailto:guillaume.gay@bigfoot.com]
- Italienisch
= Gabriele Gamba [mailto:ggamba@tiscali.it]
- NiederlÑndisch
= Jan van der Heide [mailto:j.van.der.heide@hccnet.nl]

.. =============================================================================
.2 Anhang: Beispielskripte
.. =============================================================================
.an IDPNL_APPENDIXSCRIPT
.
[=TOPICS]
.su V30

.. ----------------------------------------
.3 Beispiel-CMD-Skript
.. ----------------------------------------
.an IDPNL_APPENDIXSCRIPT_CMD
.fo off
.textinclude xwlancmd.cmd
.fo on

.. ----------------------------------------
.3 Beispiel-REXX-Skript
.. ----------------------------------------
.an IDPNL_APPENDIXSCRIPT_REXX
.fo off
.textinclude xwlanrx.cmd
.fo on

.. =============================================================================
.2 Anhang: Verwenden benutzerdefinierter Statussymbole
.. =============================================================================
.an IDPNL_APPENDIXOWNBITMAPS
.in __dragdrop
.
Benutzerdefinierte Statussymbole mÅssen in Bitmapdateien in einem Ordner
vorliegen, wobei diese Dateien einem bestimmten Namensschema folgen mÅssen.
Dann kann dieser Ordner in den [=TITLE] [.IDPNL_CHANGEBITMAPS geladen werden].

Es ist nicht unbedingt notwendig, fÅr jedes Statussymbol eine Datei in
diesem Ordner vorzuhalten. In diesem Fall werden die den fehlenden Dateien
entsprechenden Symbole nicht verÑndert.

Die Dateien in dem Ordner mÅssen eine Bitmap in 16x16 und/oder 20x20 Pixel
enthalten, wobei die Bitmap, die dann je Symbol zur Anzeige verwendet wird,
festgelegt wird durch:
.ul compact
- die in der jeweiligen Datei einthaltenen Bitmap(s)  und
- die [.IDPNL_PROPERTIES_PAGEDISPLAY gegenwÑrtig eingestellte Gîsse]
  (16x16 oder 20x20 Pixel)

Wenn eine vom Benutzer aktivierte Bitmap-Datei keine Bitmap in der
gegenwÑrtig eingestellten Grîsse beinhaltet, wird das vorhandene Symbol bei der Anzeige
auf die eingestellte Grîsse verkleinert bzw. vergîssert. Da hierfÅr die Funktion des
Presentation Manager benutzt wird, sieht das Ergebnis ggfs. nicht sehr schîn aus.
Daher ist es in solchen FÑllen vielleicht besser, in der Bitmap-Datei eine Bitmap
in der gewÅnschten Grîsse zur VerfÅgung zu stellen.

Ausserdem mÅssen die Bitmapdateien folgende Dateinamen haben, um verwendet zu werden:
.
(zur beseren Orientierung werden hier die Standardsymbole angezeigt):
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

