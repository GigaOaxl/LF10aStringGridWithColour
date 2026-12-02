# Pflichtenheft

> Punkte mit **(offen)** sind noch nicht mit der Lehrkraft bzw. im Team geklärt.
> Bitte nicht raten, sondern nachfragen und dann hier eintragen.

## 1. Ausgangssituation

Im Unterricht (Lernfeld 10a) wurde zuerst die Demo „StringGrid“ nachgebaut
(Projekt [LF10aStringGrid](https://github.com/GigaOaxl/LF10aStringGrid)). Am 02.12.2026 kam
die Fortsetzung als schriftliche Aufgabe: „Ein farbiges Zahlenraster mit TStringGrid und
Zufallszahlen“.

## 2. Zielsetzung

Geübt werden: Zufallszahlen (`Randomize`, `Random`), zweidimensionale Arrays, verschachtelte
Schleifen, Suche nach Maximum/Minimum, Summe und Durchschnitt, Zählen mit Bedingung sowie das
eigene Zeichnen von Zellen im Ereignis `OnDrawCell` des `TStringGrid`.

## 3. Funktionale Anforderungen

### 3.1 Pflichtaufgaben

| Nr.  | Anforderung (Aufgabe) | Umsetzung | Status |
|------|-----------------------|-----------|--------|
| F01  | Ein StringGrid mit 10 × 10 Zellen. | `zahlenTabelle`, 10 × 10 Zellen plus graue Kopfzeile/-spalte mit 1–10 | umgesetzt, Test in der IDE offen |
| F02  | Zufallszahlen zwischen 1 und 100. | `Random(100) + 1`, `Randomize()` beim Start | umgesetzt, Test in der IDE offen |
| F03  | Grüne, gelbe und rote Zellen: 1–29 grün, 30–69 gelb, 70–100 rot. | `farbeFuerZahl()` + `zahlenTabelleDrawCell` | umgesetzt, Test in der IDE offen |
| F04  | Button zum Erzeugen neuer Zahlen. | `neueZahlenButton` „Neue Zahlen“ | umgesetzt, Test in der IDE offen |
| F05  | Button zum Leeren des StringGrid. | `leerenButton` „Tabelle leeren“ | umgesetzt, Test in der IDE offen |
| F06  | Anzeige einer Zahl durch Mausklick. | `gewaehlteZahlLabel` unter der Tabelle, Ereignis `OnSelectCell` | umgesetzt, Test in der IDE offen |
| F07  | Ermittlung der größten Zahl. | `auswerten().groesste`, `groessteZahlLabel` | umgesetzt, Test in der IDE offen |
| F08  | Ermittlung der kleinsten Zahl. | `auswerten().kleinste`, `kleinsteZahlLabel` | umgesetzt, Test in der IDE offen |

### 3.2 Zusatzaufgaben

| Nr.  | Anforderung (Aufgabe) | Umsetzung | Status |
|------|-----------------------|-----------|--------|
| Z01  | Berechnung des Durchschnitts. | `auswerten().durchschnitt`, `durchschnittLabel` (2 Nachkommastellen) | umgesetzt, Test in der IDE offen |
| Z02  | Zählen aller roten Zellen. | `auswerten().anzahlRot`, `roteZellenLabel` | umgesetzt, Test in der IDE offen |
| Z03  | Zählen aller grünen Zellen. | `auswerten().anzahlGruen`, `grueneZellenLabel` | umgesetzt, Test in der IDE offen |
| Z04  | Anzeige der Anzahl aller geraden Zahlen. | `auswerten().anzahlGerade`, `geradeZahlenLabel` | umgesetzt, Test in der IDE offen |
| Z05  | Eine zufällige Zelle soll blau markiert werden. | bei jedem „Neue Zahlen“ neu ausgewählt | umgesetzt, Test in der IDE offen |

### 3.3 Festlegungen des Teams

Die Aufgabe lässt einige Punkte offen. Bis zur Klärung mit der Lehrkraft gilt:

| Nr.  | Festlegung |
|------|------------|
| E01  | Die Auswertung (F07, F08, Z01–Z04) wird nach „Neue Zahlen“ automatisch angezeigt, es gibt dafür keine eigenen Buttons. |
| E02  | Die blaue Zelle zählt bei „rote/grüne Zellen“ nach ihrer **Zahl** mit (Beispiel: blaue Zelle mit 85 zählt als rot). Die blaue Farbe ist nur eine Markierung. |
| E03  | Das Programm startet mit leerer Tabelle; erst „Neue Zahlen“ füllt sie. |
| E04  | Die gewählte Zelle wird mit einem schwarzen Rahmen gekennzeichnet, damit die Farbe sichtbar bleibt. |

## 4. Nichtfunktionale Anforderungen

| Nr.  | Anforderung |
|------|-------------|
| NF01 | Lauffähig unter Windows 10/11, 32-Bit-Anwendung. |
| NF02 | Oberfläche und Meldungen auf Deutsch. |
| NF03 | Sprechende Komponentennamen (`neueZahlenButton` statt `Button1`). |
| NF04 | Bedienfehler führen nicht zum Absturz (z. B. Klick in die leere Tabelle). |
| NF05 | Quelltext ist auf Deutsch kommentiert. |

## 5. Abgrenzung (nicht Bestandteil)

- Die Zellen können nicht von Hand bearbeitet werden.
- Keine Datenspeicherung, keine Dateien, keine Datenbank.
- Keine Installation – die `.exe` wird direkt gestartet.

## 6. Abnahmekriterien

- Alle Pflichtaufgaben sind umgesetzt und getestet.
- Das Projekt lässt sich aus dem Repository ohne Fehler in C++Builder erzeugen.
- Dokumentation ist vollständig.
- Abgabetermin: **(offen)**
