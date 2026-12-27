// The RealmService game requests: constructors and serializers.
#include "realmservice_gamerequests.h"

namespace RealmService {
ReqStartGame::ReqStartGame(unsigned int session, const WString& a1C, bool a20, unsigned int a24,
                           const vector<Player, allocator<Player> >& a28, const GameAttrs& a38,
                           const vector<GameAttrs, allocator<GameAttrs> >& a40)
    : GenericRequest(0x23), f18(session), str1C(a1C), f20(a20), f24(a24), attrs(a38)
{
    players.values = a28;
    playerAttrs.values = a40;
}

void ReqStartGame::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, f20);
    Base::put(stream, f24);
    players.pack(stream);
    Base::put(stream, attrs);
    playerAttrs.pack(stream);
}

ReqRecordGameOutcome::ReqRecordGameOutcome(unsigned int session, const WString& a1C, unsigned int a20,
                                           const vector<Player, allocator<Player> >& a24,
                                           const vector<GameStats, allocator<GameStats> >& a34,
                                           const vector<GameStats, allocator<GameStats> >& a44)
    : GenericRequest(0x1A), f18(session), str1C(a1C), f20(a20)
{
    players.values = a24;
    stats.values = a34;
    moreStats.values = a44;
}

void ReqRecordGameOutcome::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, f20);
    players.pack(stream);
    stats.pack(stream);
    moreStats.pack(stream);
}
}
