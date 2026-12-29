// VIWndGenericRenderer: what a button of the online menus does, and their keys. The classes are partial.
// ActionOccured has to stand in front of OnKeyDown, as in retail: the compiler uses what it knows of it.
#include "vicontainers.h"
#include <string>
typedef basic_string<char> String;
typedef basic_string<unsigned short> WString;

extern "C" {
int strcmp(const char *a, const char *b);
char *strstr(const char *s, const char *wanted);
int sprintf(char *out, const char *format, ...);
int atoi(const char *s);
int printf(const char *format, ...);
}

struct VIColor32F {
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

const char *GetMonthCode(const char *month);
int ValidateEmailAddress(const char *address);

class VITimer {
public:
    static long GetTime();
};

enum VIGUIKey {
    VIGUIKEY_START = 132,
    VIGUIKEY_CROSS = 134,
    VIGUIKEY_TRIANGLE = 135,
    VIGUIKEY_LEFT = 136,
    VIGUIKEY_RIGHT = 137,
    VIGUIKEY_UP = 138,
    VIGUIKEY_DOWN = 139
};

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown[4];
};

class VIUI : public VIStringTable {
public:
    const unsigned short *GetString(int row) { return VIStringTable::GetString(row, language); }

    int unknown10[8];
    int language;               // 0x30
};

class VIStation {
public:
    void End();
    int DoEula();

    int unknown0;
    char name[64];              // 0x04
};

class VIWnd {
public:
    VIStation *GetAppPtr();

    static VIUI *mUI;

    int unknown0[9];
};

class VIWndEdit : public VIWnd {
public:
    void OnKeyDown(int key);

    int unknown24[103];
};

class VIGUIObject {
public:
    int unknown0[37];
    virtual ~VIGUIObject();     // vtable at 0x94
};

class VIGUIComboBox : public VIGUIObject {
public:
    virtual ~VIGUIComboBox();

    int unknown98[30];
    int selection;              // 0x110
};

class VIGUIPage {
public:
    const char *GetName();
    const char *GetStringValue(const char *name);
    void SetLabelTextColor(const char *name, VIColor32F color);
    VIGUIObject *GetObjectByName(const char *name);

    int unknown0[30];
    virtual ~VIGUIPage();       // vtable at 0x78
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
};

class VIGUIDialog : public VIGUIPage {
public:
    int IsOpen();
    void Lock();
    void SetText(const unsigned short *text, bool flag);
    void Show(const unsigned short *title, const char *action);
};

namespace RealmService {

class MatchGameAttrs {
public:
    MatchGameAttrs();
    ~MatchGameAttrs();

    int unknown;
};

class RealmGatewayAPI {
public:
    int login(const unsigned short *name, const unsigned short *password, void *context);
    int createAccount(const unsigned short *name, const unsigned short *password, const unsigned short *address, const unsigned short *birthday, void *context);
    int getGame(const unsigned short *session, const unsigned short *name, void *context);
    int getRules(const char *country, const char *language, void *context);
    int logout(const unsigned short *session, void *context);
    int matchGame(const unsigned short *session, short game, unsigned int version, unsigned int unknown, int count, const MatchGameAttrs &attrs,
                  bool more, unsigned int most, unsigned int size, void *context);

    int unknown0[2];
};

}

class VIRealmInterface : public RealmService::RealmGatewayAPI {
public:
    const unsigned short *GetSessionId();
    void clientLeaveGame();
    void onLogin(unsigned int id, int result, const unsigned short *session, void *context);
    void onUpdateGameData(unsigned int id, int result, void *context);
    void onTouchSession(unsigned int id, int result, void *context);
    void notifyGameDiscovered(const char *address, int port);
    void onGetGame(int id, int result, const unsigned short *address, const unsigned short *name, int game, void *context);
    int createPublicGame(int players, const unsigned short *session, short game, unsigned int a, unsigned int b, unsigned int c, const unsigned short *name,
                         const RealmService::MatchGameAttrs &attrs, const unsigned short *password, void *context);
    int createPrivateGame(int players, const unsigned short *session, const unsigned short *name, const unsigned short *password, void *context);
    int startGame();
    int cancelGame();
    void SetGameCodeByIndex(int index);
    void SetGameName(const char *name);
    void SetGameDescription(const char *text);
    void ShowGameDescription(int index);
    void KickPlayer(int player);
};

