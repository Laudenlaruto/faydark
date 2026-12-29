// VIRealmInterface::onGetGame: the answer to a search for a private game. The classes are partial.
#define BASICSTRING_CONVERT
#define BASICSTRING_C_STR
#include "basicstring.h"

extern "C" {
int printf(const char *format, ...);
int snprintf(char *out, unsigned int size, const char *format, ...);
char *strstr(const char *s, const char *wanted);
int atoi(const char *s);
char *__wrap_strdup(const char *s);
void free(void *p);
}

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

class VIGUIPage {
public:
    void SetStringValue(const char *name, const unsigned short *value, bool now);
    void SetStringValue(const char *name, const char *value, bool now);

    int unknown;
};

class VIGUIDialog {
public:
    void SetText(const unsigned short *text, bool flag);
    void Hide();

    int unknown;
};

class VIWndGenericRenderer : public VIWnd {
public:
    void AddPage(const char *name);
    VIGUIPage *Page() { return page; }
    VIGUIDialog *Dialog() { return dialog; }

    int unknown24[4];
    VIGUIPage *page;            // 0x34
    VIGUIDialog *dialog;        // 0x38
};

namespace RealmService {

class RealmGatewayAPI {
public:
    int doClientDiscovery(const unsigned short *session, int game, const unsigned short *name, void *context);

    int unknown0[3];
};

}

class VIRealmInterface : public RealmService::RealmGatewayAPI {
public:
    void onGetGame(int id, int result, const unsigned short *address, const unsigned short *name, int newGame, void *context);

    VIWndGenericRenderer *screen;   // 0x00C
    unsigned short session[130];    // 0x010
    char gameName[1024];        // 0x114
    char unknown514[1048];
    char address[1024];         // 0x92C: of the one who runs the game
    int port;                   // 0xD2C
    int unknownD30[126];
    int game;                   // 0xF28
};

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

void VIRealmInterface::onGetGame(int id, int result, const unsigned short *wideAddress, const unsigned short *name, int newGame, void *context)
{
    printf("VIRealmInterface::onGetGame(%i, %i)\n", id, result);
    if (result == 0) {
        screen->AddPage("data/ui/GameClnt.xml");
        game = newGame;
        char *copy = __wrap_strdup(Narrow(WString(wideAddress)).c_str());
        char *colon = strstr(copy, ":");
        if (colon) {
            *colon = 0;
            port = atoi(colon + 1);
            snprintf(address, 1023, copy);
        }
        free(copy);
        doClientDiscovery(session, game, 0, 0);
        screen->Page()->SetStringValue("ServerStatus", VIWnd::mUI->GetString(1839), true);
        screen->Page()->SetStringValue("GameName", gameName, false);
        screen->Dialog()->Hide();
    } else if (result == 1) {
        screen->Dialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        screen->Dialog()->SetText(VIWnd::mUI->GetString(1853), false);
    }
}
