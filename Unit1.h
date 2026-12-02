//---------------------------------------------------------------------------
// Unit1.h - Deklaration des Hauptformulars THauptFormular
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
class THauptFormular : public TForm
{
__published:	// Von der IDE verwaltete Komponenten
	TStringGrid *zahlenTabelle;	// Kopfzeile/-spalte mit 1..10 und 10 x 10 Zellen
	TButton *neueZahlenButton;	// Erzeugt neue Zufallszahlen
	TButton *leerenButton;		// Leert die Tabelle
	TLabel *gewaehlteZahlLabel;	// Zahl der angeklickten Zelle
	TLabel *legendeLabel;		// Erklärung der Farben
	TLabel *auswertungLabel;	// Überschrift "Auswertung"
	TLabel *groessteZahlLabel;	// Größte Zahl
	TLabel *kleinsteZahlLabel;	// Kleinste Zahl
	TLabel *durchschnittLabel;	// Durchschnitt aller Zahlen
	TLabel *roteZellenLabel;	// Anzahl roter Zellen
	TLabel *grueneZellenLabel;	// Anzahl grüner Zellen
	TLabel *geradeZahlenLabel;	// Anzahl gerader Zahlen
	TBitBtn *schliessenButton;	// Schließt das Programm (Kind = bkClose)
	void __fastcall neueZahlenButtonClick(TObject *Sender);
	void __fastcall leerenButtonClick(TObject *Sender);
	void __fastcall zahlenTabelleSelectCell(TObject *Sender, System::LongInt ACol,
		System::LongInt ARow, bool &CanSelect);
	void __fastcall zahlenTabelleDrawCell(TObject *Sender, System::LongInt ACol,
		System::LongInt ARow, const TRect &Rect, TGridDrawState State);
private:	// Benutzer-Deklarationen
	TZahlenraster raster;	// Zahlen und blaue Zelle
	void tabelleLeeren();
	void zahlenAnzeigen();
	void auswertungAnzeigen();
	void auswahlAnzeigen(int spalte, int zeile);
public:		// Benutzer-Deklarationen
	__fastcall THauptFormular(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE THauptFormular *hauptFormular;
//---------------------------------------------------------------------------
#endif
