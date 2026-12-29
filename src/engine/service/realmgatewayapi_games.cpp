// RealmService::RealmGatewayAPI: the requests that carry a game's players, and the packet that finds a game on the local network.
#include "realmgateway_core.h"

extern "C" void* memcpy(void* to, const void* from, size_t size);

namespace RealmService {

int RealmGatewayAPI::startGame(const unsigned short* a1, bool a2, eGameType a3, const Player* players, unsigned int count, const GameAttrs& attrs,
                               const GameAttrs* playerAttrs, void* a8)
{
    WString s1(a1);
    core->encryptString(s1);
    vector<Player> playerList;
    for (unsigned int i = 0; i < count; i++)
        playerList.push_back(players[i]);
    vector<GameAttrs> attrsList;
    for (unsigned int i = 0; i < count; i++)
        attrsList.push_back(playerAttrs[i]);
    ReqStartGame* request = new ReqStartGame(session, s1, a2, a3, playerList, attrs, attrsList);
    ResStartGame* response = new ResStartGame(a8);
    return core->submitRequest(request, response);
}

int RealmGatewayAPI::recordGameOutcome(const unsigned short* a1, unsigned int a2, const Player* players, const GameStats* stats, unsigned int count,
                                       const GameStats* moreStats, unsigned int moreCount, void* a8)
{
    WString s1(a1);
    core->encryptString(s1);
    vector<Player> playerList;
    for (unsigned int i = 0; i < count; i++)
        playerList.push_back(players[i]);
    vector<GameStats> statsList;
    for (unsigned int i = 0; i < count; i++)
        statsList.push_back(stats[i]);
    vector<GameStats> moreStatsList;
    for (unsigned int i = 0; i < moreCount; i++)
        moreStatsList.push_back(moreStats[i]);
    ReqRecordGameOutcome* request = new ReqRecordGameOutcome(session, s1, a2, playerList, statsList, moreStatsList);
    ResRecordGameOutcome* response = new ResRecordGameOutcome(a8);
    return core->submitRequest(request, response);
}

unsigned int RealmGatewayAPI::packDiscoveryPacket(unsigned char* packet, const unsigned short* a2)
{
    WString s2(a2);
    core->encryptString(s2);
    unsigned int size = s2.size() * 2;
    if (size > 64)
        return 0;
    memcpy(packet, s2.data(), size);
    return size;
}

}
