  #include <vcl.h>
#pragma hdrstop

#include "Unit1.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

TForm1 *Form1;

// Потік читання (щоб інтерфейс не зависав)
class TClientReaderThread : public TThread
{
private:
    TForm1 *F;
    TIdTCPClient *C;

public:
    __fastcall TClientReaderThread(TForm1 *Form, TIdTCPClient *Client)
        : TThread(true), F(Form), C(Client)
    {
        FreeOnTerminate = false;
    }

    void DetachForm() { F = nullptr; }

protected:
    void __fastcall Execute() override
    {
        while (!Terminated)
        {
            try
            {
                if (!C || !C->Connected())
                {
                    Sleep(50);
                    continue;
                }

                // ReadLn може кидати виключення при таймауті або розриві
                UnicodeString line = C->IOHandler->ReadLn();

                if (Terminated) break;
                if (!F) break;

                TThread::Queue(nullptr, [this, line]()
                {
                    if (!F) return;
                    if (F->ComponentState.Contains(csDestroying)) return;
                    F->HandleIncomingLine(line);
                });
            }
            catch (...)
            {
                // Якщо ми завершуємось — просто вихід
                if (Terminated) break;
                if (!C || !C->Connected()) break;

                // Таймаут/інші помилки — пишемо в лог один раз і виходимо
                if (F)
                {
                    TThread::Queue(nullptr, [this]()
                    {
                        if (!F) return;
                        if (F->ComponentState.Contains(csDestroying)) return;
                        F->AddLog("З'єднання розірвано / помилка читання.");
                    });
                }
                break;
            }
        }
    }
};

__fastcall TForm1::TForm1(TComponent* Owner) : TForm(Owner), Reader(nullptr) {}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
    Caption = "Клієнт";
    pTime->Caption = TimeToStr(Time());

    if (leAddress->Text.IsEmpty())  leAddress->Text = "127.0.0.1";
    if (lePort->Text.IsEmpty())     lePort->Text = "9000";
    if (leNickname->Text.IsEmpty()) leNickname->Text = "User";

    btnConnect->Tag = 0;
    btnConnect->Caption = "Connect!";
    btnSend->Caption = "Send";

    edMsg->Enabled = false;

    Timer1->Interval = 1000;
    Timer1->Enabled = true;

    mLog->Clear();
    lbUsers->Clear();

    IdTCPClient1->ConnectTimeout = 3000;
    IdTCPClient1->ReadTimeout = 500;     // ⭐ важливо: щоб ReadLn не блокувався назавжди
}

void __fastcall TForm1::FormDestroy(TObject *Sender)
{
    // Важливо: спочатку зупинити потік, потім розірвати з’єднання
    StopReader(true);
}

void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
    pTime->Caption = TimeToStr(Time());
}

void __fastcall TForm1::AddLog(const UnicodeString &line)
{
    mLog->Lines->Add("[" + TimeToStr(Time()) + "] " + line);
}

void __fastcall TForm1::HandleIncomingLine(const UnicodeString &line)
{
    if (line.IsEmpty()) return;

    // Список користувачів: "#user1\nuser2\n..."
    if (line[1] == '#')
    {
        UnicodeString users = line.SubString(2, line.Length());
        lbUsers->Items->Text = users;
        AddLog("Оновлено список користувачів.");
        return;
    }

    // Повідомлення: "From~Msg"
    int pTilde = line.Pos("~");
    if (pTilde > 0)
    {
        UnicodeString from = line.SubString(1, pTilde - 1);
        UnicodeString msg  = line.SubString(pTilde + 1, line.Length());
        mLog->Lines->Add("[" + TimeToStr(Time()) + "] <" + from + "> " + msg);
        return;
    }

    AddLog(line);
}

void __fastcall TForm1::SetConnectedUI(bool connected)
{
    if (connected)
    {
        btnConnect->Tag = 1;
        btnConnect->Caption = "Disconnect!";

        leNickname->Enabled = false;
        leAddress->Enabled = false;
        lePort->Enabled = false;

        edMsg->Enabled = true;
        edMsg->Text = "";
    }
    else
    {
        btnConnect->Tag = 0;
        btnConnect->Caption = "Connect!";

        leNickname->Enabled = true;
        leAddress->Enabled = true;
        lePort->Enabled = true;

        edMsg->Enabled = false;
        lbUsers->Clear();
    }
}

void __fastcall TForm1::StartReader()
{
    // на всяк випадок зупинимо попередній
    StopReader(false);

    Reader = new TClientReaderThread(this, IdTCPClient1);
    Reader->Start();
}

void __fastcall TForm1::StopReader(bool disconnectClient)
{
    // 1) Зупинити потік
    if (Reader)
    {
        Reader->DetachForm();
        Reader->Terminate();

        // Щоб ReadLn розблокувався — розірвемо TCP (якщо потрібно)
        if (disconnectClient)
        {
            try
            {
                if (IdTCPClient1 && IdTCPClient1->Connected())
                    IdTCPClient1->Disconnect();
            }
            catch (...) {}
        }

        Reader->WaitFor();
        delete Reader;
        Reader = nullptr;
    }
    else if (disconnectClient)
    {
        // Якщо потоку нема, але треба від’єднатися
        try
        {
            if (IdTCPClient1 && IdTCPClient1->Connected())
                IdTCPClient1->Disconnect();
        }
        catch (...) {}
    }
}

void __fastcall TForm1::btnConnectClick(TObject *Sender)
{
    if (btnConnect->Tag == 0)
    {
        try
        {
            IdTCPClient1->Host = leAddress->Text;
            IdTCPClient1->Port = StrToIntDef(lePort->Text, 9000);

            AddLog("Підключаюся...");
            IdTCPClient1->Connect();

            if (IdTCPClient1->Connected())
            {
                SetConnectedUI(true);

                // запуск потоку читання
                StartReader();

                // реєстрація на сервері
                IdTCPClient1->IOHandler->WriteLn("#" + leNickname->Text);
                AddLog("Підключено як: " + leNickname->Text);
            }
            else
            {
                AddLog("Не вдалося підключитися.");
                SetConnectedUI(false);
            }
        }
        catch (const Exception &e)
        {
            AddLog("Помилка підключення: " + e.Message);
            StopReader(true);
            SetConnectedUI(false);
        }
    }
    else
    {
        AddLog("Відключаюся...");
        StopReader(true);
        SetConnectedUI(false);
        AddLog("Відключено.");
    }
}

void __fastcall TForm1::btnSendClick(TObject *Sender)
{
    if (!IdTCPClient1->Connected()) return;

    UnicodeString msg = edMsg->Text.Trim();
    if (msg.IsEmpty()) return;

    UnicodeString to = "All";
    if (lbUsers->ItemIndex >= 0)
        to = lbUsers->Items->Strings[lbUsers->ItemIndex];

    UnicodeString from = leNickname->Text;

    // To#From~Msg
    try
    {
        IdTCPClient1->IOHandler->WriteLn(to + "#" + from + "~" + msg);
        edMsg->Text = "";
    }
    catch (const Exception &e)
    {
        AddLog("Помилка відправки: " + e.Message);
    }
}

void __fastcall TForm1::edMsgKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)
{
    if (Key == 13) // Enter
    {
        btnSendClick(Sender);
        Key = 0;
    }
}
