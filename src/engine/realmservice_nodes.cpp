#define BASICSTRING_ASSIGN
#include "realmattrs.h"

namespace Base {

// Kept in this unit: declaring these in bytestream.h changes the code of other units' string destructors.
// A bool is four bytes in memory and one byte on the wire.
inline void put(ByteStream& stream, const bool& v)
{
    stream.put(&v, sizeof(char));
}

inline void get(ByteStream::ReadIterator& it, bool& v)
{
    it.stream->get(&v, it, sizeof(char));
    it.pos += sizeof(char);
}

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

#ifdef NONMATCHING
// NONMATCHING: one instruction off: retail has bnez where the first string release gets bnezl.
GameStatsNode::GameStatsNode(const GameStatsNode& other)
{
    name = other.name;
    value = other.value;
}
#endif

#ifdef NONMATCHING
// NONMATCHING: 129/131: retail has bnez where two of the string releases get bnezl.
GameAttrsNode::GameAttrsNode(const GameAttrsNode& other)
{
    flag = other.flag;
    name = other.name;
    value = other.value;
}
#endif

MatchGameNode::~MatchGameNode() {}

GameStatsNode::~GameStatsNode() {}

#ifdef NONMATCHING
// NONMATCHING: one instruction off: retail has bnez where the first string release gets bnezl.
GameAttrsNode::~GameAttrsNode() {}
#endif

#ifdef NONMATCHING
// NONMATCHING: one instruction off: retail has bnez where the first string release gets bnezl.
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
#endif

#ifdef NONMATCHING
// NONMATCHING: one instruction off: retail has bnez where the first string release gets bnezl.
GameStatsNode& GameStatsNode::operator=(const GameStatsNode& other)
{
    if (this != &other) {
        name = other.name;
        value = other.value;
    }
    return *this;
}
#endif

#ifdef NONMATCHING
// NONMATCHING: 99/101: the same bnez/bnezl difference.
GameAttrsNode& GameAttrsNode::operator=(const GameAttrsNode& other)
{
    if (this != &other) {
        flag = other.flag;
        name = other.name;
        value = other.value;
    }
    return *this;
}
#endif

}
