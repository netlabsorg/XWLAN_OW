.. ***************************** Module Header *******************************
..
.. Module Name: xwlanita.inc
..
.. Wireless LAN Monitor help source include file
.. Requires HyperText/2 package to compile
..
.. Copyright (c) WLan Project 2003
..
.. $Id: xwlanita.inc,v 1.32 2009-11-13 12:50:04 cla Exp $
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
Questo ä l'aiuto in linea per [=TITLE]. Questo programma fornisce i servizi
seguenti:
.ul compact
- controllo dello stato della connessione LAN senza fili (wireless)
- supporto per profili di connessione multipli, che possono essere esportati o importati
- configurazione dell'interfaccia TCP/IP del dispositivo LAN Wireless (opzionale)
- [.IDPNL_CONFIGURE_PROFILESCAN scansione automatica connessioni] all'avvio
- supporto per la [.IDPNL_CONFIGURE_SECURITY criptazione] WEP
- supporto per la [.IDPNL_CONFIGURE_SECURITY criptazione] WPA e WPA2 utilizzando il
  [http://hostap.epitest.fi WPA Supplicant], per i dispositivi LAN Wireless
  compatibili [.IDPNL_PREREQUISITES GenMac]
- generazione automatica di chiavi WEP
- [.IDPNL_HOTSPOT rilevamento] della presenza di LAN Wireless pubbliche
- esecuzione di [.IDPNL_CONFIGURE_SCRIPT script] al momento della connessione/disconnessione

[=TITLE] ä disponibile sia come widget XCenter che come programma "standalone".
Se ä installato *XWorkplace* o la sua versione OEM *EWorkplace* (inclusa
in *eComStation V1.1* o superiore), l'uso dell'elemento XCenter ä raccomandato
data la sua migliore integrazione nell'interfaccia utente.

[=TOPICS]
.su 1

.. ################
.include copyright.ita
.. ################

.. ----------------------------------------
.2 Prerequisiti
.. ----------------------------------------
.an IDPNL_PREREQUISITES
.
Alla versione corrente di [=TITLE] si applicano i prerequisiti seguenti:
.ul
- *OS/2 Warp 4* o superiore
- *XWorkplace* o *eWorkplace* (versione OEM inclusa in *eComStation*)
- ISC DHCP client (dhclient.exe) in a directory which is in your PATH statement. Install with 'yum install dhclient' (http://rpm.netlabs.org/release/00/i386/i386/dhclient-3.1-2.oc00.i386.rpm.
  Maybe http://download.smedley.info/Dhcp-client-preview2.zip works too, but is not tested)

Per l'utilizzo della
[.IDPNL_CONFIGURE_SECURITY criptazione WPA- e WPA2]
con il [http://hostap.epitest.fi WPA Supplicant],
che ä parte del pacchetto [=TITLE], si applicano i prerequisiti seguenti:
.ul
- WPA Supplicant 2.0. The included version is from Paul Smedleys package - http://os2ports.smedley.id.au/index.php?page=wpa-supplicant
  wpa__supplicant.exe must reside in the directory where the xwlan **.dim files are installed. Usually
  \xworkplace\plugins\xcenter\xwlan\ respectively in the directory where wlanstat.exe is installed.
- GenMac [=__WPA_GENMAC_MINVERSION_LIT__]
- Libreria runtime [=__WPA_REQUIRED_LIBC_VERSION__]
  del compilatore GCC Innotek [=__WPA_REQUIRED_LIBC_GCCVER__]
.
  Questa libreria ä preinstallata sui sistemi eComStation
  [=__WPA_REQUIRED_LIBC_ECSINST__] o superiori.
  Per sistemi OS/2 o versioni precedenti di eComStation, installare la
  [ftp://ftp.netlabs.org/pub/libc/libc-0.6.5-csd5.zip  libreria runtime]
  from Netlabs RPM repository 'yum install libc'
  in una cartella compresa nel percorso LIBPATH definito nel file config.sys.

.. ----------------------------------------
.2 Installazione
.. ----------------------------------------
.an IDPNL_INSTALL
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 installazione [=BASETITLE]
.. ----------------------------------------
.an IDPNL_INSTALL_WIDGET
.
Il pacchetto ä formato dai file seguenti:
.pl compact break=none tsize=15 bold
- instwgt.cmd
= programma di installazione per lo widget XCenter
- instexe.cmd
= programma di installazione per l'eseguibile "standalone"
- setlang.cmd
= programma per determinare [.IDPNL_INSTALL_NLS la lingua da usare]
- readme.cmd
= script per leggere il file di aiuto in linea
- file__id.diz
= descrizione del pacchetto
- xcenter\**
= sottocartella contenente programma, script e file di aiuto

Scompattare il pacchetto in una cartella vuota ed eseguire
*instwgt.cmd* oppure *instexe.cmd*, a seconda che si voglia
installare [=TITLE] come widget XCenter o come programma
"standalone".

Nel caso sia installato *XWorkplace* o la sua versione OEM *EWorkplace*
(inclusa in *eComStation V1.1* o superiore), l'uso dell'elemento
XCenter ä raccomandato data la sua migliore integrazione
nell'interfaccia utente.

.at fc=red
[=NOTE]
.ul compact
- Nel programma di configurazione TCP/IP* non impostate alcun valore per l'interfaccia
  TCP/IP collegata al dispositivo LAN Wireless: usate soltanto il
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP blocco appunti impostazioni del profilo di connessione].
.at

.. ----------------------------------------
.3 Supporto lingue nazionali
.. ----------------------------------------
.an IDPNL_INSTALL_NLS
.
Il pacchetto corrente include il supporto per le lingue
inglese, svedese, tedesca ed italiana.

La lingua utilizzata ä scelta dal programma in base alla lingua del sistema operativo.
Se la lingua del sistema operativo non ä supportata da
[=TITLE], l'inglese viene usato come lingua predefinita

Se la lingua del sistema operativo non ä supportata da
[=TITLE] oppure non ä la preferita per l'utente, si puï impostare manualmente la
lingua da usare con il programma *setlang.cmd*. Lanciarlo con i parametri
seguenti:
.pl bold tsize=3
- <nessun parametro>
= mostra la lingua correntemente utilizzata
- **
=  fa sç che [=TITLE] utilizzi la lingua di default (inglese)
- #xxx#
= specifica l'identificatore della lingua da usare.
.
 Identificatori validi sono: eng deu sve ita nld esp

.. ----------------------------------------
.2 Uso
.. ----------------------------------------
.an IDPNL_USAGE
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 Visualizzazione monitor di stato
.. ----------------------------------------
.an IDPNL_STATUS
.
Questi sono i simboli di stato utilizzati in questo momento da
[=TITLE] (a seconda della risoluzione dello schermo, i simboli
visualizzati possono apparire diversamente da quelli visualizzati
qui). Tutti i simboli elencati qui possono essere
[.IDPNL_CHANGEBITMAPS sostituiti] con simboli definiti dall'utente.
.pl break=none tsize=5
-
.bi wlan-nocard.bmp
= nessuna scheda WLAN inserita
-
.bi wlan-nodriver.bmp
= nessun driver per dispositivi WLAN installato
-
.bi wlan-disabled.bmp
= radio disabilitata
-
.bi wlan-ipdisabled.bmp
= interfaccia TCP/IP disabilitata
-
.bi wlan-nonet.bmp
= connesso ma fuori portata
-
.bi wlan-searching.bmp
= ricerca connessione in corso secondo il profilo di connessione corrente
-
.bi wlan-scanning.bmp
= ricerca connessione in corso secondo il profilo di connessione corrente,
  con passaggio al successivo profilo di connessione (tra quelli inclusi) allo
  scadere del periodo di tempo predeterminato dall'utente
-
.bi wlan-configuring.bmp
= configurazione interfaccia IP in corso
.
 (l'operazione puï richiedere un certo tempo se si usa il DHCP)
-
.bi wlan-script.bmp
= esecuzione in corso dello script di (dis)connessione
-
.bi wlan-100.bmp
= connesso, segnale da 81 a 100%
-
.bi wlan-80.bmp
= connesso, segnale da 61 a 80%
-
.bi wlan-60.bmp
= connesso, segnale da 41 a 60%
-
.bi wlan-40.bmp
= connesso, segnale da 21 a 40%
-
.bi wlan-20.bmp
= connesso, segnale da 1 a 20%
-
.bi wlan-nodataaccess.bmp
= Accesso negato, [=TITLE] ä giÖ attivo

.. ----------------------------------------
.3 Azioni mouse
.. ----------------------------------------
.an IDPNL_MOUSEACTIONS
.
[=TITLE] supporta le azioni mouse seguenti:
.ul
- un clic del tasto due del mouse sull'elemento XCenter
  apre il menu contestuale
- un doppio clic del tasto uno del mouse sull'elemento XCenter:
  esegue l'azione definita alla pagina [.IDPNL_PROPERTIES_PAGEMOUSE]
  del [.IDPNL_PROPERTIES blocco appunti impostazioni]
- spostando il puntatore del mouse sull'elemento XCenter viene
  visualizzato un testo informativo comprensivo dello stato corrente
  dell'elemento e del dispositivo LAN Wireless selezionato.
  Il dispositivo LAN Wireless si seleziona dalla pagina
  [.IDPNL_PROPERTIES_PAGEDEVSELECT] del
  [.IDPNL_PROPERTIES blocco appunti impostazioni] di [=TITLE].

Inoltre, con il tasto uno del mouse si puï spostare la
finestra del [.IDPNL_EXEOPTIONS programma "standalone"].

.. ----------------------------------------
.3 ProprietÖ monitor
.. ----------------------------------------
.an IDPNL_PROPERTIES
.res 100
.
Il blocco appunti impostazioni di [=TITLE]
comprende le pagine seguenti:
.su 1 H50

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGERADIO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGERADIO
.res 99
.
Questa pagina del blocco appunti impostazioni di [=TITLE]
permette di controllare le proprietÖ radio:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_RADIOSTARTUP]
= imposta l'azione da eseguire all'avvio del programma
.. ------------------
.pl [=PARMLIST_PARMS]
  - [=IDT_IDSTR_RADIOPROFILE]
  = selezionando questa opzione, [=TITLE] attiva la radio solo se questa
    era attiva quando il programma ä stato spento l'ultima volta. L'eventuale
    disattivazione causata dall'opzione *[=IDT_IDCHB_RADIOSHUTDOWN]* viene
    ignorata.
  - [=IDT_IDSTR_RADIOON]
  = selezionando questa opzione, [=TITLE] attiva sempre la radio
    all'avvio del programma
  - [=IDT_IDSTR_RADIOOFF]
  = selezionando questa opzione, [=TITLE] si avvia sempre con la
    radio disattivata
.el
.. ------------------
- [=IDT_IDCHB_RADIOSHUTDOWN]
= selezionare questa opzione per disabilitare la radio al termine del programma
.. ------------------
- [=IDT_IDCHB_RADIOSTOP]
= selezionare questa opzione per disabilitare la radio in caso di perdita della
  connessione o qualora non si riesca ad ottenerla all'avvio del programma
.. ------------------
- [=IDT_IDTXT_RADIOSTOPWAIT]
= il tempo, in minuti, trascorso il quale in assenza di connessione la
  radio viene disabilitata

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGESCAN]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGESCAN
.res 101
.
Questa pagina del blocco appunti impostazioni di [=TITLE] permette
di controllare le seguenti proprietÖ dei diversi profili di
connessione :
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_SCANONSTARTUP]
= selezionare questa opzione se si desidera che [=TITLE] all'avvio cerchi
  automaticamente la connessione pió adatta tra quelle presenti nei profili.
- [=IDT_IDCHB_SCANONREINSERT]
= selezionare questa opzione se si desidera che [=TITLE] cerchi automaticamente
  la connessione pió adatta tra quelle presenti nei profili ogni volta che si
  (ri)connette un dispositivo LAN Wireless al sistema.
  Questa impostazione serve solo nel caso di dispositivi LAN Wireless rimovibili,
  ad es. schede PCMCIA o dispositivi USB.
- [=IDT_IDTXT_SCANINTERVAL]
= questa opzione determina per quanti secondi la
  [.IDPNL_CONFIGURE_PROFILESCAN ricerca connessioni] resterÖ
  in attesa di collegamento prima di passare al profilo di connessione
  successivo.
- [=IDT_IDTXT_SCANRETRIES]
= questa opzione determina quanti tentativi verranno effettuati durante la ricerca
  connessioni. Ad ogni tentativo, [=TITLE] verificherÖ tutti i profili con l'attributo
  *[=IDT_IDCHB_INCLUDEINSCAN]* selezionato.

.at fc=red
[=NOTE]
.ul compact
- Per poter utilizzare la funzione ricerca connessioni, ci deve essere almeno
  un profilo connessione con l'attributo *[=IDT_IDCHB_INCLUDEINSCAN]* selezionato.
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDEVSELECT]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDEVSELECT
.res 102
.
Questa pagina del blocco appunti impostazioni di [=TITLE]
permette di selezionare il dispositivo da utilizzare; vengono inoltre
mostrate versione e capacitÖ del driver in uso:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_DRVSELECT]
= selezionare tra quelli installati nel sistema il driver
  da usare per controllare il dispositivo LAN Wireless

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGETCPIP] 1/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGETCPIP
.res 103
.
Questa pagina del blocco appunti impostazioni di [=TITLE]
determina le proprietÖ di configurazione dell'interfaccia
TCP/IP del dispositivo LAN Wireless:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_TRIGGERWAN]
= selezionare questa opzione per far sç che [=TITLE], una volta stabilita la
  connessione wireless, si colleghi ad una porta WAN (Internet) lanciando
  una richiesta DNS attraverso il router LAN Wireless.
.
  In questa maniera si stabilisce una connessione dial-up/DSL, che non sarebbe
  altrimenti attivata finchÇ il client non emette una richiesta TCP/IP.
  Utilizzare questa opzione solo se la connessione dial-up/DSL attraverso
  il router LAN Wireless non causa costi indesiderati, o perchÇ la connessione ä
  comunque richiesta o perchÇ si paga una tariffa "flat".
