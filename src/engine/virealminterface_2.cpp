// srs/VIRealmInterface.

extern "C" char *strcpy(char *dest, const char *src);

class VITimer {
public:
    static long GetTime();
};

class VIGUIPage {
public:
    void SetStringValue(const char *name, const char *value, bool notify);
};

struct VIRealmScreen {
    char unknown0[0x34];
    VIGUIPage *page;
};

class VIRealmInterface {
public:
    void SetGameDescription(const char *text);
    void UpdateNumPlayers(int count);
    void onTouchSession(unsigned int id, int result, void *data);
    void ShowGameDescription(int index);
    char unknown0[0xC];
    VIRealmScreen *screen;
    char unknown10[0xD94 - 0x10];
    int numPlayers;
    char unknownD98[0x2600 - 0xD98];
    long touchTime;
    char description[0x100];
    char descriptions[1][0x100];
};

void VIRealmInterface::SetGameDescription(const char *text)
{
    strcpy(description, text);
    UpdateNumPlayers(numPlayers);
}

void VIRealmInterface::onTouchSession(unsigned int id, int result, void *data)
{
    if (result != 1)
        touchTime = VITimer::GetTime();
}

void VIRealmInterface::ShowGameDescription(int index)
{
    screen->page->SetStringValue("HelpText", descriptions[index], false);
}
