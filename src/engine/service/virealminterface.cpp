// srs/VIRealmInterface: the game's side of the online service.
#include "virealminterface.h"
#include "../viguicombobox.h"
#include "../vistation.h"

static inline WString toWide(const String& text)
{
    WString result;
    result.resize(text.size());
    int i = 0;
    String::const_iterator end = text.end();
    for (String::const_iterator p = text.begin(); p != end; ++p)
        result[i++] = *p;
    return result;
}

static inline String toNarrow(const WString& text)
{
    String result;
    result.resize(text.size());
    int i = 0;
    WString::const_iterator end = text.end();
    for (WString::const_iterator p = text.begin(); p != end; ++p)
        result[i++] = *p;
    return result;
}

VIRealmInterface::VIRealmInterface(VIWndGenericRenderer* aRenderer, const char* server)
    : RealmService::RealmGatewayAPI(2, server ? server : "con.soegames.net", 40801), renderer(aRenderer), sessionId(), sessionLength(0), gameName(), masterIp(),
      masterPort(0), masterAddress(), hostIp(), hostPort(0), hostAddress(), socket(-1), state(REALM_IDLE), maxPlayers(0), numPlayers(0), games(), game(0), gamePorts(), players(), startTime(0), local(), localIp()
{
    if (server)
        printf("Using SRSServer (%s)\n", server);
    memset(gameName, 0, sizeof(gameName));
    memset(masterIp, 0, sizeof(masterIp));
    memset(&masterAddress, 0, sizeof(masterAddress));
    memset(hostIp, 0, sizeof(hostIp));
    memset(&hostAddress, 0, sizeof(hostAddress));
    memset(sessionId, 0, sizeof(sessionId));
    memset(games, 0, sizeof(games));
    memset(gamePorts, 0, sizeof(gamePorts));
    memset(players, 0, sizeof(players));
    memset(&local, 0, sizeof(local));
    memset(localIp, 0, sizeof(localIp));
    touchTime = VITimer::GetTime();
    memset(description, 0, sizeof(description));
    memset(descriptions, 0, sizeof(descriptions));
    memset(&hostLocal, 0, sizeof(hostLocal));
    memset(hostLocalIps, 0, sizeof(hostLocalIps));
}

static inline const char* listOf(const RealmService::Blob& blob, const char* players)
{
    return blob.size ? players : "?";
}

int VIRealmInterface::startGame()
{
    if (numPlayers < 2) {
        renderer->GetDialog()->Show(VIWnd::mUI->GetString(1827), 0);
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1864), false);
    } else if (state != REALM_HOST) {
        renderer->GetDialog()->Show(VIWnd::mUI->GetString(1827), 0);
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1865), false);
    } else {
        state = REALM_HOST_STARTS;
        for (int i = 0; i < 4; i++)
            players[i].state = PLAYER_STARTS;
        renderer->GetDialog()->Show(VIWnd::mUI->GetString(1827), 0);
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1837), true);
        startTime = VITimer::GetTime();
    }
}

void VIRealmInterface::SetGameCodeByIndex(int index)
{
    char text[256];
    printf("Setting gameCode to index %i\n", index);
    game = games[index];
    hostPort = gamePorts[index];
    snprintf(hostIp, 1023, gameHosts[index].c_str());
    snprintf(gameName, 1023, gameNames[index].c_str());
    doClientDiscovery(sessionId, game, 0, 0);
    renderer->GetCurrentPage()->SetStringValue("ServerStatus", VIWnd::mUI->GetString(1839), true);
    strcpy(text, gameName);
    char* end = strstr(text, "[");
    if (end)
        *end = 0;
    renderer->GetCurrentPage()->SetStringValue("GameName", text, false);
    printf("server local host = %s\n", hostLocalIps[index]);
    memset(&hostLocal, 0, sizeof(hostLocal));
    if (hostLocalIps[index][0])
        socket.GetInetAddress(&hostLocal, hostLocalIps[index], 3000);
}

