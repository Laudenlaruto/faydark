// Destructors of containers of owned objects, sprites, zones and sockets.
// The classes are partial: only what the destructors touch is declared.

#include "basicstring.h"

extern "C" void __wrap_free(void *);
extern "C" int printf(const char *, ...);
extern "C" void *memset(void *, int, unsigned int);
extern "C" int sceLibnetTerminate(void *);
extern "C" int close(int);

template <class T> class VIPool {
public:
    ~VIPool();

    char pad[24];
};

template <class T> class VIArray {
public:
    ~VIArray();

    char pad[8];
};

template <class T> class VIVector {
public:
    ~VIVector();

    char pad[12];
};

class VIMatrix44 {
public:
    ~VIMatrix44();

    char pad[64];
};

class VIZoneTree {
public:
    ~VIZoneTree();

    char pad[16];
};

class VISprite {
public:
    char pad0[0x3C];
    virtual void Dummy();
    virtual ~VISprite();
};

struct VIHSpritePlayNode;
struct VIHSpritePlay;
struct VIHSpriteAttachment;
struct VIHSpriteTrigger;
struct VIHSpriteNode;

class VIHSprite : public VISprite {
public:
    virtual ~VIHSprite();
    void Clear();

    VIVector<VIHSpriteNode> nodes;              // 0x40
    VIVector<VIMatrix44> matrices;              // 0x4C
    VIArray<VIHSpriteTrigger> triggers;         // 0x58
    VIPool<VIHSpriteAttachment> attachments;    // 0x60
    VIPool<VIHSpritePlay> plays;                // 0x78
    VIPool<VIHSpritePlayNode> playNodes;        // 0x90
    char padA8[0x140 - 0xA8];
    VIMatrix44 matrix;                          // 0x140
};

VIHSprite::~VIHSprite()
{
    Clear();
}

struct VIRadialFloraSet;
struct VIRadialFloraDist;
struct VIRadialFloraModel;
struct VIZoneStaticTableElem;
struct VIResourceElem;
struct VIZoneRoom;
struct VIVect3;

class VIZone {
public:
    ~VIZone();

    char pad0[0x44];
    VIZoneTree tree;                            // 0x44
    VIArray<VIVect3> vertices;                  // 0x54
    VIArray<VIZoneRoom> rooms;                  // 0x5C
    VIArray<VIResourceElem> resources;          // 0x64
    VIArray<VIZoneStaticTableElem> statics;     // 0x6C
    VIArray<VIRadialFloraModel> floraModels;    // 0x74
    VIArray<VIRadialFloraDist> floraDists;      // 0x7C
    VIArray<VIRadialFloraSet> floraSets;        // 0x84
    char pad8C[4];
    VIMatrix44 matrix;                          // 0x90
};

// NONMATCHING: retail keeps the address of floraModels in a saved register.
#ifdef NONMATCHING
VIZone::~VIZone() {}
#endif

class VIScene {
public:
    void ReleaseActor(int);
};

class VIParticleEmitter {
public:
    ~VIParticleEmitter();
};

class VIMotifBlender {
public:
    ~VIMotifBlender();
};

class VISpellActiveEvent {
public:
    ~VISpellActiveEvent();

    char pad0[0x10];
    VIScene *scene;                             // 0x10
    char pad14[0x78 - 0x14];
    VIParticleEmitter *emitter78;               // 0x78
    VIParticleEmitter *emitter7C;               // 0x7C
    VIMotifBlender *blender;                    // 0x80
    char pad84[0x8C - 0x84];
    int actor8C;                                // 0x8C
    int actor90;                                // 0x90
};

VISpellActiveEvent::~VISpellActiveEvent()
{
    if (actor8C != -1)
        scene->ReleaseActor(actor8C);
    if (actor90 != -1)
        scene->ReleaseActor(actor90);
    delete emitter78;
    delete emitter7C;
    delete blender;
}

