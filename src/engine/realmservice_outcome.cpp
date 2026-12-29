// RealmGatewayAPI::recordGameOutcome: who played, and how it went. For the form of new see realmservice_requests.cpp.
#define REALM_RECORD_OUTCOME
#include "sgivector.h"
#include "realmgatewayapi.h"
#include "realmservice.h"
#include "realmservice_gamerequests.h"

namespace RealmService {

#ifdef NONMATCHING
// 295/297: 'lw a1' and 'move a0' before the constructor of the request stand the other way round.
int RealmGatewayAPI::recordGameOutcome(const unsigned short* session, unsigned int game, const Player* players, const GameStats* stats, unsigned int count,
                                       const GameStats* moreStats, unsigned int moreCount, void* context)
{
    WString id(session);
    core->encryptString(id);
    unsigned int i;
    vector<Player> playerList;
    for (i = 0; i < count; i++)
        playerList.push_back(players[i]);
    vector<GameStats> statList;
    for (i = 0; i < count; i++)
        statList.push_back(stats[i]);
    vector<GameStats> moreList;
    for (i = 0; i < moreCount; i++)
        moreList.push_back(moreStats[i]);
    ReqRecordGameOutcome* req = new (operator new(sizeof(ReqRecordGameOutcome))) ReqRecordGameOutcome(f4, id, game, playerList, statList, moreList);
    ResRecordGameOutcome* res = new (operator new(sizeof(ResRecordGameOutcome))) ResRecordGameOutcome(context);
    return core->submitRequest(req, res);
}
#endif

}