- [=IDT_IDCHB_EXECSETUP]
= selezionare questa opzione per eseguire parti della *configurazione LAN TCP/IP*
  (setup.cmd) quando ci si disconnette da una connessione LAN Wireless.
.
  La configurazione interfacce ed instradamenti TCP/IP viene ripristinata allo
  stato immediatamente successivo all'avvio del sistema; ä un'opzione utile per
  [.IDPNL_CONFIGURE_SWITCH passare dalla connessione wireless a quella via cavo].
.
.
  Dato che lo script di configurazione della LAN normalmente cancella
  l'instradamento assunto, quando ci si riconnette ä necessario riconfigurare
  l'interfaccia TCP/IP, anche se l'evento di disconnessione ä stato generato
  semplicemente dallo spegnimento della radio (che normalmente disabilita solo
  temporaneamente l'interfaccia TCP/IP e quindi non richiede una riconfigurazione).
..
- [=IDT_IDTXT_CONFLRESOLVE]
= seleziona l'azione da intraprendere quando si verifica un conflitto nello
  spazio indirizzi TCP/P tra l'interfaccia Wireless e le altre
.ul compact
  - [=IDT_IDSTR_CONFLRESOLVE_PROMPT]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPWLAN]
  - [=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]
  - [=IDT_IDSTR_CONFLRESOLVE_AUTO]
.el
..
- [=IDT_IDCHB_GATEWAYNAME]
= selezionando questa opzione, una volta stabilita la connessione l'indirizzo
  TCP/IP del router LAN Wireless verrÖ aggiunto al file %ETC%\hosts.
- [=IDT_IDTXT_GATEWAYNAME]
= specificare il nome da associare all'indirizzo TCP/IP
  del router LAN Wireless nel file %ETC%\hosts .
- [=IDT_IDCHB_SETLLAADDRESS]
= selezionando questa opzione, quando ci si disconnette dalla rete LAN
  Wireless viene automaticamente impostato un indirizzo LLA (169.254/16)
  per l'interfaccia TCP/IP relativa alla scheda di rete wireless.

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
Questa pagina del blocco appunti impostazioni di [=TITLE]
controlla il funzionamento del WPA Supplicant.
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_WPASHOW]
= selezionare questa opzione per far sç che [=TITLE] lanci
  o renda visibile un WPA Supplicant nascosto
- [=IDT_IDTXT_WPADEBLEVEL]
= selezionare il livello di dettaglio dei messaggi debug del WPA Supplicant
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
Questa pagina del blocco appunti impostazioni di [=TITLE]
controlla le funzionalitÖ di script dell'elemento XCenter/della
finestra di [=TITLE]:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_ENABLESCRIPTS]
= selezionare questa opzione per far sç che [=TITLE] esegua uno
  script [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] o
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX]
  al momento della connessione/disconnessione (dopo aver configurato/cancellato
  la configurazione dell'interfaccia TCP/IP).
  Il nome dello script deve essere [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.cmd].
- [=IDT_IDTXT_SCRIPTPATH]
= specifica il percorso dei [.IDPNL_CONFIGURE_SCRIPT_FILES file script, input e log].
  Non viene effettuato alcun controllo sulla correttezza del percorso specificato.
- [=IDT_IDPBS_BROWSE]
= seleziona la cartella script
- [=IDT_IDPBS_OPEN]
= apre la cartella script
- [=IDT_IDCHB_WAITFORSCRIPTS]
= selezionare questa opzione per far sç che [=TITLE] avvii lo script e
  resti in attesa del suo completamento. Deselezionare questa opzione solo
  in caso di circostanza specifiche [.IDPNL_CONFIGURE_SCRIPT_ASYNC ben precise].
- [=IDT_IDPBS_EDITSCRIPT]
= apre il file script con l'Editor di sistema.
.
  Se il file script non esiste, il bottone ä disabilitato.
- [=IDT_IDPBS_VIEWLOG]
= apre il file log con l'Editor di sistema.
.
  Se il file log non esiste, il bottone ä disabilitato.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEMOUSE]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEMOUSE
.res 106
.
.. ### TODO (remove this comment line after translation)
This page of the [=TITLE] properties notebook
determines the action for the following mouse events:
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
.. Questa pagina del blocco appunti impostazioni di [=TITLE]
.. controlla le azioni mouse dell'elemento XCenter:
.. .pl [=PARMLIST_PARMS]
.. - [=IDT_IDTXT_MB1DBLCLICK]
.. = selezionare l'azione da eseguire quando si clicca due volte
..   con il tasto uno del mouse sull'elemento XCenter:
.. .. -----------------
.. .pl [=PARMLIST_PARMS]
.. - [=IDT_IDSTR_MB1DBL_NEXTPRFSCAN]
.. = l'elemento
.. .ul compact
..   - se vi ä una connessione attiva passa al successivo profilo di connessione, oppure,
..   - se non ä possibile stabilire un collegamento utilizzando il profilo di connessione
..     corrente, attiva la [.IDPNL_CONFIGURE_PROFILESCAN ricerca connessioni]
.. .el
.. - [=IDT_IDSTR_MB1DBL_NEXTPRF]
.. = passa al profilo di connessione successivo
.. - [=IDT_IDSTR_MB1DBL_ENABLERADIO]
.. = abilita o disabilita la radio
.. - [=IDT_IDSTR_MB1DBL_DISABLETCPIP]
.. = disabilita o abilita l'interfaccia TCP/IP
.. ...
.. ..  Quest'opzione utile se si vuole passare dall'interfaccia di rete wireless
.. ..  a quella via cavo.
.. .el
.. .. -----------------
..
.. .at fc=red
.. [=NOTE]
.. .ul compact
.. - se la radio ä disabilitata, non ä possibile cambiare profilo di connessione
..   o attivare la ricerca connessione usando il mouse. Si avrÖ invece un bip di
..   errore.
.. .at fc
..
...... removed from panel IDPNL_MOUSEACTIONS:
..
..   - con il tasto Alt premuto, apre il
..     [.IDPNL_PROPERTIES blocco appunti impostazioni];
..   - con il tasto Maiusc premuto, apre la finestra di dialogo
..     [.IDPNL_PROFILE gestione profili];
..   - con il tasto Ctrl premuto, apre la
..     [.IDPNL_HOTSPOT_SCAN finestra di scansione]. Tale finestra non ä
..     disponibile se si sta usando un driver GenPrism.
..
............. previous translated section ends

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEERROR]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEERROR
.res 107
.
Questa pagina del blocco appunti impostazioni di [=TITLE]
controlla la gestione degli errori:
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_BEEPPROFILEERR]
= selezionando questa opzione, [=TITLE] genera un bip di errore
  se il profilo di connessione selezionato non puï essere
  attivato
- [=IDT_IDCHB_BEEPCONFIGERR]
= selezionando questa opzione, [=TITLE] genera un bip di errore
  se per il profilo di connessione corrente ä selezionata
  una certa configurazione TCP/IP ma per qualche motivo
  non ä stato possibile attivarla
- [=IDT_IDCHB_BEEPRANGE]
= selezionando questa opzione, [=TITLE] genera un bip di errore
  ogni volta che si esce o si rientra nella portata del segnale

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEDISPLAY] 1/2
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEDISPLAY
.res 108
.
Questa pagina del blocco appunti impostazioni di [=TITLE]
controlla le proprietÖ di visualizzazione dell'elemento XCenter:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_BITMAPSIZE]
= controlla la dimensione dei simboli di stato
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_DISPLAY_DEFAULT_16] o
.
  *[=IDT_IDSTR_DISPLAY_DEFAULT_20]*
= fa sç che il simbolo di stato sia della stessa dimensione delle
  icone piccole, che ä determinata dalla risoluzione dello
  schermo e dalla dimensione del tipo di carattere standard.
  Alcuni driver video permettono di impostare la dimensioni
  del tipo di carattere standard (e con essa quelle delle
  icone normali e piccole) scegliendo tra caratteri
  grandi e piccoli.
- [=IDT_IDSTR_DISPLAY_FORCE_16]
= imposta la dimensione del simbolo di stato a 16 pixel
- [=IDT_IDSTR_DISPLAY_FORCE_20]
= imposta la dimensione del simbolo di stato a 20 pixel
.el
.. -----------------
- [=IDT_IDTXT_BITMAPROTATION]
= determina la rotazione del simbolo di stato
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
Questa pagina del blocco appunti impostazioni di [=TITLE]
determina quali simboli di stato vengono usati dall'elemento XCenter.

Usando questa finestra di dialogo si puï
.ul
- caricare un nuovo set di simboli di stato premendo il bottone *[=IDT_IDPBS_LOADSET]*:
  allo scopo, selezionare la cartella contenente i
  [.IDPNL_APPENDIXOWNBITMAPS file bitmap relativi].
..
- ripristinare la visualizzazione predefinita per tutti i simboli di stato:
  allo scopo, premere il bottone *[=IDT_IDPBS_DEFAULT]*.

[=NOTE]
.ul compact
- la cartella con i file bitmap puï essere anche caricata
  [.IDPNL_CHANGEBITMAPS trascinandola] direttamente nella finestra di [=TITLE]

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEINFO]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEINFO
.res 110
.
Questa pagina del blocco appunti impostazioni di [=TITLE]
controlla la visualizzazione delle informazioni relative al programma.

.. ----------------------------------------
.3 [=IDT_IDDLG_SELECTPRF]
.. ----------------------------------------
.an IDPNL_PROFILE
.res 200
.
Questa finestra permette la gestione dei profili di connessione.

Premere il bottone relativo per eseguire l'azione corrispondente:
.pl compact break=none tsize=15
.
- *[=IDT_IDPBS_SELECTPROFILE]*
= attiva il profilo selezionato.
  Se il profilo selezionato ä giÖ attivo, questo bottone ä disabilitato.
.
- *[=IDT_IDPBS_CREATEPROFILE]*
= crea un nuovo profilo
.
- *[=IDT_IDPBS_COPYPROFILE]*
= crea un nuovo profilo partendo da quello selezionato
.
- *[=IDT_IDPBS_EDITPROFILE]*
= modifica il profilo selezionato
.
- *[=IDT_IDPBS_DELETEPROFILE]*
= cancella il profilo selezionato.
  Se il profilo selezionato ä giÖ attivo, questo bottone ä disabilitato.
.
- *[=IDT_IDPBS_IMPORTPROFILE]*
= importa un profilo precedentemente esportato con *[=IDT_IDPBS_EXPORTPROFILE]*
.
- *[=IDT_IDPBS_EXPORTPROFILE]*
= esporta il profilo selezionato

.. ----------------------------------------
.3 Impostazioni profilo
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES
.res 300
.
Il blocco appunti impostazioni del profilo di connessione
contiene le pagine seguenti:
.su H50 1

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION] 1/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION
.res 301
.
Questa pagina del blocco appunti impostazioni dei profili
di connessione di [=TITLE]
controlla le proprietÖ seguenti:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_NAMECAPTION]
= nome del profilo
- [=IDT_IDTXT_MODECAPTION]
= modalitÖ di connessione con cui il dispositivo LAN Wireless
  si connette ad un altro dispositivo:
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_STATIONMODE_BSS]
= in questa modalitÖ il dispositivo LAN Wireless si connette agli altri dispositivi
  implementando un set di servizi, base o esteso. I dispositivi saranno essenzialmente quelli che vengono
  chiamati "communication point" e che fungono da gateway verso LAN convenzionali su cavo
  (per es., un punto di accesso pubblico/hotspot).
- [=IDT_IDSTR_STATIONMODE_ADHOC]
= in questa modalitÖ il dispositivo LAN Wireless si connette ad altri client LAN Wireless,
  creando una LAN Wireless mobile.
.el
.. -----------------
- [=IDT_IDTXT_SSIDCAPTION]
= specifica il nome della rete LAN Wireless. In questo modo, il dispositivo LAN Wireless
  si collega solo con gli altri dispositivi che stanno usando lo stesso nome di rete.
.
  Se non si specifica un nome di rete, il dispositivo LAN Wireless si connetterÖ a qualunque
  sistema che usi la sua stessa modalitÖ di connessione (BSS/ESS o ADHOC)
- [=IDT_IDCHB_CREATEIBSS]
= questa opzione ä utile se si usa il dispositivo in modo *peer* e nessuno ha giÖ stabilito
  una rete LAN Wireless "peer" coincidente con questo profilo di connessione. Selezionando questa
  opzione, sarÖ il dispositivo LAN Wireless di questo macchina a provvedere a stabilirla, non appena
  si attiva il profilo di connessione.
.
  L'opzione viene ignorata per i dispositivi supportati attraverso il driver GenMac,
  dato che i driver Windows creano sempre una rete "peer" quando non ne esista giÖ una.
- [=IDT_IDCHB_INCLUDEINSCAN]
= selezionare questa opzione se si vuole che questo profilo di connessione sia incluso nella
  [.IDPNL_CONFIGURE_PROFILESCAN scansione connessioni]

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGECONNECTION2] 2/2
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGECONNECTION2
.res 302
.
Questa pagina del blocco appunti impostazioni dei profili
di connessione di [=TITLE]
controlla le proprietÖ seguenti:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_SELNETWORK]
= determina il tipo di rete
.ul compact
  - [=IDT_IDSTR_NETWORK_ANY]
  - [=IDT_IDSTR_NETWORK_80211B_11MBIT]
  - [=IDT_IDSTR_NETWORK_80211G_54MBIT]
  - [=IDT_IDSTR_NETWORK_80211A_54MBIT]
.el
.
.at fc=red
  Si tratta di una funzione al momento solo sperimentale e
  per questo disattivata
.at

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGESECURITY]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGESECURITY
.res 303
.
Questa pagina del blocco appunti impostazioni dei profili
di connessione di [=TITLE]
controlla le impostazioni di sicurezza:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WEPCAPTION]
= determina la modalitÖ di criptazione che il dispositivo LAN Wireless userÖ
  per connettersi ad un altro dispositivo. I protocolli nella lista sono
  ordinati dal meno al pió sicuro.
