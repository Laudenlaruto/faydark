// VIWndSplash: its keys and messages, and going into the network game. The classes are partial.
#include "viuiwindow.h"

struct ezNetCnfCombination {
    int used;                   // 0x00
    int unknown4;
    char name[32];              // 0x08
    char interfaceName[32];     // 0x28
    char deviceName[32];        // 0x48
};

struct ezNetCnfCombinationList {
    int count;
    int unknown4[158];
};

extern "C" {
int printf(const char *format, ...);
void scePrintf(const char *format, ...);
unsigned int strlen(const char *text);
char *strcpy(char *to, const char *from);
int ezNetCnfGetCombinationList(const char *device, ezNetCnfCombinationList *list);
ezNetCnfCombination *ezNetCnfGetDefault(ezNetCnfCombinationList *list);
ezNetCnfCombination *ezNetCnfGetCombination(ezNetCnfCombinationList *list, int number);
}

int VIMemCardStatus(int *format);
VIWnd *McErrWnd();
int McErr(VIWnd *parent, const VIVect2I &at, int screen);

extern ezNetCnfCombinationList sCombinationList_011E9000;
#define sCombinationList sCombinationList_011E9000

struct VINetConfiguration {
    int number;                 // 0x000
    char interfaceName[256];    // 0x004
    char deviceName[256];       // 0x104
    ezNetCnfCombination combination;    // 0x204
};

class VIWndConnect : public VIWnd {
public:
    int IsConnecting() const { return connecting; }
    void StopConnecting() { connecting = 0; }
    void SetConfigurations(int first, VINetConfiguration *list, int count)
    {
        configurationCount = count;
        configurations = list;
        chosen = first;
    }

    int unknown24[470];
    int chosen;                 // 0x77C
    int unknown780[10];
    int connecting;             // 0x7A8
    int unknown7AC;
    int configurationCount;     // 0x7B0
    VINetConfiguration *configurations; // 0x7B4
    int unknown7B8[4];
};

class VIWndOptions : public VIWnd {
public:
    int unknown24[583];
};

class VIWndSplash : public VIWnd {
public:
    virtual ~VIWndSplash();
    virtual void OnDraw();
    virtual void OnDrawSelf();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);

    void SelectPlay();
    int ScanNetworkConfigurations();
    ezNetCnfCombination DefaultSceCombination() const;

    int unknown24;
    VIUIWindow window;          // 0x0028
    int item;                   // 0x0198
    int unknown19C;
    VIWndConnect connect;       // 0x01A0
    VIWndOptions options;       // 0x0968
    VIWndMessage message;       // 0x12A8
    int chosen;                 // 0x1718
    int configurationCount;     // 0x171C
    VINetConfiguration configurations[6];   // 0x1720
    int retries;                // 0x25A8
    VIWnd *child;               // 0x25AC
    int noController;           // 0x25B0
    int newController;          // 0x25B4
    int drawn;                  // 0x25B8
    int play;                   // 0x25BC
    int startOffline;           // 0x25C0
};

void VIWndSplash::OnKeyDown(int key)
{
    switch (key) {
    case 138:
        if (drawn && item > 0) {
            item--;
            window.ResetTickPulse();
            UI()->SoundPlay(VIUISOUND_KEY);
        }
        break;
    case 139:
        if (drawn && item < 1) {
            item++;
            window.ResetTickPulse();
            UI()->SoundPlay(VIUISOUND_KEY);
        }
        break;
    case 135:
        startOffline = 1;
        item = 1;
        UI()->SoundPlay(VIUISOUND_OK);
        SetFocus(0, true);
        break;
    case 134:
        if (drawn) {
            switch (item) {
            case 0:
                UI()->SoundPlay(VIUISOUND_ALERT);
                SelectPlay();
                break;
            case 1:
                UI()->SoundPlay(VIUISOUND_OK);
                SetFocus(0, true);
                break;
            case 2:
                options.Show();
                SetFocus(&options, true);
                UI()->SoundPlay(VIUISOUND_ALERT);
            }
        }
    }
}