int VIRealmInterface::createPublicGame(int playerCount, const unsigned short* a2, short a3, unsigned int a4, unsigned int a5, unsigned int a6,
                                       const unsigned short* name, const MatchGameAttrs& attrs, const unsigned short* a9, void* context)
{
    maxPlayers = playerCount;
    WString wide(name);
    snprintf(gameName, 1023, toNarrow(wide).c_str());
    RealmGatewayAPI::createPublicGame(a2, a3, a4, a5, a6, name, attrs, a9, context);
}

int VIRealmInterface::createPrivateGame(int playerCount, const unsigned short* a2, const unsigned short* name, const unsigned short* a4, void* context)
{
    maxPlayers = playerCount;
    WString wide(name);
    snprintf(gameName, 1023, toNarrow(wide).c_str());
    RealmGatewayAPI::createPrivateGame(a2, name, a4, context);
}

void VIRealmInterface::onConnect()
{
    connected = 1;
    printf("Connected to realm interface\n");
    WString user(toWide("foo") + (unsigned short)0);
    WString password(toWide("bar") + (unsigned short)0);
    login(user.data(), password.data(), 0);
}

void VIRealmInterface::KickPlayer(int number)
{
    if (numPlayers < number) {
        renderer->GetDialog()->Show(VIWnd::mUI->GetString(1869), 0);
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1872), false);
        return;
    }
    number -= 2;
    int packet = REALM_SERVER_KICK;
    socket.SendTo(players[number].address, players[number].port, discovered, players[number].localIp, 3000, (char*)&packet, sizeof(packet), 0, 0);
    int count = numPlayers - 1;
    for (int i = 0; i < count; i++) {
        if (i == number) {
            int rest = count - i - 1;
            for (int j = 0; j < rest; j++)
                players[i + j] = players[i + j + 1];
            UpdateNumPlayers(numPlayers - 1);
        }
    }
    renderer->GetDialog()->Hide();
}

static inline bool isTurn(int frame, int interval)
{
    return frame % interval == 0;
}

