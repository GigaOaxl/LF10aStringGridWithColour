# Technische Dokumentation

## 1. Entwicklungsumgebung

| Punkt          | Wert |
|----------------|------|
| IDE            | Embarcadero C++Builder 12 Community Edition |
| Framework      | VCL (Visual Component Library) |
| Sprache        | C++ (Clang-basierter Compiler bcc32c) |
| Zielplattform  | Windows 32 Bit |
| Versionsverwaltung | Git / GitHub |

## 2. Projektaufbau

```
LF10aStringGridWithColour/
├── Project1.cbproj   Projektdatei (C++Builder)
├── Project1.cpp      Hauptprogramm (WinMain)
├── Unit1.cpp         Ereignishandler des Hauptformulars
├── Unit1.h           Klassendeklaration des Hauptformulars
├── Unit1.dfm         Formularbeschreibung (Komponenten, Eigenschaften, Ereignisse)
├── Auswertung.cpp    Farben und Auswertung der Zahlen (ohne Formular)
├── Auswertung.h      Konstanten, TZahlenFarbe, TAuswertungDto und TZahlenraster
├── docs/             Dokumentation
└── README.md
```

Quelltexte (`.cpp`, `.h`) sind wie bei C++Builder üblich als UTF-8 mit BOM und CRLF gespeichert.
Texte mit Umlauten stehen im Code als `L"..."` (Unicode-Literal). Die `.exe` wird statisch
gelinkt (`UsePackages = false`, `DynamicRTL = false`) und läuft daher auch auf Rechnern ohne
C++Builder.

## 3. Units und Klassen

### 3.1 Hauptformular `THauptFormular` (`Unit1`)

Abgeleitet von `TForm`. Die Komponenten (Abschnitt 4) sind `__published`-Member.

**Private Daten**

| Member | Zweck |
|--------|-------|
| `TZahlenraster raster` | Zahlen und blaue Zelle, siehe 3.2 |

**Private Methoden**

| Methode | Zweck |
|---------|-------|
| `tabelleLeeren()` | Leert Raster (`raster.leeren()`) und Tabelle, Labels auf „-“ |
| `zahlenAnzeigen()` | Überträgt die Zahlen des Rasters in `Cells` |
| `auswertungAnzeigen()` | Schreibt größte/kleinste Zahl, Durchschnitt und Zähler in die Labels (oder „-“) |
| `auswahlAnzeigen(int spalte, int zeile)` | Schreibt die Zahl der gewählten Zelle in `gewaehlteZahlLabel` |

Der Konstruktor setzt `ColCount`/`RowCount` auf `tabellenGroesse + 1`, beschriftet Kopfzeile
und Kopfspalte mit 1–10, ruft `Randomize()` auf und leert die Tabelle.

### 3.2 Unit `Auswertung` (ohne Formular)

| Element | Beschreibung |
|---------|--------------|
| `const int tabellenGroesse = 10` | Anzahl der Spalten/Zeilen ohne Kopfzeile/-spalte |
| `kleinsteZufallszahl = 1`, `groessteZufallszahl = 100` | Bereich der Zufallszahlen |
| `enum class TZahlenFarbe` | `Keine`, `Gruen`, `Gelb`, `Rot` |
| `class TZahlenraster` | hält Zahlen und blaue Zelle privat, Spalte/Zeile ab 0 (im Grid ab 1) |
| `fuellen(zufall)`, `leeren()` | Raster mit Zufallszahlen füllen bzw. zurücksetzen |
| `istGefuellt()`, `zahlAn(spalte, zeile)`, `istBlau(spalte, zeile)` | Zustand abfragen |
| `static farbeFuerZahl(zahl)` | 1–29 → grün, 30–69 → gelb, 70–100 → rot, sonst keine |
| `struct TAuswertungDto` | größte, kleinste, Durchschnitt, Anzahl rot, grün, gerade |
| `auswerten()` | füllt das DTO mit den folgenden privaten Methoden |
| `groessteZahl()` | Start mit `zahlen[0][0]`, jede größere Zahl übernehmen |
| `kleinsteZahl()` | wie oben mit `<` |
| `durchschnitt()` | Summe / 100 (Umwandlung nach `double` vor der Division) |
| `anzahlMitFarbe(farbe)` | zählt Zahlen mit `farbeFuerZahl(zahl) == farbe` |
| `anzahlGerade()` | zählt Zahlen mit `zahl % 2 == 0` |