class VIWndGenericRenderer : public VIWnd {
public:
    void OnKeyDown(int key);
    void ActionOccured(const char *action);
    void GoBack();
    void AddPage(const char *name);
    void DrawBackdrop(VIUI *ui, int a, const unsigned short *title, const unsigned short *text);
    void SetPassword(const char *password);
    int InitDone();
    int Init();
    void ParseConfigBuffer(const char *text);
    void OnKeyUp(int key);
    int BeginEdit(VIWnd *owner, const unsigned short *title, const unsigned short *text, int length, int secret);
    char *WndEdit();
    const unsigned short *EndEdit();
    const char *GetValidMonth(const char *month);
    bool ValidateString(VIGUIPage *page, const char *text, const char *const label, VIColor32F color);

    VIWnd *child;               // 0x024
    VIList<VIGUIPage *> pages;  // 0x028
    VIGUIPage *page;            // 0x034
    VIGUIDialog *dialog;        // 0x038
    int unknown3C[335];
    int busy;                   // 0x578
    int unknown57C[3];
    int creating;               // 0x588: an account
    VIWnd *editOwner;           // 0x58C
    VIWndEdit edit;             // 0x590
    long tickStart;             // 0x750
    VIRealmInterface realm;     // 0x758
};

extern long lastRefreshTime;

static inline WString Widen(const String &text)
{
    WString wide;
    wide.resize(text.length());
    int i = 0;
    String::const_iterator end = text.end();
    for (String::const_iterator c = text.begin(); c != end; ++c)
        wide[i++] = *c;
    return wide;
}

static inline String Narrow(const WString &text)
{
    String narrow;
    narrow.resize(text.length());
    int i = 0;
    WString::const_iterator end = text.end();
    for (WString::const_iterator c = text.begin(); c != end; ++c)
        narrow[i++] = *c;
    return narrow;
}

static inline const char *TwoDigits(const char *number)
{
    static char buf[4];
    if (!number[1]) {
        sprintf(buf, "0%c", number[0]);
        return buf;
    }
    return number;
}

const char *GetMonthCode(const char *name)
{
    if (!strcmp(name, "Jan"))
        return "01";
    if (!strcmp(name, "Feb"))
        return "02";
    if (!strcmp(name, "Mar"))
        return "03";
    if (!strcmp(name, "Apr"))
        return "04";
    if (!strcmp(name, "May"))
        return "05";
    if (!strcmp(name, "Jun"))
        return "06";
    if (!strcmp(name, "Jul"))
        return "07";
    if (!strcmp(name, "Aug"))
        return "08";
    if (!strcmp(name, "Sep"))
        return "09";
    if (!strcmp(name, "Oct"))
        return "10";
    if (!strcmp(name, "Nov"))
        return "11";
    if (!strcmp(name, "Dec"))
        return "12";
    return "00";
}

WString MakeBirthdayString(const char *day, const char *month, const char *year)
{
    const char *code = GetMonthCode(month);
    char text[128];
    day = TwoDigits(day);
    sprintf(text, "%s/%s/%s", code, day, year);
    return Widen(String(text)) + (unsigned short)0;
}

static int IsLetter(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        return 1;
    return 0;
}

static int IsDigit(char c)
{
    return c >= '0' && c <= '9';
}

static int IsNameChar(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')
        return 1;
    return 0;
}

static int IsPlain(const char *text)
{
    for (; *text; text++) {
        if (!IsNameChar(*text))
            return 0;
    }
    return 1;
}