// Once a frame: keeps the session alive, looks for the other players and starts the game with them.
void VIRealmInterface::process()
{
    static int frame;
    long now = VITimer::GetTime();
    VIStation* station = (VIStation*)renderer->GetAppPtr();
    if (now - touchTime > 30000)
        renderer->ForceDisconnect();
    if (strstr(renderer->GetCurrentPage()->GetName(), "GameServ")) {
        char level[32];
        sprintf(level, "L%i", station->playerLevel);
        renderer->GetCurrentPage()->SetStringValue("Player1Name", station->playerName, false);
        renderer->GetCurrentPage()->SetStringValue("Player1Class", station->playerClass, false);
        renderer->GetCurrentPage()->SetStringValue("Player1Level", level, false);
        for (int i = 0; i < 3; i++) {
            char nameId[32];
            char classId[32];
            char levelId[32];
            sprintf(nameId, "Player%iName", i + 2);
            sprintf(classId, "Player%iClass", i + 2);
            sprintf(levelId, "Player%iLevel", i + 2);
            if (i + 1 < numPlayers) {
                sprintf(level, "L%i", players[i].info.level);
                if (players[i].info.name[0]) {
                    renderer->GetCurrentPage()->SetStringValue(nameId, players[i].info.name, false);
                    renderer->GetCurrentPage()->SetStringValue(classId, players[i].info.className, false);
                    renderer->GetCurrentPage()->SetStringValue(levelId, level, false);
                } else {
                    renderer->GetCurrentPage()->SetStringValue(nameId, "?", false);
                    renderer->GetCurrentPage()->SetStringValue(classId, "?", false);
                    renderer->GetCurrentPage()->SetStringValue(levelId, "?", false);
                }
            } else {
                renderer->GetCurrentPage()->SetStringValue(nameId, ".........", false);
                renderer->GetCurrentPage()->SetStringValue(classId, "......", false);
                renderer->GetCurrentPage()->SetStringValue(levelId, "...", false);
            }
        }
    }
    if (now - g_lastSessionTouch > 10000) {
        g_lastSessionTouch = VITimer::GetTime();
        if (connected) {
            printf("Touching session\n");
            touchSession(sessionId, 0);
            if (strstr(renderer->GetCurrentPage()->GetName(), "FindGame")) {
                getRealmStats(0);
                MatchGameAttrs attrs;
                matchGame(sessionId, 2, 0, 0, -1, attrs, true, 100, 1024, 0);
            }
        }
    }
    if (state == REALM_HOST_CREATED) {
        if (!socket.IsConnected()) {
            socket.port = 3000;
            socket.Open();
        }
        if (!masterAddress.known)
            socket.GetInetAddress(&masterAddress, masterIp, 5000);
        if (socket.IsConnected() && masterAddress.known && isTurn(frame, 30)) {
            unsigned char packet[64];
            if (!local.known) {
                socket.GetLocalAddress(&local);
                if (local.known) {
                    memset(localIp, 0, sizeof(localIp));
                    socket.GetStringAddress(&local, localIp);
                    printf("!!!!!!!!!!!!My address done equal (%s)\n", localIp);
                    UpdateNumPlayers(numPlayers);
                }
            }
            int size = packDiscoveryPacket(packet, sessionId);
            socket.SendTo(masterAddress, masterPort, (char*)packet, size, 0, 0);
        }
    } else if (state == REALM_CLIENT_SEARCH && isTurn(frame, 30)) {
        printf("Doing client discovery\n");
        if (!socket.IsConnected()) {
            socket.port = 3000;
            socket.Open();
        }
        if (!masterAddress.known)
            socket.GetInetAddress(&masterAddress, masterIp, 5000);
        if (socket.IsConnected() && masterAddress.known) {
            unsigned char packet[64];
            if (!local.known) {
                socket.GetLocalAddress(&local);
                if (local.known) {
                    memset(localIp, 0, sizeof(localIp));
                    socket.GetStringAddress(&local, localIp);
                    printf("!!!!!!!!!!!!My address done equal (%s)\n", localIp);
                }
            }
            int size = packDiscoveryPacket(packet, sessionId);
            socket.SendTo(masterAddress, masterPort, (char*)packet, size, 0, 0);
        }
    } else if (state == REALM_CLIENT_FOUND || state == REALM_CLIENT) {
        if (!socket.IsConnected()) {
            printf("\tserver socket not connected\n");
            socket.port = 3000;
            socket.Open();
        }
        if (!hostAddress.known) {
            printf("\tserver address not initialized\n");
            socket.GetInetAddress(&hostAddress, hostIp, 5000);
        }
        if (socket.IsConnected() && hostAddress.known && isTurn(frame, 30)) {
            int message = state;
            char ip[24];
            memset(ip, 0, sizeof(ip));
            strcpy(ip, g_localIp);
            int port = g_localPort;
            char packet[108];
            memset(packet, 0, sizeof(packet));
            memcpy(packet, &message, 4);
            memcpy(packet + 4, localIp, 24);
            memcpy(packet + 28, ip, 24);
            memcpy(packet + 52, &port, 4);
            VIRealmPlayerInfo info;
            memset(&info, 0, sizeof(info));
            strcpy(info.name, station->playerName);
            strcpy(info.className, station->playerClass);
            info.level = station->playerLevel;
            memcpy(packet + 56, &info, sizeof(info));
            socket.SendTo(hostAddress, hostPort, discovered, hostLocal, 3000, packet, sizeof(packet), 0, 0);
        }
        if (now - discoverTime > 10000) {
            renderer->GoBack();
            renderer->GetDialog()->Show(VIWnd::mUI->GetString(1840), 0);
            renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1858), false);
            state = REALM_IDLE;
            Reset();
        }
    } else if (state == REALM_HOST || state == REALM_HOST_STARTS || state == REALM_HOST_CANCELS) {
        int count = numPlayers - 1;
        if (isTurn(frame, 30)) {
            for (int i = 0; i < count; i++) {
                if (!players[i].address.known)
                    socket.GetInetAddress(&players[i].address, players[i].ip, 5000);
                if (socket.IsConnected() && players[i].address.known) {
                    if (players[i].state != PLAYER_STARTS) {
                        char packet[256];
                        VIRealmPlayerInfo infos[4];
                        memset(packet, 0, sizeof(packet));
                        int what = players[i].state;
                        printf("Server sending ping packet to client, state = %i\n", what);
                        memcpy(packet, &what, 4);
                        if (players[i].state == PLAYER_ASKED)
                            memcpy(packet + 4, localIp, 24);
                        sprintf(packet + 28, "%i/%i", numPlayers, maxPlayers);
                        memset(infos, 0, sizeof(infos));
                        strcpy(infos[0].name, station->playerName);
                        strcpy(infos[0].className, station->playerClass);
                        infos[0].level = station->playerLevel;
                        for (int j = 0; j < 3; j++) {
                            if (j + 1 < numPlayers)
                                infos[j + 1] = players[j].info;
                        }
                        memcpy(packet + 32, infos, sizeof(infos));
                        socket.SendTo(players[i].address, players[i].port, discovered, players[i].localIp, 3000, packet, sizeof(packet), 0, 0);
                    } else {
                        VIRealmStart start;
                        memset(&start, 0, sizeof(start));
                        start.message = players[i].state;
                        start.numClients = numPlayers;
                        sprintf(start.ips[0], hostIp);
                        start.ports[0] = hostPort;
                        sprintf(start.localIps[0], localIp);
                        start.localPorts[0] = 3000;
                        for (int j = 1; j < numPlayers; j++) {
                            sprintf(start.ips[j], players[j - 1].ip);
                            start.ports[j] = players[j - 1].port;
                            sprintf(start.localIps[j], players[j - 1].localIp);
                            start.localPorts[j] = players[j - 1].localPort;
                        }
                        start.index = i + 1;
                        printf("Server sending start game packet to client\n");
                        int sent = socket.SendTo(players[i].address, players[i].port, discovered, players[i].localIp, players[i].localPort, (char*)&start,
                                                 sizeof(start), 0, 0);
                        printf("Server sending start game packet to client, sent %i of %i bytes\n", sent, sizeof(start));
                    }
                }
                if (now - players[i].time > 20000) {
                    int rest = count - i - 1;
                    for (int j = 0; j < rest; j++)
                        players[i + j] = players[i + j + 1];
                    UpdateNumPlayers(numPlayers - 1);
                }
                count = numPlayers - 1;
            }
        }
        if (state == REALM_HOST_STARTS && now - startTime > 5000) {
            g_mode = 1;
            g_numClients = numPlayers;
            sprintf(g_ips[0], hostIp);
            g_ports[0] = hostPort;
            sprintf(g_localClientIps[0], localIp);
            g_localClientPorts[0] = 3000;
            for (int i = 1; i < g_numClients; i++) {
                sprintf(g_ips[i], players[i - 1].ip);
                g_ports[i] = players[i - 1].port;
                sprintf(g_localClientIps[i], players[i - 1].localIp);
                g_localClientPorts[i] = players[i - 1].localPort;
            }
            renderer->Finish();
            state = REALM_IDLE;
            Reset();
        }
        if (state == REALM_HOST_CANCELS) {
            long time = VITimer::GetTime();
            if (numPlayers == 1 || time - startTime > 5000) {
                state = REALM_IDLE;
                Reset();
                renderer->GoBack();
                RealmGatewayAPI::cancelGame(sessionId, 0);
            }
        }
    }
    if (socket.IsConnected()) {
        int port;
        VIInetAddress from;
        char packet[1024];
        memset(packet, 0, sizeof(packet));
        int received = socket.RecvFrom(&from, &port, packet, sizeof(packet), 0, 0);
        int what = *(int*)packet;
        VIStation* app = (VIStation*)renderer->GetAppPtr();
        if (received > 0 && app->mode == 2 && state == REALM_IDLE) {
            int message = REALM_CLIENT_LEAVE;
            socket.SendTo(from, port, (char*)&message, 4, 0, 0);
            received = 0;
        }
        if (received > 0) {
            printf("client received packet from server, port = %i\n", port);
            printf("ret returned %i\n", received);
            if (what == REALM_CLIENT_LEAVE && app->mode == 1) {
                int count = numPlayers - 1;
                for (int i = 0; i < count; i++) {
                    if (memcmp(&players[i].address, &from, sizeof(from)) == 0 && players[i].port == port) {
                        int rest = count - i - 1;
                        for (int j = 0; j < rest; j++)
                            players[i + j] = players[i + j + 1];
                        UpdateNumPlayers(numPlayers - 1);
                    }
                }
            } else if ((what == REALM_CLIENT_FOUND || what == REALM_CLIENT) && app->mode == 1) {
                char ip[24];
                printf("!!!!received ping from local ip %s!!!!\n", packet + 4);
                memcpy(ip, packet + 28, 24);
                int message;
                memcpy(&message, packet + 52, 4);
                printf("\tdiscoveredIp = %s\n", ip);
                printf("\tdiscoveredPort = %i\n", message);
                bool found = false;
                for (int i = 0; i < numPlayers - 1; i++) {
                    if (players[i].localIp[0] && strcmp(packet + 4, players[i].localIp) != 0)
                        continue;
                    if (memcmp(&from, &players[i].address, 16) == 0 && port == players[i].port) {
                        found = true;
                        if (players[i].state == PLAYER_ASKED)
                            players[i].state = PLAYER_HERE;
                        players[i].time = VITimer::GetTime();
                        strcpy(players[i].localIp, packet + 4);
                        players[i].localPort = 3000;
                        if (received > 50)
                            memcpy(&players[i].info, packet + 56, sizeof(players[i].info));
                        break;
                    }
                    if (strcmp(players[i].ip, ip) == 0 && players[i].port == message) {
                        found = true;
                        if (players[i].state == PLAYER_ASKED)
                            players[i].state = PLAYER_HERE;
                        players[i].time = VITimer::GetTime();
                        strcpy(players[i].localIp, packet + 4);
                        players[i].localPort = 3000;
                        players[i].address = from;
                        players[i].port = port;
                        if (received > 50)
                            memcpy(&players[i].info, packet + 56, sizeof(players[i].info));
                        break;
                    }
                }
                if (!found) {
                    for (int i = 0; i < numPlayers - 1; i++) {
                        if (memcmp(&from, &players[i].address, 16) == 0 && port != players[i].port) {
                            players[i].port = port;
                            if (players[i].state == PLAYER_ASKED)
                                players[i].state = PLAYER_HERE;
                            players[i].time = VITimer::GetTime();
                            strcpy(players[i].localIp, packet + 4);
                            players[i].localPort = 3000;
                            if (received > 50)
                                memcpy(&players[i].info, packet + 56, sizeof(players[i].info));
                        }
                    }
                }
            } else if (what == PLAYER_ASKED && app->mode == 2) {
                discoverTime = VITimer::GetTime();
                char text[32];
                unsigned char* bytes = (unsigned char*)&from;
                sprintf(text, "%d.%d.%d.%d", bytes[7], bytes[6], bytes[5], bytes[4]);
                if (strcmp(text, g_localIp) == 0) {
                    char ip[32];
                    strcpy(ip, packet + 4);
                    printf("Received message from machine behind the same NAT, localIP = %s\n", ip);
                    hostPort = 3000;
                    socket.GetInetAddress(&hostAddress, ip, 1000);
                } else if (port != 3000) {
                    memcpy(&hostAddress, &from, sizeof(hostAddress));
                    hostPort = port;
                }
                printf("Received REALM_SERVER_CLIENT_INITIAL\n");
                state = REALM_CLIENT;
                renderer->GetCurrentPage()->SetStringValue("ServerStatus", VIWnd::mUI->GetString(1842), true);
            } else if (what == PLAYER_HERE && app->mode == 2) {
                discoverTime = VITimer::GetTime();
                state = REALM_CLIENT;
                char text[8];
                VIRealmPlayerInfo infos[4];
                memset(text, 0, sizeof(text));
                sprintf(text, "%c / %c", packet[28], packet[30]);
                memcpy(infos, packet + 32, sizeof(infos));
                if (strstr(renderer->GetCurrentPage()->GetName(), "GameClnt")) {
                    char level[32];
                    for (int i = 0; i < 4; i++) {
                        char nameId[32];
                        char classId[32];
                        char levelId[32];
                        sprintf(nameId, "Player%iName", i + 1);
                        sprintf(classId, "Player%iClass", i + 1);
                        sprintf(levelId, "Player%iLevel", i + 1);
                        sprintf(level, "L%i", infos[i].level);
                        if (infos[i].name[0]) {
                            renderer->GetCurrentPage()->SetStringValue(nameId, infos[i].name, false);
                            renderer->GetCurrentPage()->SetStringValue(classId, infos[i].className, false);
                            renderer->GetCurrentPage()->SetStringValue(levelId, level, false);
                        } else {
                            renderer->GetCurrentPage()->SetStringValue(nameId, ".........", false);
                            renderer->GetCurrentPage()->SetStringValue(classId, "......", false);
                            renderer->GetCurrentPage()->SetStringValue(levelId, "...", false);
                        }
                    }
                }
                printf("Received REALM_SERVER_CLIENT_RECEIVED_PACKET\n");
                renderer->GetCurrentPage()->SetStringValue("ServerStatus", VIWnd::mUI->GetString(1843), true);
                renderer->GetCurrentPage()->SetStringValue("NumPlayers", text, false);
            } else if (what == REALM_SERVER_KICK && app->mode == 2) {
                if (strstr(renderer->GetCurrentPage()->GetName(), "GameClnt")) {
                    renderer->GoBack();
                    renderer->GoBack();
                    state = REALM_IDLE;
                    Reset();
                    renderer->GetDialog()->Show(VIWnd::mUI->GetString(1869), 0);
                    renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1871), false);
                }
            } else if (what == PLAYER_STARTS && state == REALM_CLIENT && app->mode == 2) {
                discoverTime = VITimer::GetTime();
                VIRealmStart start;
                memcpy(&start, packet, sizeof(start));
                if (received > 0 && (memcmp(&from, &hostAddress, sizeof(from)) == 0 || memcmp(&from, &hostLocal, sizeof(from)) == 0)) {
                    g_numClients = start.numClients;
                    for (int i = 0; i < g_numClients; i++) {
                        sprintf(g_ips[i], start.ips[i]);
                        g_ports[i] = start.ports[i];
                        sprintf(g_localClientIps[i], start.localIps[i]);
                        g_localClientPorts[i] = start.localPorts[i];
                    }
                    g_mode = 2;
                    g_myIndex = start.index;
                    printf("!!g_numClients = %i\n", g_numClients);
                    renderer->Finish();
                    state = REALM_IDLE;
                    Reset();
                }
            } else if (what == PLAYER_CANCELLED && app->mode == 2) {
                discoverTime = VITimer::GetTime();
                if (state != REALM_IDLE) {
                    renderer->GoBack();
                    renderer->GoBack();
                    renderer->GetDialog()->Show(VIWnd::mUI->GetString(1840), 0);
                    renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1841), false);
                    state = REALM_IDLE;
                    Reset();
                }
            }
        }
    }
    frame++;
    RealmGatewayAPI::process();
}

