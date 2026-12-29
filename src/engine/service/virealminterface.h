// VIRealmInterface: the game's side of the online service, with what it uses of the user interface and the sockets. The names of the members are guesses;
// the classes of the user interface are partial.
#pragma once
#include "realmgateway_core.h"

typedef RealmService::MatchGameAttrs MatchGameAttrs;

extern "C" {
int printf(const char* format, ...);
int sprintf(char* text, const char* format, ...);
int snprintf(char* text, unsigned int size, const char* format, ...);
int atoi(const char* text);
char* strcpy(char* to, const char* from);
int memcmp(const void* a, const void* b, unsigned int size);
void* memcpy(void* to, const void* from, unsigned int size);
char* strstr(const char* text, const char* part);
int strcmp(const char* a, const char* b);
char* __wrap_strdup(const char* text);
void* memset(void* p, int c, unsigned int size);
void free(void* p);
}

void strncpyWide(unsigned short* to, const unsigned short* from, unsigned int count);
int strlenWide(const unsigned short* text);

class VITimer {
public:
    static long GetTime();
};

class VIString {
public:
    static void snprintf16(unsigned short* text, int size, const char* format, ...);
    static void snprintf16(unsigned short* text, int size, const unsigned short* format, ...);
};

class VIStringTable {
public:
    const unsigned short* GetString(int row, int column);

    char pad0[48];
};

class VIUI {
public:
    const unsigned short* GetString(int row) { return strings.GetString(row, language); }

    VIStringTable strings;      // 0x00
    int language;               // 0x30
};

// The application, as the user interface's base class returns it.
class VIStation {
public:
    void ReceiveEula(int result, const unsigned short* text, int length);

    int f0;                     // 0x00000
    char pad4[0x17A34 - 4];
    char playerName[64];        // 0x17A34
    char playerClass[64];       // 0x17A74
    int playerLevel;            // 0x17AB4
};

class VIWnd {
public:
    VIStation* GetAppPtr();

    static VIUI* mUI;

    char pad0[52];
};

class VIGUIObject {
public:
    char pad0[0x94];
    virtual ~VIGUIObject();
};

class VIGUIComboBox : public VIGUIObject {
public:
    virtual ~VIGUIComboBox();
    void AddOption(char* text);
    void SetValue(int index);
    void Clear();
    int GetSelectedIndex() { return selected; }

    char pad98[0x110 - 0x98];
    int selected;               // 0x110
};

class VIGUIPage {
public:
    const char* GetName();
    VIGUIObject* GetObjectByName(const char* name);
    void SetStringValue(const char* name, const char* value, bool wide);
    void SetStringValue(const char* name, const unsigned short* value, bool wide);
};

class VIGUIDialog {
public:
    void SetText(const unsigned short* text, bool lock);
    void SetText(int row, bool lock);
    void UnLock();
    void Show(const unsigned short* text, const char* action);
    void Hide();
};

class VIWndGenericRenderer : public VIWnd {
public:
    void AddPage(const char* file);
    void GoBack();
    void ForceDisconnect();
    void Finish();
    VIGUIPage* GetCurrentPage() { return page; }
    VIGUIDialog* GetDialog() { return dialog; }

    VIGUIPage* page;            // 0x34
    VIGUIDialog* dialog;        // 0x38
};

struct VIInetAddress {
    int f0[4];                  // 0x00
    int known;                  // 0x10
};

class VIUDPSocket {
public:
    VIUDPSocket(int port);
    int Open();
    bool IsConnected();
    int GetInetAddress(VIInetAddress* address, const char* host, int port);
    int GetLocalAddress(VIInetAddress* address);
    int GetStringAddress(VIInetAddress* address, char* text);
    int SendTo(VIInetAddress address, int port, const char* data, int size, int* sent, int flags);
    int SendTo(VIInetAddress address, int port, VIInetAddress local, const char* localIp, int localPort, const char* data, int size, int* sent, int flags);
    int SendTo(VIInetAddress address, int port, VIInetAddress address2, VIInetAddress local, int localPort, const char* data, int size, int* sent, int flags);
    int RecvFrom(VIInetAddress* address, int* port, char* data, int size, int* received, int flags);

    int port;                   // 0x00
    void* buffer;               // 0x04
    char net[0x3C];             // 0x08
    int socket;                 // 0x44
};

// What the lobby shows of a player.
struct VIRealmPlayerInfo {
    char name[24];              // 0x00
    char className[24];         // 0x18
    int level;                  // 0x30
};

enum VIRealmPlayerState { PLAYER_NONE = 0, PLAYER_ASKED = 7, PLAYER_HERE = 8, PLAYER_STARTS = 9, PLAYER_CANCELLED = 10 };

struct VIRealmPlayer {
    char ip[1024];              // 0x000
    int port;                   // 0x400
    VIInetAddress address;      // 0x404
    VIRealmPlayerState state;   // 0x418
    long time;                  // 0x420
    char localIp[24];           // 0x428
    int localPort;              // 0x440
    VIRealmPlayerInfo info;     // 0x444
};

// The first word of a packet: the state of the one who sends it (VIRealmPlayerState from the host, VIRealmState from a client), or one of these.
enum {
    REALM_CLIENT_LEAVE = 13,
    REALM_SERVER_KICK = 14
};

