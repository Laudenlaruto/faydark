#include "realmattrs.h"

namespace RealmService {

#ifdef NONMATCHING
// 7/9 aligned: retail keeps a 16-byte frame, likely from the STL vector's allocator temporary.
MatchGameAttrsImp::MatchGameAttrsImp()
{
}
#endif

#ifdef NONMATCHING
// 7/9 aligned: retail keeps a 16-byte frame, likely from the STL vector's allocator temporary.
GameAttrsImp::GameAttrsImp()
{
}
#endif

#ifdef NONMATCHING
// 7/9 aligned: retail keeps a 16-byte frame, likely from the STL vector's allocator temporary.
GameStatsImp::GameStatsImp()
{
}
#endif

MatchGameAttrs::MatchGameAttrs() : imp(new MatchGameAttrsImp)
{
}

MatchGameAttrs::MatchGameAttrs(const MatchGameAttrs& other) : imp(new MatchGameAttrsImp(*other.imp))
{
}

MatchGameAttrs::~MatchGameAttrs()
{
    delete imp;
}

#ifdef NONMATCHING
// 46/47, only beqz/beqzl differ.
MatchGameAttrs& MatchGameAttrs::operator=(const MatchGameAttrs& other)
{
    if (this != &other) {
        delete imp;
        imp = 0;
        if (other.imp)
            imp = new MatchGameAttrsImp(*other.imp);
        else
            imp = new MatchGameAttrsImp;
    }
    return *this;
}
#endif

GameAttrs::GameAttrs() : imp(new GameAttrsImp)
{
}

GameAttrs::GameAttrs(const GameAttrs& other) : imp(new GameAttrsImp(*other.imp))
{
}

GameAttrs::~GameAttrs()
{
    delete imp;
}

#ifdef NONMATCHING
// 34/35, only beqz/beqzl differ.
GameAttrs& GameAttrs::operator=(const GameAttrs& other)
{
    if (this != &other) {
        delete imp;
        if (other.imp)
            imp = new GameAttrsImp(*other.imp);
    }
    return *this;
}
#endif

GameStats::GameStats() : imp(new GameStatsImp)
{
}

GameStats::GameStats(const GameStats& other) : imp(new GameStatsImp(*other.imp))
{
}

GameStats::~GameStats()
{
    delete imp;
}

#ifdef NONMATCHING
// 34/35, only beqz/beqzl differ.
GameStats& GameStats::operator=(const GameStats& other)
{
    if (this != &other) {
        delete imp;
        if (other.imp)
            imp = new GameStatsImp(*other.imp);
    }
    return *this;
}
#endif

PlayerImp::PlayerImp() : id(0), flag(false), outcome(eGameOutcome_4)
{
}

void PlayerImp::setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome)
{
    this->name.assign(name);
    this->id = id;
    this->flag = flag;
    this->outcome = outcome;
}

Player::Player() : imp(new PlayerImp)
{
}

Player::Player(const Player& other) : imp(new PlayerImp(*other.imp))
{
}

Player::~Player()
{
    delete imp;
}

Player& Player::operator=(const Player& other)
{
    if (this != &other) {
        delete imp;
        if (other.imp)
            imp = new PlayerImp(*other.imp);
    }
    return *this;
}

void Player::setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome)
{
    imp->setPlayerInfo(name, id, flag, outcome);
}

}
