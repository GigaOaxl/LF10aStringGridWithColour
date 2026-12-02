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
// Reicht den Zufallsgenerator der VCL an das Zahlenraster weiter
static int zufallsZahl(int bereich)
{
	return Random(bereich);
}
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
	tabelleLeeren();
}
//---------------------------------------------------------------------------
// Leert alle Zellen und setzt die Anzeigen zurück
void TfrmHaupt::tabelleLeeren()
{
	raster.leeren();
	zahlenAnzeigen();
	sgrTabelle->Invalidate();	// Tabelle neu zeichnen (Farben entfernen)

	lblAuswahl->Caption = L"Gewählte Zahl: -";
	auswertungAnzeigen();
}
//---------------------------------------------------------------------------
// Überträgt die Zahlen in das StringGrid (Index 0 ist dort die Kopfzeile/-spalte)
void TfrmHaupt::zahlenAnzeigen()
{
	for (int zeile = 0; zeile < tabellenGroesse; zeile++)
	{
		for (int spalte = 0; spalte < tabellenGroesse; spalte++)
		{
			String text = "";
			if (raster.istGefuellt())
			{
				text = IntToStr(raster.zahlAn(spalte, zeile));
			}
			sgrTabelle->Cells[spalte + 1][zeile + 1] = text;
		}
	}
}
//---------------------------------------------------------------------------
// Schreibt Größte, Kleinste, Durchschnitt und die Zähler in die Labels
void TfrmHaupt::auswertungAnzeigen()
{
	if (!raster.istGefuellt())
	{
		lblGroesste->Caption = L"Größte Zahl: -";
		lblKleinste->Caption = L"Kleinste Zahl: -";
		lblDurchschnitt->Caption = L"Durchschnitt: -";
		lblRot->Caption = L"Rote Zellen: -";
		lblGruen->Caption = L"Grüne Zellen: -";
		lblGerade->Caption = L"Gerade Zahlen: -";
		return;
	}
	TAuswertungDto werte = raster.auswerten();
	lblGroesste->Caption = L"Größte Zahl: " + IntToStr(werte.groesste);
	lblKleinste->Caption = L"Kleinste Zahl: " + IntToStr(werte.kleinste);
	lblDurchschnitt->Caption = L"Durchschnitt: " + FormatFloat(L"0.00", werte.durchschnitt);
	lblRot->Caption = L"Rote Zellen: " + IntToStr(werte.anzahlRot);
	lblGruen->Caption = L"Grüne Zellen: " + IntToStr(werte.anzahlGruen);
	lblGerade->Caption = L"Gerade Zahlen: " + IntToStr(werte.anzahlGerade);
}
//---------------------------------------------------------------------------
// Zeigt die Zahl der gewählten Zelle unter der Tabelle an
void TfrmHaupt::auswahlAnzeigen(int spalte, int zeile)
{
	if (!raster.istGefuellt())
	{
		lblAuswahl->Caption = L"Gewählte Zahl: - (zuerst neue Zahlen erzeugen)";
		return;
	}
	lblAuswahl->Caption = L"Gewählte Zahl: " + IntToStr(raster.zahlAn(spalte - 1, zeile - 1))
		+ L"  (Spalte " + IntToStr(spalte) + L", Zeile " + IntToStr(zeile) + L")";
}
//---------------------------------------------------------------------------
// Füllt alle Zellen mit Zufallszahlen von 1 bis 100 und wählt eine blaue Zelle
void __fastcall TfrmHaupt::btnNeueZahlenClick(TObject *Sender)
{
	raster.fuellen(zufallsZahl);
	zahlenAnzeigen();
	sgrTabelle->Invalidate();

	lblAuswahl->Caption = L"Gewählte Zahl: - (Zelle anklicken)";
	auswertungAnzeigen();
}
//---------------------------------------------------------------------------
// Leert die Tabelle
void __fastcall TfrmHaupt::btnLeerenClick(TObject *Sender)
{
	tabelleLeeren();
}
//---------------------------------------------------------------------------
// Wird aufgerufen, wenn eine Zelle angeklickt oder mit den Pfeiltasten gewählt wird
void __fastcall TfrmHaupt::sgrTabelleSelectCell(TObject *Sender, System::LongInt ACol,
	System::LongInt ARow, bool &CanSelect)
{
	auswahlAnzeigen(ACol, ARow);
}
//---------------------------------------------------------------------------
// Zeichnet jede Zelle mit Zahl in ihrer Farbe (die feste Kopfzeile/-spalte zeichnet
// das StringGrid selbst). Wird von Windows bei jedem Neuzeichnen aufgerufen.
void __fastcall TfrmHaupt::sgrTabelleDrawCell(TObject *Sender, System::LongInt ACol,
	System::LongInt ARow, const TRect &Rect, TGridDrawState State)
{
	if (ACol < 1 || ARow < 1 || !raster.istGefuellt())
	{
		return;		// Kopfzeile/-spalte oder leere Tabelle: Standardzeichnung reicht
	}

	TColor hintergrund = clWhite;
	TColor schrift = clBlack;
	if (raster.istBlau(ACol - 1, ARow - 1))
	{
		hintergrund = clBlue;
		schrift = clWhite;
	}
	else
	{
		switch (TZahlenraster::farbeFuerZahl(raster.zahlAn(ACol - 1, ARow - 1)))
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