#ifdef NONMATCHING
// 146/158: retail has value in s3 and from in s4 (0x010D66BC, 0x010D66C4), ours the other way round.
void VIWndSplash::OnMessage(VIWnd *from, int message, int value, int extra)
{
    scePrintf("VIWndSplash::OnMessage(From = %d, MEssageId = %d, Param1 = %d, Param2 = %d)\n", from, message, value, extra);
    switch (message) {
    case 295:
        scePrintf("VIWndSplash::OnMessage CHANGE_FOCUS\n");
        if ((VIWnd *)extra == this && (VIWnd *)value != &connect && (VIWnd *)value != &options && (VIWnd *)value != &this->message) {
            if (connect.IsConnecting()) {
                connect.StopConnecting();
                retries = 0;
                drawn = 0;
                noController = 0;
                newController = 0;
                play = 0;
            }
            window.Init(UI(), VIVect2I(0, 190), VIVect2I(320, 224), 64, 1, 0);
            window.Open(true);
            if ((VIWnd *)value != McErrWnd())
                play = 0;
        }
        break;
    case 307:
        scePrintf("VIWndSplash::OnMessage MESSAGE_CLOSE\n");
        noController = 0;
        newController = 0;
        SetFocus(this, true);
        break;
    case 0x1104:
        scePrintf("VIWndSplash::OnMessage MCERR_SET_FOCUS\n");
        SetFocus(from, true);
        break;
    case 0x1100:
        scePrintf("VIWndSplash::OnMessage MCERR_ADD_CHILD\n");
        AddChild(from);
        break;
    case 0x1102:
        scePrintf("VIWndSplash::OnMessage MCERR_REM_CHILD\n");
        child = from;
        break;
    case 0x1106:
        scePrintf("VIWndSplash::OnMessage MCERR_DONE\n");
        SetFocus(this, true);
        if (play == 1) {
            switch (value) {
            default:
                play = 0;
                retries = 0;
                break;
            case 1:
                play = 2;
                break;
            }
        } else {
            retries++;
        }
        break;
    default:
        scePrintf("VIWndSplash::OnMessage DEFAULT\n");
        VIWnd::OnMessage(from, message, value, extra);
        break;
    }
}
#endif

void VIWndSplash::SelectPlay()
{
    scePrintf("SelectPlay() 1\n");
    int status = VIMemCardStatus(0);
    if (status) {
        scePrintf("SelectPlay() 2 status = %d\n", status);
        McErr(this, VIVect2I(320, 236), 4);
        scePrintf("SelectPlay() 3 status = %d\n", status);
        play = 1;
        return;
    }
    scePrintf("SelectPlay() 4 status = %d\n", status);
    int error = ScanNetworkConfigurations();
    switch (error) {
    case -15: {
        scePrintf("SelectPlay() 5, error = %d, status = %d\n", error, status);
        unsigned short text[512];
        VIString::strcpy16(text, sizeof(text), UI()->GetString(806));
        VIString::strcat16(text, sizeof(text), "\n\n");
        VIString::strcat16(text, sizeof(text), UI()->GetString(984));
        message.Setup(UI()->GetString(767), text, VIMESSAGEPROMPT_NONE, VIVect2I(320, 246), 400);
        message.Show();
        SetFocus(&message, true);
        break;
    }
    case 0:
        scePrintf("SelectPlay() 6, error = %d, status = %d\n", error, status);
        message.Setup(UI()->GetString(767), UI()->GetString(783), VIMESSAGEPROMPT_NONE, VIVect2I(320, 246), 400);
        message.Show();
        SetFocus(&message, true);
        break;
    case 1:
        scePrintf("SelectPlay() 7, error = %d, status = %d\n", error, status);
        connect.SetConfigurations(chosen, configurations, configurationCount);
        connect.Show();
        SetFocus(&connect, true);
        break;
    default:
        scePrintf("SelectPlay() 8, error = %d, status = %d\n", error, status);
        printf("ScanNetworkConfigurations() returned %d.\n", error);
        break;
    }
}

int VIWndSplash::ScanNetworkConfigurations()
{
    chosen = 0;
    configurationCount = 0;
    int result = ezNetCnfGetCombinationList("mc0:", &sCombinationList);
    if (result <= 0)
        return result;
    ezNetCnfCombination *standard = ezNetCnfGetDefault(&sCombinationList);
    for (int i = 0; i < sCombinationList.count; i++) {
        ezNetCnfCombination *combination = ezNetCnfGetCombination(&sCombinationList, i + 1);
        if (combination->used) {
            if (combination == standard)
                chosen = configurationCount;
            configurations[configurationCount].combination = *combination;
            configurations[configurationCount].number = combination->name[strlen(combination->name) - 1] - '0';
            strcpy(configurations[configurationCount].interfaceName, combination->interfaceName);
            strcpy(configurations[configurationCount].deviceName, combination->deviceName);
            configurationCount++;
        }
    }
    return 1;
}

ezNetCnfCombination VIWndSplash::DefaultSceCombination() const
{
    return configurations[chosen].combination;
}
