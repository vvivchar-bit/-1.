object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 441
  ClientWidth = 624
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  TextHeight = 15
  object leAddress: TLabeledEdit
    Left = 8
    Top = 32
    Width = 121
    Height = 23
    EditLabel.Width = 51
    EditLabel.Height = 15
    EditLabel.Caption = 'leAddress'
    TabOrder = 0
    Text = ''
  end
  object lePort: TLabeledEdit
    Left = 184
    Top = 32
    Width = 121
    Height = 23
    EditLabel.Width = 31
    EditLabel.Height = 15
    EditLabel.Caption = 'lePort'
    TabOrder = 1
    Text = ''
  end
  object leNickname: TLabeledEdit
    Left = 368
    Top = 32
    Width = 121
    Height = 23
    EditLabel.Width = 63
    EditLabel.Height = 15
    EditLabel.Caption = 'leNickname'
    TabOrder = 2
    Text = ''
  end
  object mLog: TMemo
    Left = 8
    Top = 152
    Width = 297
    Height = 257
    Lines.Strings = (
      'mLog')
    TabOrder = 3
  end
  object lbUsers: TListBox
    Left = 368
    Top = 152
    Width = 248
    Height = 257
    ItemHeight = 15
    TabOrder = 4
  end
  object edMsg: TEdit
    Left = 8
    Top = 128
    Width = 201
    Height = 23
    TabOrder = 5
    Text = 'edMsg'
    OnKeyDown = edMsgKeyDown
  end
  object pTime: TPanel
    Left = 209
    Top = 128
    Width = 153
    Height = 23
    Caption = 'pTime'
    TabOrder = 6
  end
  object btnConnect: TButton
    Left = 384
    Top = 121
    Width = 75
    Height = 25
    Caption = 'btnConnect'
    TabOrder = 7
    OnClick = btnConnectClick
  end
  object btnSend: TButton
    Left = 520
    Top = 121
    Width = 75
    Height = 25
    Caption = 'btnSend'
    TabOrder = 8
    OnClick = btnSendClick
  end
  object Timer1: TTimer
    OnTimer = Timer1Timer
    Left = 16
    Top = 72
  end
  object IdTCPClient1: TIdTCPClient
    ConnectTimeout = 0
    Port = 0
    ReadTimeout = -1
    Left = 72
    Top = 72
  end
end
