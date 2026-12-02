//---------------------------------------------------------------------------
// Auswertung.cpp - Farben und Auswertung der Zufallszahlen (ohne Formular)
//---------------------------------------------------------------------------

#pragma hdrstop

#include "Auswertung.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
// Grün: 1-29, Gelb: 30-69, Rot: 70-100 (laut Aufgabe)
TZahlenFarbe farbeFuerZahl(int zahl)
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
// Sucht die größte Zahl: Start mit der ersten Zahl, dann jede größere übernehmen
int groessteZahl(const int zahlen[tabellenGroesse][tabellenGroesse])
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
int kleinsteZahl(const int zahlen[tabellenGroesse][tabellenGroesse])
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
double durchschnitt(const int zahlen[tabellenGroesse][tabellenGroesse])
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
int anzahlMitFarbe(const int zahlen[tabellenGroesse][tabellenGroesse], TZahlenFarbe farbe)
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
int anzahlGerade(const int zahlen[tabellenGroesse][tabellenGroesse])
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
