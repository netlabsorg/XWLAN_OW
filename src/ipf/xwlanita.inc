.. ***************************** Module Header *******************************
..
.. Module Name: xwlanita.inc
..
.. Wireless LAN Monitor help source include file
.. Requires HyperText/2 package to compile
..
.. Copyright (c) WLan Project 2003
..
.. $Id: xwlanita.inc,v 1.20 2008-01-13 00:39:57 cla Exp $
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

Per l'utilizzo della
[.IDPNL_CONFIGURE_SECURITY criptazione WPA- e WPA2]
con il [http://hostap.epitest.fi WPA Supplicant],
che ä parte del pacchetto [=TITLE], si applicano i prerequisiti seguenti:
.ul
- GenMac [=__WPA_GENMAC_MINVERSION_LIT__]
- Libreria runtime [=__WPA_REQUIRED_LIBC_VERSION__]
  del compilatore GCC Innotek [=__WPA_REQUIRED_LIBC_GCCVER__]
.
  Questa libreria ä preinstallata sui sistemi eComStation
  [=__WPA_REQUIRED_LIBC_ECSINST__] o superiori.
  Per sistemi OS/2 o versioni precedenti di eComStation, installare la
  [http://download.innotek.de/gccos2/runtime/libc-0.5.1.exe libreria runtime]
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
 Identificatori validi sono: eng deu sve ita nld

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
.. ### TODO (remove this comment line after translation)
- a double-click with mouse button one on the widget
  - with no keys pressed will execute the action defined
    on the [.IDPNL_PROPERTIES_PAGEMOUSE] page of the
    [.IDPNL_PROPERTIES properties notebook].
  - with the Alt key pressed will launch the
    [.IDPNL_PROPERTIES properties notebook].
  - with the Shift key pressed will launch the
    [.IDPNL_PROFILE profile dialog]
  - with the Ctrl key pressed will launch the
    [.IDPNL_HOTSPOT_SCAN scan dialog]. This dialog is
    not available for GenPrism style drivers.
............. previous translated section starts
............. (remove this paragraph after translation)
..- un doppio clic del tasto uno del mouse sull'elemento XCenter
..  esegue l'azione definita alla pagina [.IDPNL_PROPERTIES_PAGEMOUSE]
..  del [.IDPNL_PROPERTIES blocco appunti impostazioni].
............. previous translated section ends
- spostando il puntatore del mouse sull'elemento XCenter viene
  visualizato un testo informativo comprensivo dello stato corrente
  dell'elemento e del dispostivo LAN Wireless selezionato.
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
.4 [=IDT_IDDLG_PROPERTIES_PAGETCPIP]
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
.. ### TODO (remove this comment line after translation)
- [=IDT_IDCHB_GATEWAYNAME]
= select this option to have the TCP/IP address of the Wireless LAN router
  being added to the %ETC%\hosts file, when the connection is established.
- [=IDT_IDTXT_GATEWAYNAME]
= enter the name that is used to add the TCP/IP address of the Wireless
  LAN router to the %ETC%\hosts file
- [=IDT_IDCHB_SETLLAADDRESS]
= select this option to set an LLA Address (169.254/16) for the TCP/IP
  interface of the wireless network interface, when a Wireless LAN connection
  is disconnected from.

.. ----------------------------------------
.4 [=IDT_IDDLG_PROPERTIES_PAGEWPASUPP]
.. ----------------------------------------
.an IDPNL_PROPERTIES_PAGEWPASUPP
.res 104
.
.. ### TODO (remove this comment line after translation)
This page of the [=TITLE] properties notebook
determines the properties for the WPA Supplicant.
.pl [=PARMLIST_PARMS]
- [=IDT_IDCHB_WPASHOW]
= select this option to let [=TITLE] launch 
  or turn a currently hidden WPA Supplicant visible 
- [=IDT_IDTXT_WPADEBLEVEL]
= select the debug output level of the WPA Supplicant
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
Questa pagina del blocco appunti impostazioni di [=TITLE]
controlla le funzionalitÖ di scripting dell'elemento XCenter/della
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
Questa pagina del blocco appunti impostazioni di [=TITLE]
controlla le azioni mouse dell'elemento XCenter:
.pl [=PARMLIST_PARMS]
- [=IDT_IDTXT_MB1DBLCLICK]
= selezionare l'azione da eseguire quando si clicca due volte
  con il tasto uno del mouse sull'elemento XCenter:
.. -----------------
.pl [=PARMLIST_PARMS]
- [=IDT_IDSTR_MB1DBL_NEXTPRFSCAN]
= l'elemento
.ul compact
  - se vi ä una connessione attiva passa al successivo profilo di connessione, oppure,
  - se non ä possibile stabilire un collegamento utilizzando il profilo di connessione
    corrente, attiva la [.IDPNL_CONFIGURE_PROFILESCAN ricerca connessioni]
.el
- [=IDT_IDSTR_MB1DBL_NEXTPRF]
= passa al profilo di connessione successivo
- [=IDT_IDSTR_MB1DBL_ENABLERADIO]
= abilita o disabilita la radio
- [=IDT_IDSTR_MB1DBL_DISABLETCPIP]
= disabilita o abilita l'interfaccia TCP/IP
...
..  Quest'opzione utile se si vuole passare dall'interfaccia di rete wireless
..  a quella via cavo.
.el
.. -----------------

.at fc=red
[=NOTE]
.ul compact
- se la radio ä disabilitata, non ä possibile cambiare profilo di connessione
  o attivare la ricerca connessione usando il mouse. Si avrÖ invece un bip di
  errore.
.at fc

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
.. ### TODO (remove this comment line after translation)
.. Please see your previous translation below
This dialog allows you to maintain the available profiles.

Press one of the pushbuttons in order to perform the respective action:
.pl compact break=none tsize=15
.
- *[=IDT_IDPBS_SELECTPROFILE]*
= activate the selected profile.
  If the selected profile is currently active, this pushbutton is disabled.
.
- *[=IDT_IDPBS_CREATEPROFILE]*
= create a new profile
.
- *[=IDT_IDPBS_COPYPROFILE]*
= create a new profile from the selected one
.
- *[=IDT_IDPBS_EDITPROFILE]*
= edit the selected profile
.
- *[=IDT_IDPBS_DELETEPROFILE]*
= delete the selected profile.
  If the selected profile is currently active, this pushbutton is disabled.
.
- *[=IDT_IDPBS_IMPORTPROFILE]*
= import a profile previously exported with *[=IDT_IDPBS_EXPORTPROFILE]*
.
- *[=IDT_IDPBS_EXPORTPROFILE]*
= export the selected profile

.. ### TODO (your previous translation - please remove)
.. Questa finestra permette di creare o importare un nuovo profilo di connessione
.. oppure di selezionare un profilo esistente per modificarlo, cancellarlo o esportarlo.
.. 
.. Per creare un nuovo profilo, premere il bottone *[=IDT_IDPBS_CREATEPROFILE]*.
.. 
.. Per copiare un profilo esistente, selezionarlo e premere il bottone
.. *[=IDT_IDPBS_COPYPROFILE]*.
.. 
.. Per modificare un profilo esistente, selezionarlo e premere il bottone
.. *[=IDT_IDPBS_EDITPROFILE]* oppure cliccarvi sopra due volte.
.. 
.. Per cancellare un profilo esistente, selezionare lo slot e premere il bottone
.. *[=IDT_IDPBS_DELETEPROFILE]*.
.. Non ä possibile cancellare il profilo di connessione correntemente attivo.
.. 
.. Per esportare un profilo esistente, selezionarlo e premere il bottone *[=IDT_IDPBS_EXPORTPROFILE]*.
.. 
.. Per importare un profilo, selezionare uno slot profilo vuoto e premere il bottone
.. *[=IDT_IDPBS_IMPORTPROFILE]* che permetterÖ di selezionare il file contenente il profilo precedentemente
.. esportato. Nel caso non vi fossero slot profilo liberi, bisognerÖ cancellare uno dei profili di
.. connessione esistenti.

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
  evitare che qualcuno possa abusare del vostro sistema ed acccedere ai vostri dati.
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
- [=IDT_IDRBT_CONFIGNONE]
= selezionando questa opzione, [=TITLE] non configura l'interfaccia
  TCP/IP del proprio dispositivo LAN Wireless.
- [=IDT_IDRBT_CONFIGDHCP]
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
- [=IDT_IDRBT_CONFIGMANUALLY]
= selezionare questa opzione per configurare manualmente indirizzo e maschera di
  rete dell'interfaccia TCP/IP del dispositivo LAN Wireless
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
- [=IDT_IDRBT_CONFIGNONE]
- [=IDT_IDRBT_CONFIGDHCP]
- [=IDT_IDRBT_CONFIGMANUALLY]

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
propria rete locale, che a sua volta dispone di una connessione ad internet.
.at fc=red
E' diffusa la convinzione, assolutamente sbagliata, che un sistema su cui non sono conservati
dati importanti non abbia bisogno di essere protetto: in realtÖ, qualunque sistema non
protetto connesso ad internet puï essere utilizzato da sconosciuti per azioni illegali, lasciando
come unica traccia visibile l'indirizzo TCP/IP del vostro computer! Inoltre, se l'accesso internet
non ä attraverso una connessione con contratto "flat", se altri usassero a vostra insaputa
la vostra connessione internet la spesa ricadrebbe sulla vostra bolletta.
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
  dello scriptxwlan.cmd.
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
instadamento assunto per  192.168.1.1/255.255.255.0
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
- anche se il client DHCP OS/2 ed eComstation permette la configurazione via DHCP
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
TCPIP agli altri sistemi che fanno parte di quella stessa sottorete
TCP/IP (come ad es. il router, configurato come _192.168.1_.1).

Se due o pió interfacce di rete sono configurate per la stessa sottorete,
o meglio, per la fascia di indirizzi delimitata da quella sottorete,
queste interfacce sono tra loro in conflitto. In un caso del genere, lo stack
TP/IP decide autonomamente quale interfaccia utilizzare per la sottorete.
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
con conseguente rischio di perditÖ di connettivitÖ, ä necessario commutare in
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

[=TITLE] ä in grado di sovraintendere in una certa misura tutto questo
meccanismo. Se si desidera sfruttare questa funzionalitÖ, segusuire le istruzioni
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
    - *[=IDT_IDRBT_CONFIGDHCP]* oppure
    - *[=IDT_IDRBT_CONFIGMANUALLY]*
    per l'interfaccia TCP/IP del dispositivo LAN Wireless. Nel caso della
    configurazione manuale, non dimenticarsi di indicare come indirizzo del
    gateway di default l'indirizzo
    TCP/IP del dispositivo router che all'interno della rete fornisce
    connettivitÖ internet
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

.... ----------------------------------------
...3 Versioni non rilasciate
.... ----------------------------------------
...an IDPNL_REVISION_UNRELEASED
...
.. ----------------------------------------
.3 Version 3.10
.. ----------------------------------------
.an IDPNL_REVISION_310
.
.. ### TODO (remove this comment line after translation)
_*New:*_
.ul
- added code to set a LLA compliant address (169.254/16) for the TCP/IP
  interface of the wireless network interface, when a Wireless LAN
  connection is disconnected from. This prevents from problems when 
  using the network protocol *NetBIOS over TCP/IP*. This feature can be
  turned off on the [.IDPNL_PROPERTIES_PAGETCPIP] properties page.
- added new [.IDPNL_MOUSEACTIONS], holding one or more shift keys
  while double-clicking the widget with mouse button one launches certain
  dialogs or performs certain actions
- added new properties page [.IDPNL_PROPERTIES_PAGEWPASUPP] and a corresponding
  submenu *[=IDT_IDMEN_WPASUPP]*, allowing to make the WPA Supplicant visible
  and to determine the debug output level of it.
- Priority for WPA Supplicant is raised to "Foreground Server", so that the
  peridodic WPA key exchange works in most cases even while CPU-intensive
  applications are active.
  The item *[=IDT_IDMEN_WPASUPP_RECFG]* in the *[=IDT_IDMEN_WPASUPP]* menu
  allows to reconnect to the WPA Supplicant, in case that the key exchange
  still has broken down.
- added item *[=IDT_IDMEN_IPCFG_PING]* to menu *[=IDT_IDMEN_IPCFG]*
- added [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP properties]
  *[=IDT_IDCHB_GATEWAYNAME]* and *[=IDT_IDTXT_GATEWAYNAME]*
  to allow addition of the Wireless LAN router to the %ETC%\hosts file,
  so that it can always be reached unter the same name.
- renamed and reworked dialog [.IDPNL_PROFILE], now a connection prfile
  can be selected from within this dialog.
- extended the [.IDPNL_HOTSPOT_SCAN Scan-Dialog] so that it can be 
  closed with the Escape key

_*Fixed:*_
.ul
- fixed an error in the GenMac Driver Interface Module, sometimes reporting more
  than 100% signal strength 
- fixed an error in the WPA Supplicant that would delay the 
  connection to an accesspoint, when using certain GenMac drivers
- fixed error preventing to connect to an access point with the GenPrism driver,
  when using no encryption
- the DHCP client deamon is now stopped when radio is turned
  off and the TCP/IP interface of the Wireless LAN device was
  configured by DHCP. This allows proper [.IDPNL_CONFIGURE_SWITCH].
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY WEP keys] entered in hexadecimal format
  may now also begin with *0X* (upercase x character)
- the [=TITLE] will not abort anymore if the property [=IDT_IDTXT_WPAPSK]
  specfied on the [.IDPNL_PROFILEPROPERTIES_PAGESECURITY] page
  for *[=IDT_IDSTR_WEPMODE_WPA_PSK]* or *[=IDT_IDSTR_WEPMODE_WPA2_PSK]*
  is longer than 43 characters (maximum allowed are 63 characters)
- reworked DHCP handling, preventing from issuing DHCP requests twice
- fixed error preventing to connect to an access point without encryption using
  the GenPrism driver interface under certain circumstances

_*Online Help:*_
.ul compact
- [.IDPNL_MOUSEACTIONS]: added information on new mouse actions
- [.IDPNL_PROPERTIES_PAGETCPIP]: added information about new properties
  *[=IDT_IDCHB_GATEWAYNAME]* and *[=IDT_IDTXT_GATEWAYNAME]*
- [.IDPNL_PROPERTIES_PAGEWPASUPP]: added new properties page
- [.IDPNL_PROFILE]: reworked panel and added information on new
  pushbutton *[=IDT_IDPBS_SELECTPROFILE]*

.. ----------------------------------------
.3 Version 3.00
.. ----------------------------------------
.an IDPNL_REVISION_300
.
_*New:*_
.ul
- WPA- and WPA2 encryption is now supported for [.IDPNL_PREREQUISITES GenMac]
  compatible Wireless LAN devices
- the TCP/IP interface of the WLAN device is now unconfigured on startup
  when radio is being disabled automatically on startup and the TCP/IP
  interface is configured at that point of time
- when the TCP/IP interface of the Wireless LAN device is determined
  [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manually], within the dialog for
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP more TCP/IP options] the size
  of the MTU can be configured, especially for DSL connections
