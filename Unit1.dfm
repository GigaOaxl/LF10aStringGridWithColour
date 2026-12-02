object hauptFormular: THauptFormular
  Left = 0
  Top = 0
  Caption = 'Farbiges Zahlenraster'
  ClientHeight = 450
  ClientWidth = 720
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poScreenCenter
  TextHeight = 15
  object gewaehlteZahlLabel: TLabel
    Left = 16
    Top = 376
    Width = 105
    Height = 15
    Caption = 'Gew'#228'hlte Zahl: -'
  end
  object legendeLabel: TLabel
    Left = 16
    Top = 400
    Width = 330
    Height = 15
    Caption = 'Gr'#252'n: 1-29    Gelb: 30-69    Rot: 70-100    Blau: zuf'#228'llige Zelle'
  end
  object auswertungLabel: TLabel
    Left = 496
    Top = 112
    Width = 63
    Height = 15
    Caption = 'Auswertung'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object groessteZahlLabel: TLabel
    Left = 496
    Top = 136
    Width = 80
    Height = 15
    Caption = 'Gr'#246#223'te Zahl: -'
  end
  object kleinsteZahlLabel: TLabel
    Left = 496
    Top = 160
    Width = 86
    Height = 15
    Caption = 'Kleinste Zahl: -'
  end
  object durchschnittLabel: TLabel
    Left = 496
    Top = 184
    Width = 88
    Height = 15
    Caption = 'Durchschnitt: -'
  end
  object roteZellenLabel: TLabel
    Left = 496
    Top = 208
    Width = 78
    Height = 15
    Caption = 'Rote Zellen: -'
  end
  object grueneZellenLabel: TLabel
    Left = 496
    Top = 232
    Width = 86
    Height = 15
    Caption = 'Gr'#252'ne Zellen: -'
  end
  object geradeZahlenLabel: TLabel
    Left = 496
    Top = 256
    Width = 92
    Height = 15
    Caption = 'Gerade Zahlen: -'
  end
  object zahlenTabelle: TStringGrid
    Left = 16
    Top = 16
    Width = 456
    Height = 345
    ColCount = 11
    DefaultColWidth = 40
    DefaultRowHeight = 30
    RowCount = 11
    ScrollBars = ssNone
    TabOrder = 0
    OnDrawCell = zahlenTabelleDrawCell
    OnSelectCell = zahlenTabelleSelectCell
  end
  object neueZahlenButton: TButton
    Left = 496
    Top = 16
    Width = 200
    Height = 30
    Caption = 'Neue Zahlen'
    TabOrder = 1
    OnClick = neueZahlenButtonClick
  end
  object leerenButton: TButton
    Left = 496
    Top = 56
    Width = 200
    Height = 30
    Caption = 'Tabelle leeren'
    TabOrder = 2
    OnClick = leerenButtonClick
  end
  object schliessenButton: TBitBtn
    Left = 601
    Top = 410
    Width = 95
    Height = 25
    Caption = '&Schlie'#223'en'
    Kind = bkClose
    NumGlyphs = 2
    TabOrder = 3
  end
end