Die Unit braucht keine VCL und lässt sich deshalb auch ohne C++Builder testen, z. B. unter
Linux mit `g++` und einem kleinen Testprogramm (geprüft am 02.12.2026: Farbgrenzen 0/1/29/30/
69/70/100/101, Tabelle 1–100 → max 100, min 1, Durchschnitt 50,5, 29 grün, 31 rot, 50 gerade).

### 3.3 Färben der Zellen (`OnDrawCell`)

`DefaultDrawing` bleibt `true`: Das StringGrid zeichnet jede Zelle zuerst selbst und ruft dann
`zahlenTabelleDrawCell` auf. Für Zellen mit Zahl (nicht Kopfzeile/-spalte, Tabelle gefüllt) wird
dort darübergemalt:

1. Farbe bestimmen: blaue Zelle → `clBlue`, sonst nach `farbeFuerZahl()` `clLime` / `clYellow` /
   `clRed`. Auf Blau und Rot ist die Schrift weiß, sonst schwarz.
2. `Canvas->FillRect(Rect)` füllt den Hintergrund.
3. `Canvas->TextRect(...)` schreibt die Zahl zentriert.
4. Ist die Zelle gewählt (`State.Contains(gdSelected)`), zeichnet `FrameRect` einen schwarzen
   Rahmen.

Nach „Neue Zahlen“ und „Tabelle leeren“ ruft das Programm `zahlenTabelle->Invalidate()` auf,
damit alle Zellen neu gezeichnet werden.

## 4. Komponenten

Namenskonvention: ausgeschriebener deutscher Name, der Typ steht am Ende (`...Button`, `...Label`).

| Name | Typ | Wichtige Eigenschaften | Zweck |
|------|-----|------------------------|-------|
| `hauptFormular` | `TForm` | `Caption = "Farbiges Zahlenraster"`, `Position = poScreenCenter` | Hauptfenster |
| `zahlenTabelle` | `TStringGrid` | `ColCount = 11`, `RowCount = 11`, `FixedCols = 1`, `FixedRows = 1`, `DefaultColWidth = 40`, `DefaultRowHeight = 30`, `ScrollBars = ssNone` | Tabelle 10 × 10 |
| `neueZahlenButton` | `TButton` | `Caption = "Neue Zahlen"` | Zufallszahlen erzeugen |
| `leerenButton` | `TButton` | `Caption = "Tabelle leeren"` | Tabelle leeren |
| `gewaehlteZahlLabel` | `TLabel` | `Caption = "Gewählte Zahl: -"` | Zahl der gewählten Zelle |
| `legendeLabel` | `TLabel` | Text mit den Farbbereichen | Legende |
| `auswertungLabel` | `TLabel` | `Caption = "Auswertung"`, fett | Überschrift |
| `groessteZahlLabel` | `TLabel` | `Caption = "Größte Zahl: -"` | größte Zahl |
| `kleinsteZahlLabel` | `TLabel` | `Caption = "Kleinste Zahl: -"` | kleinste Zahl |
| `durchschnittLabel` | `TLabel` | `Caption = "Durchschnitt: -"` | Durchschnitt |
| `roteZellenLabel` | `TLabel` | `Caption = "Rote Zellen: -"` | Anzahl rot |
| `grueneZellenLabel` | `TLabel` | `Caption = "Grüne Zellen: -"` | Anzahl grün |
| `geradeZahlenLabel` | `TLabel` | `Caption = "Gerade Zahlen: -"` | Anzahl gerade |
| `schliessenButton` | `TBitBtn` | `Kind = bkClose`, `Caption = "&Schließen"` | Programm beenden |