class VITCPSocket2 {
public:
    ~VITCPSocket2();
    void Close();
};

struct data_block {
    char pad0[0x10];
    data_block *next;                           // 0x10
};

class BlockAllocator {
public:
    ~BlockAllocator();
    void returnBlock(data_block *);

    struct Node {
        char pad0[0xC];
        char *data;                             // 0xC
        Node *next;                             // 0x10
    };

    Node *head;                                 // 0x0
    int f4;
    int f8;
    int count;                                  // 0xC
};

BlockAllocator::~BlockAllocator()
{
    while (head) {
        Node *node = head;
        head = node->next;
        if (node->data)
            delete[] node->data;
        delete node;
        count--;
    }
}

class TcpConnection {
public:
    ~TcpConnection();
    void Release();

    TcpConnection *next;                        // 0x0
    int f4;
    VITCPSocket2 *socket;                       // 0x8
    char padC[0x30 - 0xC];
    BlockAllocator *allocator;                  // 0x30
    data_block *block;                          // 0x34
    char pad38[0xA8 - 0x38];
    char *buffer;                               // 0xA8
};

TcpConnection::~TcpConnection()
{
    if (buffer)
        delete[] buffer;
    if (socket) {
        socket->Close();
        delete socket;
    }
    while (block) {
        data_block *old = block;
        block = old->next;
        allocator->returnBlock(old);
    }
}

class TcpManager {
public:
    ~TcpManager();

    char pad0[0x6C];
    TcpConnection *connections;                 // 0x6C
    int count;                                  // 0x70
    int socket;                                 // 0x74
    int open;                                   // 0x78
    BlockAllocator allocator;                   // 0x7C
    char *buffer;                               // 0x8C
    char net[4];                                // 0x90
};

// NONMATCHING: retail uses beql for the buffer test.
#ifdef NONMATCHING
TcpManager::~TcpManager()
{
    if (open)
        close(socket);
    while (connections) {
        TcpConnection *connection = connections;
        connections = connection->next;
        connection->Release();
        count--;
    }
    if (buffer) {
        __wrap_free(buffer);
        buffer = 0;
    }
    sceLibnetTerminate(net);
}
#endif

class VIUDPSocket {
public:
    ~VIUDPSocket();
    void Close();

    int f0;
    char *buffer;                               // 0x4
    char net[0x3C];                             // 0x8
    int f44;                                    // 0x44
};

// NONMATCHING: retail keeps buffer in v1 and stores the -1s after the flag test.
#ifdef NONMATCHING
VIUDPSocket::~VIUDPSocket()
{
    Close();
    if (buffer) {
        __wrap_free(buffer);
        buffer = 0;
    }
    sceLibnetTerminate(net);
    f44 = -1;
    f0 = -1;
}
#endif

class VINetworkStatus {
public:
    ~VINetworkStatus();

    char net[0x3C];
    char *buffer;                               // 0x3C
    char info[0x28];                            // 0x40
    int f68;                                    // 0x68
};

VINetworkStatus::~VINetworkStatus()
{
    if (buffer) {
        __wrap_free(buffer);
        buffer = 0;
        printf("a1\n");
        sceLibnetTerminate(this);
        printf("a2\n");
    }
    memset(this, 0, 0x3C);
    memset(info, 0, 0x28);
    f68 = 0;
}

class StringConv {
public:
    ~StringConv();

    String str;
};

StringConv::~StringConv() {}

class VIGUIDataModel {
public:
    VIGUIDataModel();

    char pad0[0x24];
    virtual void Dummy();
    virtual ~VIGUIDataModel() {}
};

class VIGUIStringDataModel : public VIGUIDataModel {
public:
    virtual ~VIGUIStringDataModel();

    char *text;                                 // 0x28
    int selected;                               // 0x2C
};

VIGUIStringDataModel::~VIGUIStringDataModel()
{
    if (text)
        __wrap_free(text);
    selected = -1;
}
