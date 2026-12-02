//---------------------------------------------------------------------------
// Unit1.cpp - Ereignishandler des Hauptformulars TfrmHaupt
//---------------------------------------------------------------------------
// Texte mit Umlauten stehen als L"..." im Code, damit sie als Unicode
// (und nicht über die ANSI-Codepage) in den String kommen.

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmHaupt *frmHaupt;
//---------------------------------------------------------------------------
__fastcall TfrmHaupt::TfrmHaupt(TComponent* Owner)
	: TForm(Owner)
{
	// Eine feste Kopfzeile/-spalte plus tabellenGroesse Zeilen und Spalten
	sgrTabelle->ColCount = tabellenGroesse + 1;
	sgrTabelle->RowCount = tabellenGroesse + 1;

	// Kopfzeile und Kopfspalte mit 1..10 beschriften
	for (int nummer = 1; nummer <= tabellenGroesse; nummer++)
	{
		sgrTabelle->Cells[nummer][0] = IntToStr(nummer);
		sgrTabelle->Cells[0][nummer] = IntToStr(nummer);
	}

	Randomize();	// Zufallsgenerator mit der Uhrzeit starten, sonst immer dieselben Zahlen
	leereTabelle();
}
//---------------------------------------------------------------------------
// Leert alle Zellen und setzt die Anzeigen zurück
void TfrmHaupt::leereTabelle()
{
	for (int zeile = 1; zeile <= tabellenGroesse; zeile++)
	{
		for (int spalte = 1; spalte <= tabellenGroesse; spalte++)
		{
			sgrTabelle->Cells[spalte][zeile] = "";
			zahlen[zeile - 1][spalte - 1] = 0;
		}
	}
	istGefuellt = false;
	blaueSpalte = 0;	// 0 = keine blaue Zelle
	blaueZeile = 0;
	sgrTabelle->Invalidate();	// Tabelle neu zeichnen (Farben entfernen)

	lblAuswahl->Caption = L"Gewählte Zahl: -";
	zeigeAuswertung();
}
//---------------------------------------------------------------------------
// Schreibt Größte, Kleinste, Durchschnitt und die Zähler in die Labels
void TfrmHaupt::zeigeAuswertung()
{
	if (!istGefuellt)
	{
		lblGroesste->Caption = L"Größte Zahl: -";
		lblKleinste->Caption = L"Kleinste Zahl: -";
		lblDurchschnitt->Caption = L"Durchschnitt: -";
		lblRot->Caption = L"Rote Zellen: -";
		lblGruen->Caption = L"Grüne Zellen: -";
		lblGerade->Caption = L"Gerade Zahlen: -";
		return;
	}
	lblGroesste->Caption = L"Größte Zahl: " + IntToStr(groessteZahl(zahlen));
	lblKleinste->Caption = L"Kleinste Zahl: " + IntToStr(kleinsteZahl(zahlen));
	lblDurchschnitt->Caption = L"Durchschnitt: " + FormatFloat(L"0.00", durchschnitt(zahlen));
	lblRot->Caption = L"Rote Zellen: " + IntToStr(anzahlMitFarbe(zahlen, TZahlenFarbe::Rot));
	lblGruen->Caption = L"Grüne Zellen: " + IntToStr(anzahlMitFarbe(zahlen, TZahlenFarbe::Gruen));
	lblGerade->Caption = L"Gerade Zahlen: " + IntToStr(anzahlGerade(zahlen));
}
//---------------------------------------------------------------------------
// Zeigt die Zahl der gewählten Zelle unter der Tabelle an
void TfrmHaupt::zeigeAuswahl(int spalte, int zeile)
{
	if (!istGefuellt)
	{
		lblAuswahl->Caption = L"Gewählte Zahl: - (zuerst neue Zahlen erzeugen)";
		return;
	}
	lblAuswahl->Caption = L"Gewählte Zahl: " + IntToStr(zahlen[zeile - 1][spalte - 1])
		+ L"  (Spalte " + IntToStr(spalte) + L", Zeile " + IntToStr(zeile) + L")";
}
//---------------------------------------------------------------------------
// Füllt alle Zellen mit Zufallszahlen von 1 bis 100 und wählt eine blaue Zelle
void __fastcall TfrmHaupt::btnNeueZahlenClick(TObject *Sender)
{
	for (int zeile = 1; zeile <= tabellenGroesse; zeile++)
	{
		for (int spalte = 1; spalte <= tabellenGroesse; spalte++)
		{
			// Random(100) liefert 0..99, +1 ergibt 1..100
			int zahl = Random(groessteZufallszahl) + kleinsteZufallszahl;
			zahlen[zeile - 1][spalte - 1] = zahl;
			sgrTabelle->Cells[spalte][zeile] = IntToStr(zahl);
		}
	}
	istGefuellt = true;

	// Eine zufällige Zelle wird blau markiert (Random(10) + 1 = 1..10)
	blaueSpalte = Random(tabellenGroesse) + 1;
	blaueZeile = Random(tabellenGroesse) + 1;
	sgrTabelle->Invalidate();

	lblAuswahl->Caption = L"Gewählte Zahl: - (Zelle anklicken)";
	zeigeAuswertung();
}
//---------------------------------------------------------------------------
// Leert die Tabelle
void __fastcall TfrmHaupt::btnLeerenClick(TObject *Sender)
{
	leereTabelle();
}
//---------------------------------------------------------------------------
// Wird aufgerufen, wenn eine Zelle angeklickt oder mit den Pfeiltasten gewählt wird
void __fastcall TfrmHaupt::sgrTabelleSelectCell(TObject *Sender, System::LongInt ACol,
	System::LongInt ARow, bool &CanSelect)
{
	zeigeAuswahl(ACol, ARow);
}
//---------------------------------------------------------------------------
// Zeichnet jede Zelle mit Zahl in ihrer Farbe (die feste Kopfzeile/-spalte zeichnet
// das StringGrid selbst). Wird von Windows bei jedem Neuzeichnen aufgerufen.
void __fastcall TfrmHaupt::sgrTabelleDrawCell(TObject *Sender, System::LongInt ACol,
	System::LongInt ARow, const TRect &Rect, TGridDrawState State)
{
	if (ACol < 1 || ARow < 1 || !istGefuellt)
	{
		return;		// Kopfzeile/-spalte oder leere Tabelle: Standardzeichnung reicht
	}

	TColor hintergrund = clWhite;
	TColor schrift = clBlack;
	if (ACol == blaueSpalte && ARow == blaueZeile)
	{
		hintergrund = clBlue;
		schrift = clWhite;
	}
	else
	{
		switch (farbeFuerZahl(zahlen[ARow - 1][ACol - 1]))
		{
			case TZahlenFarbe::Gruen: hintergrund = clLime;   break;
			case TZahlenFarbe::Gelb:  hintergrund = clYellow; break;
			case TZahlenFarbe::Rot:   hintergrund = clRed;    schrift = clWhite; break;
			default:      break;
		}
	}

	TCanvas *leinwand = sgrTabelle->Canvas;
	TRect zelle = Rect;	// Kopie, weil TextRect ein veränderbares TRect braucht
	leinwand->Brush->Color = hintergrund;
	leinwand->Font->Color = schrift;
	leinwand->FillRect(zelle);

	// Zahl in die Mitte der Zelle schreiben
	String text = sgrTabelle->Cells[ACol][ARow];
	int x = zelle.Left + (zelle.Width() - leinwand->TextWidth(text)) / 2;
	int y = zelle.Top + (zelle.Height() - leinwand->TextHeight(text)) / 2;
	leinwand->TextRect(zelle, x, y, text);

	// Gewählte Zelle mit schwarzem Rahmen kennzeichnen
	if (State.Contains(gdSelected))
	{
		leinwand->Brush->Color = clBlack;
		leinwand->FrameRect(zelle);
	}
}
//---------------------------------------------------------------------------
