#include "realmattrs.h"

namespace Base {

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