void VIRealmInterface::onLogin(unsigned int request, int result, const unsigned short* session, void*)
{
    renderer->GetAppPtr();
    renderer->GetDialog()->UnLock();
    if (result == 0) {
        strncpyWide(sessionId, session, 256);
        sessionLength = strlenWide(sessionId);
    } else {
        WString user(toWide("foo") + (unsigned short)0);
        WString password(toWide("bar") + (unsigned short)0);
        login(user.data(), password.data(), 0);
    }
    printf("VIRealmInterface::onLogin(%i, %i)\n", request, result);
}

void VIRealmInterface::onCreateAccount(unsigned int request, int result, const unsigned short* session, void*)
{
    printf("VIRealmInterface::onCreateAccount(%i, %i)\n", request, result);
    renderer->GetDialog()->UnLock();
    if (result != 0) {
        if (result == 36)
            renderer->GetDialog()->SetText(1371, false);
        else if (result == 37)
            renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1844), false);
        else if (result == 38)
            renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1845), false);
        else if (result == 39)
            renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1846), false);
        else if (result == 1)
            renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        renderer->GetDialog()->SetText(1384, false);
        strncpyWide(sessionId, session, 256);
        sessionLength = strlenWide(sessionId);
        if (((VIStation*)renderer->GetAppPtr())->mode == 1)
            renderer->AddPage("data/ui/SRSMains.xml");
        else
            renderer->AddPage("data/ui/SRSMainc.xml");
    }
}

