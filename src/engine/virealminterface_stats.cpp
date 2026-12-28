// VIRealmInterface: the numbers of players. The classes are partial.

extern "C" {
int printf(const char *format, ...);
int sprintf(char *text, const char *format, ...);
}

class VIGUIPage {
public:
    void SetStringValue(const char *name, const char *value, bool wide);
};

class VIWndGenericRenderer {
public:
    char pad0[52];
    VIGUIPage *page;            // 0x34
};

class VIRealmInterface {
public:
    void onGetRealmStats(unsigned int request, int result, unsigned int players, unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f, unsigned int g, void *context);

    int unknown[3];
    VIWndGenericRenderer *renderer; // 0x0C
};

void VIRealmInterface::onGetRealmStats(unsigned int request, int result, unsigned int players, unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f, unsigned int g, void *context)
{
    printf("VIRealmInterface::onGetRealmStats(%i, %i)\n", request, result);
    if (result == 0) {
        char text[32];
        sprintf(text, "%i", players);
        renderer->page->SetStringValue("PlayersConnected", text, false);
    }
}
