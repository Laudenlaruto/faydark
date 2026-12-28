#include "wirenumbers.h"
#include "realmattrs.h"

namespace Base {
void get(ByteStream::ReadIterator& it, RealmService::MatchGameAttrsImp& value);
void get(ByteStream::ReadIterator& it, RealmService::GameAttrsImp& value);
void get(ByteStream::ReadIterator& it, RealmService::GameStatsImp& value);


void put(ByteStream& stream, const RealmService::MatchGameAttrs& value)
{
    put(stream, *value.imp);
}

void put(ByteStream& stream, const RealmService::GameAttrs& value)
{
    put(stream, *value.imp);
}

void put(ByteStream& stream, const RealmService::GameStats& value)
{
    put(stream, *value.imp);
}

}

namespace RealmService {

void MatchGameAttrs::addMatchAttr(unsigned int key, const unsigned short* value, eRequiredLevel level)
{
    imp->addMatchAttr(key, value, level);
}

void MatchGameAttrs::addMatchAttr(unsigned int key, unsigned int value, eRequiredLevel level)
{
    imp->addMatchAttr(key, value, level);
}

void MatchGameAttrs::addMatchAttr(unsigned int key, unsigned int low, unsigned int high, eRequiredLevel level)
{
    imp->addMatchAttr(key, low, high, level);
}

void GameAttrs::addAttr(bool flag, const unsigned short* name, const unsigned short* value)
{
    imp->addNode(flag, name, value);
}

void GameStats::addStat(const unsigned short* name, int value)
{
    imp->addNode(name, value);
}

void Player::setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome)
{
    imp->setPlayerInfo(name, id, flag, outcome);
}

void MatchGameAttrsImp::setNodeList(const vector<MatchGameNode>& list)
{
    nodes = list;
}

void GameAttrsImp::setNodeList(const vector<GameAttrsNode>& list)
{
    nodes = list;
}

void GameStatsImp::setNodeList(const vector<GameStatsNode>& list)
{
    nodes = list;
}

MatchGameAttrsImp& MatchGameAttrsImp::operator=(const MatchGameAttrsImp& other)
{
    if (this != &other)
        nodes = other.nodes;
    return *this;
}

GameAttrsImp& GameAttrsImp::operator=(const GameAttrsImp& other)
{
    if (this != &other)
        nodes = other.nodes;
    return *this;
}

GameStatsImp& GameStatsImp::operator=(const GameStatsImp& other)
{
    if (this != &other)
        nodes = other.nodes;
    return *this;
}

}

namespace Base {

// Inlined into the Player serializer.
static inline void putFields(ByteStream& stream, const RealmService::PlayerImp& value)
{
    put(stream, value.name);
    put(stream, (int)value.id);
    put(stream, value.flag);
    put(stream, (short)value.outcome);
}

void put(ByteStream& stream, const RealmService::PlayerImp& value)
{
    putFields(stream, value);
}

void put(ByteStream& stream, const RealmService::Player& value)
{
    putFields(stream, *value.imp);
}

void get(ByteStream::ReadIterator& it, RealmService::PlayerImp& value)
{
    get(it, value.name);
    get(it, value.id);
    get(it, value.flag);
    short outcome;
    get(it, outcome);
    switch (outcome) {
    case 1:
        value.outcome = (RealmService::eGameOutcome)outcome;
        break;
    case 2:
        value.outcome = (RealmService::eGameOutcome)outcome;
        break;
    case 3:
        value.outcome = (RealmService::eGameOutcome)outcome;
        break;
    case 4:
        value.outcome = (RealmService::eGameOutcome)outcome;
        break;
    }
}

void get(ByteStream::ReadIterator& it, RealmService::Player& value)
{
    delete value.imp;
    value.imp = new RealmService::PlayerImp;
    get(it, *value.imp);
}


void get(ByteStream::ReadIterator& it, RealmService::MatchGameAttrs& value)
{
    delete value.imp;
    value.imp = new RealmService::MatchGameAttrsImp;
    get(it, *value.imp);
}

void get(ByteStream::ReadIterator& it, RealmService::GameAttrs& value)
{
    delete value.imp;
    value.imp = new RealmService::GameAttrsImp;
    get(it, *value.imp);
}

void get(ByteStream::ReadIterator& it, RealmService::GameStats& value)
{
    delete value.imp;
    value.imp = new RealmService::GameStatsImp;
    get(it, *value.imp);
}

}
