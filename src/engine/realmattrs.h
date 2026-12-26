// The RealmService attribute, statistic and player classes, each a handle to its
// implementation. Only what the forwarding members need is declared.
#pragma once

#include "bytestream.h"

// The engine declares operator new as not throwing, so new-expressions check for null.
void* operator new(__SIZE_TYPE__) throw();

// SGI containers, declared only: engine units cannot include the library headers.
template <class T> class allocator {};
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
};

namespace RealmService {

enum eRequiredLevel { eRequiredLevel_0 };
enum eGameOutcome { eGameOutcome_0 };

class Blob {
public:
    Blob(const unsigned char* source, unsigned int length);
    Blob(const Blob& other);
    ~Blob();
    Blob& operator=(const Blob& other);
    unsigned char* data;        // 0x00
    unsigned int size;          // 0x04
};

class GameAttrsNode;
class GameStatsNode;
class MatchGameNode;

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

class PlayerImp {
public:
    PlayerImp();
    PlayerImp(const PlayerImp& other);
    virtual ~PlayerImp();
    void setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome);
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
    virtual ~Player();
    Player& operator=(const Player& other);
    void setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome);
    PlayerImp* imp;             // 0x00
};

}

namespace Base {
void put(ByteStream& stream, const RealmService::MatchGameAttrsImp& value);
void put(ByteStream& stream, const RealmService::GameAttrsImp& value);
void put(ByteStream& stream, const RealmService::GameStatsImp& value);
void put(ByteStream& stream, const RealmService::MatchGameAttrs& value);
void put(ByteStream& stream, const RealmService::GameAttrs& value);
void put(ByteStream& stream, const RealmService::GameStats& value);
}
