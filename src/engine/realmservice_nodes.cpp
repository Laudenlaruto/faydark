#define BASICSTRING_ASSIGN
#define SGIALLOC_INLINE
#include "sgivector_impl.h"
#include "sgialloc_impl.h"
#include "wirenumbers.h"
#include "realmattrs.h"
#include "userstats.h"

// First in the unit: retail's vector code below knows it already.
template void* __malloc_alloc_template<0>::_S_oom_malloc(size_t);

namespace Base {

// Kept in this unit: declaring these in bytestream.h changes the code of other units' string destructors.
inline void put(ByteStream& stream, unsigned short v)
{
    stream.put(&v, sizeof(v));
}

inline void put(ByteStream& stream, unsigned int v)
{
    stream.put(&v, sizeof(v));
}

void put(ByteStream& stream, const RealmService::MatchGameNode& value)
{
    put(stream, value.type);
    put(stream, value.key);
    put(stream, value.text);
    put(stream, value.number);
    put(stream, value.low);
    put(stream, value.high);
    put(stream, (short)value.level);
}

void get(ByteStream::ReadIterator& it, RealmService::MatchGameNode& value)
{
    get(it, value.type);
    get(it, value.key);
    get(it, value.text);
    get(it, value.number);
    get(it, value.low);
    get(it, value.high);
    short level;
    get(it, level);
    switch (level) {
    case 0:
        value.level = (RealmService::eRequiredLevel)0;
        break;
    case 1:
        value.level = (RealmService::eRequiredLevel)level;
        break;
    case 2:
        value.level = (RealmService::eRequiredLevel)level;
        break;
    case 3:
        value.level = (RealmService::eRequiredLevel)level;
        break;
    }
}

void put(ByteStream& stream, const RealmService::UserStats& value)
{
    put(stream, value.level);
    put(stream, value.f4);
    put(stream, value.f8);
    put(stream, value.fC);
    put(stream, value.f10);
    put(stream, value.f14);
    put(stream, value.f18);
    put(stream, value.f1C);
    put(stream, value.f20);
    put(stream, value.f24);
    put(stream, value.f28);
    put(stream, value.f2C);
    put(stream, value.f30);
}

void get(ByteStream::ReadIterator& it, RealmService::UserStats& value)
{
    get(it, value.level);
    get(it, value.f4);
    get(it, value.f8);
    get(it, value.fC);
    get(it, value.f10);
    get(it, value.f14);
    get(it, value.f18);
    get(it, value.f1C);
    get(it, value.f20);
    get(it, value.f24);
    get(it, value.f28);
    get(it, value.f2C);
    get(it, value.f30);
}

}

namespace RealmService {

void GameStatsImp::addNode(const unsigned short* name, int value)
{
    nodes.push_back(GameStatsNode(name, value));
}

void GameAttrsImp::addNode(bool flag, const unsigned short* name, const unsigned short* value)
{
    nodes.push_back(GameAttrsNode(flag, name, value));
}

GameStatsNode::GameStatsNode() {}

MatchGameNode::MatchGameNode() {}

GameAttrsNode::GameAttrsNode() {}

MatchGameNode::MatchGameNode(unsigned int key, eRequiredLevel level) : key(key), level(level) {}

GameStatsNode::GameStatsNode(const unsigned short* name, int value) : name(name), value(value) {}

GameAttrsNode::GameAttrsNode(bool flag, const unsigned short* name, const unsigned short* value)
    : flag(flag), name(name), value(value) {}

MatchGameNode::MatchGameNode(const MatchGameNode& other)
    : type(other.type), key(other.key), text(other.text), number(other.number), low(other.low),
      high(other.high), level(other.level) {}

GameStatsNode::GameStatsNode(const GameStatsNode& other)
{
    name = other.name;
    value = other.value;
}

GameAttrsNode::GameAttrsNode(const GameAttrsNode& other)
{
    flag = other.flag;
    name = other.name;
    value = other.value;
}

MatchGameNode::~MatchGameNode() {}

GameStatsNode::~GameStatsNode() {}

GameAttrsNode::~GameAttrsNode() {}

MatchGameNode& MatchGameNode::operator=(const MatchGameNode& other)
{
    if (this != &other) {
        type = other.type;
        key = other.key;
        text = other.text;
        number = other.number;
        low = other.low;
        high = other.high;
        level = other.level;
    }
    return *this;
}

GameStatsNode& GameStatsNode::operator=(const GameStatsNode& other)
{
    if (this != &other) {
        name = other.name;
        value = other.value;
    }
    return *this;
}

GameAttrsNode& GameAttrsNode::operator=(const GameAttrsNode& other)
{
    if (this != &other) {
        flag = other.flag;
        name = other.name;
        value = other.value;
    }
    return *this;
}

}

using namespace RealmService;

template void vector<GameAttrsNode>::_M_insert_aux(GameAttrsNode*, const GameAttrsNode&);
template void vector<GameStatsNode>::_M_insert_aux(GameStatsNode*, const GameStatsNode&);
template vector<MatchGameNode>& vector<MatchGameNode>::operator=(const vector<MatchGameNode>&);
template vector<GameAttrsNode>& vector<GameAttrsNode>::operator=(const vector<GameAttrsNode>&);
template vector<GameStatsNode>& vector<GameStatsNode>::operator=(const vector<GameStatsNode>&);
