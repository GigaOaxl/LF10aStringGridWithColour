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

// DTO: alle Ergebnisse der Auswertung zur Übergabe an das Formular
struct TAuswertungDto
{
	int groesste;
	int kleinste;
	double durchschnitt;
	int anzahlRot;
	int anzahlGruen;
	int anzahlGerade;
};

// Zufallsfunktion, die eine Zahl von 0 bis bereich-1 liefert (im Formular: Random)
typedef int (*TZufallsFunktion)(int bereich);

// Verwaltet die Zahlen und die blaue Zelle. Spalte und Zeile beginnen bei 0.
class TZahlenraster
{
public:
	TZahlenraster();

	// Ordnet einer Zahl ihre Farbe zu (Zahlen außerhalb von 1..100 -> Keine)
	static TZahlenFarbe farbeFuerZahl(int zahl);

	void fuellen(TZufallsFunktion zufall);
	void leeren();
	bool istGefuellt() const;
	int zahlAn(int spalte, int zeile) const;
	bool istBlau(int spalte, int zeile) const;

	TAuswertungDto auswerten() const;	// nur sinnvoll bei gefülltem Raster

private:
	int groessteZahl() const;
	int kleinsteZahl() const;
	double durchschnitt() const;
	int anzahlMitFarbe(TZahlenFarbe farbe) const;
	int anzahlGerade() const;

	int zahlen[tabellenGroesse][tabellenGroesse];	// zahlen[zeile][spalte]
	bool gefuellt;
	int blaueSpalte;
	int blaueZeile;
};
//---------------------------------------------------------------------------
#endif
