// VIWndGenericRenderer::OnKeyDown: the keys of the online menus. The classes are partial.
#include "vicontainers.h"
#define BASICSTRING_CONVERT
#define BASICSTRING_C_STR
#include "basicstring.h"

extern "C" {
char *strstr(const char *s, const char *wanted);
int printf(const char *format, ...);
}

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

class VIWnd {
public:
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
};

class VIGUIPage {
public:
    const char *GetName();
    VIGUIObject *GetObjectByName(const char *name);

    int unknown0[30];
    virtual ~VIGUIPage();       // vtable at 0x78
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
};

class VIGUIDialog : public VIGUIPage {
public:
    int IsOpen();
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
};

class VIWndGenericRenderer : public VIWnd {
public:
    void OnKeyDown(int key);
    void ActionOccured(const char *action);
    void GoBack();

    VIWnd *child;               // 0x024
    VIList<VIGUIPage *> pages;  // 0x028
    VIGUIPage *page;            // 0x034
    VIGUIDialog *dialog;        // 0x038
    int unknown3C[335];
    int busy;                   // 0x578
    int unknown57C[4];
    VIWnd *editOwner;           // 0x58C
    VIWndEdit edit;             // 0x590
    long tickStart;             // 0x750
    VIRealmInterface realm;     // 0x758
};

extern long lastRefreshTime;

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

#ifdef NONMATCHING
// 403/404: a plain branch where this has a likely one, after IsOpen() on the last page.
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
#endif
