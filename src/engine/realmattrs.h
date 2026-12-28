// The RealmService attribute, statistic and player classes, each a handle to its
// implementation. Only what the forwarding members need is declared.
#pragma once

#include "bytestream.h"
#include "realmblob.h"
#include "placementnew.h"

#ifndef REALMATTRS_PLAIN_NEW     // realmservice_handles.cpp allocates and constructs in two steps
// The engine declares operator new as not throwing, so new-expressions check for null.
void* operator new(__SIZE_TYPE__) throw();
#endif

#ifndef SGI_VECTOR_H
// SGI containers, declared only: engine units cannot include the library headers.
template <class T> class allocator {
public:
    allocator() {}
    allocator(const allocator&) {}
    ~allocator() {}
};
template <class T, class Alloc> class _Vector_base;
template <class T, class Alloc>
class _Vector_base {
public:
    _Vector_base(const Alloc&) : start(0), finish(0), endOfStorage(0) {}
    T* start;                   // 0x00
    T* finish;                  // 0x04
    T* endOfStorage;            // 0x08
};

template <class T, class Alloc = allocator<T> >
class vector : public _Vector_base<T, Alloc> {
public:
    explicit vector(const Alloc& a = Alloc()) : _Vector_base<T, Alloc>(a) {}
    vector& operator=(const vector& other);
    void push_back(const T& x)
    {
        if (this->finish != this->endOfStorage) {
            new (this->finish) T(x);
            ++this->finish;
        } else {
            _M_insert_aux(this->finish, x);
        }
    }
    void _M_insert_aux(T* position, const T& x);
};
#endif

namespace RealmService {

enum eRequiredLevel { eRequiredLevel_0 };
enum eGameOutcome { eGameOutcome_0, eGameOutcome_4 = 4 };

class GameAttrsNode {
public:
    GameAttrsNode();
    GameAttrsNode(bool flag, const unsigned short* name, const unsigned short* value);
    GameAttrsNode(const GameAttrsNode& other);
    virtual ~GameAttrsNode();
    GameAttrsNode& operator=(const GameAttrsNode& other);
    bool flag;                  // 0x00
    WString name;               // 0x04
    WString value;              // 0x08
};

class GameStatsNode {
public:
    GameStatsNode();
    GameStatsNode(const unsigned short* name, int value);
    GameStatsNode(const GameStatsNode& other);
    virtual ~GameStatsNode();
    GameStatsNode& operator=(const GameStatsNode& other);
    WString name;               // 0x00
    int value;                  // 0x04
};

class MatchGameNode {
public:
    MatchGameNode();
    MatchGameNode(unsigned int key, eRequiredLevel level);
    MatchGameNode(const MatchGameNode& other);
    virtual ~MatchGameNode();
    MatchGameNode& operator=(const MatchGameNode& other);
    unsigned short type;        // 0x00
    unsigned int key;           // 0x04
    WString text;               // 0x08
    unsigned int number;        // 0x0C
    unsigned int low;           // 0x10
    unsigned int high;          // 0x14
    eRequiredLevel level;       // 0x18
};

class MatchGameAttrsImp {
public:
    MatchGameAttrsImp();
    MatchGameAttrsImp(const MatchGameAttrsImp& other);
    virtual ~MatchGameAttrsImp();
    MatchGameAttrsImp& operator=(const MatchGameAttrsImp& other);
    void addMatchAttr(unsigned int key, const unsigned short* value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int low, unsigned int high, eRequiredLevel level);
    void setNodeList(const vector<MatchGameNode>& list);
    vector<MatchGameNode> nodes;
};

class GameAttrsImp {
public:
    GameAttrsImp();
    GameAttrsImp(const GameAttrsImp& other);
    virtual ~GameAttrsImp();
    GameAttrsImp& operator=(const GameAttrsImp& other);
    void addNode(bool flag, const unsigned short* name, const unsigned short* value);
    void setNodeList(const vector<GameAttrsNode>& list);
    vector<GameAttrsNode> nodes;
};

class GameStatsImp {
public:
    GameStatsImp();
    GameStatsImp(const GameStatsImp& other);
    virtual ~GameStatsImp();
    GameStatsImp& operator=(const GameStatsImp& other);
    void addNode(const unsigned short* name, int value);
    void setNodeList(const vector<GameStatsNode>& list);
    vector<GameStatsNode> nodes;
};

// A plain structure (16 bytes), copied and destroyed inline.
class PlayerImp {
public:
    PlayerImp();
    void setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome);
    WString name;               // 0x00
    unsigned int id;            // 0x04
    bool flag;                  // 0x08
    eGameOutcome outcome;       // 0x0C
};

class MatchGameAttrs {
public:
    MatchGameAttrs();
    MatchGameAttrs(const MatchGameAttrs& other);
    virtual ~MatchGameAttrs();
    MatchGameAttrs& operator=(const MatchGameAttrs& other);
    void addMatchAttr(unsigned int key, const unsigned short* value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int low, unsigned int high, eRequiredLevel level);
    MatchGameAttrsImp* imp;     // 0x00
};

class GameAttrs {
public:
    GameAttrs();
    GameAttrs(const GameAttrs& other);
    virtual ~GameAttrs();
    GameAttrs& operator=(const GameAttrs& other);
    void addAttr(bool flag, const unsigned short* name, const unsigned short* value);
    GameAttrsImp* imp;          // 0x00
};

class GameStats {
public:
    GameStats();
    GameStats(const GameStats& other);
    virtual ~GameStats();
    GameStats& operator=(const GameStats& other);
    void addStat(const unsigned short* name, int value);
    GameStatsImp* imp;          // 0x00
};

class Player {
public:
    Player();
    Player(const Player& other);
    ~Player();
    Player& operator=(const Player& other);
    void setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome);
    PlayerImp* imp;             // 0x00
};

}

namespace Base {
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

void put(ByteStream& stream, const RealmService::MatchGameNode& value);
void put(ByteStream& stream, const RealmService::GameAttrsNode& value);
void put(ByteStream& stream, const RealmService::GameStatsNode& value);
void get(ByteStream::ReadIterator& it, RealmService::MatchGameNode& value);
void get(ByteStream::ReadIterator& it, RealmService::GameAttrsNode& value);
void get(ByteStream::ReadIterator& it, RealmService::GameStatsNode& value);
void put(ByteStream& stream, const RealmService::MatchGameAttrsImp& value);
void put(ByteStream& stream, const RealmService::GameAttrsImp& value);
void put(ByteStream& stream, const RealmService::GameStatsImp& value);
void put(ByteStream& stream, const RealmService::MatchGameAttrs& value);
void put(ByteStream& stream, const RealmService::GameAttrs& value);
void put(ByteStream& stream, const RealmService::GameStats& value);
void put(ByteStream& stream, const RealmService::PlayerImp& value);
void put(ByteStream& stream, const RealmService::Player& value);
void get(ByteStream::ReadIterator& it, RealmService::PlayerImp& value);
void get(ByteStream::ReadIterator& it, RealmService::Player& value);
}