.
  Il dispositivo cui ci si connette, sia esso un punto di accesso o il dispositivo
  LAN Wireless di un altro computer, deve usare la stessa impostazione. Si consiglia di
  [.IDPNL_CONFIGURE_SECURITY usare la criptazione WPA o WPA2] ogniqualvolta sia possibile.
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_WEPMODE_DISABLED]
= disabilita la criptazione. Non usare questa impostazione per reti LAN Wireless private per
  evitare che qualcuno possa abusare del vostro sistema ed accedere ai vostri dati.
  Non usare la criptazione ha senso solo se il proprio sistema fa parte di una
  [.IDPNL_CONFIGURE_SECURITY LAN Wireless pubblica].
.
- [=IDT_IDSTR_WEPMODE_WEP64]
= il dispositivo cripta tutti i dati con una chiave WEP a 64 bit.
.
  Selezionare questa opzione solo in caso di LAN Wireless private in cui non vi ä
  possibilitÖ di utilizzare su tutte le macchine uno standard pió adeguato: questo
  livello di criptazione ä infatti violabile con relativa facilitÖ. E' comunque sempre
  meglio utilizzare questo livello di criptazione piuttosto che non utilizzarne nessuno.
  Per ulteriori informazioni si legga la sezione [.IDPNL_CONFIGURE_SECURITY].
- [=IDT_IDSTR_WEPMODE_WEP128]
= il dispositivo cripta tutti i dati con una chiave WEP a 128 bit.
.
  Selezionare questa opzione in caso di LAN Wireless private in cui non sia disponibile
  la criptazione WPA. Per ulteriori informazioni si veda la sezione [.IDPNL_CONFIGURE_SECURITY].
.
.
  La *criptazione WEP* si configura attraverso le impostazioni seguenti:
.. ---------
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_TXKEYCAPTION]
= determina la chiave da utilizzare per criptare i dati trasmessi dal proprio dispositivo
  LAN Wireless. Il dispositivo cui ci si collega deve aver configurato la stessa chiave in uno
  dei suoi quattro slot, altrimenti non sarÖ in grado di decriptare i dati inviatigli. Se il
  dispositivo cui ci si collega ha nella propria configurazione le stesse quattro chiavi del
  proprio dispositivo, si puï scegliere di usarne una qualsiasi.
- da ##1 a ##4
= le chiavi WEP da utilizzare, specificate come
.ul compact
  - caratteri e numeri, oppure come
  - valore esadecimale (il valore ä preceduto dal tag *0x*)
.el
.el
Per [.IDPNL_KEYGEN generare automaticamente le chiavi WEP per la criptazione], premere il tasto
*[=IDT_IDPBS_GENERATE]*. In questa maniera si eviterÖ di dover digitare a mano lunghi valori esadecimali.
.el
.
- [=IDT_IDSTR_WEPMODE_WPA_PSK]
= fa sç che il dispositivo LAN Wireless compatibile [.IDPNL_PREREQUISITES GenMac]
  cripti tutti i dati con WPA, utilizzando la cifratura "RC4 stream".
  La chiave condivisa permette di calcolare la chiave principale, usata dal protocollo TKIP
  per generare le chiavi di lavoro. Queste ultime devono essere cambiate periodicamente.
.
  Selezionare questa opzione per reti LAN Wireless private in cui non sia disponibile la
  criptazione WPA2. Per ulteriori informazioni si veda la sezione [.IDPNL_CONFIGURE_SECURITY].
- [=IDT_IDSTR_WEPMODE_WPA2_PSK]
= fa sç che il dispositivo LAN Wireless compatibile [.IDPNL_PREREQUISITES GenMac]
  cripti tutti i dati con WPA2, utilizzando la cifratura "AES block", pió sicura.
  La chiave condivisa permette di calcolare la chiave principale, usata dal protocollo CCMP
  per generare le chiavi di lavoro. Queste ultime devono essere cambiate periodicamente.
  Si tratta del protocollo pió sicuro tra quelli disponibili al momento ed ä per questo
  il pió consigliato per tutte le reti LAN Wireless private.
  Per ulteriori informazioni si veda la sezione  [.IDPNL_CONFIGURE_SECURITY].
.el
.
.. ---------
  Per la *criptazione WPA* sono disponibili le opzioni seguenti:
.sl
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_WPAPSK]
= questa impostazione controlla la chiave condivisa; puï avere lunghezza da 8 a 63
  caratteri.

.. ----------------------------------------
.5 Generazione delle chiavi WEP
.. ----------------------------------------
.an IDPNL_KEYGEN
.res 400
.
Questa finestra di dialogo permette di generare automaticamente le chiavi WEP
per le [.IDPNL_PROFILEPROPERTIES_PAGESECURITY impostazioni di sicurezza], che
sono necessarie per criptare i dati trasmessi nella rete LAN Wireless:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_KEYGENTYPE]
= l'algoritmo da utilizzare per generare le chiavi WEP
- [=IDT_IDTXT_PASSPHRASE]
= una stringa di lunghezza a piacere

.. ----------------------------------------
.4 [=IDT_IDDLG_PROFILE_PAGETCPIP]
.. ----------------------------------------
.an IDPNL_PROFILEPROPERTIES_PAGETCPIP
.res 304
.
Questa pagina del blocco appunti impostazioni dei profili
di connessione di [=TITLE]
controlla le proprietÖ di configurazione TCP/IP:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_CONFIGTYPE_NONE]
= selezionando questa opzione, [=TITLE] non configura l'interfaccia
  TCP/IP del proprio dispositivo LAN Wireless.
- [=IDT_IDSTR_CONFIGTYPE_DHCP]
= selezionando questa opzione, [=TITLE] configura automaticamente l'interfaccia
  TCP/IP del proprio dispositivo LAN Wireless utilizzando il DHCP.
  Il server DHCP deve essere raggiungibile nell'ambito della rete LAN Wireless.
.
  Se l'indirizzo assegnato all'interfaccia TCP/IP ä uguale a quello ricevuto in
  occasione dell'ultima configurazione DHCP avvenuta con successo, questo
  passaggio viene saltato.
  Per forzare la configurazione DHCP, lanciare da linea di comando l'istruzione
  *ifconfig #lanx# down* per l'interfaccia TCP/IP desiderata, quindi impostare
  la configurazione DHCP nel profilo di connessione.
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
= selezionare questa opzione per configurare manualmente indirizzo e maschera di
  rete dell'interfaccia TCP/IP del dispositivo LAN Wireless
.. ---------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_TCPIPADDRESS]
= specifica l'indirizzo assegnato all'interfaccia TCP/IP del dispositivo LAN
  Wireless in caso di configurazione manuale
- [=IDT_IDTXT_NETMASK]
= specifica la maschera di rete assegnata all'interfaccia TCP/IP del
  dispositivo LAN Wireless in caso di configurazione manuale
  Se non si specifica nessun valore, viene usata la maschera standard per
  l'indirizzo TCP/IP specificato.
- [=IDT_IDPBS_CONFIGMORETCPIP]
= permette la [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]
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

.. -------------------------------------------
.5 configurazione delle altre opzioni TCP/IP
.. -------------------------------------------
.an IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP
.res 401
.
Da questa finestra ä possibile configurare le altre opzioni TCP/IP relative al
profilo di connessione:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_GATEWAY]
= specifica l'indirizzo TCP/IP del gateway assunto
.
  Se non si specifica un indirizzo per il gateway di default, il percorso di rete
  di default esistente non viene cancellato.
- [=IDT_IDCHB_CONFIGDNS]
= selezionare questa opzione per configurare il Servizio Nomi di Dominio (DNS)
  per il dispositivo LAN Wireless
- [=IDT_IDTXT_DOMAIN]
= specifica il nome di dominio TCP/IP della rete LAN Wireless
- [=IDT_IDTXT_DNS]
= specifica l'indirizzo TCP/IP del server DNS
- [=IDT_IDTXT_MTU]
= determina il valore Maximum Transmission Unit (MTU)
.. ------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MTUTYPE_ETHERNETMAX]
= selezionare questa opzione per impostare lo MTU su 1500 byte, valore assunto per le reti Ethernet
- [=IDT_IDSTR_MTUTYPE_DSL]
= selezionare questa opzione per impostare lo MTU su 1492 byte, valore ottimizzato per il
  protocollo di rete *PPP over Ethernet*, normalmente utilizzato per connessioni DSL
- [=IDT_IDSTR_MTUTYPE_USERDEFINED]
= selezionare questa impostazione per impostare lo MTU su un valore a piacere compreso tra 128 e 1500 byte
.. ------------

.. ----------------------------------------
.3 Rilevamento di LAN Wireless pubbliche
.. ----------------------------------------
.an IDPNL_HOTSPOT
.res 150
.
Per rilevare eventuali punti di accesso pubblici a reti LAN Wireless (hotspot),
selezionare la voce di menu *[=IDT_IDMEN_HOTSPOT]*.

A seconda del tipo di driver (GenPrism o GenMac) utilizzato per il dispositivo
Wireless LAN correntemente selezionato, il menu conterrÖ una o entrambe
le voci seguenti:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_HOTSPOT_SCAN]
= il driver GenMac permette di effettuare la scansione di tutti gli hotspot a
  portata: viene aperta una [.IDPNL_HOTSPOT_SCAN finestra di dialogo] in cui
  sono elencate tutte le reti wireless pubbliche e private a portata e dalla
  quale ä possibile scegliere a quale punto di accesso pubblico/hotspot connettersi
  Questa voce di menu non ä disponibile per i driver di tipo GenPrism.
- [=IDT_IDMEN_HOTSPOT_CONNECT]
= il driver GenPrism ed altri driver con esso compatibili non permettono di
  effettuare una scansione degli hotspot, ma solo di connettersi alle altre
  LAN Wireless pubbliche all'interno della propria portata.
.
  Se anche vi fosse pió di uno hotspot a portata, non ä comunque possibile scegliere
  con quale stabilire la connessione. La scelta viene effettuata dal dispositivo
  LAN Wireless, o in base alla potenza del segnale o in base al canale
  di utilizzato. Questa voce del menu ä disponibile per entrambi i tipi di
  driver.

Per sapere a quale rete LAN pubblica Wireless si ä al momento connessi e con quale
profilo, spostare il mouse su [=TITLE]. Il *SSID* della rete LAN Wireless cui si ä
connessi ä riportato alla terza riga del testo di aiuto.

Se [=TITLE] ha stabilito una connessione con un punto di accesso pubblico/hotspot, ä
possibile usarla per [.IDPNL_HOTSPOT_NEWPROFILE creare un profilo di connessione]; allo
scopo, selezionare la voce di menu
*[=IDT_IDMEN_HOTSPOT]* - *[=IDT_IDMEN_HOTSPOT_COPYPRF]*.

Qualora fosse necessario utilizzare un browser web per registrarsi sul punto di
accesso pubblico/hotspot scelto, nel menu ä disponibile la voce di menu
*[=IDT_IDMEN_HOTSPOT_BROWSER]*, che permette di lanciare il browser web standard
del sistema.

.. ----------------------------------------
.4 [=IDT_IDDLG_NEWPROFILE]
.. ----------------------------------------
.an IDPNL_HOTSPOT_NEWPROFILE
.res 151
.
Questa finestra di dialogo permette di dare un nome al profilo che si sta creando
partendo dalla connessione corrente ad una LAN Wireless pubblica .

Il nuovo profilo sarÖ attivato una volta completatane la creazione.

.. ----------------------------------------
.4 [=IDT_IDDLG_SCANHOTSPOT]
.. ----------------------------------------
.an IDPNL_HOTSPOT_SCAN
.res 152
.
Questa finestra di dialogo visualizza tutte le reti wireless
pubbliche e/o private a portata e permette di connettersi agli
eventuali punti di accesso pubblici (hotspot) o ai punti di
accesso privati conosciuti. Per ogni rete possono esistere pió
punti di accesso differenti.

Per connettersi, selezionare un punto di accesso/una rete e premere
il bottone *[=IDT_IDPBS_CONNECT]* oppure premere due volte sul nome
della rete se si tratta di
.ul compact
- una rete pubblica e quindi non protetta
- una rete privata e quindi protetta per cui esistono uno o pió
  profili di connessione adeguati

Il bottone *[=IDT_IDPBS_CONNECT]* ä disattivato se si seleziona una rete
.ul compact
- cui il proprio sistema ä giÖ connesso, comprendendo tra queste le voci
  con lo stesso nome di rete (lo stesso SSID)
- nascosta

La finestra elenco reti visualizza su differenti colonne i dati seguenti:
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_TITLE_TYPE]
= Questa colonna mostra l'identificatore del tipo di rete:
.pl break=none tsize=3
..-
...bi 80211a11.bmp
..= rete 11 MBit a 5 Ghz secondo lo standard IEEE 802.11a
-
.bi 80211a54.bmp
= rete 54 MBit a 5 Ghz secondo lo standard IEEE 802.11a
-
.bi 80211b11.bmp
= rete 11 MBit a 2.4 Ghz secondo lo standard IEEE 802.11b
-
.bi 80211g54.bmp
= rete 54 MBit a 2.4 Ghz secondo lo standard IEEE 802.11g
.el
- [=IDT_IDSTR_TITLE_SSID]
= Il nome della rete (System Service Identifier/SSID).
.
  Sono possibili i seguenti tipi di visualizzazione (usando il nome
  di rete *MiaRete* come esempio):
.pl [=PARMLIST_PARMS]
- *MiaRete*
= Questa rete ä visibile (ne sta venendo trasmesso il SSID).
  Se la rete non ä protetta, ä possibile connettervisi.
- *MiaRete (**)*
= Il punto di accesso cui il proprio sistema ä attualmente connesso.
- *MiaRete <**>*
= Un punto di accesso con lo stesso SSID del punto di accesso cui si ä correntemente connessi.
- *[=IDT_IDSTR_ITEM_HIDDEN]*
= Questa rete ä nascosta (non ne sta venendo trasmesso il SSID).
  PoichÇ il proprio sistema non ä mai stato connesso a questo punto di accesso,
  [=TITLE] non ne conosce il nome di rete.
- *(MiaRete)*
= Questa rete ä nascosta (il suo SSID non sta venendo trasmesso).
  Il nome ä noto e viene visualizzato, dato che in occasione dell'ultima connessione
  con quel punto di accesso era stato possibile salvarlo.
