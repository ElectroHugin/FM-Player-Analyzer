# Modifiche

<!-- Italian translation of CHANGELOG.md, shown in the app ("What's new").
     Only the newest versions are translated; older ones show in English. -->

## Unreleased

## 2.3.3 – 2026-12-07

- Migliore XI FM27: i giocatori mantengono la loro fascia tra le due formazioni (la sinistra resta a sinistra, la destra a destra); solo le ali sulla linea della trequarti possono scambiarsi. Si sceglie Rigido, Bilanciato (predefinito) o Libero, oppure linea per linea, in Impostazioni → Rosa e analisi → Formazione automatica. I posti fissati con il clic destro non sono limitati.
- Quando due formazioni sono quasi uguali (fino a 2 DWRS per l'intera squadra, regolabile), vince quella con più giocatori nelle loro posizioni naturali.
- Corretto: la tolleranza DWRS per percorsi più brevi veniva salvata al massimo come 1; ora i valori fino a 20 restano. L'anteprima della familiarità con la posizione nelle impostazioni non è più tagliata.
- Corretto: alcuni salvataggi di FM27 non si potevano importare («the save layout … differs from the known builds»). I giocatori creati durante una carriera potevano nascondere l'Unique ID di altri giocatori.

## 2.3.2 – 2026-12-06

- Nuove lingue dell'interfaccia: cinese semplificato (简体中文, contributo della community), francese, italiano, spagnolo e russo. Si scelgono nel menu Lingua. Francese, italiano, spagnolo e russo sono stati tradotti con uno strumento di IA e non sono ancora stati revisionati da madrelingua; le correzioni sono benvenute come segnalazione Translation.
- I testi non ancora tradotti appaiono in inglese.
- Tradurre l'app in altre lingue ora è molto più semplice: vedi TRANSLATING.md o apri una segnalazione Translation.
- I termini di gioco (attributi, posizioni, piede, personalità, minutaggio e altro) seguono ora i testi ufficiali di ciascuna versione linguistica del gioco.
- Nomi e sigle dei ruoli FM27 seguono la lingua dell'interfaccia, come nella relativa versione linguistica del gioco. Le tue tattiche e impostazioni restano invariate.
- Allo stesso modo i valori dei giocatori seguono la lingua dell'interfaccia: attributi, personalità, piede debole, piede preferito e posizioni.
- Gli importi si possono mostrare in sterline, dollari USA, euro, franchi svizzeri, yuan cinesi o rubli russi (Lingua → Valuta), convertiti con i tassi di cambio del gioco. Per impostazione predefinita la valuta corrisponde alla lingua dell'interfaccia. I valori salvati restano invariati.
- Per FM27 l'importazione propone ora prima il salvataggio. Le esportazioni HTML/CSV funzionano come prima.
- Le esportazioni HTML/CSV vengono lette in ogni lingua di gioco supportata (inglese, tedesco, francese, italiano, cinese semplificato, russo, spagnolo). La lingua viene riconosciuta dalle intestazioni delle colonne; si può anche impostare in Impostazioni → Importazione.
- Controllo aggiornamenti facoltativo, disattivato per impostazione predefinita: l'app chiede una volta se può cercare nuove versioni all'avvio. Chiede a GitHub solo l'ultima versione e non invia dati su di te o sui tuoi salvataggi.
- Una nuova versione appare come avviso con le sue modifiche e un pulsante di download che apre la pagina della versione. Nulla viene installato automaticamente; una versione si può saltare.
- Impostazioni → Salvataggi → Aggiornamenti: attiva o disattiva il controllo, includi le versioni di prova o controlla ora.
- Dopo un aggiornamento l'app mostra una volta le novità, nella lingua dell'interfaccia. «Non mostrare più» lo disattiva (anche in Impostazioni → Salvataggi → Aggiornamenti); Aiuto → Novità le mostra in qualsiasi momento. Anche l'avviso di aggiornamento mostra le modifiche della nuova versione nella lingua dell'interfaccia.
- Migliore XI FM27: un giocatore può adattarsi in un posto fuori dalle sue posizioni in una delle due formazioni, così i posti non restano più vuoti solo perché nessuno ha entrambe le posizioni. Il ruolo appare tratteggiato quando lì il suo valore è ridotto.
- Il Migliore XI FM27 usa dal salvataggio la familiarità di ogni giocatore con ogni posizione (1–20, i punti colorati nel gioco). Da 8 in su conta per intero in un posto, perché i test del motore partita di FM27 non mostrano penalità da lì; da 7 a 5 il suo valore scende un po', sotto 5 non gioca lì. Regolabile in Impostazioni → Rosa e analisi. Le esportazioni senza questi valori mantengono il fattore 0,80.
- Gli attributi nascosti (Continuità, Partite importanti, Pressione, Professionalità, Temperamento, Propensione agli infortuni, Fallosità, Versatilità) si possono leggere da un salvataggio FM27 su richiesta: Impostazioni → Importazione, disattivo per impostazione predefinita. I profili di valutazione DWRS possono poi pesarli; il loro peso resta 0 finché non lo cambi. I giocatori senza questi valori vengono valutati come prima.
- I giocatori vengono valutati anche per ruoli non assegnati quando la formazione ne ha bisogno.
- Migliore XI FM27: anche i giocatori della squadra B si spostano con il clic destro, come i titolari.
- La tolleranza DWRS per percorsi più brevi tra i due schieramenti ora arriva fino a 20 (prima 1).
- Vista combinata: un posto libero sia in possesso sia non in possesso appare in un unico riquadro, e i posti liberi non disegnano più linee di collegamento.
- Il profilo di valutazione FM27 «DWRS FM27 · harvestgreen22» usa le nuove misurazioni di harvestgreen22: livelli di attributo da 1 a 20 (prima fino a 18), partite contro tutte le 19 squadre di Premier League con le loro tattiche reali. Velocità e Accelerazione contano ancora di più; Impegno conta meno, Integrità fisica e Cross non contano più, Decisioni ora sì.
- I salvataggi con questo profilo passano ai nuovi dati e vengono ricalcolati una volta. I profili modificati mantengono le tue modifiche; «Ripristina originale» fornisce i nuovi dati.
