//---------------------------------------------------------------------------
// Auswertung.cpp - Zahlenraster mit Farben und Auswertung (ohne Formular)
//---------------------------------------------------------------------------

#pragma hdrstop

#include "Auswertung.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
// Grün: 1-29, Gelb: 30-69, Rot: 70-100 (laut Aufgabe)
TZahlenFarbe TZahlenraster::farbeFuerZahl(int zahl)
{
	if (zahl >= 1 && zahl <= 29)
	{
		return TZahlenFarbe::Gruen;
	}
	if (zahl >= 30 && zahl <= 69)
	{
		return TZahlenFarbe::Gelb;
	}
	if (zahl >= 70 && zahl <= 100)
	{
		return TZahlenFarbe::Rot;
	}
	return TZahlenFarbe::Keine;
}
//---------------------------------------------------------------------------
TZahlenraster::TZahlenraster()
{
	leeren();
}
//---------------------------------------------------------------------------
// Füllt alle Zellen mit Zufallszahlen von 1 bis 100 und wählt eine blaue Zelle
void TZahlenraster::fuellen(TZufallsFunktion zufall)
{
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			// zufall(100) liefert 0..99, +1 ergibt 1..100
			zahlen[zeile][spalte] = zufall(groessteZufallszahl) + kleinsteZufallszahl;
		}
	}
	blaueSpalte = zufall(tabellenGroesse);
	blaueZeile = zufall(tabellenGroesse);
	gefuellt = true;
}
//---------------------------------------------------------------------------
// Setzt alle Zahlen zurück, danach gibt es auch keine blaue Zelle mehr
void TZahlenraster::leeren()
{
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			zahlen[zeile][spalte] = 0;
		}
	}
	gefuellt = false;
	blaueSpalte = -1;	// -1 = keine blaue Zelle
	blaueZeile = -1;
}
//---------------------------------------------------------------------------
bool TZahlenraster::istGefuellt() const
{
	return gefuellt;
}
//---------------------------------------------------------------------------
int TZahlenraster::zahlAn(int spalte, int zeile) const
{
	return zahlen[zeile][spalte];
}
//---------------------------------------------------------------------------
bool TZahlenraster::istBlau(int spalte, int zeile) const
{
	return spalte == blaueSpalte && zeile == blaueZeile;
}
//---------------------------------------------------------------------------
// Fasst alle Ergebnisse in einem DTO zusammen
TAuswertungDto TZahlenraster::auswerten() const
{
	TAuswertungDto werte;
	werte.groesste = groessteZahl();
	werte.kleinste = kleinsteZahl();
	werte.durchschnitt = durchschnitt();
	werte.anzahlRot = anzahlMitFarbe(TZahlenFarbe::Rot);
	werte.anzahlGruen = anzahlMitFarbe(TZahlenFarbe::Gruen);
	werte.anzahlGerade = anzahlGerade();
	return werte;
}
//---------------------------------------------------------------------------
// Sucht die größte Zahl: Start mit der ersten Zahl, dann jede größere übernehmen
int TZahlenraster::groessteZahl() const
{
	int groesste = zahlen[0][0];
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			if (zahlen[zeile][spalte] > groesste)
			{
				groesste = zahlen[zeile][spalte];
			}
		}
	}
	return groesste;
}
//---------------------------------------------------------------------------
// Sucht die kleinste Zahl (wie groessteZahl, nur mit "<")
int TZahlenraster::kleinsteZahl() const
{
	int kleinste = zahlen[0][0];
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			if (zahlen[zeile][spalte] < kleinste)
			{
				kleinste = zahlen[zeile][spalte];
			}
		}
	}
	return kleinste;
}
//---------------------------------------------------------------------------
// Summe aller Zahlen geteilt durch ihre Anzahl (100)
double TZahlenraster::durchschnitt() const
{
	int summe = 0;
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			summe = summe + zahlen[zeile][spalte];
		}
	}
	return (double)summe / (tabellenGroesse * tabellenGroesse);
}
//---------------------------------------------------------------------------
// Zählt die Zellen, deren Zahl die gesuchte Farbe hat
int TZahlenraster::anzahlMitFarbe(TZahlenFarbe farbe) const
{
	int anzahl = 0;
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			if (farbeFuerZahl(zahlen[zeile][spalte]) == farbe)
			{
				anzahl++;
			}
		}
	}
	return anzahl;
}
//---------------------------------------------------------------------------
// Zählt die geraden Zahlen (Rest 0 bei Division durch 2)
int TZahlenraster::anzahlGerade() const
{
	int anzahl = 0;
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			if (zahlen[zeile][spalte] % 2 == 0)
			{
				anzahl++;
			}
		}
	}
	return anzahl;
}
//---------------------------------------------------------------------------