- new [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP property] *[=IDT_IDCHB_TRIGGERWAN]* was added
- new value *[=IDT_IDSTR_CONFLRESOLVE_AUTO]* was added for the
  [.IDPNL_PROPERTIES_PAGETCPIP TCP/IP property] *[=IDT_IDTXT_CONFLRESOLVE]*.
  This was required for [.IDPNL_CONFIGURE_SWITCH]

_*Fixed:*_
.ul
- the TCP/IP interface of the WLAN device is now properly resumed for static
  configuration when radio is reenabled
- the [.IDPNL_CONFIGURE_SCRIPT script call on connect event]
  is now called after the TCP/IP interface is available
- the calculation scheme of signal strength in percent
  in the GenMac Driver Interface Module (DIM) has been corrected
- when TCP/IP address range conflicts occurr during a
  [.IDPNL_CONFIGURE_HYBRID switch from a wireless to a cabled connection to the same network or vice versa],
  the existing routes for the TCP/IP interface to be deconfigured
  will now be deleted and afterwards be reconfigured for the
  remaining TCP/IP interface.

_*Online Help:*_
.ul compact
- [.IDPNL_MAIN]: added note on WPA supplicant
- [.IDPNL_PREREQUISITES]: added information requirements for WPA encryption
- [.IDPNL_PROFILEPROPERTIES_PAGESECURITY]: added information on WPA encryption
- [.IDPNL_PROPERTIES_PAGETCPIP]: added information about new property *[=IDT_IDCHB_TRIGGERWAN]*
- [.IDPNL_PROPERTIES_PAGETCPIP]: added information about property *[=IDT_IDTXT_CONFLRESOLVE]*
- [.IDPNL_CONFIGURE_SECURITY]: added information on WPA encryption
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: added information on cofiguration of MTU
- [.IDPNL_CONFIGURE_SCRIPT]: corrected information on execution of scripts
- [.IDPNL_CONFIGURE_SWITCH]: changed recommendation for to set property *[=IDT_IDTXT_CONFLRESOLVE]*
  from *[=IDT_IDSTR_CONFLRESOLVE_KEEPOTHER]* to *[=IDT_IDSTR_CONFLRESOLVE_AUTO]*
