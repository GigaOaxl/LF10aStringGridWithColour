//---------------------------------------------------------------------------
// Auswertung.h - Zahlenraster mit Farben und Auswertung (ohne Formular)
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
enum class TZahlenFarbe
{
	Keine,			// keine Zahl (leere Zelle)
	Gruen,			// 1 bis 29
	Gelb,			// 30 bis 69
	Rot			// 70 bis 100
};

// Zufallsfunktion, die eine Zahl von 0 bis bereich-1 liefert (im Formular: Random)
typedef int (*TZufall)(int bereich);

// Verwaltet die Zahlen und die blaue Zelle. Spalte und Zeile beginnen bei 0.
class TZahlenraster
{
public:
	TZahlenraster();

	// Ordnet einer Zahl ihre Farbe zu (Zahlen außerhalb von 1..100 -> Keine)
	static TZahlenFarbe farbeFuerZahl(int zahl);

	void fuelle(TZufall zufall);
	void leere();
	bool istGefuellt() const;
	int zahl(int spalte, int zeile) const;
	bool istBlau(int spalte, int zeile) const;

	// Auswertung, nur sinnvoll bei gefülltem Raster
	int groessteZahl() const;
	int kleinsteZahl() const;
	double durchschnitt() const;
	int anzahlMitFarbe(TZahlenFarbe farbe) const;
	int anzahlGerade() const;

private:
	int zahlen[tabellenGroesse][tabellenGroesse];	// zahlen[zeile][spalte]
	bool gefuellt;
	int blaueSpalte;
	int blaueZeile;
};
//---------------------------------------------------------------------------
#endif
