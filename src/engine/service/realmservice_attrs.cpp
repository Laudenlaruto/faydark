// RealmService: what a client asks of a game (MatchGameAttrs), what a game and its players say about themselves (GameAttrs, GameStats). The lists behind
// the handles.
#include "genericapi_core.h"

namespace RealmService {

enum eRequiredLevel { eRequiredLevel_0 };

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

class MatchGameAttrsImp {
public:
    MatchGameAttrsImp();
    MatchGameAttrsImp(const MatchGameAttrsImp& other);
    virtual ~MatchGameAttrsImp();
    MatchGameAttrsImp& operator=(const MatchGameAttrsImp& other);
    void addMatchAttr(unsigned int key, const unsigned short* value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int value, eRequiredLevel level);
    void addMatchAttr(unsigned int key, unsigned int low, unsigned int high, eRequiredLevel level);

    vector<MatchGameNode> nodes; // 0x00
};

class GameAttrsImp {
public:
    GameAttrsImp();
    GameAttrsImp(const GameAttrsImp& other);
    virtual ~GameAttrsImp();
    GameAttrsImp& operator=(const GameAttrsImp& other);
    void addNode(bool flag, const unsigned short* name, const unsigned short* value);

    vector<GameAttrsNode> nodes; // 0x00
};

class GameStatsImp {
public:
    GameStatsImp();
    GameStatsImp(const GameStatsImp& other);
    virtual ~GameStatsImp();
    GameStatsImp& operator=(const GameStatsImp& other);
    void addNode(const unsigned short* name, int value);

    vector<GameStatsNode> nodes; // 0x00
};

MatchGameNode::MatchGameNode(unsigned int key, eRequiredLevel level)
    : key(key), level(level)
{
}

MatchGameNode::MatchGameNode(const MatchGameNode& other)
    : type(other.type), key(other.key), text(other.text), number(other.number), low(other.low), high(other.high), level(other.level)
{
}

MatchGameNode::~MatchGameNode()
{
}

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

MatchGameAttrsImp::MatchGameAttrsImp()
{
}

MatchGameAttrsImp::~MatchGameAttrsImp()
{
}

MatchGameAttrsImp::MatchGameAttrsImp(const MatchGameAttrsImp& other)
    : nodes(other.nodes)
{
}

MatchGameAttrsImp& MatchGameAttrsImp::operator=(const MatchGameAttrsImp& other)
{
    if (this != &other)
        nodes = other.nodes;
    return *this;
}

void MatchGameAttrsImp::addMatchAttr(unsigned int key, const unsigned short* value, eRequiredLevel level)
{
    MatchGameNode node(key, level);
    node.type = 0;
    node.text = value;
    nodes.push_back(node);
}

void MatchGameAttrsImp::addMatchAttr(unsigned int key, unsigned int value, eRequiredLevel level)
{
    MatchGameNode node(key, level);
    node.type = 1;
    node.number = value;
    nodes.push_back(node);
}

void MatchGameAttrsImp::addMatchAttr(unsigned int key, unsigned int low, unsigned int high, eRequiredLevel level)
{
    MatchGameNode node(key, level);
    node.type = 2;
    node.low = low;
    node.high = high;
    nodes.push_back(node);
}

GameAttrsNode::GameAttrsNode(bool flag, const unsigned short* name, const unsigned short* value)
    : flag(flag), name(name), value(value)
{
}

GameAttrsNode::~GameAttrsNode()
{
}

GameAttrsNode::GameAttrsNode(const GameAttrsNode& other)
{
    flag = other.flag;
    name = other.name;
    value = other.value;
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

GameAttrsImp::GameAttrsImp()
{
}

GameAttrsImp::~GameAttrsImp()
{
}

GameAttrsImp::GameAttrsImp(const GameAttrsImp& other)
    : nodes(other.nodes)
{
}

GameAttrsImp& GameAttrsImp::operator=(const GameAttrsImp& other)
{
    if (this != &other)
        nodes = other.nodes;
    return *this;
}

void GameAttrsImp::addNode(bool flag, const unsigned short* name, const unsigned short* value)
{
    nodes.push_back(GameAttrsNode(flag, name, value));
}

GameStatsNode::GameStatsNode(const unsigned short* name, int value)
    : name(name), value(value)
{
}

GameStatsNode::~GameStatsNode()
{
}

GameStatsNode::GameStatsNode(const GameStatsNode& other)
{
    name = other.name;
    value = other.value;
}

GameStatsNode& GameStatsNode::operator=(const GameStatsNode& other)
{
    if (this != &other) {
        name = other.name;
        value = other.value;
    }
    return *this;
}

GameStatsImp::GameStatsImp()
{
}

GameStatsImp::~GameStatsImp()
{
}

GameStatsImp::GameStatsImp(const GameStatsImp& other)
    : nodes(other.nodes)
{
}

GameStatsImp& GameStatsImp::operator=(const GameStatsImp& other)
{
    if (this != &other)
        nodes = other.nodes;
    return *this;
}

void GameStatsImp::addNode(const unsigned short* name, int value)
{
    nodes.push_back(GameStatsNode(name, value));
}

}
