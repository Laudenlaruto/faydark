// The RealmService attributes and statistics of games: the values, and the lists of them behind the handles in realmattrs.h.
// Include it behind the declaration of WString and vector: genericapi_core.h in service/, realmattrs.h elsewhere.
#pragma once

namespace RealmService {

enum eRequiredLevel { eRequiredLevel_0 };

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
#ifdef REALM_NODELIST            // only for realmservice_matchgameattrsimp_2.cpp: seen by realmservice_lists.cpp, ~AutoArray<GameStatsNode> differs
    const vector<MatchGameNode>& getNodeList() const;
#endif
    vector<MatchGameNode> nodes; // 0x00
};

class GameAttrsImp {
public:
    GameAttrsImp();
    GameAttrsImp(const GameAttrsImp& other);
    virtual ~GameAttrsImp();
    GameAttrsImp& operator=(const GameAttrsImp& other);
    void addNode(bool flag, const unsigned short* name, const unsigned short* value);
    void setNodeList(const vector<GameAttrsNode>& list);
#ifdef REALM_NODELIST            // only for realmservice_matchgameattrsimp_2.cpp: seen by realmservice_lists.cpp, ~AutoArray<GameStatsNode> differs
    const vector<GameAttrsNode>& getNodeList() const;
#endif
    vector<GameAttrsNode> nodes; // 0x00
};

class GameStatsImp {
public:
    GameStatsImp();
    GameStatsImp(const GameStatsImp& other);
    virtual ~GameStatsImp();
    GameStatsImp& operator=(const GameStatsImp& other);
    void addNode(const unsigned short* name, int value);
    void setNodeList(const vector<GameStatsNode>& list);
#ifdef REALM_NODELIST            // only for realmservice_matchgameattrsimp_2.cpp: seen by realmservice_lists.cpp, ~AutoArray<GameStatsNode> differs
    const vector<GameStatsNode>& getNodeList() const;
#endif
    vector<GameStatsNode> nodes; // 0x00
};

}
