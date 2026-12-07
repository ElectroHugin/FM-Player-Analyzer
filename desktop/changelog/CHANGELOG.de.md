# Änderungen

<!-- German translation of CHANGELOG.md, shown in the app ("What's new").
     Only the newest versions are translated; older ones show in English. -->

## Unreleased

## 2.3.3 – 2026-12-07

- FM27 Best XI: Spieler behalten ihre Seite zwischen den beiden Aufstellungen (links bleibt links, rechts bleibt rechts); nur Flügelspieler auf der Linie des offensiven Mittelfelds dürfen tauschen. Wählbar als Streng, Ausgewogen (Standard) oder Frei, oder je Linie, unter Einstellungen → Kader und Analyse → Automatische Aufstellung. Plätze, die du per Rechtsklick setzt, sind nicht eingeschränkt.
- Sind zwei Aufstellungen fast gleich (bis 2 DWRS für das ganze Team, einstellbar), gewinnt die mit mehr Spielern auf ihren angestammten Positionen.
- Behoben: Der DWRS-Spielraum für kürzere Wege wurde höchstens als 1 gespeichert; Werte bis 20 bleiben jetzt erhalten. Die Vorschau der Positionsvertrautheit in den Einstellungen wird nicht mehr abgeschnitten.
- Behoben: Manche FM27-Spielstände ließen sich nicht importieren („the save layout … differs from the known builds“). Während einer Karriere neu erzeugte Spieler konnten die Unique ID anderer Spieler verdecken.

## 2.3.2 – 2026-12-06

- Neue Sprachen der Oberfläche: Vereinfachtes Chinesisch (简体中文, von der Community beigesteuert), Französisch, Italienisch, Spanisch und Russisch. Auswahl im Menü Sprache. Französisch, Italienisch, Spanisch und Russisch wurden mit einem KI-Werkzeug übersetzt und noch nicht von Muttersprachlern geprüft; Korrekturen gern als Translation-Issue.
- Noch nicht übersetzte Texte erscheinen auf Englisch.
- Die App in weitere Sprachen zu übersetzen ist jetzt viel einfacher: siehe TRANSLATING.md oder ein Translation-Issue öffnen.
- Spielbegriffe (Attribute, Positionen, Fußstärke, Persönlichkeiten, Einsatzzeit und mehr) folgen jetzt den offiziellen Texten der jeweiligen Sprachversion des Spiels.
- FM27-Rollennamen und -Kürzel folgen der Sprache der Oberfläche, so wie in dieser Sprachversion des Spiels (z. B. „Inverser Außenstürmer“, „IAS“). Deine Taktiken und Einstellungen bleiben, wie sie sind.
- Spielerwerte folgen der Sprache der Oberfläche ebenso: Attribute, Persönlichkeit, Fußstärke, starker Fuß und Positionen (z. B. „Erfolgshungrig“, „Sehr stark“, „V (Z)“).
- Geldbeträge lassen sich in Pfund, US-Dollar, Euro, Schweizer Franken, chinesischen Yuan oder russischen Rubel anzeigen (Sprache → Währung), umgerechnet mit den Wechselkursen des Spiels. Standardmäßig passt die Währung zur Sprache der Oberfläche. Gespeicherte Werte bleiben, wie sie sind.
- Für FM27 bietet der Import jetzt zuerst den Spielstand an. HTML/CSV-Exporte funktionieren weiter wie bisher.
- HTML/CSV-Exporte werden in jeder unterstützten Spielsprache gelesen (Englisch, Deutsch, Französisch, Italienisch, Vereinfachtes Chinesisch, Russisch, Spanisch). Die Sprache wird an den Spaltenköpfen erkannt; sie lässt sich auch unter Einstellungen → Import festlegen.
- Optionale Update-Prüfung, standardmäßig aus: Die App fragt einmal, ob sie beim Start nach neuen Versionen suchen darf. Sie fragt GitHub nur nach der neuesten Version und sendet keine Daten über dich oder deine Spielstände.
- Eine neue Version erscheint als Hinweis mit ihren Änderungen und einem Download-Knopf, der die Release-Seite öffnet. Nichts wird automatisch installiert; eine Version lässt sich überspringen.
- Einstellungen → Spielstände → Updates: Prüfung ein- oder ausschalten, Testversionen einbeziehen oder jetzt prüfen.
- Nach einem Update zeigt die App einmal die Neuerungen, in der Sprache der Oberfläche. „Nicht mehr anzeigen“ schaltet das ab (auch unter Einstellungen → Spielstände → Updates); Hilfe → Neuerungen zeigt sie jederzeit. Auch der Update-Hinweis zeigt die Änderungen der neuen Version in der Sprache der Oberfläche.
- FM27 Best XI: Ein Spieler kann in einer der beiden Aufstellungen auf einem Platz außerhalb seiner Positionen aushelfen, damit Plätze nicht mehr leer bleiben, nur weil niemand beide Positionen hat. Die Rolle erscheint schraffiert, wenn sein Wert dort verringert ist.
- FM27 Best XI nutzt aus dem Spielstand die Vertrautheit jedes Spielers mit jeder Position (1–20, die farbigen Punkte im Spiel). Ab 8 zählt er auf einem Platz voll, weil Tests mit der FM27-Spiel-Engine ab dort keinen Abzug zeigen; von 7 bis 5 sinkt sein Wert etwas, unter 5 spielt er dort nicht. Einstellbar unter Einstellungen → Kader und Analyse. Exporte ohne diese Werte behalten den Faktor 0,80.
- Verborgene Attribute (Konstanz, Wichtige Spiele, Druck, Professionalität, Temperament, Verletzungsanfälligkeit, Unsportlichkeit, Vielseitigkeit) lassen sich auf Wunsch aus einem FM27-Spielstand lesen: Einstellungen → Import, standardmäßig aus. DWRS-Bewertungsprofile können sie dann gewichten; ihr Gewicht bleibt 0, bis du es änderst. Spieler ohne diese Werte werden wie bisher bewertet.
- Spieler werden auch für Rollen bewertet, die ihnen nicht zugewiesen sind, wenn die Aufstellung sie braucht.
- FM27 Best XI: Spieler des B-Teams lassen sich jetzt wie in der Startelf per Rechtsklick verschieben.
- Der DWRS-Spielraum für kürzere Wege zwischen den beiden Aufstellungen geht jetzt bis 20 (bisher 1).
- Kombinierte Ansicht: Ein Platz, der mit und ohne Ball frei ist, erscheint als ein Kasten, und freie Plätze zeichnen keine Verbindungslinien mehr.
- FM27-Bewertungsprofil „DWRS FM27 · harvestgreen22“ nutzt die neuen Messungen von harvestgreen22: Attributwerte 1 bis 20 (bisher bis 18), Spiele gegen alle 19 Premier-League-Teams mit ihren echten Taktiken. Schnelligkeit und Antritt zählen weiter am meisten; Einsatzfreude zählt weniger, Grundfitness und Flanken zählen nicht mehr, Entscheidungen jetzt schon.
- Spielstände mit diesem Profil wechseln auf die neuen Daten und rechnen einmal neu. Bearbeitete Profile behalten deine Änderungen; „Original wiederherstellen“ liefert die neuen Daten.
