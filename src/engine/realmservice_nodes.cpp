#define BASICSTRING_ASSIGN
#define SGIALLOC_INLINE
#include "sgivector_impl.h"
#include "sgialloc_impl.h"
#include "realmattrs.h"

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

void put(ByteStream& stream, const RealmService::GameAttrsNode& value)
{
    put(stream, value.flag);
    put(stream, value.name);
    put(stream, value.value);
}

void put(ByteStream& stream, const RealmService::GameStatsNode& value)
{
    put(stream, value.name);
    put(stream, value.value);
}

void get(ByteStream::ReadIterator& it, RealmService::GameAttrsNode& value)
{
    get(it, value.flag);
    get(it, value.name);
    get(it, value.value);
}

#ifdef NONMATCHING
// NONMATCHING: retail holds &value.value across the string read, in swapped saved registers.
void get(ByteStream::ReadIterator& it, RealmService::GameStatsNode& value)
{
    get(it, value.name);
    get(it, value.value);
}
#endif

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
