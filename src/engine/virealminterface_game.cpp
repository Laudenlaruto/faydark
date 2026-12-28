// VIRealmInterface: the players of a game that is about to start. The class is partial.

extern "C" {
int printf(const char *format, ...);
int sprintf(char *text, const char *format, ...);
int snprintf(char *text, unsigned int size, const char *format, ...);
char *strcpy(char *to, const char *from);
void *memset(void *p, int c, unsigned int size);
int strcmp(const char *a, const char *b);
}

extern char g_localIp[];
extern int g_localPort;

class VITimer {
public:
    static long GetTime();
};

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    char pad0[48];
};

class VIUI {
public:
    VIStringTable strings;      // 0x00
    int language;               // 0x30
};

class VIWnd {
public:
    static VIUI *mUI;
};

class VIGUIPage {
public:
    void SetStringValue(const char *name, const char *value, bool wide);
    void SetStringValue(const char *name, const unsigned short *value, bool wide);
};

class VIGUIDialog {
public:
    void Show(const unsigned short *text, const char *name);
    void SetText(const unsigned short *text, bool wide);
};

class VIWndGenericRenderer {
public:
    VIGUIPage *Page() { return page; }
    VIGUIDialog *Dialog() { return dialog; }

    char pad0[52];
    VIGUIPage *page;            // 0x34
    VIGUIDialog *dialog;        // 0x38
};

struct VIInetAddress {
    int f0[4];
};

class VIUDPSocket {
public:
    int GetInetAddress(VIInetAddress *address, const char *host, int port);

    int f0;
};

namespace RealmService {
class RealmGatewayAPI {
public:
    unsigned int updateGameData(const unsigned short *game, const unsigned char *data, unsigned int size, void *context);

    int f0[3];
};
}

struct VIRealmHost {
    char ip[1024];              // 0x000
    int port;                   // 0x400
    char data[20];              // 0x404
};

struct VIRealmPlayer {
    char ip[1024];              // 0x000
    int port;                   // 0x400
    int unknown404[5];
    int state;                  // 0x418
    long time;                  // 0x420
    int unknown428[7];
    char data[52];              // 0x444
};

struct VIGameOptions {
    int unknown0[6];
};

// What the server keeps for a game.
struct VIGameData {
    char text[220];             // 0x00: players and description
    VIGameOptions options;      // 0xDC
    int unknownF4[3];
};

class VIRealmInterface : public RealmService::RealmGatewayAPI {
public:
    void Reset();
    void cancelGame();
    void UpdateNumPlayers(int count);
    void notifyClientDiscovered(const char *ip, int port);
    void notifyClientRequestsConnect(const char *ip, int port);

    VIWndGenericRenderer *renderer; // 0x000C
    unsigned short game[130];       // 0x0010
    char password[1024];            // 0x0114
    VIRealmHost hosts[2];           // 0x0514
    VIUDPSocket socket;             // 0x0D44
    int unknownD48[17];
    int state;                      // 0x0D8C
    int maxPlayers;                 // 0x0D90
    int numPlayers;                 // 0x0D94
    int unknownD98[100];
    int fF28;
    int unknownF2C[301];
    VIRealmPlayer players[4];       // 0x13E0
    long cancelTime;                // 0x25C0
    int unknown25C8[5];
    VIGameOptions options;          // 0x25DC
    int unknown25F4;
    long discoverTime;              // 0x25F8
    int unknown2600[2];
    char description[256];          // 0x2608
    char descriptions[100][256];    // 0x2708
    char f8B08[20];
    char f8B1C[100][24];
    VIInetAddress address;          // 0x947C
};

void VIRealmInterface::Reset()
{
    maxPlayers = 0;
    numPlayers = 0;
    fF28 = 0;
    memset(password, 0, sizeof(password));
    memset(hosts[0].ip, 0, sizeof(hosts[0].ip));
    memset(hosts[0].data, 0, sizeof(hosts[0].data));
    memset(hosts[1].ip, 0, sizeof(hosts[1].ip));
    memset(hosts[1].data, 0, sizeof(hosts[1].data));
    memset(players, 0, sizeof(players));
    state = 0;
    memset(description, 0, sizeof(description));
    memset(descriptions, 0, sizeof(descriptions));
    memset(f8B08, 0, sizeof(f8B08));
    memset(f8B1C, 0, sizeof(f8B1C));
}

void VIRealmInterface::cancelGame()
{
    state = 4;
    int count = numPlayers;
    for (int i = 0; i < count; i++)
        players[i].state = 10;
    renderer->Dialog()->Show(VIWnd::mUI->strings.GetString(1838, VIWnd::mUI->language), 0);
    renderer->Dialog()->SetText(VIWnd::mUI->strings.GetString(1837, VIWnd::mUI->language), true);
    cancelTime = VITimer::GetTime();
}

void VIRealmInterface::UpdateNumPlayers(int count)
{
    VIGameData data;
    char text[16];
    memset(&data, 0, sizeof(data));
    numPlayers = count;
    sprintf(text, "%i / %i", count, maxPlayers);
    snprintf(data.text, 255, "%s:%s", text, description);
    data.options = options;
    renderer->Page()->SetStringValue("NumPlayers", text, false);
    updateGameData(game, (const unsigned char *)&data, sizeof(data), 0);
}

void VIRealmInterface::notifyClientDiscovered(const char *ip, int port)
{
    printf("VIRealmInterface::notifyClientDiscovered(%s, %i)\n", ip, port);
    strcpy(g_localIp, ip);
    g_localPort = port;
    discoverTime = VITimer::GetTime();
    state = 11;
    renderer->Page()->SetStringValue("ServerStatus", VIWnd::mUI->strings.GetString(1856, VIWnd::mUI->language), true);
    socket.GetInetAddress(&address, g_localIp, 1000);
}

void VIRealmInterface::notifyClientRequestsConnect(const char *ip, int port)
{
    printf("notifyClientRequestsConnect(%s, %i)\n", ip, port);
    // Nothing is done with the comparison (0x1109128).
    for (int i = 0; i < numPlayers - 1; i++)
        strcmp(ip, players[i].ip);
    if (numPlayers < maxPlayers) {
        int added = numPlayers - 1;
        memset(&players[added], 0, sizeof(players[added]));
        snprintf(players[added].ip, 1023, ip);
        players[added].port = port;
        players[added].state = 7;
        players[added].time = VITimer::GetTime();
        memset(players[added].data, 0, sizeof(players[added].data));
        UpdateNumPlayers(numPlayers + 1);
    }
}