.el
- [=IDT_IDSTR_TITLE_PROFILES]
= mostra tutti i profili di connessione corrispondenti con il SSID e le impostazioni di sicurezza della rete
- [=IDT_IDSTR_TITLE_ACCESSTYPE]
= mostra il tipo di accesso della rete, che puï essere
  *[=IDT_IDSTR_ITEM_PUBLIC]* oppure *[=IDT_IDSTR_ITEM_PRIVATE]*
- [=IDT_IDSTR_TITLE_SIGNAL]
= mostra la potenza del segnale, in percentuale
- [=IDT_IDSTR_TITLE_CHANNEL]
= mostra il canale sul quale trasmette il punto di accesso della rete
- [=IDT_IDSTR_TITLE_MACADDRESS]
= mostra l'indirizzo MAC del punto di accesso

.. ----------------------------------------
.5 Selezione profilo
.. ----------------------------------------
.an IDPNL_HOSTPOT_SELPROFILE
.res 153
.
Questa finestra di dialogo permette di selezionare uno dei profili di connessione esistenti per
la rete wireless al momento selezionata nella [.IDPNL_HOTSPOT_SCAN finestra di scansione].

.. ----------------------------------------
.3 Modificare i simboli di stato
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS
.
[=TITLE] permette di modificare le immagini usate per i [.IDPNL_STATUS simboli di stato].

Per poterlo fare, ä necessario copiare uno o pió
[.IDPNL_APPENDIXOWNBITMAPS file bitmap dal nome predefinito]
nella giusta cartella.

Per copiare i file bitmap:
.ul
- trascinare sulla finestra di [=TITLE] la cartella che li contiene, oppure
..
- caricare tale cartella dalla [.IDPNL_PROPERTIES_PAGEDISPLAY2 seconda pagina delle impostazioni di visualizzazione]

Entrambe le operazioni fanno sç che si apra la [.IDPNL_CHANGEBITMAPS_DIALOG].

.. ----------------------------------------
.4 finestra immagini di stato
.. ----------------------------------------
.an IDPNL_CHANGEBITMAPS_DIALOG
.res 402
.
La finestra immagini di stato contiene due campi: sulla sinistra ä visualizzato il
set di simboli di stato utilizzato al momento, sulla destra i simboli di stato
presenti nella cartella appena trascinata sulla finestra di [=TITLE].
Tutti i simboli nella parte destra non ancora attivi risulteranno automaticamente
selezionati.

Si possono eseguire le azioni seguenti:
.ul
- i simboli di stato nella parte sinistra della finestra divengono attivi non appena quest'ultima viene chiusa
- tutti i simboli di stato selezionati nella parte destra della finestra possono essere applicati alla
  parte sinistra premendo il tasto *[=IDT_IDPBS_APPLY]*
- premendo il tasto *[=IDT_IDPBS_DEFAULT]* si puï ripristinare l'aspetto predefinito dei simboli
  di stato nella parte sinistra della finestra
- l'aspetto corrente dei simboli in entrambi i campi puï essere ripristinato premendo
  il tasto *[=IDT_IDPBS_UNDO]*

.. ----------------------------------------
.3 Opzioni addizionali per [=BASETITLE] in modalitÖ "standalone"
.. ----------------------------------------
.an IDPNL_EXEOPTIONS
.in __standalone
.
[=TITLE] ä disponibile sia come elemento XCenter che come programma indipendente
La versione "standalone" del programma dispone di opzioni addizionali  nel menu contestuale
*[=IDT_IDMEN_WINDOWCFG]*, che non sono richieste per l'elemento XCenter:
.pl [=PARMLIST_PARMS]
- [=IDT_IDMEN_STAYONTOP]
= selezionare questa opzione per far sç che la finestra di [=TITLE] resti sempre davanti
  alle altre finestre senza mai venire nascosta
- [=IDT_IDMEN_HIDETLENTRY]
= selezionare questa opzione se si desidera che la voce relativa a [=TITLE] non appaia nell'elenco finestre
- [=IDT_IDMEN_LARGESIZE]
= selezionare questa opzione se si vuole visualizzare che la finestra di [=TITLE] abbia dimensioni maggiori

Oltre a ciï, la finestra del programma in versione "standalone" puï essere spostata utilizzando il tasto
uno del mouse.

.. ----------------------------------------
.2 Configurazione
.. ----------------------------------------
.an IDPNL_CONFIG
.
[=TOPICS]
.su V30 u 1

.. ----------------------------------------
.3 Configurare [=BASETITLE]
.. ----------------------------------------
.an IDPNL_CONFIG_CONFIGURE
.
La configurazione di [=TITLE] copre due settori, uno relativo
alla connessione LAN Wireless, che analogamente ad un cavo di rete
fornisce il collegamento "fisico", e l'altro relativo all'interfaccia
TCP/IP del dispositivo LAN Wireless LAN, che fornisce la connessione
logica.

_*Configurazione della connessione LAN Wireless*_

La prima cosa da sapere ä che ä possibile connettersi o a reti LAN Wireless non
mobili, sfruttando un punto di accesso, o a reti mobili *ad-hoc*, o *peer*.
Reti non mobili, cablate, possono consentire il collegamento a client LAN
Wireless LAN attraverso uno o pió punti di accesso, implementando in questa
maniera un servizio Wireless cosiddetto di base, o di LAN estesa.
Una rete mobile *ad-hoc* consiste invece solo di client LAN
Wireless, due o pió, collegati direttamente tra loro senza che sia necessario un
punto di accesso.

Un'altra importante distinzione ä quella tra
.ul compact
- reti [.IDPNL_HOTSPOT pubbliche] (e perciï non sicure), in cui i
  punti di accesso sono detti anche [.IDPNL_HOTSPOT hotspot]
- reti private (e [.IDPNL_CONFIGURE_SECURITY sicure])

In questo programma, per configurare una connessione LAN Wireless si
usano i [.IDPNL_PROFILEPROPERTIES profili di connessione]. Cliccando
sull'elemento / sulla finestra di [=TITLE] con il tasto due del mouse
si potrÖ scegliere tra le due azioni seguenti
.ul compact
- ricercare o connettersi ad un [.IDPNL_HOTSPOT punto di accesso pubblico/hotspot]
  attraverso le voci di menu del sottomenu *[=IDT_IDMEN_HOTSPOT]*, usando il profilo
  di connessione standard integrato
- creare ed utilizzare un numero a piacimento di [.IDPNL_PROFILEPROPERTIES profili di connessione],
  che permetteranno di accedere comodamente a LAN Wireless conosciute
.ul compact
  - creando o modificando un profilo di connessione selezionando
    *[=IDT_IDMEN_EDITPROFILE]*
  - attivando un profilo di connessione nel sottomenu *[=IDT_IDMEN_SELECTPROFILE]*
  - in via opzionale, aggiungendo profili di connessione definiti dall'utente nella
    [.IDPNL_CONFIGURE_PROFILESCAN finestra scansione profili]
.el

_*Configurazione dell'interfaccia TCP/IP*_

Una volta stabilita la connessione alla LAN Wireless
bisogna provvedere alla configurazione dei protocolli di rete.
Correntemente, [=TITLE] supporta la configurazione dell'interfaccia
*TCP/IP* del dispositivo LAN Wireless.
L'utente puï definire configurazioni aggiuntive attraverso
l'uso di uno [.IDPNL_CONFIGURE_SCRIPT script] che verrÖ richiamato
automaticamente al momento della connessione/disconnessione.