- [.IDPNL_LIMITATIONS]: reworked
- [.IDPNL_CREDITS_GENERAL]: added several credits

.. ----------------------------------------
.3 Version 2.14
.. ----------------------------------------
.an IDPNL_REVISION_214
.
_*New:*_
.ul
- added [.IDPNL_CREDITS_TRANSLATORS language support] for swedish
- the [.IDPNL_HOTSPOT_SCAN hotspot scan dialog] now can be sized and stores
  position and size.
- the new property *[=IDT_IDCHB_RADIOSTOP]* on the properties page
  [.IDPNL_PROPERTIES_PAGERADIO] deactivates the radio automatically,
  if the connection gets lost or cannot be obtained on program startup
- added *setlang.cmd* to the [.IDPNL_INSTALL_WIDGET installation package],
  allowing to [.IDPNL_INSTALL_NLS determine the language used]

_*Online Help:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGERADIO]: added new property *[=IDT_IDCHB_RADIOSTOP]*

.. ----------------------------------------
.3 Version 2.13
.. ----------------------------------------
.an IDPNL_REVISION_213
.
_*New:*_
.ul
- modified [.IDPNL_PROPERTIES_PAGERADIO] properties page:
  the property for (de)activating radio on program startup
  is now selectable by a combobox instead of radio buttons.