void VIRealmInterface::onCreatePublicGame(unsigned int request, int result, const char* address, int port, void*)
{
    unsigned short message[2048];
    printf("VIRealmInterface::onCreatePublicGame(%i, %i)\n", request, result);
    memset(players, 0, sizeof(players));
    if (result == 0) {
        VIString::snprintf16(message, 4095, VIWnd::mUI->GetString(1848), gameName);
        renderer->GetDialog()->SetText(message, false);
        masterPort = port;
        if (address) {
            if (strcmp(address, "sdrealm-test") == 0)
                snprintf(masterIp, 1023, "sdrealm-test.station.sony.com");
            else
                snprintf(masterIp, 1023, address);
        }
        state = REALM_HOST_CREATED;
        renderer->AddPage("data/ui/GameServ.xml");
        char text[256];
        strcpy(text, gameName);
        char* end = strstr(text, "[");
        if (end)
            *end = 0;
        renderer->GetCurrentPage()->SetStringValue("GameName", text, false);
        UpdateNumPlayers(1);
    } else if (result == 36) {
        VIString::snprintf16(message, 4095, VIWnd::mUI->GetString(1847), gameName);
        renderer->GetDialog()->SetText(message, false);
    } else if (result == 40) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1849), false);
    } else if (result == 1) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1850), false);
    }
}

