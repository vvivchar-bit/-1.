 #ifndef Unit1H
#define Unit1H

#include <System.Classes.hpp>
#include <System.SysUtils.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Forms.hpp>

#include <IdBaseComponent.hpp>
#include <IdComponent.hpp>
#include <IdTCPConnection.hpp>
#include <IdTCPClient.hpp>
#include <Vcl.Mask.hpp>

class TClientReaderThread;

class TForm1 : public TForm
{
__published:
    TLabeledEdit *leAddress;
    TLabeledEdit *lePort;
    TLabeledEdit *leNickname;

    TMemo *mLog;
    TListBox *lbUsers;
    TPanel *pTime;

    TEdit *edMsg;
    TButton *btnConnect;
    TButton *btnSend;

    TTimer *Timer1;
    TIdTCPClient *IdTCPClient1;

    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall btnConnectClick(TObject *Sender);
    void __fastcall btnSendClick(TObject *Sender);
    void __fastcall edMsgKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);

public:
    __fastcall TForm1(TComponent* Owner);

    void __fastcall HandleIncomingLine(const UnicodeString &line);
    void __fastcall AddLog(const UnicodeString &line);

private:
    TClientReaderThread *Reader;

    void __fastcall StartReader();
    void __fastcall StopReader(bool disconnectClient);
    void __fastcall SetConnectedUI(bool connected);
};

extern PACKAGE TForm1 *Form1;

#endif