- implemented new [.IDPNL_PROPERTIES_PAGERADIO]
  property *[=IDT_IDCHB_RADIOSHUTDOWN]*
- added support for MPTS configuration hack of installation
  program of Injoy Firewall

_*Fixed:*_
.ul
- implemented missing code to store property
  *[=IDT_IDCHB_BEEPRANGE]* of the [.IDPNL_PROPERTIES_PAGEERROR]
  page of the [=TITLE] properties notebook
- fixed error in GenMac module preventing from using a WLAN driver
  if it was not the first and only one
- fixed error in the [.IDPNL_HOTSPOT_SCAN hotspot scan dialog] preventing from
  activating a public hostspot without a corresponding connection profile

.. ----------------------------------------
.3 Version 2.12
.. ----------------------------------------
.an IDPNL_REVISION_212
.
_*Fixed:*_
.ul
- fixed error which sporadically prevented the program from
  querying the TCP/IP interface and lead to the status
  *[=IDT_IDSTR_STATUS_IPDISABLED]*
- added code to reconfigue the TP/IP interface with DHCP when
  radio is turned on again and no default route is set any longer
  for the given interface.
.
.
  This likely happens if the option *[=IDT_IDCHB_EXECSETUP]*
  is selected on the [.IDPNL_PROPERTIES_PAGETCPIP] properties
  page, and the radio was turned off before and therefore a
  DISCONNECT event took place. The LAN configuration script
  then is called and normally deletes the default route.