Anche se il driver NDIS del dispositivo LAN Wireless garantisce
un'interfaccia *LAN* ("Local Area Network", rete area locale),
esso dovrÖ essere configurato come interfaccia *WAN* ("Wide Area
Network", rete area estesa), come se fosse una connessione modem.

E' per questo motivo che ä sconsigliabile configurare l'interfaccia attraverso il
*programma di configurazione del TCP/IP* e bisogna invece usare
lo stesso programma che stabilisce/rilascia la connessione WAN
(nel nostro caso: [=TITLE])

Quando si crea un [.IDPNL_PROFILEPROPERTIES profilo di connessione],
si possono selezionare tre diverse tipi di
[.IDPNL_PROFILEPROPERTIES_PAGETCPIP configurazione TCP/IP]:
.ul compact
- [=IDT_IDSTR_CONFIGTYPE_NONE]
- [=IDT_IDSTR_CONFIGTYPE_DHCP]
- [=IDT_IDSTR_CONFIGTYPE_MANUALLY]

Quando ci si connette ad uno hotspot viene utilizzato il profilo di connessione standard
integrato, che prevede che la connessione sia non sicura (senza criptazione) e che
la configurazione TCP/IP sia fornita automaticamente via DHCP.

Quando si estende una rete domestica attraverso punti di accesso LAN Wireless, un quesito
frequente ä come fare per [.IDPNL_CONFIGURE_SWITCH alternare comodamente la connessione
wireless a quella via cavo nell'ambito della stessa rete].

.. ----------------------------------------
.3 Utilizzo della criptazione nelle LAN Wireless
.. ----------------------------------------
.an IDPNL_CONFIGURE_SECURITY
.
Quando si prende parte ad una rete Wireless bisogna provvedere a difendersi da eventuali
attacchi dall'esterno, dato che il proprio sistema risulta altrimenti facilmente accessibile.

Questo risulta particolarmente vero se si sta aggiungendo un punto di accesso LAN Wireless alla
propria rete locale, che a sua volta dispone di una connessione ad Internet.
.at fc=red
E' diffusa la convinzione, assolutamente sbagliata, che un sistema su cui non sono conservati
dati importanti non abbia bisogno di essere protetto: in realtÖ, qualunque sistema non
protetto connesso ad interne puï essere utilizzato da sconosciuti per azioni illegali, lasciando
come unica traccia visibile l'indirizzo TCP/IP del vostro computer! Inoltre, se l'accesso interne
non ä attraverso una connessione con contratto "flat", se altri usassero a vostra insaputa
la vostra connessione interne la spesa ricadrebbe sulla vostra bolletta.
.at

Detto questo, i client che prendono parte ad una LAN Wireless (computer portatili)
richiedono una protezione extra. A seconda che la LAN Wireless sia o meno pubblica,
sono raccomandate le azioni seguenti:

_*Connettersi ad una LAN Wireless pubblica*_

Ci si collega ad una LAN Wireless pubblica attraverso il cosiddetto hotspot, che altro
non ä se non un punto di accesso pubblico e perciï non sicuro. Nell'accedere allo hotspot
non ha evidentemente senso criptare i dati trasmessi, dato che la chiave di criptazione
utilizzata dovrebbe comunque essere pubblica anch'essa.
.
In questi casi, per prevenire possibili attacchi raccomandiamo vivamente di utilizzare
sul proprio computer un programma "firewall" che precluda l'accesso dall'esterno a
.ul compact
- i servizi di condivisione stampa e file via protocollo di rete *NetBIOS su TCP/IP*
- ogni altro servizio TCP/IP del proprio sistema, come ad es. server web, Telnet o FTP.

In alternativa al programma "firewall", prima di attivare la connessione LAN
Wireless provvedete a fermare tutti i servizi ed i programmi che potrebbero essere
oggetto di attacco dall'esterno.

_*Connettersi ad una LAN Wireless privata*_

Quando si prende parte ad una rete Wireless privata, sia attraverso un punto di accesso
che in una rete senza punti di accesso, cosiddetta "adhoc", raccomandiamo vivamente di
utilizzare il livello di criptazione pió elevato tra quelli a disposizione di tutti i
client che formano la rete. Questo ä importante poichÇ
.ul compact
- una rete LAN Wireless che utilizzi WPA, o meglio ancora WPA2, garantisce una efficace
  protezione contro attacchi che potrebbero invece avere ragione di LAN Wireless protette
  col protocollo WEP.
  La criptazione WPA/WPA2 ä disponibile solo per i dispositivi LAN Wireless che utilizzano
  il [.IDPNL_PREREQUISITES driver GenMac].
- una LAN Wireless protetta con WEP ä se non altro un bersaglio meno appetibile per
  un attacco rispetto ad una rete non protetta, specie per coloro che cercano soltanto
  una via di accesso veloce e gratuita; si tenga perï presente che *puï* essere forzata.
- in alcune nazioni ä illegale spiare il traffico di una LAN Wireless che sia protetta da
  criptazione

.. ----------------------------------------
.3 Scansione profilo di connessione
.. ----------------------------------------
.an IDPNL_CONFIGURE_PROFILESCAN
.
E' possibile creare [.IDPNL_PROFILEPROPERTIES profili di connessione] definiti
dall'utente ed aggiungerli alla finestra scansione profili. Quando si avvia la
scansione, [=TITLE] carica un profilo dopo l'altro finchÇ non riesce a
stabilire una connessione.

Questo vale solo per le reti private, dato che per accedere ad una rete
pubblica ä preferibile effettuare una scansione manuale per connettersi ad un
[.IDPNL_HOTSPOT punto di accesso pubblico/hotspot] - per
[.IDPNL_CONFIGURE_SECURITY ragioni di sicurezza] ci si dovrebbe connettere
ad uno hotspot solo intenzionalmente, non per caso o in maniera automatica.

Dal blocco appunti impostazioni [.IDPNL_PROPERTIES_PAGESCAN], si
puï configurare la scansione connessioni per avviarsi automaticamente
all'avvio del programma e/o con l'inserimento di una carta PCMCIA.

L'uso pió comune per la scansione profili di connessione ä quando si sono
configurati almeno due profili distinti, ad es. uno per la rete Wireless in
ufficio ed un altro per quella di casa.
Se [=TITLE] ä configurato per effettuare all'avvio una scansione tra i
profili esistenti, la connessione avverrÖ automaticamente
non appena si entra nel raggio d'azione di una delle due reti
per le quali si ä configurato il profilo.

.. ---------------------------------------------------------
.3 Utilizzo di script per gli eventi di (dis)connessione
.. ---------------------------------------------------------
.an IDPNL_CONFIGURE_SCRIPT
.
Al momento della connessione/disconnessione, [=TITLE] puï eseguire
automaticamente uno script (sia un semplice file CMD che uno REXX) nel
quale si sono definiti specifici comandi da associare alle connessioni
LAN Wireless.

Lo script viene eseguito
.ul compact
- dopo che l'interfaccia TCP/IP ä stata configurata, oppure
- prima che ne venga annullata la configurazione

[=TOPICS]
.su H50

.. ----------------------------------------
.4 Nomi file script e file log
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_FILES
.
[=TITLE] richiama automaticamente i file seguenti se presenti nella
[.IDPNL_PROPERTIES_PAGESCRIPT cartella script]:
.pl [=PARMLIST_PARMS]
- xwlan.cmd
= deve essere un file script di tipo [.IDPNL_CONFIGURE_SCRIPT_CMD CMD] o
  [.IDPNL_CONFIGURE_SCRIPT_REXX REXX]
- xwlan.in
= file di testo contenente i dati per la
  [.IDPNL_CONFIGURE_SCRIPT_REDIRINPUT redirezione dell'input da tastiera]

[=TITLE] scrive nei file seguenti all'interno della
[.IDPNL_PROPERTIES_PAGESCRIPT cartella script]:
.pl [=PARMLIST_PARMS]
- xwlan.log
= file log cumulativo per l'output standard e gli eventuali errori
  generati nell'esecuzione dello script xwlan.cmd
- xwlan.#xxx#
= dove #xxx# ä un numero casuale di tre cifre: file log temporaneo
  con l'output di una singola chiamata allo script xwlan.cmd. Questo
  file temporaneo resta nella cartella script se per qualche motivo non
  ä stato possibile aggiungerlo al file log cumulativo

.. ----------------------------------------
.4 Utilizzo di uno script CMD
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_CMD
.
Se si sceglie di usare un semplice [.IDPNL_APPENDIXSCRIPT_CMD script CMD]
per gli eventi di connessione/disconnessione,
per consentirne la corretta esecuzione sono disponibili le
variabili ambiente seguenti:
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
.4 Utilizzo di uno script REXX
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REXX
.
Se per gli eventi di connessione/disconnessione si usa
invece uno [.IDPNL_APPENDIXSCRIPT_REXX script REXX],
per consentirne la corretta esecuzione sono disponibili le
variabili ambiente seguenti:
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
.4 utilizzo asincrono dello script
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_ASYNC
.
Come impostazione assunta, [=TITLE] attende il termine dell'esecuzione dello
script prima di procedere con la connessione/disconnessione, in modo che
altre operazioni possano avvenire solo una volta usciti dallo script.

Nel caso lo script richiedesse molto tempo per l'esecuzione e bloccasse
perciï [=TITLE] troppo a lungo, si puï deselezionare l'opzione
*[=IDT_IDCHB_WAITFORSCRIPTS]* dalla pagina[.IDPNL_PROPERTIES_PAGESCRIPT]
delle impostazioni.

Cosç facendo, [=TITLE] non resterÖ pió bloccato durante l'esecuzione dello
script. In ogni caso, si puï eseguire un solo script per volta, dato che
ogni chiamata allo script, venendo avviata in un sottoprocesso separato,
resta in attesa della chiusura dell'eventuale chiamata precedente attiva
in quel momento.

Ci puï essere un problema se, in seguito a ripetute azioni da parte
dell'utente, lo script ä avviato diverse volte e le varie chiamate restano
tutte in attesa del completamento dello script in corso di esecuzione in
quel momento. In un caso del genere, non ä possibile garantire il corretto
ordine di esecuzione delle chiamate.

Per evitare che il problema si verifichi:
.ul compact
- lasciare che [=TITLE] richiami nuovamente lo script in esecuzione sincrona
- spostare i comandi di esecuzione in uno script separato, da lanciare con
  il comando [inf:cmdref START] dall'interno dello script [=TITLE].

.. ----------------------------------------
.4 Utilizzo della redirezione dell'input da tastiera
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_REDIRINPUT
.
Nel caso un comando eseguito all'interno dello script richieda
input da tastiera, si puï emularlo utilizzando il contenuto
del file [.IDPNL_CONFIGURE_SCRIPT_FILES xwlan.in], nella
[.IDPNL_PROPERTIES_PAGESCRIPT cartella script]. Altrimenti lo
script potrebbe bloccarsi in attesa di un input impossibile da
ricevere.

.at fc=red
[=NOTE]
.ul compact
- questo sistema funziona solo con i comandi che *non scaricano il buffer
  della tastiera* prima di accettarne l'input. I comandi che scaricano
  il buffer della tastiera non possono essere utilizzati all'interno
  dello script xwlan.cmd.
.at

.. ----------------------------------------
.4 Considerazioni importanti sulla cartella di lavoro
.. ----------------------------------------
.an IDPNL_CONFIGURE_SCRIPT_WORKINGDIR
.
Quando si esegue uno script dall'elemento [=TITLE], la cartella
corrente ä la cartella radice dell'unitÖ di avvio del sistema
operativo.

.at fc=red
[=NOTE]
.ul compact
- lo script non puï cambiare la cartella corrente, neanche se poi
  la ripristinasse prima del completamento dell'esecuzione, perchÇ
  facendolo cambierebbe la cartella di lavoro dell'intera *Workplace
  Shell*, con risultati del tutto imprevedibili.
- per modificare la cartella di esecuzione corrente va usato uno dei
  due modi seguenti:
.ul
  - in uno [.IDPNL_APPENDIXSCRIPT_CMD script CMD]
.ul compact
    - all'avvio eseguire il comando [inf:cmdref SETLOCAL] e
    - al termine eseguire il comando [inf:cmdref ENDLOCAL]
.el
.
    Attenzione: questi comandi non possono essere annidati.
  - in uno [.IDPNL_APPENDIXSCRIPT_REXX script REXX]
.ul compact
    - all'avvio eseguire il comando [inf:rexx SETLOCAL] e
    - al termine eseguire il comando [inf:rex ENDLOCAL]
.el
.el
.at

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_EVENT
.
variabile script CMD: WLAN__EVENT
.
variabile script REXX: WLan.__EVENT

Questa variabile specifica l'evento in base al quale lo script ä richiamato
e puï avere uno dei valori seguenti:
.ul compact
- CONNECT
- DISCONNECT
.el

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_PROFILENAME
.
variabile script CMD: WLAN__PROFILENAME
.
variabile script REXX: WLan.__PROFILENAME

Questa variabile specifica il nome del profilo,
come indicato nella pagina impostazioni profili
[.IDPNL_PROFILEPROPERTIES_PAGECONNECTION].

Se ä attiva una connessione con uno [.IDPNL_HOTSPOT hotspot],
questa variabile ä vuota.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SSID
.
variabile script CMD: WLAN__SSID
.
variabile script REXX: WLan.__SSID

Questa variabile specifica il [=IDT_IDTXT_SSIDCAPTION] del punto di accesso
cui si ä connessi.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPCONFIG
.
variabile script CMD: WLAN__IPCONFIG
.
variabile script REXX: WLan.__IPCONFIG

Questa variabile specifica il tipo di configurazione TCP/IP che sta venendo attivata,
come specificato nella pagina impostazioni profili
[.IDPNL_PROFILEPROPERTIES_PAGETCPIP],
e puï avere uno dei valori seguenti:
.ul compact
- NONE
- MANUALLY
- DHCP
.el

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPINTERFACE
.
variabile script CMD: WLAN__IPINTERFACE
.
variabile script REXX: WLan.__IPINTERFACE

Questa variabile specifica a quale interfaccia TCP/IP
ä collegato il dispositivo LAN Wireless.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPADDRESS
.
variabile script CMD: WLAN__IPADDRESS
.
variabile script REXX: WLan.__IPADDRESS

Questa variabile specifica l'indirizzo TCP/IP col quale ä correntemente
configurata l'interfaccia del dispositivo LAN Wireless.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_IPNETMASK
.
variabile script CMD: WLAN__IPNETMASK
.
variabile script REXX: WLan.__IPNETMASK

Questa variabile specifica la maschera di rete con la quale ä correntemente
configurata l'interfaccia del dispositivo LAN Wireless.

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERNAME
.
variabile script CMD: WLAN__DRIVERNAME
.
variabile script REXX: WLan.__DRIVERNAME
.
Script variable: DRIVERNAME

Questa variabile specifica il nome del driver del dispositivo
LAN Wireless, ad es.: *PRISMC$*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_DRIVERTITLE
.
variabile script CMD: WLAN__DRIVERTITLE
.
variabile script REXX: WLan.__DRIVERTITLE

Questa variabile specifica il titolo del driver del dispositivo
LAN Wireless, ad es.: *Driver PRISM generico per schede PCMCIA/PLX*

.. + + + + + + + + + + + + + + + + + + + +
.fn
.an FN_VAR_SCRIPTDIR
.
variabile script CMD: WLAN__SCRIPTDIR
.
variabile script REXX: WLan.__SCRIPTDIR

Questa variabile specifica la cartella script in cui si
trova lo script stesso, come specificato
nella pagina impostazioni
[.IDPNL_PROPERTIES_PAGESCRIPT].

.. ----------------------------------------
.3 Connessione wireless e via cavo verso la stessa rete
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID
.
Una situazione frequente ä quella in cui l'utente desidera connettere
il proprio portatile ad una certa rete (ad. es. quella di casa) attraverso
due connessioni allo stesso tempo, cioä sia via wireless che via cavo.
In questa situazione, si desidererebbe che il sistema fosse in grado di
determinare da solo quale delle due connessioni ä disponibile in un dato
momento, passando automaticamente dall'una all'altra. Nel caso entrambe le
connessioni fossero disponibili, il sistema dovrebbe automaticamente
scegliere la pió veloce.

*Questo sfortunatamente non ä possibile.*
.
[=TOPICS]
.su 1 H50

.. ----------------------------------------
.4 scenario di configurazione di esempio
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SCENARIO
.
Prendiamo come esempio una configurazione di rete utilizzata comunemente, consistente di:
.ul compact
- un router (A)DSL, che funge anche da punto di accesso LAN Wireless e da server DHCP;
- un computer portatile con dispositivo LAN Wireless installato e funzionante.

Nota:
.ul compact
- l'esempio ä valido anche nel caso si usino indirizzi TCP/IP statici al
  posto del server DHCP
- al posto del router DSL, o in aggiunta ad esso, potrebbero far parte
  della configurazione un secondo PC o pió di uno. Anche in questo caso il problema
  sarÖ che _ciascuno_ degli altri componenti di rete (router o PC) dovrÖ
  essere raggiungibile allo stesso tempo sia via Wireless che via cavo.

Nel nostro esempio la configurazione TCP/IP sarÖ:

_*router/punto di accesso/server DHCP*_
.fo off
lan0 192.168.1.1/255.255.255.0
.fo on

_*computer portatile*_
.fo off
  cavo   - lan0           192.168.1.2/255.255.255.0
wireless - lan1           192.168.1.3/255.255.255.0
instradamento assunto per  192.168.1.1/255.255.255.0
.fo on

[=NOTE]
.ul
- sul portatile, sia l'interfaccia TCP/IP del cavo che quella del
  dispositivo wireless sono configurate sulla stessa sottorete
  TCP/IP (192.168.1), dato che entrambe ricevono la configurazione dallo
  stesso server DHCP. La configurazione dovrebbe essere la stessa anche
  in caso di indirizzi IP statici, dato che da entrambe le interfacce si
  devono poter raggiungere gli altri componenti della sottorete TCP/IP
  (nel caso minimo: the router).
- anche se il client DHCP OS/2 ed eComStation permette la configurazione via DHCP
  di una sola interfaccia LAN per volta, ä perï possibile configurare via DHCP
  una seconda interfaccia, fermando dhcpcd.exe (o chiudendolo o con dhcpmon /t)
  prima di richiamare *dhcpstrt* per ottenere un ulteriore "lease" DHCP.
.
  E' precisamente questa la procedura seguita da [=TITLE].

.. ----------------------------------------------
.4 conflitto nello spazio degli indirizzi TCP/IP
.. ----------------------------------------------
.an IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT
.
Un limite del protocollo di rete TCP/IP ä che in un sistema ci
puï essere solo una interfaccia di rete configurata per una data
sottorete TCP/IP (nel nostro scenario di esempio: 192.168.1).
In caso contrario, lo stack TCP/IP non ä pió in grado di decidere
in maniera univoca quale interfaccia va usata per spedire pacchetti
TCP/IP agli altri sistemi che fanno parte di quella stessa sottorete
TCP/IP (come ad es. il router, configurato come _192.168.1_.1).

Se due o pió interfacce di rete sono configurate per la stessa sottorete,
o meglio, per la fascia di indirizzi delimitata da quella sottorete,
queste interfacce sono tra loro in conflitto. In un caso del genere, lo stack
TCP/IP decide autonomamente quale interfaccia utilizzare per la sottorete.
Viene preferita l'interfaccia con l'indirizzo pió basso e tutti i conflitti
tra le interfacce vengono ignorati. La connessione con la sottorete funzionerÖ
finchÇ l'interfaccia scelta dallo stack dispone di una connessione fisica.

Nel nostro [.IDPNL_CONFIGURE_HYBRID_SCENARIO esempio], tutti i pacchetti
dal portatile alla sottorete 192.168.1 verrebbero spediti attraverso
l'interfaccia lan0 mentre l'interfaccia lan1 verrebbe completamente
ignorata. Nel momento in cui l'utente scollegasse il cavo di rete
non sarebbe pió disponibile nessuna connettivitÖ, a prescindere dalla
disponibilitÖ o meno della connessione wireless, la cui interfaccia
ä ignorata.

Lo stesso problema si presenta se ä l'interfaccia del dispositivo
wireless ad essere configurata con l'indirizzo pió basso. La connettivitÖ
verrebbe a mancare nel momento in cui cade la connessione LAN
Wireless, a prescindere dalla disponibilitÖ o meno dell'interfaccia
via cavo.

.. ----------------------------------------
.4 Riconoscimento automatico di un conflitto nello spazio degli indirizzi TCP/IP
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_DETECTCONFLICT
.
Se la configurazione dell'interfaccia TCP/IP del dispositivo LAN Wireless
avviene attraverso [=TITLE] o DHCP, l'eventuale
[.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT conflitto nello spazio degli indirizzi]
viene rilevato automaticamente e per risolverlo si chiede all'utente
di decidere quale delle due interfacce in conflitto disabilitare, tra quella
del dispositivo LAN Wireless LAN e il cavo.

La stessa cosa avviene se l'utente decide di [.IDPNL_CONFIGURE_HYBRID_SOLUTION].

.. ----------------------------------------
.4 commutare le diverse interfacce TCP/IP
.. ----------------------------------------
.an IDPNL_CONFIGURE_HYBRID_SOLUTION
.
Per evitare un [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT]
con conseguente rischio di perdita di connettivitÖ, ä necessario commutare in
maniera esplicita le interfacce cavo e wireless.

Dal punto di vista dello stack TCP/IP, questo significa cancellare un'interfaccia
e al tempo stesso configurare l'altro, in modo che solo una interfaccia per volta
sia configurata su una data sottorete TCP/IP.

Al momento dello scambio, prima di ogni altra cosa dovrÖ essere cancellato
l'instradamento di rete assunti, che andrÖ ridefinito subito dopo lo scambio in
modo da collegarlo all'interfaccia attiva in quel momento. BisognerÖ inoltre
svuotare il contenuto della cache ARP in modo da rigenerare tutte le
informazioni di connessione in base al nuovo instradamento assunto sulla
interfaccia appena configurata.

[=TITLE] ä in grado di sovrintendere in una certa misura tutto questo
meccanismo. Se si desidera sfruttare questa funzionalitÖ, seguire le istruzioni
di configurazione seguenti:
.sl compact
- [.IDPNL_CONFIGURE_SWITCH]

.. ----------------------------------------
.3 Passare dalla connessione wireless a quella via cavo e viceversa
.. ----------------------------------------
.an IDPNL_CONFIGURE_SWITCH
.
Per poter passare dalla connessione via cavo a quella wireless per una data rete,
seguire le istruzioni di configurazione seguenti:

connessione ad una data rete:
.ul
- attraverso il *programma di configurazione TCP/IP*
.ul compact
  - configurare l'interfaccia TCP/IP per la scheda di rete collegata via cavo
  - _non_ configurare l'interfaccia TCP/IP per il dispositivo LAN Wireless
..
- creare un profilo di connessione per la rete LAN Wireless
  (vedi [.IDPNL_CONFIG_CONFIGURE] per i dettagli)
.ul compact
  - nella [.IDPNL_PROFILEPROPERTIES_PAGETCPIP] del blocco appunti impostazioni
    di questo profilo di connessione scegliere:
    - *[=IDT_IDSTR_CONFIGTYPE_DHCP]* oppure
    - *[=IDT_IDSTR_CONFIGTYPE_MANUALLY]*
    per l'interfaccia TCP/IP del dispositivo LAN Wireless. Nel caso della
    configurazione manuale, non dimenticarsi di indicare come indirizzo del
    gateway di default l'indirizzo
    TCP/IP del dispositivo router che all'interno della rete fornisce
    connettivitÖ Internet
..
- nella pagina [.IDPNL_PROPERTIES_PAGETCPIP] selezionare l'opzione
  *[=IDT_IDCHB_EXECSETUP]*, che esegue parte della *configurazione
  LAN TCP/IP* (setup.cmd) quando ci si disconnette dalla
  connessione LAN Wireless.
  In questo modo si reimposta la configurazione delle interfacce
  e degli instradamenti TCP/IP allo stato cui era all'avvio
  del sistema e si riconfigura quindi correttamente l'interfaccia
  TCP/IP della connessione via cavo.

Configurando in questa maniera il sistema, subito dopo l'avvio verrÖ
configurata la connessione via cavo. Il passaggio dall'interfaccia
via cavo a quella wireless avverrÖ nel modo seguente:

_*Passaggio alla connessione LAN Wireless*_

Quando [=TITLE] stabilisce una connessione al punto di accesso della LAN
Wireless, l'interfaccia TCP/IP del dispositivo LAN Wireless viene
configurata automaticamente.
A questo punto viene rilevato il [.IDPNL_CONFIGURE_HYBRID_ADDRCONFLICT] e
l'utente ä invitato a scegliere tra continuare a usare la scheda di rete
collegata via cavo o passare a quella wireless.
Premendo *Sç* si mantiene la configurazione appena impostata per
l'interfaccia wireless e si rimuove quella relativa all'interfaccia su
cavo. Il passaggio all'interfaccia wireless ä a questo punto completato.

[=NOTE]
.ul
- per evitare che [=TITLE] attivi accidentalmente l'interfaccia LAN
  Wireless, disturbando eventuali trasferimenti dati TCP/IP in corso
  (ad es. un download FTP), si puï disabilitare la funzione radio
  deselezionando *[=IDT_IDMEN_ENABLERADIO]* dal menu contestuale
  dell'elemento o della finestra [=TITLE].
.
  Si puï anche impostare [=TITLE] perchÇ all'avvio la funzione radio
  sia disabilitata automaticamente, scegliendo l'opzione *[=IDT_IDRBT_RADIOOFF]*
  dalla pagina [.IDPNL_PROPERTIES_PAGERADIO] nel blocco appunti
  impostazioni.
..
- se non si vuole che [=TITLE] chieda ogni volta se passare o meno
  al dispositivo LAN Wireless, impostare l'opzione
  *[=IDT_IDTXT_CONFLRESOLVE]* su *[=IDT_IDSTR_CONFLRESOLVE_AUTO]*
  dalla pagina [.IDPNL_PROPERTIES_PAGETCPIP] del blocco appunti
  impostazioni.

_*Passaggio alla connessione via cavo*_

Per tornare ad usare la connessione via cavo, dal menu contestuale
dell'elemento o della finestra [=TITLE]:
.ul compact
- selezionare *[=IDT_IDMEN_ENABLERADIO]* per attivare la funzione radio, o
- selezionare *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_UNCONFIG]*

Nel caso si voglia poi tornare ad utilizzare la connessione wireless:
.ul compact
- deselezionare *[=IDT_IDMEN_ENABLERADIO]* to per disattivare la radio
- *[=IDT_IDMEN_IPCFG]* - *[=IDT_IDMEN_IPCFG_CONFIG]*

Per semplificare questo passaggio, nella pagina [.IDPNL_PROPERTIES_PAGEMOUSE] del blocco appunti
impostazioni si imposti l'opzione *[=IDT_IDTXT_MB1DBLCLICK]* su uno dei due valori seguenti:
.ul compact
- *[=IDT_IDSTR_MB1DBL_ENABLERADIO]*
- *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*

Una volta eseguita questa modifica, basterÖ un doppio clic sull'elemento XCenter o sulla finestra
[=TITLE] per passare dalla connessione via cavo a quella wireless.

[=NOTE]
.ul compact
- Utilizzare uno solo dei due metodi, o (dis)attivando la radio o disattivando e
  poi riconfigurando l'interfaccia TCP/IP. Se si usano contemporaneamente i due metodi,
  il passaggio tra i due tipi di connessione non sempre funziona.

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
...2 Limitazioni
.... ----------------------------------------
...an IDPNL_LIMITATIONS
...
..La versione corrente di [=TITLE] ha le limitazioni seguenti:
...ul

.. ################
.include history.ita
.. ################


.. ################
.. #.. ----------------------------------------
.. #.3 Versioni non rilasciate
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
_*Nuovo:*_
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

_*Aiuto in linea:*_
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
.3 Versione 3.10
.. ----------------------------------------
.an IDPNL_REVISION_310
.
_*Nuovo:*_
.ul
- aggiunto codice per impostare automaticamente un indirizzo "LLA compliant" (169.254/16)
  per l'interfaccia TCP/IP della scheda di rete wireless nel momento in cui ci si disconnette
  dalla rete LAN Wireless, in modo da evitare problemi se si sta usando il protocollo *NetBIOS
  su TCP/IP*. La funzione si puï disattivare dalla pagina di impostazioni [.IDPNL_PROPERTIES_PAGETCPIP].
- aggiunte nuove [.IDPNL_MOUSEACTIONS]: premendo uno o pió tasti
  mentre si clicca sullo widget con il tasto uno del mouse si determinano azioni
  particolari
- aggiunta nuova pagina impostazioni [.IDPNL_PROPERTIES_PAGEWPASUPP] e sottomenu corrispondente
  *[=IDT_IDMEN_WPASUPP]*, per permettere di rendere visibile il WPA Supplicant e controllarne il
  debug
- prioritÖ del WPA Supplicant alzata a "Foreground Server" cosç che il periodico
  scambio di chiavi WPA funziona anche se sono attive applicazioni che usano molto la
  CPU
  La voce *[=IDT_IDMEN_WPASUPP_RECFG]* nel menu *[=IDT_IDMEN_WPASUPP]* permette
  di riconnettersi al WPA Supplicant nel caso lo scambio di chiavi non sia andato a
  buon fine
- aggiunto *[=IDT_IDMEN_IPCFG_PING]* al menu *[=IDT_IDMEN_IPCFG]*
- aggiunte le [.IDPNL_PROPERTIES_PAGETCPIP impostazioni TCP/IP]
  *[=IDT_IDCHB_GATEWAYNAME]* e *[=IDT_IDTXT_GATEWAYNAME]*
  per aggiungere il router LAN Wireless al file %ETC%\hosts,
  in modo che sia sempre raggiungibile collo stesso nome
- modificata la finestra [.IDPNL_PROFILE] in modo da permettere di selezionare un
  profilo di connessione
- modificata la [.IDPNL_HOTSPOT_SCAN finestra scansione] in modo di poterla chiudere con
  il tasto Esc

_*Corretto:*_
.ul
- corretto un errore nel GenMac Driver Interface Module che in certi casi faceva risultare
  la potenza del segnale superiore al 100%
- corretto un errore nel WPA Supplicant che, in combinazione con certi driver
  GenMac, rallentava la connessione all'access point
- corretto errore che in certi casi impediva di connettersi ad un access point
  usando il driver GenPrism senza criptazione
- il demone DHCP client viene ora fermato se si spegne la radio e l'interfaccia
  TCP/IP del dispositivo LAN Wireless ä configurata per usare il
  DHCP, in modo da permettere un corretto [.IDPNL_CONFIGURE_SWITCH]
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY chiavi WEP] in formato esadecimale possono ora
  iniziare anche con *0X* (maiuscola x carattere)
- [=TITLE] non si chiude pió se il valore [=IDT_IDTXT_WPAPSK]
  specificato alla pagina [.IDPNL_PROFILEPROPERTIES_PAGESECURITY]
  per *[=IDT_IDSTR_WEPMODE_WPA_PSK]* or *[=IDT_IDSTR_WEPMODE_WPA2_PSK]*
  ä pió lungo di 43 caratteri (il massimo consentito ä 63 caratteri)
- modificata gestione DHCP, in modo da prevenire doppie richieste DHCP

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_MOUSEACTIONS]: aggiunte informazioni sulle nuove azioni mouse
- [.IDPNL_PROPERTIES_PAGETCPIP]: aggiunte informazioni sulle nuove impostazioni
  *[=IDT_IDCHB_GATEWAYNAME]* e *[=IDT_IDTXT_GATEWAYNAME]*
