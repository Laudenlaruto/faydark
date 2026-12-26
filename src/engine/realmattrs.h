// The RealmService attribute, statistic and player classes, each a handle to its
// implementation. Only what the forwarding members need is declared.
#pragma once

#include "bytestream.h"

// SGI containers, declared only: engine units cannot include the library headers.
template <class T> class allocator;
template <class T, class Alloc = allocator<T> >
class vector {
public:
    vector& operator=(const vector& other);
};

namespace RealmService {

enum eRequiredLevel { eRequiredLevel_0 };
enum eGameOutcome { eGameOutcome_0 };

class GameAttrsNode;
class GameStatsNode;
class MatchGameNode;

class MatchGameAttrsImp {
public:
    MatchGameAttrsImp& operator=(const MatchGameAttrsImp& other);
    void addMatchAttr(unsigned int key, const unsigned short* value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int low, unsigned int high, eRequiredLevel level);
    void setNodeList(const vector<MatchGameNode>& list);
    vector<MatchGameNode> nodes;
};

class GameAttrsImp {
public:
    GameAttrsImp& operator=(const GameAttrsImp& other);
    void addNode(bool flag, const unsigned short* name, const unsigned short* value);
    void setNodeList(const vector<GameAttrsNode>& list);
    vector<GameAttrsNode> nodes;
};

class GameStatsImp {
public:
    GameStatsImp& operator=(const GameStatsImp& other);
    void addNode(const unsigned short* name, int value);
    void setNodeList(const vector<GameStatsNode>& list);
    vector<GameStatsNode> nodes;
};

class PlayerImp {
public:
    void setPlayerInfo(const unsigned short* name, unsigned int id, bool flag, eGameOutcome outcome);
};

class MatchGameAttrs {
public:
    void addMatchAttr(unsigned int key, const unsigned short* value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int low, unsigned int high, eRequiredLevel level);
    MatchGameAttrsImp* imp;     // 0x00
};

class GameAttrs {
public:
    void addAttr(bool flag, const unsigned short* name, const unsigned short* value);
    GameAttrsImp* imp;          // 0x00
};

class GameStats {
public:
    void addStat(const unsigned short* name, int value);
    GameStatsImp* imp;          // 0x00
};

class Player {
public:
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
