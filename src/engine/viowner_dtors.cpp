// Destructors of engine classes that release their resources and then their members.
// The classes are partial: only what the destructors touch is declared.

template <class T> class VIArray {
public:
    ~VIArray();

    char pad[8];
};

template <class T> class VIPool {
public:
    ~VIPool();

    char pad[0x18];
};

class VILList {
public:
    ~VILList();

    char pad[0xC];
};

class VIMatrix33 {
public:
    ~VIMatrix33();

    char pad[0x24];
};

class VIMatrix44 {
public:
    ~VIMatrix44();

    char pad[0x40];
};

class VILNode {
public:
    ~VILNode() { if (list) Remove(); }
    void Remove();

    char pad0[0x10];
    void *list;                                 // 0x10
};

struct VIZoneNode;
struct VIZoneLeaf;
struct VIWorldNode;
struct VIWorldLeaf;
struct VIVect3;
class VICollBuffer;
class VIParticleMotif;

class VIZoneRoom {
public:
    ~VIZoneRoom();
    void Clear();

    char pad0[0x3C];
    VIArray<int> first;                         // 0x3C
    VIArray<int> second;                        // 0x44
};

class VIZoneTree {
public:
    ~VIZoneTree();
    void Clear();

    VIArray<VIZoneNode> nodes;                  // 0x00
    VIArray<VIZoneLeaf> leaves;                 // 0x08
};

class VIWorldTree {
public:
    ~VIWorldTree();
    void Clear();

    VIArray<VIWorldNode> nodes;                 // 0x00
    VIArray<VIWorldLeaf> leaves;                // 0x08
};

class VISpellEventList {
public:
    ~VISpellEventList() { Destroy(); }
    void Destroy();

    char pad[0xC];
};

class VISpellEffect {
public:
    ~VISpellEffect();
    void Destroy();

    char pad0[0xC];
    VISpellEventList events1;                   // 0x0C
    VISpellEventList events2;                   // 0x18
    VISpellEventList events3;                   // 0x24
};

class VITrailFx {
public:
    ~VITrailFx();
    void Clear();

    char pad0[0x1C];
    VILList first;                              // 0x1C
    VILList second;                             // 0x28
};

class VICollide {
public:
    ~VICollide();
    void Close();

    char pad0[0x10];
    VIMatrix44 first;                           // 0x10
    VIMatrix44 second;                          // 0x50
    char pad90[0x210 - 0x90];
    VIPool<VICollBuffer *> buffers;             // 0x210
};

struct VIVertexArrays {
    VIArray<VIVect3> first;
    VIArray<VIVect3> second;
};

class VIQueryTriList {
public:
    ~VIQueryTriList();
    void Clear();

    char pad0[0xC];
    VIVertexArrays vertices;                    // 0x0C
};

class VIParticleAttributes {
public:
    ~VIParticleAttributes();

    char pad[4];
};

class VIParticleEmitter {
public:
    ~VIParticleEmitter();
    void Destroy();

    char pad0[0x28];
    VIMatrix33 orientation;                     // 0x28
    char pad4C[0x60 - 0x4C];
    VIMatrix44 transform;                       // 0x60
    VILList first;                              // 0xA0
    char padAC[0xB0 - 0xAC];
    VILList second;                             // 0xB0
    VIParticleAttributes attributes;            // 0xBC
};

class VIParticleDefinitionEx {
public:
    ~VIParticleDefinitionEx();

    char pad0[0x2D4];
    VIPool<VIParticleMotif *> motifs;           // 0x2D4
};

class VISpellEffectDriver {
public:
    ~VISpellEffectDriver();
    void Destroy();

    char pad0[0x48];
    VILList events;                             // 0x48
};

class VIMotifBlender : public VILNode {
public:
    ~VIMotifBlender();
};

VIZoneRoom::~VIZoneRoom()
{
    Clear();
}

VIZoneTree::~VIZoneTree()
{
    Clear();
}

VIWorldTree::~VIWorldTree()
{
    Clear();
}

VISpellEffect::~VISpellEffect()
{
    Destroy();
}

VITrailFx::~VITrailFx()
{
    Clear();
}

VICollide::~VICollide()
{
    Close();
}

VIQueryTriList::~VIQueryTriList()
{
    Clear();
}

VIParticleEmitter::~VIParticleEmitter()
{
    Destroy();
}

VIParticleDefinitionEx::~VIParticleDefinitionEx()
{
}

VISpellEffectDriver::~VISpellEffectDriver()
{
    Destroy();
}

VIMotifBlender::~VIMotifBlender()
{
}
