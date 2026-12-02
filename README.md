# LF10aStringGridWithColour

Windows-Desktopanwendung im Rahmen der Ausbildung zum Fachinformatiker für
Anwendungsentwicklung (Lernfeld 10a), erstellt mit Embarcadero C++Builder (VCL).
Fortsetzung von [LF10aStringGrid](https://github.com/GigaOaxl/LF10aStringGrid).

## Projektbeschreibung

„Farbiges Zahlenraster“: Ein `TStringGrid` mit 10 × 10 Zellen wird per Knopfdruck mit
Zufallszahlen von 1 bis 100 gefüllt. Jede Zelle bekommt je nach Zahl eine Farbe
(1–29 grün, 30–69 gelb, 70–100 rot), eine zufällige Zelle wird blau markiert. Rechts daneben
stehen größte und kleinste Zahl, Durchschnitt, Anzahl roter und grüner Zellen und die Anzahl
der geraden Zahlen. Ein Klick auf eine Zelle zeigt ihre Zahl an. Die genauen Anforderungen
stehen im [Pflichtenheft](docs/Pflichtenheft.md).

> Stand: alle Pflicht- und Zusatzaufgaben sind umgesetzt, die Auswertung (Unit `Auswertung`)
> ist mit `g++` geprüft. Offen: Test in C++Builder (siehe Testfälle in der
> technischen Dokumentation).

## Voraussetzungen

- Windows 10 oder 11
- Embarcadero **C++Builder 12 Community Edition** (oder höher)
- Git (z. B. Git for Windows oder GitHub Desktop)

## Build-Anleitung in C++Builder

1. Repository klonen:
   ```
   git clone https://github.com/GigaOaxl/LF10aStringGridWithColour.git
   ```
2. C++Builder starten und über **Datei → Projekt öffnen…** die Datei `Project1.cbproj`
   im Projektordner öffnen.
3. In der **Projektverwaltung** als Zielplattform **Windows 32 Bit** auswählen.
4. Konfiguration **Debug** (zum Entwickeln) oder **Release** (zur Abgabe) wählen.
5. **Projekt → Erzeugen** (Umschalt+F9) bzw. mit **F9** starten.
6. Die fertige `Project1.exe` liegt danach in `Win32\Debug\` bzw. `Win32\Release\`
   (dieser Ordner wird nicht ins Repository übernommen).

## Bedienung

Kurzüberblick – ausführlich im [Benutzerhandbuch](docs/Benutzerhandbuch.md).

| Element | Funktion |
|---------|----------|
| **Neue Zahlen** | Füllt alle 100 Zellen mit Zufallszahlen 1–100, färbt sie und markiert eine zufällige Zelle blau |
| **Tabelle leeren** | Leert alle Zellen und setzt die Auswertung zurück |
| Zelle anklicken | Zeigt die Zahl unter der Tabelle an („Gewählte Zahl: 42 (Spalte 3, Zeile 5)“) |
| Auswertung (rechts) | Größte / kleinste Zahl, Durchschnitt, rote / grüne Zellen, gerade Zahlen |
| **Schließen** | Beendet das Programm |

## Dokumentation

- [Pflichtenheft](docs/Pflichtenheft.md)
- [Benutzerhandbuch](docs/Benutzerhandbuch.md)
- [Technische Dokumentation](docs/Technische_Dokumentation.md)
- [Projektdokumentation](docs/Projektdokumentation.md)

## Autoren

- **Vova**
- **Alex** ([GigaOaxl](https://github.com/GigaOaxl))
