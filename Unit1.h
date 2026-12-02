//---------------------------------------------------------------------------
// Unit1.h - Deklaration des Hauptformulars TfrmHaupt
//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.Buttons.hpp>
#include "Auswertung.h"
//---------------------------------------------------------------------------
class TfrmHaupt : public TForm
{
__published:	// Von der IDE verwaltete Komponenten
	TStringGrid *sgrTabelle;	// Kopfzeile/-spalte mit 1..10 und 10 x 10 Zellen
	TButton *btnNeueZahlen;		// Erzeugt neue Zufallszahlen
	TButton *btnLeeren;		// Leert die Tabelle
	TLabel *lblAuswahl;		// Zahl der angeklickten Zelle
	TLabel *lblLegende;		// Erklärung der Farben
	TLabel *lblAuswertung;		// Überschrift "Auswertung"
	TLabel *lblGroesste;		// Größte Zahl
	TLabel *lblKleinste;		// Kleinste Zahl
	TLabel *lblDurchschnitt;	// Durchschnitt aller Zahlen
	TLabel *lblRot;			// Anzahl roter Zellen
	TLabel *lblGruen;		// Anzahl grüner Zellen
	TLabel *lblGerade;		// Anzahl gerader Zahlen
	TBitBtn *btnSchliessen;		// Schließt das Programm (Kind = bkClose)
	void __fastcall btnNeueZahlenClick(TObject *Sender);
	void __fastcall btnLeerenClick(TObject *Sender);
	void __fastcall sgrTabelleSelectCell(TObject *Sender, System::LongInt ACol,
		System::LongInt ARow, bool &CanSelect);
	void __fastcall sgrTabelleDrawCell(TObject *Sender, System::LongInt ACol,
		System::LongInt ARow, const TRect &Rect, TGridDrawState State);
private:	// Benutzer-Deklarationen
	TZahlenraster raster;	// Zahlen und blaue Zelle
	void tabelleLeeren();
	void zahlenAnzeigen();
	void auswertungAnzeigen();
	void auswahlAnzeigen(int spalte, int zeile);
public:		// Benutzer-Deklarationen
	__fastcall TfrmHaupt(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmHaupt *frmHaupt;
//---------------------------------------------------------------------------
#endif
