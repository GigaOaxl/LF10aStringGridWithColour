//---------------------------------------------------------------------------
// Auswertung.h - Farben und Auswertung der Zufallszahlen (ohne Formular)
//---------------------------------------------------------------------------

#ifndef AuswertungH
#define AuswertungH
//---------------------------------------------------------------------------

// Anzahl der Spalten und Zeilen, die mit Zahlen gefüllt werden
// (ohne die feste Kopfzeile und Kopfspalte des StringGrids)
const int tabellenGroesse = 10;

// Bereich der Zufallszahlen
const int kleinsteZufallszahl = 1;
const int groessteZufallszahl = 100;

// Farbe einer Zelle, abhängig von ihrer Zahl
enum TZahlenFarbe
{
	zfKeine,		// keine Zahl (leere Zelle)
	zfGruen,		// 1 bis 29
	zfGelb,			// 30 bis 69
	zfRot			// 70 bis 100
};

// Ordnet einer Zahl ihre Farbe zu (Zahlen außerhalb von 1..100 -> zfKeine)
TZahlenFarbe farbeFuerZahl(int zahl);

// Die folgenden Funktionen werten alle tabellenGroesse x tabellenGroesse Zahlen aus.
// zahlen[zeile][spalte], beide ab 0. Die Tabelle muss vollständig gefüllt sein.
int groessteZahl(const int zahlen[tabellenGroesse][tabellenGroesse]);
int kleinsteZahl(const int zahlen[tabellenGroesse][tabellenGroesse]);
double durchschnitt(const int zahlen[tabellenGroesse][tabellenGroesse]);
int anzahlMitFarbe(const int zahlen[tabellenGroesse][tabellenGroesse], TZahlenFarbe farbe);
int anzahlGerade(const int zahlen[tabellenGroesse][tabellenGroesse]);
//---------------------------------------------------------------------------
#endif