void VIRealmInterface::onCreatePrivateGame(unsigned int request, int result, const char* address, int port, void*)
{
    unsigned short message[2048];
    printf("VIRealmInterface::onCreatePublicGame(%i, %i)\n", request, result);
    memset(players, 0, sizeof(players));
    if (result == 0) {
        VIString::snprintf16(message, 4095, VIWnd::mUI->GetString(1848), gameName);
        renderer->GetDialog()->SetText(message, false);
        masterPort = port;
        if (address) {
            if (strcmp(address, "sdrealm-test") == 0)
                snprintf(masterIp, 1023, "sdrealm-test.station.sony.com");
            else
                snprintf(masterIp, 1023, address);
        }
        state = REALM_HOST_CREATED;
        renderer->AddPage("data/ui/GameServ.xml");
        renderer->GetCurrentPage()->SetStringValue("GameName", gameName, false);
        UpdateNumPlayers(1);
    } else if (result == 36) {
        VIString::snprintf16(message, 4095, VIWnd::mUI->GetString(1847), gameName);
        renderer->GetDialog()->SetText(message, false);
    } else if (result == 40) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1849), false);
    } else if (result == 1) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1850), false);
    }
}

void VIRealmInterface::onMatchGame(int request, int result, unsigned int count, const unsigned short* const* hosts, const unsigned short* const* names,
                                   const unsigned short* const*, const int* ids, const RealmService::Blob* data, void*)
{
    printf("VIRealmInterface::onMatchGame(%i, %i, %i)\n", request, result, count);
    if (result == 0 && count != 0) {
        if (!strstr(renderer->GetCurrentPage()->GetName(), "FindGame")) {
            unsigned short message[2048];
            VIString::snprintf16(message, 4095, VIWnd::mUI->GetString(1851), count);
            renderer->GetDialog()->SetText(message, false);
            renderer->AddPage("data/ui/FindGame.xml");
        }
        VIGUIComboBox* box = dynamic_cast<VIGUIComboBox*>(renderer->GetCurrentPage()->GetObjectByName("GameName"));
        int current = -1;
        if (box) {
            current = box->GetSelectedIndex();
            box->Clear();
        }
        int id = -1;
        if (current >= 0)
            id = games[current];
        memset(hostLocalIps, 0, sizeof(hostLocalIps));
        int selected = 0;
        if (box) {
            for (unsigned int i = 0; i < count; i++) {
                char text[1024];
                WString name(names[i]);
                char* players = (char*)data[i].data;
                char* about = 0;
                char* colon = strstr(players, ":");
                if (colon) {
                    *colon = 0;
                    about = colon + 1;
                }
                sprintf(text, "%s (%s)", toNarrow(name).c_str(), listOf(data[i], players));
                if (about)
                    strcpy(descriptions[i], about);
                else
                    descriptions[i][0] = 0;
                if (data[i].size >= 220)
                    strcpy(hostLocalIps[i], (char*)data[i].data + 220);
                box->AddOption(text);
                games[i] = ids[i];
                if (id == ids[i]) {
                    box->SetValue(i);
                    selected = i;
                }
                char* address = __wrap_strdup(toNarrow(WString(hosts[i])).c_str());
                char* port = strstr(address, ":");
                if (port) {
                    *port = 0;
                    gamePorts[i] = atoi(port + 1);
                    gameHosts[i] = address;
                }
                free(address);
                gameNames[i] = toNarrow(WString(names[i]));
            }
            renderer->GetCurrentPage()->SetStringValue("HelpText", descriptions[selected], false);
        }
    } else if (result == 1) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        if (result == 0 && count == 0) {
            VIGUIComboBox* box = dynamic_cast<VIGUIComboBox*>(renderer->GetCurrentPage()->GetObjectByName("GameName"));
            if (box)
                box->Clear();
        }
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1852), false);
    }
}

