// VIRealmInterface: the players of a game that is about to start.
#include "service/virealminterface.h"
#include "viwndgenericrenderer.h"
#include "vitimer.h"

// What the server keeps for a game.
struct VIGameData {
    char text[220];             // 0x00: players and description
    char localIp[24];           // 0xDC: of the host
    int unknownF4[3];
};

void VIRealmInterface::Reset()
{
    maxPlayers = 0;
    numPlayers = 0;
    game = 0;
    memset(gameName, 0, sizeof(gameName));
    memset(masterIp, 0, sizeof(masterIp));
    memset(&masterAddress, 0, sizeof(masterAddress));
    memset(hostIp, 0, sizeof(hostIp));
    memset(&hostAddress, 0, sizeof(hostAddress));
    memset(players, 0, sizeof(players));
    state = REALM_IDLE;
    memset(description, 0, sizeof(description));
    memset(descriptions, 0, sizeof(descriptions));
    memset(&hostLocal, 0, sizeof(hostLocal));
    memset(hostLocalIps, 0, sizeof(hostLocalIps));
}

void VIRealmInterface::cancelGame()
{
    state = REALM_HOST_CANCELS;
    int count = numPlayers;
    for (int i = 0; i < count; i++)
        players[i].state = PLAYER_CANCELLED;
    renderer->GetDialog()->Show(VIWnd::mUI->GetString(1838), 0);
    renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1837), true);
    startTime = VITimer::GetTime();
}

void VIRealmInterface::UpdateNumPlayers(int count)
{
    VIGameData data;
    char text[16];
    memset(&data, 0, sizeof(data));
    numPlayers = count;
    sprintf(text, "%i / %i", count, maxPlayers);
    snprintf(data.text, 255, "%s:%s", text, description);
    memcpy(data.localIp, localIp, sizeof(localIp));
    renderer->GetCurrentPage()->SetStringValue("NumPlayers", text, false);
    updateGameData(sessionId, (const unsigned char *)&data, sizeof(data), 0);
}

void VIRealmInterface::notifyClientDiscovered(const char *ip, int port)
{
    printf("VIRealmInterface::notifyClientDiscovered(%s, %i)\n", ip, port);
    strcpy(g_localIp, ip);
    g_localPort = port;
    discoverTime = VITimer::GetTime();
    state = REALM_CLIENT_FOUND;
    renderer->GetCurrentPage()->SetStringValue("ServerStatus", VIWnd::mUI->GetString(1856), true);
    socket.GetInetAddress(&discovered, g_localIp, 1000);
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
        players[added].state = PLAYER_ASKED;
        players[added].time = VITimer::GetTime();
        memset(&players[added].info, 0, sizeof(players[added].info));
        UpdateNumPlayers(numPlayers + 1);
    }
}