.... ----------------------------------------
.3 Version 2.11
.. ----------------------------------------
.an IDPNL_REVISION_211
.
_*New:*_
.ul
- reinvented [.IDPNL_PROPERTIES_PAGETCPIP] properties page
  with new properties

_*Fixed:*_
.ul
- fixed an error of V2.10
.ul compact
  - lead to overwrite existing profiles when copying or
    renaming connection profiles
  - prevented connection scan from starting

_*Online Help:*_
.ul compact
- new help panels:
  - [.IDPNL_CONFIG]
    - [.IDPNL_CONFIG_CONFIGURE]
    - [.IDPNL_CONFIGURE_PROFILESCAN]
    - [.IDPNL_CONFIGURE_HYBRID]
    - [.IDPNL_CONFIGURE_SWITCH]
- [.IDPNL_PROPERTIES_PAGETCPIP]: readded help panel for properties page

.. ----------------------------------------
.3 Version 2.10
.. ----------------------------------------
.an IDPNL_REVISION_210
.
_*New:*_
.ul
- new [.IDPNL_PROPERTIES_PAGEMOUSE action] *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  added for mouse double-click
- removed code to import connection profiles of an old format, previously exported
  by [=TITLE] V1.02.
- added additional stream format for storage of connection profiles
  that can be extended by more profile properties in the future, while such
  a stored stream profile remains downwards compatible.
.
  The previous format will still be supported for the next versions and profiles will
  additionally be stored in that format as well, so that older versions
  can still read profiles stored by this or newer versions.
- Modification of TCP/IP configuration so that with static configuration of the TCP/IP
  interface an existing default route is not deleted when within the dialog
  [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP] no default gateway address is specified.
- extended the [.IDPNL_PROPERTIES_PAGESCRIPT] properties page by the pushbuttons
.ul compact
  - [=IDT_IDPBS_OPEN] - opens the script directory
  - [=IDT_IDPBS_EDITSCRIPT] - loads the scriptfile into the System Editor.
  - [=IDT_IDPBS_VIEWLOG] - loads the logfile into the System Editor.
.el
- implemented second profile page for
  [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2 connection properties]

_*Fixed:*_
.ul
- when deactivating a connection profile with manual TCP/IP configuration the
  TCP/IP interface will be unconfigured before e.g. another profile gets activated
- added code to properly call the [.IDPNL_PROPERTIES_PAGESCRIPT script] for the
  CONNECT event when radio is reenabled
- fixed error, which sometimes left the [.FN_VAR_SSID SSID variable] empty, when the
  [.IDPNL_PROPERTIES_PAGESCRIPT script] was called on the [.FN_VAR_EVENT CONNECT event].
- fixed the following errors when on the [.IDPNL_PROPERTIES_PAGESCRIPT script properties page]
  a new directory is selected via the *[=IDT_IDPBS_BROWSE]* pushbutton:
.ul compact
  - the page gets updated correctly
  - the [=TITLE] does not turn into the status [.IDPNL_STATUS "no WLAN card inserted"]
- fixed error in GenMac Driver Interface Module preventing from connection to adhoc networks
- fixed error in GenPrism Driver Interface Module preventing from setting up a connection
  using the driver *IBM miniPCI Prism V2.5 Wireless Card*
- fixed errors in [.IDPNL_HOTSPOT_SCAN Scan dialog]
.ul compact
  - public access points/hotspots could not be selected
  - networks with matching connection profiles could not be selected properly
  - on refresh of a list with multiple items the selection jumped to first entry
  - under certain circumstances the current profile would be reset to
    *[=IDT_IDSTR_HOTSPOT_PRFNAME]* when the dialog was cancelled