// The packet that starts the game: all players, the host first.
struct VIRealmStart {
    int message;                // 0x00
    int numClients;             // 0x04
    char ips[4][24];            // 0x08
    int ports[4];               // 0x68
    char localIps[4][24];       // 0x78
    int localPorts[4];          // 0xD8
    int index;                  // 0xE8
};

// What the interface is doing. The names are guesses.
enum VIRealmState {
    REALM_IDLE = 0,
    REALM_HOST_CREATED = 1,     // tells the master server where this console is
    REALM_HOST = 2,             // keeps in touch with the players
    REALM_HOST_STARTS = 3,
    REALM_HOST_CANCELS = 4,
    REALM_CLIENT_SEARCH = 5,    // asks the master server for the host
    REALM_CLIENT_FOUND = 11,    // knows where the host is
    REALM_CLIENT = 12           // the host has answered
};

class VIRealmInterface : public RealmService::RealmGatewayAPI {
public:
    VIRealmInterface(VIWndGenericRenderer* renderer, const char* server);
    virtual ~VIRealmInterface();
    virtual void onConnect();
    virtual void onDisconnect();
    virtual void onCreateAccount(unsigned int request, int result, const unsigned short* session, void* context);
    virtual void onLogin(unsigned int request, int result, const unsigned short* session, void* context);
    virtual void onTouchSession(unsigned int request, int result, void* context);
    virtual void onGetRealmStats(unsigned int request, int result, unsigned int players, unsigned int a, unsigned int b, unsigned int c, unsigned int d,
                                 unsigned int e, unsigned int f, unsigned int g, void* context);
    virtual void onCreatePrivateGame(unsigned int request, int result, const char* host, int port, void* context);
    virtual void onCreatePublicGame(unsigned int request, int result, const char* host, int port, void* context);
    virtual void onMatchGame(int request, int result, unsigned int count, const unsigned short* const* hosts, const unsigned short* const* names,
                             const unsigned short* const* descriptions, const int* games, const RealmService::Blob* data, void* context);
    virtual void onCancelGame(unsigned int request, int result, void* context);
    virtual void onGetGame(int request, int result, const unsigned short* host, const unsigned short* name, int game, void* context);
    virtual void onDoClientDiscovery(unsigned int request, int result, const char* host, int port, void* context);
    virtual void onGetRules(unsigned int request, int result, const unsigned short* text, unsigned int length, void* context);
    virtual void onUpdateGameData(unsigned int request, int result, void* context);
    virtual void notifyGameDiscovered(const char* ip, int port);
    virtual void notifyClientRequestsConnect(const char* ip, int port);
    virtual void notifyClientDiscovered(const char* ip, int port);
    virtual void process();
    virtual int createPublicGame(int players, const unsigned short* a2, short a3, unsigned int a4, unsigned int a5, unsigned int a6, const unsigned short* name,
                                 const MatchGameAttrs& attrs, const unsigned short* a9, void* context);
    virtual int createPrivateGame(int players, const unsigned short* a2, const unsigned short* name, const unsigned short* a4, void* context);

    void Reset();
    int startGame();
    void cancelGame();
    void clientLeaveGame();
    void SetGameCodeByIndex(int index);
    void SetGameName(const char* name);
    void SetGameDescription(const char* text);
    void ShowGameDescription(int index);
    void UpdateNumPlayers(int count);
    void KickPlayer(int number);
    unsigned short* GetSessionId() { return sessionId; }

    VIWndGenericRenderer* renderer; // 0x000C
    unsigned short sessionId[128];  // 0x0010
    int sessionLength;              // 0x0110
    char gameName[1024];            // 0x0114
    char masterIp[1024];            // 0x0514: the server that lets the players find each other
    int masterPort;                 // 0x0914
    VIInetAddress masterAddress;    // 0x0918
    char hostIp[1024];              // 0x092C: the player whose game it is
    int hostPort;                   // 0x0D2C
    VIInetAddress hostAddress;      // 0x0D30
    VIUDPSocket socket;             // 0x0D44
    VIRealmState state;             // 0x0D8C
    int maxPlayers;                 // 0x0D90
    int numPlayers;                 // 0x0D94
    int games[100];                 // 0x0D98
    int game;                       // 0x0F28
    int gamePorts[100];             // 0x0F2C
    String gameHosts[100];          // 0x10BC
    String gameNames[100];          // 0x124C
    VIRealmPlayer players[4];       // 0x13E0
    long startTime;                 // 0x25C0
    VIInetAddress local;            // 0x25C8
    char localIp[24];               // 0x25DC
    long discoverTime;              // 0x25F8
    long touchTime;                 // 0x2600
    char description[256];          // 0x2608
    char descriptions[100][256];    // 0x2708
    VIInetAddress hostLocal;        // 0x8B08
    char hostLocalIps[100][24];     // 0x8B1C
    VIInetAddress discovered;       // 0x947C
};

extern int connected;
extern long g_lastSessionTouch;
extern int g_mode;              // 1: the host of the game, 2: a client
extern int g_myIndex;
extern char g_ips[4][24];
extern int g_ports[4];
extern char g_localClientIps[4][24];
extern int g_localClientPorts[4];
extern int g_numClients;
extern char g_localIp[24];
extern int g_localPort;
