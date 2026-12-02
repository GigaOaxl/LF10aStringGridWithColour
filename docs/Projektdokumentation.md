# Projektdokumentation

## 1. Projektübersicht

| Punkt        | Inhalt |
|--------------|--------|
| Projekt      | Windows-Anwendung „Farbiges Zahlenraster“ mit C++Builder (Lernfeld 10a) |
| Team         | Vova, Alex |
| Zeitraum     | ab 02.12.2026 – Abgabe: **(offen)** |
| Repository   | https://github.com/GigaOaxl/LF10aStringGridWithColour |
| Vorgänger    | https://github.com/GigaOaxl/LF10aStringGrid („StringGrid“, Zahlen-Dreiecke) |

## 2. Projektablauf

| Datum      | Schritt | Wer |
|------------|---------|-----|
| 02.12.2026 | Repository eingerichtet (Struktur, `.gitignore`, `.gitattributes`, `CLAUDE.md` vom Vorgänger übernommen) | Vova |
| 02.12.2026 | Pflichtenheft nach der Aufgabe erstellt | Vova |
| 02.12.2026 | Unit `Auswertung` (Farben, Max/Min, Durchschnitt, Zähler), mit `g++` geprüft | Vova |
| 02.12.2026 | Hauptformular mit Zufallszahlen, `OnDrawCell` und Auswertung | Vova |
| 02.12.2026 | Benutzerhandbuch, technische Dokumentation, README | Vova |
| 02.12.2026 | Umbau auf `enum class`, Klasse `TZahlenraster` und DTO `TAuswertungDto` | Alex |

## 3. Aufgabenverteilung

Grundregel: `.dfm` und `.cbproj` lassen sich schlecht mergen. **Am Formular arbeitet
immer nur eine Person gleichzeitig.** Wer das Formular gerade „besitzt“, steht hier.

| Aufgabe | Verantwortlich | Branch | Status |
|---------|----------------|--------|--------|
| Repository und Dokumentation | Vova | `main` | erledigt |
| Formular und Ereignishandler | Vova | `main` | erledigt |
| Unit `Auswertung` | Vova | `main` | erledigt, mit `g++` geprüft |
| Test in C++Builder (T01–T15), Screenshots | Vova / Alex | `main` | offen |
| Fazit | Vova / Alex | `main` | offen |

**Formular wird aktuell bearbeitet von:** niemand

## 4. Arbeitsweise

- Gearbeitet wird direkt auf `main`: vor dem Arbeiten `git pull`, danach committen und pushen.
- Wer gerade am Formular arbeitet, steht in Abschnitt 3.
- Kleine Commits mit deutschen Nachrichten.
- Nach jedem Feature Dokumentation aktualisieren.

## 5. Probleme und Lösungen

| Problem | Lösung |
|---------|--------|
| Ein `TStringGrid` kann einzelne Zellen nicht über eine Eigenschaft färben. | Ereignis `OnDrawCell`: Hintergrund mit `Canvas->FillRect` malen, Zahl mit `Canvas->TextRect` neu schreiben. |
| Beim eigenen Zeichnen ist die blaue Hervorhebung der gewählten Zelle nicht mehr zu sehen. | Gewählte Zelle bekommt einen schwarzen Rahmen (`FrameRect`). |
| Die Aufgabe sagt nicht, ob die blaue Zelle bei „rote/grüne Zellen“ mitzählt und ob Max/Min eigene Buttons brauchen. | Festlegungen E01–E04 im Pflichtenheft; bei Bedarf mit der Lehrkraft klären. |
| Umlaute in `"..."`-Texten im Code werden über die ANSI-Codepage umgewandelt und können falsch erscheinen. | Texte mit Umlauten als `L"..."` schreiben. |
| Ohne `Randomize()` liefert `Random()` bei jedem Programmstart dieselben Zahlen. | `Randomize()` einmal im Konstruktor des Formulars. |
| Das Projekt wurde außerhalb der IDE (mit Claude Code unter Linux) angelegt, `Project1.cbproj` ist also nicht von C++Builder erzeugt. | Beim ersten Öffnen in C++Builder prüfen. Falls die IDE die Datei ablehnt: neues VCL-Projekt anlegen, `Unit1.cpp` und `Auswertung.cpp` über **Projekt → Dem Projekt hinzufügen** einbinden und als `Project1.cbproj` speichern. |
| Die Logik kann unter Linux nicht mit der VCL getestet werden. | Auswertung in die Unit `Auswertung` ohne VCL ausgelagert und mit `g++` geprüft. |

## 6. Fazit

*(Am Projektende: Was hat gut funktioniert? Was würden wir beim nächsten Mal anders machen?
Was haben wir gelernt?)*