.el
- fixed error in [.IDPNL_CONFIGURE_SCRIPT_ASYNC asynchronous call] of the [=TITLE] script,
  leading to loss of log data.
  From now on only one call to the script is being executed at a time.
  All following calls each wait in a separate thread for the end of the
  currently executing call. Currently the order or processing for
  the calls waiting in the background is not guaranteed.
- modified mnemonics in context menu to avoid conflicts

_*Online Help:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEMOUSE]: added information on new action *[=IDT_IDSTR_MB1DBL_DISABLETCPIP]*
  for mouse double-click
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: added information on not deleting default gateway
- [.IDPNL_PROPERTIES_PAGESCRIPT]: added information about added pushbuttons
- [.IDPNL_PROFILEPROPERTIES_PAGECONNECTION2]: added information about new profile property page
- [.IDPNL_CONFIGURE_SCRIPT_ASYNC]: adapted to new behaviour when calling the script asynchrously

.. ----------------------------------------
.3 Version 2.02
.. ----------------------------------------
.an IDPNL_REVISION_202
.
_*New:*_
.ul
- extended installation programms *instwgt.cmd* and *instexe.cmd*, so that
  TCP/IP binding information is checked that may have been previously stored
- extended [.IDPNL_HOTSPOT_SCAN scan dialog]
.ul compact
  - column *Protected*
    - changed title to *Access type*
    - changed items from *0* or *1* to *private* and *public*
  - added column for *Matching Profiles*
  - if a network is selected, which matches an existing connection profile
    with its SSID and access type, this profile is activated.
    If more than one matching connection profile
    exists, a dialog comes up to select the profile to use
- for GenMac driver readded item *[=IDT_IDMEN_HOTSPOT_CONNECT]* to menu *[=IDT_IDMEN_HOTSPOT]*

_*Fixed:*_
.ul
- fixed trap in [.IDPNL_HOTSPOT_SCAN scan dialog]

_*Online Help:*_
.ul compact
- [.IDPNL_HOTSPOT_SCAN]: added information about changes to the scan dialog
- [.IDPNL_HOTSPOT]: added information about readded menu item *[=IDT_IDMEN_HOTSPOT_CONNECT]*
- [.IDPNL_HOTSPOT]: added information about menu item *[=IDT_IDMEN_HOTSPOT_BROWSER]* added in V2.01

.. ----------------------------------------
.3 Version 2.01
.. ----------------------------------------
.an IDPNL_REVISION_201
.
_*New:*_
.ul
- added item *[=IDT_IDMEN_HOTSPOT_LAUNCHBROWSER]* to menu *[=IDT_IDMEN_HOTSPOT]*
- modified the [.IDPNL_HOTSPOT_SCAN scan dialog] to display
  all SSIDs of the network connected to with a tag

_*Fixed:*_
.ul
- corrected error handling in GenMac Driver Interface Module, so that
  Intel cards can be used
- fixed error in main module and DIM modules, preventing from configuring
  the TCP/IP interface

_*Online Help:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGESCRIPT]: added link to [.IDPNL_CONFIGURE_SCRIPT_FILES]
- [.IDPNL_HOTSPOT_SCAN]: added information about changes to the scan dialog

.. ----------------------------------------
.3 Version 2.00
.. ----------------------------------------
.an IDPNL_REVISION_200
.
_*New:*_
.ul
- Implementation of the driver access with the new Driver Interface
  Modules (DIM), with integration of the GenMac driver of Willibald Meyer.
- on disconnect the route to the default gateways is deleted
- configuration of the TCP/IP interface per driver is not longer required

_*Fixed:*_
.ul
- adapted size of text fields in welcome dialog
- when starting the profile selection dialog, the profile being currently
  active is being preselected
- the hotspot menu is disabled when radio is deactivated
- when selecting the menu item *[=IDT_IDMEN_SCANCONNECTION]* after the hotspot mode was
  activated with *[=IDT_IDMEN_HOTSPOT_CONNECT]*, the [=TITLE] fell into an endless loop
  using 100% CPU, if no connection profile was activated for the
  [.IDPNL_CONFIGURE_PROFILESCAN connection scan]. This has been fixed.

_*Online Help:*_
.ul compact
- TCP/IP: added comments on automatic TCP/IP interface selection

.. ----------------------------------------
.3 Version 1.20
.. ----------------------------------------
.an IDPNL_REVISION_120
.
_*New:*_
.ul
- basic skin support
  - added a [.IDPNL_PROPERTIES_PAGEDISPLAY2 display] properties page, which shows
    the currently used status symbols and allows loading a new set of bitmaps
  - added Drag&Drop support to [.IDPNL_CHANGEBITMAPS replace the status symbols] with user provided ones. For that
    a folder containing the bitmap files can be dropped onto the window of the [=TITLE]