- [.IDPNL_PROPERTIES_PAGEWPASUPP]: nuova pagina impostazioni
- [.IDPNL_PROFILE]: modificato pannello e aggiunte informazioni sul nuovo bottone
  *[=IDT_IDPBS_SELECTPROFILE]*

.. ----------------------------------------
.3 Versione 3.00
.. ----------------------------------------
.an IDPNL_REVISION_300
.
_*Nuovo:*_
.ul
- criptazione WPA- e WPA2 supportata per dispositivi LAN Wireless compatibili
  [.IDPNL_PREREQUISITES GenMac]
- la configurazione dell'interfaccia TCP/IP del dispositivo WLAN viene ora annullata all'avvio
  se la radio ä automaticamente disattivata all'avvio e l'interfaccia TCP/IP ä impostata per
  venire configurata in quel momento
- se l'interfaccia TCP/IP del dispositivo LAN Wireless ä determinata
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manualmente], dalla finestra di dialogo delle
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP opzioni TCP/IP] ä possibile modificare la dimensione
  MTU, utile in particolare per le connessioni DSL
- nuova [.IDPNL_PROPERTIES_PAGETCPIP impostazione TCP/IP] *[=IDT_IDCHB_TRIGGERWAN]*
- nuovo valore *[=IDT_IDSTR_CONFLRESOLVE_AUTO]* per
  [.IDPNL_PROPERTIES_PAGETCPIP l'impostazione TCP/IP] *[=IDT_IDTXT_CONFLRESOLVE]*.
  Necessario per [.IDPNL_CONFIGURE_SWITCH]

_*Corretto:*_
.ul
- l'interfaccia TCP/IP del dispositivo WLAN ä ora correttamente reimpostata all'avvio della radio anche
  in caso di configurazione statica
- lo [.IDPNL_CONFIGURE_SCRIPT script per l'evento connessione] ä ora
  richiamato solo dopo che l'interfaccia TCP/IP ä diventata disponibile
- corretto lo schema di calcolo della forza del segnale in percentuale per il
  GenMac Driver Interface Module (DIM)
- se si verifica un conflitto di indirizzi TCP/IP durante il passaggio dalla
  [.IDPNL_CONFIGURE_HYBRID connessione via cavo a quella wireless o viceversa nello stesso ambito di rete],
  i percorsi impostati per l'interfaccia TCP/IP da deconfigurare verranno cancellate e
  poi riconfigurate per la rimanente interfaccia TCP/IP

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_MAIN]: aggiunta nota WPA Supplicant
- [.IDPNL_PREREQUISITES]: aggiunti requisiti per WPA encryption
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY]: aggiunte informazioni sulla criptazione WPA
- [.IDPNL_PROPERTIES_PAGETCPIP]: aggiunte informazioni sulla nuova impostazione *[=IDT_IDCHB_TRIGGERWAN]*
- [.IDPNL_PROPERTIES_PAGETCPIP]: aggiunte impostazioni sulla impostazione *[=IDT_IDTXT_CONFLRESOLVE]*
- [.IDPNL_CONFIGURE_SECURITY]: aggiunte informazioni sulla criptazione WPA
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: aggiunte informazioni sulla configurazione MTU
- [.IDPNL_CONFIGURE_SCRIPT]: corrette informazioni sull'esecuzione degli script
- [.IDPNL_CONFIGURE_SWITCH]: modificata raccomandazione per impostare correttamente *[=IDT_IDTXT_CONFLRESOLVE]*
  da *[=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]* a *[=IDT_IDSTR_CONFLRESOLVE_AUTO]*