inline bool VIWndGenericRenderer::ValidateString(VIGUIPage *page, const char *text, const char *const label, VIColor32F color)
{
    if (!page || !text)
        return false;
    int letters = 0;
    int digits = 0;
    for (int i = 0; text[i]; i++) {
        if (IsLetter(text[i]))
            letters++;
        else if (IsDigit(text[i]))
            digits++;
    }
    if (!letters && !digits) {
        if (label)
            page->SetLabelTextColor(label, color);
        return false;
    }
    return true;
}

void VIWndGenericRenderer::ActionOccured(const char *action)
{
    printf("ACTION OCCURED: %s\n", action);
    if (!page && !strcmp(action, "DisconnectConfirmed")) {
        VIStation *station = GetAppPtr();
        if (!station)
            return;
        printf("DISCONNECTING\n");
        station->End();
        busy = 2;
    }
    if (!action || !page)
        return;

    if (!strcmp(action, "Disconnect")) {
        if (!GetAppPtr() || !dialog)
            return;
        dialog->Lock();
        dialog->Show(mUI->GetString(1234), "DisconnectConfirmed");
        dialog->SetText(mUI->GetString(1212), false);
    } else if (!strcmp(action, "DisconnectConfirmed")) {
        VIStation *station = GetAppPtr();
        if (!station)
            return;
        printf("DISCONNECTING\n");
        station->End();
        busy = 2;
    }

    if (!strcmp(action, "SubmitStationLogin")) {
        dialog->Show(mUI->GetString(1300), 0);
        if (!dialog)
            return;
        dialog->SetText(mUI->GetString(758), true);
        const char *name = page->GetStringValue("StationName");
        const char *password = page->GetStringValue("StationPassword");
        if (name && password) {
            dialog->Lock();
            WString wideName = Widen(String(name)) + (unsigned short)0;
            WString widePassword = Widen(String(password)) + (unsigned short)0;
            realm.login(wideName.data(), widePassword.data(), 0);
        } else {
            dialog->SetText(mUI->GetString(1264), false);
        }
    } else if (!strcmp(action, "SubmitAcctCreate")) {
        if (!dialog || !page)
            return;
        const char *name = page->GetStringValue("StationName");
        const char *password = page->GetStringValue("StationPassword");
        const char *password2 = page->GetStringValue("StationPassword2");
        const char *day = page->GetStringValue("BirthDay");
        const char *month = GetValidMonth(page->GetStringValue("BirthMonth"));
        const char *year = page->GetStringValue("BirthYear");
        const char *address = page->GetStringValue("EmailAddress");
        VIColor32F color(232.0f / 255.0f, 140.0f / 255.0f, 57.0f / 255.0f, 1.0f);
        bool valid = ValidateString(page, name, "StationNameLabel", color);
        valid &= ValidateString(page, password, "Password1Label", color);
        valid &= ValidateString(page, password2, "Password2Label", color);
        valid &= ValidateString(page, day, "BirthDayLabel", color);
        valid &= ValidateString(page, month, "BirthMonthLabel", color);
        valid &= ValidateString(page, year, "BirthYearLabel", color);
        if (!IsPlain(name)) {
            dialog->Show(mUI->GetString(1294), 0);
            dialog->SetText(mUI->GetString(1312), false);
            return;
        }
        if (!IsPlain(password)) {
            dialog->Show(mUI->GetString(1292), 0);
            dialog->SetText(mUI->GetString(1311), false);
            return;
        }
        if (!valid) {
            dialog->Show(mUI->GetString(1288), 0);
            dialog->SetText(mUI->GetString(1310), false);
            return;
        }
        if (strcmp(password, password2)) {
            dialog->Show(mUI->GetString(1288), 0);
            dialog->SetText(mUI->GetString(1314), false);
            return;
        }
        switch (ValidateEmailAddress(address)) {
        case 1:
            dialog->Show(mUI->GetString(1286), 0);
            dialog->SetText(mUI->GetString(1390), false);
            return;
        case 2:
            dialog->Show(mUI->GetString(1286), 0);
            dialog->SetText(mUI->GetString(1392), false);
            return;
        case 3:
            dialog->Show(mUI->GetString(1286), 0);
            dialog->SetText(mUI->GetString(1391), false);
            return;
        case 4:
            dialog->Show(mUI->GetString(1286), 0);
            dialog->SetText(mUI->GetString(1393), false);
            return;
        }
        dialog->Show(mUI->GetString(1241), 0);
        dialog->SetText(mUI->GetString(758), false);
        dialog->Lock();
        creating = 1;
        WString birthday = MakeBirthdayString(day, month, year);
        WString wideName = Widen(String(name)) + (unsigned short)0;
        WString widePassword = Widen(String(password)) + (unsigned short)0;
        WString wideAddress = Widen(String(address)) + (unsigned short)0;
        realm.createAccount(wideName.data(), widePassword.data(), wideAddress.data(), birthday.data(), 0);
    } else if (!strcmp(action, "SubmitCreatePublicGame")) {
        if (!dialog || !page)
            return;
        dialog->Show(mUI->GetString(758), 0);
        dialog->SetText(mUI->GetString(758), false);
        if (!dialog)
            return;
        const char *number = page->GetStringValue("NumPlayers");
        int players = 4;
        if (number)
            players = atoi(number);
        const char *name = page->GetStringValue("GameName");
        if (!name)
            return;
        if (!name[0]) {
            dialog->Show(mUI->GetString(1859), 0);
            dialog->SetText(mUI->GetString(1860), false);
            return;
        }
        char text[2048];
        sprintf(text, "%s [%s]", name, GetAppPtr()->name);
        WString wideName = Widen(String(text)) + (unsigned short)0;
        RealmService::MatchGameAttrs attrs;
        realm.createPublicGame(players, realm.GetSessionId(), 2, 0, 9999, 9999, wideName.data(), attrs, 0, 0);
    } else if (!strcmp(action, "SubmitCreatePrivateGame")) {
        if (!dialog || !page)
            return;
        dialog->Show(mUI->GetString(758), 0);
        dialog->SetText(mUI->GetString(758), false);
        if (!dialog)
            return;
        const char *name = page->GetStringValue("GameName");
        const char *number = page->GetStringValue("NumPlayers");
        int players = 4;
        if (number)
            players = atoi(number);
        if (!name)
            return;
        if (!name[0]) {
            dialog->Show(mUI->GetString(1859), 0);
            dialog->SetText(mUI->GetString(1860), false);
            return;
        }
        WString wideName = Widen(String(name)) + (unsigned short)0;
        RealmService::MatchGameAttrs attrs;
        realm.createPrivateGame(players, realm.GetSessionId(), wideName.data(), 0, 0);
    } else if (!strcmp(action, "SubmitJoinPrivateGame")) {
        if (!dialog || !page)
            return;
        dialog->Show(mUI->GetString(758), 0);
        dialog->SetText(mUI->GetString(758), false);
        if (!dialog)
            return;
        const char *name = page->GetStringValue("GameName");
        if (!name)
            return;
        if (!name[0]) {
            dialog->Show(mUI->GetString(1859), 0);
            dialog->SetText(mUI->GetString(1860), false);
            return;
        }
        WString wideName = Widen(String(name)) + (unsigned short)0;
        RealmService::MatchGameAttrs attrs;
        realm.SetGameName(name);
        realm.getGame(realm.GetSessionId(), wideName.data(), 0);
    } else if (!strcmp(action, "SRSFindGame")) {
        if (!dialog || !page)
            return;
        WString id(realm.GetSessionId());
        printf("Calling matchGame with id %s\n", Narrow(id).c_str());
        RealmService::MatchGameAttrs attrs;
        dialog->Show(mUI->GetString(758), 0);
        dialog->SetText(mUI->GetString(758), false);
        realm.matchGame(realm.GetSessionId(), 2, 0, 0, -1, attrs, true, 100, 1024, 0);
    } else if (!strcmp(action, "CancelSRSGame")) {
        if (!dialog || !page)
            return;
        realm.cancelGame();
    } else if (!strcmp(action, "SubmitStartGame")) {
        realm.startGame();
    } else if (!strcmp(action, "SubmitFindGame")) {
        if (!dialog || !page)
            return;
        int index = -1;
        VIGUIComboBox *games = dynamic_cast<VIGUIComboBox *>(page->GetObjectByName("GameName"));
        if (games)
            index = games->selection;
        if (index != -1) {
            AddPage("data/ui/GameClnt.xml");
            realm.SetGameCodeByIndex(index);
        }
    } else if (!strcmp(action, "ShowTOS")) {
        VIStation *station = GetAppPtr();
        if (!station)
            return;
        station->DoEula();
        realm.getRules("en", "en", 0);
    } else if (strstr(action, "GameDescription")) {
        realm.SetGameDescription(page->GetStringValue("GameDescription"));
    } else if (strstr(action, "ModifyComboSelection") && strstr(action, "GameName")) {
        VIGUIComboBox *games = dynamic_cast<VIGUIComboBox *>(page->GetObjectByName("GameName"));
        if (games)
            realm.ShowGameDescription(games->selection);
    } else if (strstr(action, "KickPlayer") && strstr(action, "Confirmed")) {
        int player = 2;
        if (strstr(action, "Player3"))
            player = 3;
        else if (strstr(action, "Player4"))
            player = 4;
        realm.KickPlayer(player);
    } else if (strstr(action, "KickPlayer")) {
        char confirmed[256];
        sprintf(confirmed, "%sConfirmed", action);
        dialog->Show(mUI->GetString(1869), confirmed);
        dialog->SetText(mUI->GetString(1870), false);
    }
}