- extensions to status symbol handling
  - when a user provided bitmap file for a  status symbol does not contain a bitmap in the
    [.IDPNL_PROPERTIES_PAGEDISPLAY configured size] (16x16 or 20x20 pixel), the existing
    bitmap will be scaled to the configured size.
  - the status symbols now can be rotated by determining the rotation on the
    first [.IDPNL_PROPERTIES_PAGEDISPLAY display] properties page.
- TCP/IP configuration
  - modified handling for TCP/IP interfaces configured via DHCP. When radio is disabled
    or the Wireless LAN device is unplugged, the TCP/IP interface is only disabled instead
    of being unconfigured. This avoids unnecessary and lengthy reconfiguation of the TCP/IP
    interface via DHCP when radio is enabled or the Wireless LAN device is plugged again.
- added pushbutton *[=IDT_IDPBS_BROWSE]* to [.IDPNL_PROPERTIES_PAGESCRIPT Script]
  properties page for selection of a script directory
- now on first start of a new version of the standalone executable the welcome dialog is launched.
  Before, this was only done on the very first start of the program on a given system.
- the [.IDPNL_INSTALL_WIDGET installation script] *instexe.cmd*
  for the standalone executable now creates a subfolder within the
  WPS folder of the [=TITLE], containing a shadow of the supplied status symol
  set *Smiley*. An additional help icon refers to the online help for to
  configure the status symbols with Drag&Drop.

_*Fixed:*_
.ul
- the modified size of the [.IDPNL_STATUS status symbols] was not correctly read
  on restart
- implemented a workaround for a possible trap in Script-Engine, caused by a
  damaged environment variable C1, being modified by either the Scitech Display Doctor,
  Scitech Snap driver or any other installed GRADD module in the original CONFIG.SYS
  environment (it is not yet clear which driver is guilty). This could only
  happen when more than the default GRADD module was installed, like e.g. an
  additional WarpOverlay.
.
  In the CONFIG.SYS multiple GRADD module names in the value of the C1 variable are still
  separated by commas, but in the running system they are separated by invalid (!) zero bytes.
  This had an unexpected impact on the code manipulating the einvironment variables for the
  script engine.

_*Online Help:*_
.ul compact
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: added rotation of the status symbols
- [.IDPNL_PROPERTIES_PAGEDISPLAY2]: new help panel on new properties page
- [.IDPNL_CHANGEBITMAPS]: new panel on Drag&Drop feature
- [.IDPNL_CHANGEBITMAPS_DIALOG]: help panel for new dialog
- [.IDPNL_PROPERTIES_PAGESCRIPT]: added note for pushbutton *[=IDT_IDPBS_BROWSE]*

.. ----------------------------------------
.3 Version 1.12
.. ----------------------------------------
.an IDPNL_REVISION_112
.
_*New:*_
.ul
- for [.IDPNL_PROFILEPROPERTIES_PAGETCPIP manual TCP/IP configuration]
  within a connection profile [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP more TCP/IP options]
  can be set to configure the default gateway and Domain Name service