## 5. Ereignisse

| Komponente | Ereignis | Handler | Ablauf |
|------------|----------|---------|--------|
| `neueZahlenButton` | `OnClick` | `neueZahlenButtonClick` | `raster.fuellen()` (100 Zufallszahlen und blaue Zelle), `zahlenAnzeigen()`, `Invalidate()`, `auswertungAnzeigen()` |
| `leerenButton` | `OnClick` | `leerenButtonClick` | `tabelleLeeren()` |
| `zahlenTabelle` | `OnSelectCell` | `zahlenTabelleSelectCell` | `auswahlAnzeigen(ACol, ARow)` |
| `zahlenTabelle` | `OnDrawCell` | `zahlenTabelleDrawCell` | Zelle färben, siehe 3.3 |
| `schliessenButton` | – | – | `Kind = bkClose` schließt das Formular von selbst, kein Handler nötig |

## 6. Fehlerbehandlung

Es gibt keine Texteingaben, daher keine Umwandlungsfehler. Ein Klick in die leere Tabelle
liest kein Array, sondern zeigt einen Hinweis (`raster.istGefuellt()` wird geprüft). Die Auswertung
wird nur bei gefüllter Tabelle berechnet. Die Schleifen laufen nur über die Zellen 1–10, die
Kopfzeile/-spalte wird nicht ausgewertet. Unerwartete Ausnahmen fängt `Project1.cpp` ab und
zeigt sie mit `Application->ShowException` an.

## 7. Tests

| Nr. | Testfall | Eingabe | Erwartetes Ergebnis | Ergebnis |
|-----|----------|---------|---------------------|----------|
| T01 | Programmstart | – | Fenster „Farbiges Zahlenraster“, Tabelle leer, Kopfzeile/-spalte 1–10, Auswertung „-“ | |
| T02 | Neue Zahlen | Klick „Neue Zahlen“ | alle 100 Zellen mit Zahlen 1–100 gefüllt | |
| T03 | Farben | nach T02 | 1–29 grün, 30–69 gelb, 70–100 rot (Stichproben an Grenzwerten, z. B. 29/30, 69/70) | |
| T04 | Blaue Zelle | nach T02 | genau eine Zelle blau mit weißer Schrift | |
| T05 | Neue Zahlen erneut | noch einmal klicken | andere Zahlen, blaue Zelle meist an anderer Stelle | |
| T06 | Neustart | Programm zweimal starten, je „Neue Zahlen“ | unterschiedliche Zahlen (`Randomize`) | |
| T07 | Größte / kleinste Zahl | nach T02 | Werte stimmen mit der Tabelle überein | |
| T08 | Durchschnitt | nach T02 | Wert zwischen 1 und 100, 2 Nachkommastellen mit Komma | |
| T09 | Rote / grüne Zellen | nach T02 | stimmt mit Abzählen überein (blaue Zelle nach ihrer Zahl mitzählen) | |
| T10 | Gerade Zahlen | nach T02 | stimmt mit Abzählen überein | |
| T11 | Zahl per Klick | Klick auf Spalte 3 / Zeile 5 | „Gewählte Zahl: … (Spalte 3, Zeile 5)“, Zelle schwarz umrandet | |
| T12 | Pfeiltasten | Pfeiltasten | Anzeige und Rahmen folgen der Auswahl | |
| T13 | Klick in leere Tabelle | Start, dann Zelle anklicken | Hinweis „zuerst neue Zahlen erzeugen“, kein Absturz | |
| T14 | Tabelle leeren | Klick „Tabelle leeren“ | alle Zellen leer und weiß, Auswertung „-“ | |
| T15 | Programm beenden | Klick „Schließen“ | Programm wird beendet | |

Die Funktionen der Unit `Auswertung` (T03, T07–T10) sind bereits mit `g++` geprüft
(02.12.2026); in der IDE steht der Test noch aus.