void VIRealmInterface::onGetGame(int request, int result, const unsigned short* address, const unsigned short*, int id, void*)
{
    printf("VIRealmInterface::onGetGame(%i, %i)\n", request, result);
    if (result == 0) {
        renderer->AddPage("data/ui/GameClnt.xml");
        game = id;
        char* text = __wrap_strdup(toNarrow(WString(address)).c_str());
        char* port = strstr(text, ":");
        if (port) {
            *port = 0;
            hostPort = atoi(port + 1);
            snprintf(hostIp, 1023, text);
        }
        free(text);
        doClientDiscovery(sessionId, game, 0, 0);
        renderer->GetCurrentPage()->SetStringValue("ServerStatus", VIWnd::mUI->GetString(1839), true);
        renderer->GetCurrentPage()->SetStringValue("GameName", gameName, false);
        renderer->GetDialog()->Hide();
    } else if (result == 1) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1853), false);
    }
}

void VIRealmInterface::onCancelGame(unsigned int request, int result, void*)
{
    state = REALM_IDLE;
    Reset();
    printf("VIRealmInterface::onCancelGame(%i, %i)\n", request, result);
    if (result == 0) {
        renderer->GetDialog()->UnLock();
        renderer->GetDialog()->Show(VIWnd::mUI->GetString(1840), 0);
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1854), false);
    } else if (result == 1) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        renderer->GetDialog()->Show(VIWnd::mUI->GetString(1835), 0);
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1855), false);
    }
}