- the [.IDPNL_STATUS status symbols] is now
  - displayed in the size of the mini icons/system icons of 16x16 or 20x20 pixels,
    according to the screen resolution (96dpi or 120 dpi), this can also be
    [.IDPNL_PROPERTIES_PAGEDISPLAY overridden] by the user.
  - (vertically centered also within the XCenter widget
- on first start of the standalone executable a welcome dialog is launched, and
  the program window blinks until it is clicked with the mouse. This eases spotting
  the small program window for beginners.

_*Online Help:*_
.ul compact
- [.IDPNL_PROFILEPROPERTIES_CONFIGMORETCPIP]: new configuration dialog
- [.IDPNL_PROPERTIES_PAGEDISPLAY]: new properties page

.. ----------------------------------------
.3 Version 1.11
.. ----------------------------------------
.an IDPNL_REVISION_111
.
_*New:*_
.ul
- IP address range conflicts are now also dectected,
  when any other interfaces is configured to a TCP/IP address
  of the same range of the interface of the Wireless LAN device
.
  (before range was checked only at that point of time when
  TCP/IP interface of the Wireless LAN device got configured)

_*Fixed:*_
.ul
- The configuration via DHCP did not work if another TCP/IP interface was previously
  configured with a *dhcpstrt* command. In such cases the TCP/IP interface of the
  Wireless LAN device remained deactivated.


.. ----------------------------------------
.3 Version 1.10
.. ----------------------------------------
.an IDPNL_REVISION_110
.
_*New:*_
.ul
- added [.IDPNL_HOTSPOT hotspot mode] and a feature to create a
  [.IDPNL_HOTSPOT_NEWPROFILE new profile] from a connection to a hotspot
- added feature to un- or reconfigure the TCP/IP interface
- added feature to call a script on disconnect and connect events
- added TCP/IP address range conflict detection for cases, where the TCP/IP
  interface of the Wireless LAN device is to be configured for the same
  address range like one of the other TCP/IP interfaces in the system
- added new property settings:
.ul compact
  - new page for [.IDPNL_PROPERTIES_PAGERADIO] settings
  - new page for [.IDPNL_PROPERTIES_PAGESCRIPT] settings
  - new property *[=IDT_IDCHB_BEEPRANGE]* on page [.IDPNL_PROPERTIES_PAGEERROR]
- added new [.IDPNL_STATUS status codes]
.ul compact
  -
.bi wlan-ipdisabled.bmp
  TCP/IP interface disabled
  -
.bi wlan-script.bmp
  script executing
- added new menu items
.ul compact
  - [=IDT_IDMEN_HOTSPOT]
  - [=IDT_IDMEN_IPCFG]
  - [=IDT_IDMEN_SELECTDEVICE]
- connection profiles can now be [.IDPNL_PROFILE copied]
- [=TITLE] now appends the default extension ***.wlp* to the names of the files,
  to which connection profiles are [.IDPNL_PROFILE exported], if no filename extension
  has been specified. In order to store to a file without a filename extension, specify
  a dot at the end of the filename.
- adds Wireless LAN driver title to tooltip text if no card is detected

_*Fixed:*_
.ul
- in order to replace the XCenter Widget DLL it is now sufficient to
  close all XCenter instances. Before, it was required to restart the Workplace Shell.
- encryption data is now being sent to the Wireless LAN driver only if it reported to support
  encryption. If it was sent anyway before, this would
  leave the [=TITLE] in an indefinite state
- switching between Wireless LAN drivers will now properly work
- fixed undo error on the properties page [.IDPNL_PROPERTIES_PAGEDEVSELECT]
- when configuring the TCP/IP interface of the Wireless LAN device, the ARP cache
  will now be flushed
- the [.IDPNL_PROFILE connection profile selection dialog] does not anymore allow
  deletion of the currently active connection profile
- tooltip text will not longer be modified if mouse pointer is not over widget
- handling of DHCP configuration and release of DHCP lease reworked and optimized
- storage of properties data redesigned, preventing incompatibilities between future
  versions
- [=TITLE] will now also load status strings in other language than english
- reworked notificaton beeps on events when getting in range or out of range

_*Online Help:*_
.ul compact
- [.IDPNL_STATUS]: added information on new status symbols
- [.IDPNL_PROPERTIES_PAGERADIO]: new property page
- [.IDPNL_PROPERTIES_PAGEERROR]: added new property for range beeps
- [.IDPNL_PROPERTIES_PAGESCRIPT]: new property page
- [.IDPNL_HOTSPOT]: new page on hotspot mode
- [.IDPNL_MOUSEACTIONS] and
.
  [.IDPNL_EXEOPTIONS]: added information on moving the standalone program with mouse button one
- [.IDPNL_LIMITATIONS]: removed information concerning problems when replacing
  the XCenter Widget DLL

.. ----------------------------------------
.3 Version 1.03
.. ----------------------------------------
.an IDPNL_REVISION_103
.
_*New:*_
.ul
- the [=TITLE] now can handle more than four connection profiles.
.at fc=red
  Connection profiles read and stored with the [=TITLE] therefore are not anylonger
  downwards compatible to those of the older application *WifiState*,
  being part of some Wireless LAN driver packages.
.at
- the [=TITLE] executes DHCP configuration only if the TCP/IP interface does
  not have the same IP address as after the last successful DHCP configuration.
- the standalone version of the [=TITLE] can now be displayed [.IDPNL_EXEOPTIONS in larger size]
- the tooltip text has been reworked and now also includes the System Service
  Identifier (SSID) of the WLAN partner as well as the transfer rate
- the DCHP request handling has been reworked, so that no DHCP request is being put
  if the last requested address is still configured for the TCP/IP interface

_*Fixed:*_
.ul
- the [.IDPNL_INSTALL_WIDGET installation scripts]
  instwgt.cmd and instexe.cmd load the REXXUTIL functions properly

_*Online Help:*_
.ul compact
- [.IDPNL_PROFILE]: modified to reflect the new handling of connection profiles
- [.IDPNL_STATUS]: added status symbol for the [=TITLE] being already active
- [.IDPNL_INSTALL_WIDGET]: Added note on TCP/IP configuration using the [=TITLE]
- [.IDPNL_PROFILEPROPERTIES_PAGETCPIP]: Added note on the new conditional DHCP configuration
- [.IDPNL_EXEOPTIONS]: Added note about new feature to display the [=TITLE] in larger size
- [.IDPNL_HOTSPOT]: Added information on detection of public Wireless LANs

.. ----------------------------------------
.3 Version 1.02
.. ----------------------------------------
.an IDPNL_REVISION_102
.
First public release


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

I file nella cartella devono comprendere bitmap 16x16 e/o 20x20 pixe; la bitmap utilizzata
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