void VIWndGenericRenderer::OnKeyDown(int key)
{
    if (busy)
        return;
    if (key == 27)
        key = VIGUIKEY_TRIANGLE;
    if (key == 19)
        key = VIGUIKEY_UP;
    else if (key == 20)
        key = VIGUIKEY_DOWN;
    else if (key == 18)
        key = VIGUIKEY_RIGHT;
    else if (key == 17)
        key = VIGUIKEY_LEFT;
    else if (key == 13)
        key = VIGUIKEY_CROSS;

    if (dialog && dialog->IsOpen()) {
        dialog->OnKeyDown(key);
        return;
    }
    if (editOwner) {
        edit.OnKeyDown(key);
        return;
    }
    if (pages.Size() == 1 && key == VIGUIKEY_TRIANGLE && !dialog->IsOpen()) {
        ActionOccured("DisconnectConfirmed");
        return;
    }
    if (key == VIGUIKEY_START && strstr(page->GetName(), "FindGame")) {
        long now = VITimer::GetTime();
        if (now - lastRefreshTime < 5000)
            return;
        lastRefreshTime = now;
        dynamic_cast<VIGUIComboBox *>(page->GetObjectByName("GameName"));
        WString id(realm.GetSessionId());
        printf("Calling matchGame with id %s\n", Narrow(id).c_str());
        RealmService::MatchGameAttrs attrs;
        realm.matchGame(realm.GetSessionId(), 2, 0, 0, -1, attrs, true, 100, 1024, 0);
        return;
    }
    if (strstr(page->GetName(), "GameServ") && key == VIGUIKEY_TRIANGLE && !dialog->IsOpen()) {
        dialog->Show(mUI->GetString(1835), "CancelSRSGame");
        dialog->SetText(mUI->GetString(1836), false);
        return;
    }
    if (strstr(page->GetName(), "SRSMain") && key == VIGUIKEY_TRIANGLE)
        realm.logout(realm.GetSessionId(), 0);
    if (strstr(page->GetName(), "GameClnt") && key == VIGUIKEY_TRIANGLE) {
        realm.clientLeaveGame();
        GoBack();
    }
    if (page)
        page->OnKeyDown(key);
}