void VIRealmInterface::onDoClientDiscovery(unsigned int request, int result, const char* address, int port, void*)
{
    printf("VIRealmInterface::onDoClientDiscovery(%i, %i)\n", request, result);
    if (result == 0) {
        masterPort = port;
        if (address) {
            if (strcmp(address, "sdrealm-test") == 0)
                snprintf(masterIp, 1023, "sdrealm-test.station.sony.com");
            else
                snprintf(masterIp, 1023, address);
        }
        state = REALM_CLIENT_SEARCH;
    } else if (result == 1) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        renderer->GoBack();
        renderer->GetDialog()->Show(VIWnd::mUI->GetString(1840), 0);
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1841), false);
        state = REALM_IDLE;
        Reset();
    }
}

void VIRealmInterface::onGetRules(unsigned int request, int result, const unsigned short* text, unsigned int length, void*)
{
    unsigned short rules[0x96000 / 2];
    printf("VIRealmInterface::onGetRules(%i, %i)\n", request, result);
    VIStation* station = (VIStation*)renderer->GetAppPtr();
    VIString::snprintf16(rules, sizeof(rules), "%S\n\n\n\n", text);
    station->ReceiveEula(result, rules, length + 4);
    printf("%s\n", toNarrow(WString(text, length)).c_str());
}
