// RealmService: the requests that carry a game's players and their attributes.
// Members are named by offset: their meaning is not known.
#pragma once

#pragma interface
#include "sgivector_impl.h"
#include "genericapi.h"
#include "realmattrs.h"
#include "autoarray.h"

namespace RealmService {

class ReqStartGame : public GenericAPI::GenericRequest {
public:
    ReqStartGame(unsigned int session, const WString& a1C, bool a20, unsigned int a24,
                 const vector<Player, allocator<Player> >& players, const GameAttrs& attrs,
                 const vector<GameAttrs, allocator<GameAttrs> >& playerAttrs);
    ~ReqStartGame();
    void pack(Base::ByteStream& stream);
    int f18;                                // 0x18
    WString str1C;                          // 0x1C
    bool f20;                               // 0x20
    int f24;                                // 0x24
    Base::AutoArray<Player> players;        // 0x28
    GameAttrs attrs;                        // 0x38
    Base::AutoArray<GameAttrs> playerAttrs; // 0x40
};

class ReqRecordGameOutcome : public GenericAPI::GenericRequest {
public:
    ReqRecordGameOutcome(unsigned int session, const WString& a1C, unsigned int a20,
                         const vector<Player, allocator<Player> >& players,
                         const vector<GameStats, allocator<GameStats> >& stats,
                         const vector<GameStats, allocator<GameStats> >& moreStats);
    ~ReqRecordGameOutcome();
    void pack(Base::ByteStream& stream);
    int f18;                                // 0x18
    WString str1C;                          // 0x1C
    int f20;                                // 0x20
    Base::AutoArray<Player> players;        // 0x24
    Base::AutoArray<GameStats> stats;       // 0x34
    Base::AutoArray<GameStats> moreStats;   // 0x44
};

}