- [.IDPNL_LIMITATIONS]: modificate
- [.IDPNL_CREDITS_GENERAL]: aggiunti diversi ringraziamenti

.. ----------------------------------------
.3 Versione 2.14
.. ----------------------------------------
.an IDPNL_REVISION_214
.
_*Nuovo:*_
.ul
- aggiunto [.IDPNL_CREDITS_TRANSLATORS supporto lingua] per lo svedese
- la [.IDPNL_HOTSPOT_SCAN finestra scansione hotspot] ä ora ridimensionabile e ne vengono
  salvate posizione e dimensioni.
- la nuova impostazione *[=IDT_IDCHB_RADIOSTOP]* alla pagina
  [.IDPNL_PROPERTIES_PAGERADIO] disattiva automaticamente la radio se la connessione viene persa
  o non puï essere ottenuta all'avvio del programma
- aggiunto *setlang.cmd* al [.IDPNL_INSTALL_WIDGET pacchetto installazione],
  in modo da poter [.IDPNL_INSTALL_NLS scegliere la lingua da usare]

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGERADIO]: aggiunta nuova impostazione *[=IDT_IDCHB_RADIOSTOP]*

.. ----------------------------------------
.3 Versione 2.13
.. ----------------------------------------
.an IDPNL_REVISION_213
.
_*Nuovo:*_
.ul
- modificato pagina impostazioni [.IDPNL_PROPERTIES_PAGERADIO]:
  l'impostazione per (dis)attivare la radio all'avvio del programma
  ä ora selezionabile da combobox anzichÇ radio button.
- nella pagina [.IDPNL_PROPERTIES_PAGERADIO], nuova impostazione
  *[=IDT_IDCHB_RADIOSHUTDOWN]*
- aggiunto supporto per configurazione MPTS modificata dal programma di
  installazione del Firewall Injoy

_*Corretto:*_
.ul
- implementato codice mancante per il salvataggio dell'impostazione
  *[=IDT_IDCHB_BEEPRANGE]* della pagina [.IDPNL_PROPERTIES_PAGEERROR]
- corretto errore nel modulo GenMac che impediva di usare un driver WLAN
  a meno che non fosse il solo e unico
- corretto errore nella [.IDPNL_HOTSPOT_SCAN finestra scansione hotspot] che impediva di
  attivare uno hostspot pubblico in mancanza del profilo di connessione corrispondente

.. ----------------------------------------
.3 Versione 2.12
.. ----------------------------------------
.an IDPNL_REVISION_212
.
_*Corretto:*_
.ul
- corretto errore che sporadicamente impediva al programma di
  interpellare l'interfaccia TCP/IP e causava lo stato
  *[=IDT_IDSTR_STATUS_IPDISABLED]*
- aggiunto codice per riconfigurare l'interfaccia TCP/IP via DHCP quando
  la radio viene riaccesa e nessun percorso ä pió impostata per quell'interfaccia
.
.
  Questo problema si verificava facilmente selezionando l'opzione
  *[=IDT_IDCHB_EXECSETUP]* alla pagina [.IDPNL_PROPERTIES_PAGETCPIP]
  e spegnendo la radio prima di si verificasse l'evento
  DISCONNECT. Lo script di configurazione LAN viene ora richiamato e cancella
  normalmente il percorso assunto.

.... ----------------------------------------
.3 Versione 2.11
.. ----------------------------------------
.an IDPNL_REVISION_211
.
_*Nuovo:*_
.ul
- nuove impostazioni per la pagina [.IDPNL_PROPERTIES_PAGETCPIP]

_*Corretto:*_
.ul
- corretto un errore di V2.10
.ul compact
  - causava la sovrascrittura dei profili esistenti quando si provavano a copiarli
    o rinominarli
  - impediva l'avvio della scansione connessioni

_*Aiuto in linea:*_
.ul compact
- nuovi pannelli:
  - [.IDPNL_CONFIG]
    - [.IDPNL_CONFIG_CONFIGURE]
    - [.IDPNL_CONFIGURE_PROFILESCAN]
    - [.IDPNL_CONFIGURE_HYBRID]
    - [.IDPNL_CONFIGURE_SWITCH]
- [.IDPNL_PROPERTIES_PAGETCPIP]: riaggiunto il pannello relativo alla pagina impostazioni

.. ----------------------------------------
.3 Versione 2.10
.. ----------------------------------------
.an IDPNL_REVISION_210
.
_*Nuovo:*_
.ul
- nuova [.IDPNL_PROPERTIES_PAGEMOUSE azione] *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  in caso di doppio clic mouse
- eliminato codice per importare i profili connessione del vecchio formato esportato da
  [=TITLE] V1.02.
- aggiunto formato stream addizionale per salvare i profili connessione, in modo da poterlo
  estendere con nuove proprietÖ in futuro mantenendo al tempo stesso la compatibilitÖ
  all'indietro
.
  Il formato precedente sarÖ ancora supportato nelle prossime versioni e volendolo
  si potranno salvare i dati anche in quel formato, in modo che possano essere letti
  con le vecchi versioni.
- Modifica alla configurazione TCP/IP in modo che in caso di configurazione statica
  dell'interfaccia, il percorso esistente non viene cancellato se nella finestra
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP] non si ä specificato un indirizzo per il gateway
- nuove impostazioni nella pagina [.IDPNL_PROPERTIES_PAGESCRIPT]  per
.ul compact
  - [=IDT_IDPBS_OPEN] - apre directory script
  - [=IDT_IDPBS_EDITSCRIPT] - carica lo script nell'editor
  - [=IDT_IDPBS_VIEWLOG] - carica il log nell'editor
.el
- implementata seconda pagina profilo per le
  [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2 impostazioni connessione]

_*Corretto:*_
.ul
- disattivando un profilo di connessione che prevede configurazione manuale del TCP/IP,
  la configurazione dell'interfaccia TCP/IP verrÖ annullata prima di attivare un altro profilo
- nuovo codice per chiamare correttamente lo [.IDPNL_PROPERTIES_PAGESCRIPT script] per l'evento
  CONNECT quando si riattiva la radio
- corretto errore che lasciava talora la [.FN_VAR_SSID variabile SSID] vuota se lo
  [.IDPNL_PROPERTIES_PAGESCRIPT script] era chiamato per [.FN_VAR_EVENT l'evento CONNECT].
- corretto gli errori seguenti quando dalla [.IDPNL_PROPERTIES_PAGESCRIPT pagina impostazioni script]
  si selezionava una nuova cartella con il tasto *[=IDT_IDPBS_BROWSE]*:
.ul compact
  - la pagina viene correttamente aggiornata
  - [=TITLE] non passa allo stato [.IDPNL_STATUS "nessuna scheda WLAN inserita"]
- corretto errore nel modulo GenMac Driver Interface che impediva il collegamento a reti adhoc
- corretto errore nel modulo GenPrism Driver Interface che impediva il collegamento usando il driver
  *IBM miniPCI Prism V2.5 Wireless Card*
- corretti errori nella [.IDPNL_HOTSPOT_SCAN finestra scansione]
.ul compact
  - impossibile selezionare i public access points/hotspots
  - impossibile selezionare correttamente le reti corrispondenti ad un profilo di collegamento
  - aggiornando una lista con pió voci, veniva automaticamente selezionata la prima voce
  - in certi casi, il profilo corrente veniva reimpostato a
    *[=IDT_IDSTR_HOTSPOT_PRFNAME]* alla chiusura della finestra
.el
- corretto errore nella [.IDPNL_CONFIGURE_SCRIPT_ASYNC chiamata asincrona] dello script [=TITLE],
  che causava la perdita di dati di log.
  D'ora in avanti verrÖ eseguita solo una chiamata per volta allo script.
  Tutte le chiamate seguenti aspetteranno in un thread separato la fine della chiamata in esecuzione.
  Al momento l'ordine di esecuzione delle chiamate in attesa non ä garantito.
- corretta mnemonica dei menu contestuali

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEMOUSE]: aggiunte informazioni per l'azione *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  con doppio clic mouse
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: aggiunte informazioni sulla non cancellazione del gateway default
- [.IDPNL_PROPERTIES_PAGESCRIPT]: aggiunte informazioni sui bottoni
- [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2]: aggiunte informazioni sulla nuova pagina impostazioni profilo
- [.IDPNL_CONFIGURE_SCRIPT_ASYNC]: modificato per il nuovo funzionamento asincrono dello script

.. ----------------------------------------
.3 Versione 2.02
.. ----------------------------------------
.an IDPNL_REVISION_202
.
_*Nuovo:*_
.ul
- migliorati i programmi di installazione *instwgt.cmd* e *instexe.cmd*, in modo da
  verificare eventuali informazioni salvate relative al TCP/IP binding
- estesa la [.IDPNL_HOTSPOT_SCAN finestra scansione]
.ul compact
  - colonna *Protetto*
    - cambiato titolo in *Tipo di accesso*
    - cambiato da *0* o *1* a *privato* e *pubblico*
  - aggiunta colonna per *Profili corrispondenti*
  - se si seleziona un che corrisponde a un profilo di connessione esistente per
    SSID e tipo di accesso, il profilo ä attivato automaticamente.
    Se vi sono pió profili corrispondenti, si apre una finestra di selezione
- riaggiunta la voce *[=IDT_IDMEN_HOTSPOT_CONNECT]* al menu *[=IDT_IDMEN_HOTSPOT]* per il driver GenMac

_*Corretto:*_
.ul
- corretto trap in [.IDPNL_HOTSPOT_SCAN finestra scansione]

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_HOTSPOT_SCAN]: aggiunte informazioni sulle modifiche alla finestra scansione
- [.IDPNL_HOTSPOT]: aggiunte informazioni sulla voce di menu *[=IDT_IDMEN_HOTSPOT_CONNECT]*
- [.IDPNL_HOTSPOT]: aggiunte informazioni sulla voce di menu *[=IDT_IDMEN_HOTSPOT_BROWSER]*

.. ----------------------------------------
.3 Versione 2.01
.. ----------------------------------------
.an IDPNL_REVISION_201
.
_*Nuovo:*_
.ul
- aggiunta voce *[=IDT_IDMEN_HOTSPOT_LAUNCHBROWSER]* al menu *[=IDT_IDMEN_HOTSPOT]*
- modificata la [.IDPNL_HOTSPOT_SCAN finestra di scansione] per mostrare tutti
  gli SSID dei network cui si ä connessi con un tag

_*Corretto:*_
.ul
- corretto errore nel modulo GenMac Driver Interface, in modo da poter usare le
  schede Intel
- corretto errore nel modulo principale e in quelli DIM che impediva la configurazione dell'interfaccia
  TCP/IP

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGESCRIPT]: aggiunto link a [.IDPNL_CONFIGURE_SCRIPT_FILES]
- [.IDPNL_HOTSPOT_SCAN]: aggiunte informazioni sulle modifiche alla finestra scansione

.. ----------------------------------------
.3 Versione 2.00
.. ----------------------------------------
.an IDPNL_REVISION_200
.
_*Nuovo:*_
.ul
- Implementazione dell'accesso al driver con i nuovi Driver Interface
  Modules (DIM) e integrazione del driver GenMac di Willibald Meyer.
- al momento della disconnessione, il percorso ai gateway assunti viene cancellato
- la configurazione dell'interfaccia TCP/IP per singolo driver non ä pió necessaria

_*Corretto:*_
.ul
- modificata dimensione campi testi nella finestra di benvenuto
- all'avvio della finestra selezioni profili, il profilo in uso viene preselezionato
- menu hotspot disattivato se la radio non ä attiva
- selezionando la voce di menu *[=IDT_IDMEN_SCANCONNECTION]* dopo aver attivato la modalitÖ hotspot
  con *[=IDT_IDMEN_HOTSPOT_CONNECT]*, si entrava in un loop che consumava
  il 100% della CPU se non si era attivato un profilo di connessione per la
  [.IDPNL_CONFIGURE_PROFILESCAN scansione connessione]. Corretto

_*Aiuto in linea:*_
.ul compact
- TCP/IP: aggiunti commenti sulla selezione automatica dell'interfaccia TCP/IP

.. ----------------------------------------
.3 Versione 1.20
.. ----------------------------------------
.an IDPNL_REVISION_120
.
_*Nuovo:*_
.ul
- supporto skin base
  - aggiunta pagina impostazioni [.IDPNL_PROPERTIES_PAGEDISPLAY2 visualizzazione] che mostra il set
    di simboli correntemente in uso e permette di caricarne di nuovi
  - aggiunto supporto Drag&Drop per [.IDPNL_CHANGEBITMAPS la modifica dei simboli di stato] con altri scelti dall'utente: ä
    possibile rilasciare una cartella contenente i file bitmap sulla finestra di [=TITLE]
- estensioni della gestione simboli di stato
  - se il file bitmap scelto dall'utente non contiene una bitmap per la
    [.IDPNL_PROPERTIES_PAGEDISPLAY dimensione configurata] (16x16 o 20x20 pixel), la bitmap esistente
    viene scalata alla dimensione configurata
  i simboli di stato possono essere ruotati attraverso le impostazioni nella prima
    pagina di impostazioni [.IDPNL_PROPERTIES_PAGEDISPLAY visualizzazione]
- configurazione TCP/IP
  - modificata la gestione delle interfacce TCP/IP via DHCP. Quando la radio ä disattivata o il dispositivo
    LAN Wireless viene estratto, l'interfaccia TCP/IP viene solo disabilitata e non rimossa. Questo evita inutili e
    lente riconfigurazioni dell'interfaccia via DHCP nel momento in cui si reinserisce il dispositivo o si riattiva
    la radio.
