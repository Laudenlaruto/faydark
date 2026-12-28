#define REALMATTRS_PLAIN_NEW
#include "realmattrs.h"

namespace RealmService {

MatchGameAttrsImp::MatchGameAttrsImp()
{
}

GameAttrsImp::GameAttrsImp()
{
}

GameStatsImp::GameStatsImp()
{
}

MatchGameAttrs::MatchGameAttrs() : imp(new (operator new(sizeof(MatchGameAttrsImp))) MatchGameAttrsImp)
{
}

MatchGameAttrs::MatchGameAttrs(const MatchGameAttrs& other) : imp(new (operator new(sizeof(MatchGameAttrsImp))) MatchGameAttrsImp(*other.imp))
{
}

MatchGameAttrs::~MatchGameAttrs()
{
    delete imp;
}

MatchGameAttrs& MatchGameAttrs::operator=(const MatchGameAttrs& other)
{
    if (this != &other) {
        if (imp) {
            delete imp;
            imp = 0;
        }
        if (other.imp)
            imp = new (operator new(sizeof(MatchGameAttrsImp))) MatchGameAttrsImp(*other.imp);
        else
            imp = new (operator new(sizeof(MatchGameAttrsImp))) MatchGameAttrsImp;
    }
    return *this;
}

GameAttrs::GameAttrs() : imp(new (operator new(sizeof(GameAttrsImp))) GameAttrsImp)
{
}

GameAttrs::GameAttrs(const GameAttrs& other) : imp(new (operator new(sizeof(GameAttrsImp))) GameAttrsImp(*other.imp))
{
}

GameAttrs::~GameAttrs()
{
    delete imp;
}

GameAttrs& GameAttrs::operator=(const GameAttrs& other)
{
    if (this != &other) {
        delete imp;
        if (other.imp)
            imp = new (operator new(sizeof(GameAttrsImp))) GameAttrsImp(*other.imp);
    }
    return *this;
}

GameStats::GameStats() : imp(new (operator new(sizeof(GameStatsImp))) GameStatsImp)
{
}

GameStats::GameStats(const GameStats& other) : imp(new (operator new(sizeof(GameStatsImp))) GameStatsImp(*other.imp))
{
}

GameStats::~GameStats()
{
    delete imp;
}

GameStats& GameStats::operator=(const GameStats& other)
{
    if (this != &other) {
        delete imp;
        if (other.imp)
            imp = new (operator new(sizeof(GameStatsImp))) GameStatsImp(*other.imp);
    }
    return *this;
}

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

Player::Player() : imp(new (operator new(sizeof(PlayerImp))) PlayerImp)
{
}

Player::Player(const Player& other) : imp(new (operator new(sizeof(PlayerImp))) PlayerImp(*other.imp))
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
            imp = new (operator new(sizeof(PlayerImp))) PlayerImp(*other.imp);
    }
    return *this;
}

}
