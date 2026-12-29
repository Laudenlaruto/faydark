// VIWndConnect: its keys and messages, and loading the drivers of the chosen network. The classes are partial.
#define VISTRING_SNPRINTF
#include "viuiwindow.h"

extern "C" {
int printf(const char *format, ...);
int strncmp(const char *a, const char *b, unsigned int n);
int ezNetCtlDownInterface(int interface);
int sceGsSyncV(int mode);
int sceSifLoadModule(const char *path, int size, const char *arguments);
}

int VIEELoadIrx(const char *name, int size, const char *arguments);
void VIEEUnloadIrx(int id);
VIWnd *McErrWnd();

struct ezNetCnfCombination {
    int used;                   // 0x00
    int type;                   // 0x04
    char name[32];              // 0x08
    char interfaceName[32];     // 0x28
    char deviceName[32];        // 0x48
};

struct VINetConfiguration {
    int number;                 // 0x000
    char interfaceName[256];    // 0x004
    char deviceName[256];       // 0x104
    ezNetCnfCombination combination;    // 0x204
};

class VIWndConnect : public VIWnd {
public:
    virtual ~VIWndConnect();
    virtual void OnDraw();
    virtual void OnDrawSelf();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);

    int BeginConnect();
    int BringUpNetwork();

    int unknown24;
    VIWndMessage message;       // 0x028
    VIUIWindow window;          // 0x498
    VIUIWindow popup;           // 0x608
    VIWnd *child;               // 0x778
    int selection;              // 0x77C
    int connecting;             // 0x780
    int starting;               // 0x784
    int smap;                   // 0x788: the drivers that are loaded, or -1
    int unknown78C;
    int an986;                  // 0x790
    int ppp;                    // 0x794
    int pppoe;                  // 0x798
    int spduart;                // 0x79C
    int unknown7A0;
    int countdown;              // 0x7A4
    int restartRequired;        // 0x7A8
    int failing;                // 0x7AC
    int numConfigurations;      // 0x7B0
    VINetConfiguration *configurations; // 0x7B4
};

void VIWndConnect::OnKeyDown(int key)
{
    if (countdown)
        return;
    switch (key) {
    case 136:
        if (!connecting) {
            selection = (selection + numConfigurations - 1) % numConfigurations;
            UI()->SoundPlay(VIUISOUND_KEY);
        }
        break;
    case 137:
        if (!connecting) {
            selection = (selection + 1) % numConfigurations;
            UI()->SoundPlay(VIUISOUND_KEY);
        }
        break;
    case 134:
        if (!connecting) {
            UI()->SoundPlay(VIUISOUND_ALERT);
            connecting = 1;
            BeginConnect();
            popup.Close(true);
            int width = UI()->TextWidth(configurations[selection].deviceName);
            if (width < 300)
                width = 300;
            popup.Init(UI(), VIVect2I(0, 0), window.Middle(), width + 120, 4, 0);
            popup.Open(false);
        }
        break;
    case 135:
        if (!connecting) {
            UI()->SoundPlay(VIUISOUND_BACK);
            Hide();
            SetFocus(parent, true);
        } else if (!failing) {
            ezNetCtlDownInterface(0);
            connecting = 0;
            UI()->SoundPlay(VIUISOUND_BACK);
            for (int i = 0; i < 60; i++)
                sceGsSyncV(0);
        }
        break;
    }
}

void VIWndConnect::OnMessage(VIWnd *from, int message, int value, int extra)
{
    switch (message) {
    case 295:
        if ((VIWnd *)extra == this) {
            window.Close(true);
            window.Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 400, 5, 0);
            if ((VIWnd *)value == McErrWnd())
                window.Open(true);
            else
                window.Open(false);
            window.SetTitle(UI()->GetString(815));
            starting = 0;
            if ((VIWnd *)value != McErrWnd() && child) {
                RemoveChild(child);
                child = 0;
            }
            restartRequired = 0;
        }
        break;
    case 307:
        SetFocus(this, true);
        break;
    case 0x1104:
        SetFocus(from, true);
        break;
    case 0x1100:
        AddChild(from);
        break;
    case 0x1102:
        child = from;
        break;
    case 0x1106:
        if (value == 3) {
            restartRequired = 1;
            UI()->SoundPlay(VIUISOUND_BACK);
            Hide();
            SetFocus(parent, true);
            connecting = 0;
        } else {
            SetFocus(this, true);
            countdown = 3;
        }
        break;
    case 259:
        break;
    default:
        VIWnd::OnMessage(from, message, value, extra);
        break;
    }
}

int VIWndConnect::BeginConnect()
{
    ezNetCnfCombination combination = configurations[selection].combination;
    int overPppoe = 0;
    int isSce = 0;
    switch (combination.type) {
    case 2:
        overPppoe = 1;
    case 3:
        isSce = strncmp(combination.deviceName, "SCE", 3) == 0;
        break;
    }
    if (!isSce && smap >= 0) {
        printf("unloading smap\n");
        VIEEUnloadIrx(smap);
        smap = -1;
    }
    if (spduart >= 0) {
        printf("unloading spduart\n");
        VIEEUnloadIrx(spduart);
        spduart = -1;
    }
    if (!overPppoe && pppoe >= 0) {
        printf("unloading pppoe\n");
        VIEEUnloadIrx(pppoe);
        pppoe = -1;
    }
    sceGsSyncV(0);
    sceGsSyncV(0);
    sceGsSyncV(0);
    sceGsSyncV(0);
    switch (combination.type) {
    case 2:
        if (ppp < 0)
            ppp = VIEELoadIrx("PPP.IRX", 0, 0);
        if (pppoe < 0)
            pppoe = VIEELoadIrx("PPPOE.IRX", 0, 0);
    case 3:
        if (strncmp(combination.deviceName, "SCE", 3) == 0) {
            if (smap < 0) {
                char path[256];
                VIString::snprintf(path, sizeof(path), "cdrom0:\\MODULES\\%s;1", "SMAP.IRX");
                printf("%s\n", path);
                int tries = 25;
                int id;
                while ((id = sceSifLoadModule(path, 0, 0)) < 0 && tries > 0) {
                    printf("sceSifLoadModule: cannot load '%s'\n", path);
                    tries--;
                }
                smap = id < -1 ? -1 : id;
            }
        } else {
            if (an986 < 0)
                an986 = VIEELoadIrx("AN986.IRX", 0, 0);
        }
        return BringUpNetwork();
    }
    return -1;
}