- aggiunto bottone *[=IDT_IDPBS_BROWSE]* alla pagina impostazioni [.IDPNL_PROPERTIES_PAGESCRIPT script],
  che permette di selezionare la cartella degli script
- al primo avvio di una nuova versione dell'applicativo standalone, viene presentata la finestra di benvenuto; in precedenza
  questo avveniva solo al primo avvio del programma in assoluto
- lo [.IDPNL_INSTALL_WIDGET script di installazione] *instexe.cmd*
  per l'eseguibile standalone crea una sottocartella nella cartella
  WPS di [=TITLE], con una copia collegata del set di simboli di stato
  *Smiley*. Un'icona di aiuto aggiuntiva rimanda all'aiuto in linea per la configurazione dei simboli di
  stato via Drag&Drop.

_*Corretto:*_
.ul
- la dimensione modificata dei [.IDPNL_STATUS simboli di stato] non veniva letta correttamente
  al riavvio
- implementato una correzione per un possibile trap nello Script-Engine, causato da una scorretta
  variabile ambiente C1, modificata dal driver Scitech Display Doctor, da
  Scitech Snap o da altri moduli GRADD installati. Il problema si verificava solo se pió di un modulo
  GRADD era installato (per esempio il modulo aggiuntivo WarpOverlay)
.
  Nel file CONFIG.SYS vi possono essere pió nomi di moduli come valore della variabile C1, separati da virgole,
  ma il sistema li considera separati, non correttamente, da byte zero.
  Questo provoca un problema con il codice che manipola le variabili ambiente nello script engine

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: aggiunta rotazione dei simboli di stato
- [.IDPNL_PROPERTIES_PAGEDISPLAY2]: nuovo pannello aiuto per la nuova pagina impostazioni
- [.IDPNL_CHANGEBITMAPS]: nuovo pannello sulla funzione Drag&Drop
- [.IDPNL_CHANGEBITMAPS_DIALOG]: pannello di aiuto per la nuova finestra
- [.IDPNL_PROPERTIES_PAGESCRIPT]: aggiunta nota sul bottone *[=IDT_IDPBS_BROWSE]*

.. ----------------------------------------
.3 Versione 1.12
.. ----------------------------------------
.an IDPNL_REVISION_112
.
_*Nuovo:*_
.ul
- nel caso di [.IDPNL_PROFILEPROPERTIES_PAGETCPIP configurazione manuale del TCP/IP]
  in un profilo di connessione, sono disponibili [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP pió opzioni TCP/IP]
  per configurare il gateway default e il DNS
- i [.IDPNL_STATUS simboli di stato] sono ora
  - visualizzati come mini icone o di sistema a seconda della risoluzione dello schermo
    (96dpi o 120 dpi); l'impostazione ä
    [.IDPNL_PROPERTIES_PAGEDISPLAY modificabile] dall'utente
  - centrate verticalmente anche sullo widget XCenter
- al primo avvio del programma in versione standalone, viene visualizzata una finestra di benvenuto che lampeggia finchÇ non vi si clicca
  sopra con il mouse, in modo da semplificare la vita agli utenti inesperti.

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: nuova finestra configurazione
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: nuova pagina impostazioni

.. ----------------------------------------
.3 Versione 1.11
.. ----------------------------------------
.an IDPNL_REVISION_111
.
_*Nuovo:*_
.ul
- vengono ora rilevati i conflitti di indirizzo IP quando una qualunque delle interfacce
  risulta configurata per un indirizzo TCP/IP nella stessa gamma di indirizzi dell'interfaccia
  del dispositivo LAN Wireless
.
  (in precedenza il controllo avveniva solo durante la configurazione dell'interfaccia
  TCP/IP del dispositivo Wireless LAN

_*Corretto:*_
.ul
- La configurazione via DHCP non funzionava se un'altra interfaccia TCP/IP era stata in precedenza
  configurata con il comando *dhcpstrt*. In questi casi, l'interfaccia TCP/IP del dispositivo LAN
  Wireless restava disattivata


.. ----------------------------------------
.3 Versione 1.10
.. ----------------------------------------
.an IDPNL_REVISION_110
.
_*Nuovo:*_
.ul
- aggiunta la nuova [.IDPNL_HOTSPOT modalitÖ hotspot] e la funzionalitÖ che permette di creare
  un [.IDPNL_HOTSPOT_NEWPROFILE nuovo profilo] da una connessione a uno hotspot
- aggiunta funzionalitÖ per de- o riconfigurare l'interfaccia TCP/IP
- aggiunta funzionalitÖ per chiamare uno script in occasione della connessione / disconnessione
- aggiunta verifica dei conflitti di spazio indirizzo TCP/IP per quei casi in cui l'interfaccia TCP/IP
  del dispositivo LAN Wireless veniva configurata per lo stesso spazio di indirizzi di una delle altre
  interfacce TCP/IP nel sistema
- nuove impostazioni
.ul compact
  - nuova pagina impostazioni per [.IDPNL_PROPERTIES_PAGERADIO]
  - nuova pagina impostazioni per [.IDPNL_PROPERTIES_PAGESCRIPT]
  - nuova impostazione *[=IDT_IDCHB_BEEPRANGE]* alla pagina [.IDPNL_PROPERTIES_PAGEERROR]
- aggiunti nuovi [.IDPNL_STATUS codici stato]
.ul compact
  -
.bi wlan-ipdisabled.bmp
  interfaccia TCP/IP disabilitata
  -
.bi wlan-script.bmp
  script in esecuzione
- aggiunte nuove voci menu
.ul compact
  - [=IDT_IDMEN_HOTSPOT]
  - [=IDT_IDMEN_IPCFG]
  - [=IDT_IDMEN_SELECTDEVICE]
- i profili di connessione ora possono essere [.IDPNL_PROFILE copiati]
- [=TITLE] ora aggiunge l'estensione ***.wlp* per i nomi dei salvataggi dei profili di connessione
  [.IDPNL_PROFILE esportati] ogni qual volta non si specifica una estensione differente. Per salvare un
  file senza estensione si aggiunga un punto dopo il nome
- se non vengono rilevate schede, viene aggiunto il nome del dispositivo LAN Wireless LAN al testo del suggerimento

_*Corretto:*_
.ul
- per sostituire la DLL dell'elemento XCenter ä ora sufficiente chiudere tutte le istanze di
  XCenter aperte. Prima era necessario riavviare la Workplace Shell
- al dispositivo LAN Wireless vendono inviati dati criptati solo se risulta supportare la criptazione. Un diverso
  funzionamento poteva lasciare [=TITLE] in uno stato non definito
- il passaggio da  un driver LAN Wireless a un altro ora funziona correttamente
- corretto errore nella pagina impostazioni [.IDPNL_PROPERTIES_PAGEDEVSELECT]
- la cache ARP viene ora svuotata quando si configura l'interfaccia TCP/IP del
  dispositivo LAN Wireless
- la [.IDPNL_PROFILE finestra di selezione del profilo di connessione] non permette pió di cancellare
  il profilo di connessione correntemente attivo
- il testo di suggerimento non viene pió modificato se il puntatore del mouse non ä sullo widget
- la gestione della configurazione DHCP e il rilascio del DHCP lease ä stato riscritto e ottimizzato
- riscritto il salvataggio delle impostazioni, in modo da prevenire incompatibilitÖ con le versioni
  future
- [=TITLE] carica ora le stringhe di stato anche in lingue diverse dall'inglese
- modificati i bip di notifica nel caso di perdita del segnale

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_STATUS]: aggiunte informazioni sui nuovi simboli di stato
- [.IDPNL_PROPERTIES_PAGERADIO]: nuova pagina impostazioni
- [.IDPNL_PROPERTIES_PAGEERROR]: aggiunta nuova impostazione per i bip che segnalano la portata
- [.IDPNL_PROPERTIES_PAGESCRIPT]: nuova pagina impostazioni
- [.IDPNL_HOTSPOT]: nuova pagina modalitÖ hotspot
- [.IDPNL_MOUSEACTIONS] e
.
  [.IDPNL_EXEOPTIONS]: aggiunte informazioni su come spostare il programma standalone con il tasto uno del mouse
- [.IDPNL_LIMITATIONS]: rimosse informazioni relative alla sostituzione della libreria dell'elemento XCenter

.. ----------------------------------------
.3 Versione 1.03
.. ----------------------------------------
.an IDPNL_REVISION_103
.
_*Nuovo:*_
.ul
- [=TITLE] puï ora gestire pió di quattro profili di connessione
.at fc=red
  i profili di connessione di [=TITLE] non sono per questo pió compatibili con quelli del vecchio
  programma *WifiState*, che faceva parte di alcuni pacchetti driver per LAN Wireless
.at
- [=TITLE] esegue la configurazione DHCP solo se l'interfaccia TCP/IP non ha lo stesso indirizzo
  IP dell'ultima configurazione DHCP conclusa positivamente
- la versione standalone di [=TITLE] puï ora essere visualizzata [.IDPNL_EXEOPTIONS ingrandita]
- il testo di suggerimento ä stato riscritto ed ora comprende anche il System Service
  Identifier (SSID) del partner WLAN come pure la velocitÖ di trasferimento
- la gestione richieste DCHP ä stata riscritta: non vengono effettuare richieste DHCP se
  l'ultimo indirizzo richiesto ä ancora configurato per l'interfaccia TCP/IP

_*Corretto:*_
.ul
- gli [.IDPNL_INSTALL_WIDGET script di installazione]
  instwgt.cmd e instexe.cmd caricano le funzioni REXXUTIL correttamente

_*Aiuto in linea:*_
.ul compact
- [.IDPNL_PROFILE]: modificato secondo la nuova gestione dei profili di connessione
- [.IDPNL_STATUS]: aggiunto simbolo di stato per [=TITLE] giÖ attivo
- [.IDPNL_INSTALL_WIDGET]: Aggiunta nota relativa alla configurazione del TCP/IP usando [=TITLE]
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: aggiunta nota sulla configurazione condizionale del DHCP
- [.IDPNL_EXEOPTIONS]: aggiunta nota sulla nuova visualizzazione ingrandita di [=TITLE]
- [.IDPNL_HOTSPOT]: aggiunte informazioni sul rilevamento delle LAN Wireless pubbliche

.. ----------------------------------------
.3 Versione 1.02
.. ----------------------------------------
.an IDPNL_REVISION_102
.
Prima versione pubblica


.. ################
.include trademarks.ita
.. ################

.. =============================================================================
.2 Ringraziamenti
.. =============================================================================
.an IDPNL_CREDITS
.
[=TOPICS]
.su V30

.. ----------------------------------------
.3 Ringraziamenti in genere
.. ----------------------------------------
.an IDPNL_CREDITS_GENERAL
.
I miei ringraziamenti a:
.ul
- Jouni Malinen [mailto:jkmaline@cc.hut.fi] per aver creato il
.sl
  - [http://hostap.epitest.fi WPA Supplicant]
.el
- Jonas Buys per aver testato a fondo [=TITLE]
- Robert Lalla che mi ha aiutato a correggere lo schema di calcolo della
  potenza del segnale in percentuale nel Driver Interface Module (DIM) di GenMac
- Hermann Ulrichskîtter per aver testato il Driver Interface Module di GenMac
  e per averne corretto un difetto, come pure per i suggerimenti forniti per
  ampliare l'aiuto in linea
- Thorolf Godawa per aver testato il Driver Interface Module di GenMac e per
  i difetti segnalati

.. ----------------------------------------
.3 Ringraziamenti ai traduttori
.. ----------------------------------------
.an IDPNL_CREDITS_TRANSLATORS
.
Le seguenti persone hanno supportato [=TITLE] traducendone le risorse
nella loro lingua:

.pl tsize=15 break=none
- *Lingua*
= *Traduttore*
- Tedesco
= Christian Langanke [mailto:cla@clanganke.de]
- Svedese
= Bjîrn Sîderstrîm [mailto:bjorso@bjorso.com]
.. - Francese
.. = Guillaume Gay [mailto:guillaume.gay@bigfoot.com]
- Italiano
= Gabriele Gamba [mailto:ggamba@tiscali.it]
- Dutch
= Jan van der Heide [mailto:j.van.der.heide@hccnet.nl]

.. =============================================================================
.2 Appendice: Script di esempio
.. =============================================================================
.an IDPNL_APPENDIXSCRIPT
.
[=TOPICS]
.su V30

.. ----------------------------------------
.3 Esempio di script CMD
.. ----------------------------------------
.an IDPNL_APPENDIXSCRIPT_CMD
.fo off
.textinclude xwlancmd.cmd
.fo on


.. ----------------------------------------
.3 Esempio di script REXX
.. ----------------------------------------
.an IDPNL_APPENDIXSCRIPT_REXX
.fo off
.textinclude xwlanrx.cmd
.fo on

.. =============================================================================
.2 Appendice: personalizzare i simboli di stato
.. =============================================================================
.an IDPNL_APPENDIXOWNBITMAPS
.in __dragdrop
.
Eventuali simboli di stato personalizzati vanno [.IDPNL_CHANGEBITMAPS passati]
a [=TITLE] sotto forma di file bitmap, che devono essere riuniti in una cartella
e rispettare un preciso schema di nomi.

Non ä necessario che in questa cartella ci sia un file bitmap per ciascuno dei simboli
di stato possibili: i simboli corrispondenti ai file mancanti semplicemente non
vengono modificati.

I file nella cartella devono comprendere bitmap 16x16 e/o 20x20 pixel; la bitmap utilizzata
dipende per la visualizzazione del simbolo dipende da
.ul compact
- la/le bitmap presente/i nel file e
- la [.IDPNL_PROPERTIES_PAGEDISPLAY dimensione impostata] (16x16 o 20x20 pixel)

Se il file bitmap scelto dall'utente per un dato simbolo non contiene una bitmap della
giusta dimensione, verrÖ scalata una delle immagini presenti.  Dato che questa operazione
ä effettuata direttamente dal Presentation Manager, il risultato potrebbe non essere
ottimale.  E' perciï preferibile fornire direttamente la bitmap della dimensione desiderata.

Inoltre, i file bitmap per poter essere caricati devono i nomi seguenti:
.
(per comoditÖ, sono mostrati di seguito i simboli standard):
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

