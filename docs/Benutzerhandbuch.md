# Benutzerhandbuch

## 1. Einleitung

Dieses Handbuch beschreibt die Bedienung des Programms „Farbiges Zahlenraster“. Das Programm
füllt eine Tabelle mit 10 × 10 Feldern mit Zufallszahlen, färbt die Felder nach der Größe der
Zahl und wertet die Zahlen aus.

## 2. Systemvoraussetzungen

- Windows 10 oder 11
- Keine Installation nötig: die Datei `Project1.exe` kann direkt gestartet werden.

## 3. Programmstart

1. `Project1.exe` per Doppelklick starten.
2. Das Fenster „Farbiges Zahlenraster“ öffnet sich in der Bildschirmmitte. Die Tabelle ist
   leer, in der Auswertung steht überall „-“.

*(Screenshot des Hauptfensters einfügen: `docs/bilder/hauptfenster.png`)*

## 4. Aufbau des Hauptfensters

| Nr. | Element | Beschreibung |
|-----|---------|--------------|
| 1 | Tabelle | 10 × 10 Felder, oben und links grau nummeriert (1–10) |
| 2 | **Neue Zahlen** | füllt die Tabelle mit neuen Zufallszahlen |
| 3 | **Tabelle leeren** | leert alle Felder |
| 4 | Auswertung (rechts) | größte und kleinste Zahl, Durchschnitt, rote und grüne Zellen, gerade Zahlen |
| 5 | „Gewählte Zahl: …“ | Zahl des angeklickten Feldes |
| 6 | Legende | Bedeutung der Farben |
| 7 | **Schließen** | beendet das Programm |

## 5. Funktionen

### 5.1 Neue Zahlen erzeugen

Auf **Neue Zahlen** klicken. In jedem Feld steht danach eine Zahl von 1 bis 100. Die Felder
sind gefärbt:

| Farbe | Zahlen |
|-------|--------|
| grün  | 1 bis 29 |
| gelb  | 30 bis 69 |
| rot   | 70 bis 100 |
| blau  | ein zufällig gewähltes Feld (wechselt bei jedem Klick) |

Gleichzeitig wird rechts die Auswertung aktualisiert. Das blaue Feld wird bei „Rote Zellen“
bzw. „Grüne Zellen“ nach seiner Zahl mitgezählt.

### 5.2 Zahl anzeigen

Ein Feld mit der Maus anklicken oder mit den Pfeiltasten wählen. Das gewählte Feld bekommt
einen schwarzen Rahmen, unter der Tabelle steht z. B. „Gewählte Zahl: 42 (Spalte 3, Zeile 5)“.
Ist die Tabelle leer, erscheint der Hinweis, zuerst neue Zahlen zu erzeugen.

### 5.3 Tabelle leeren

Auf **Tabelle leeren** klicken. Alle Felder werden leer und weiß, die Auswertung zeigt „-“.

## 6. Fehlermeldungen

Im normalen Betrieb erscheinen keine Fehlermeldungen. Sollte trotzdem ein unerwarteter
Fehler auftreten, zeigt Windows ein Meldungsfenster mit der Fehlerbeschreibung an.

## 7. Programm beenden

Auf **Schließen** unten rechts klicken, das Kreuz **×** oben rechts verwenden oder **Alt+F4**
drücken.
