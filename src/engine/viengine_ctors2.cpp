// Constructors of engine classes holding arrays, lists and vectors.
// The classes are partial: only what the constructors touch is declared.

class VILList {
public:
    VILList();

    char pad[0xC];
};

class VILNode {
public:
    VILNode();

    char pad[0x28];
};

template <class T> class VIArray {
public:
    VIArray();

    char pad[8];
};

template <class T> class VIPool {
public:
    VIPool();

    char pad[0x18];
};

struct VIVect3 {
    VIVect3() { x = 0; y = 0; z = 0; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }

    float x, y, z;
};

struct VIVect4 {
    VIVect4() { x = 0; y = 0; z = 0; w = 0; }

    float x, y, z, w;
};

struct VIBox {
    VIBox() { low.Set(0, 0, 0); high.Set(0, 0, 0); }

    VIVect3 low, high;
};

class VIPrimBuffer {
public:
    VIPrimBuffer();
    void Clear();

    int f0;
    int f4;
    char pad8[0x14 - 8];
    VIBox box;                                  // 0x14
    char pad2C[4];
    VIVect4 sphere;                             // 0x30
    char pad40[0x68 - 0x40];
    int f68;
};

VIPrimBuffer::VIPrimBuffer()
{
    f4 = 0;
    f0 = 0;
    f68 = 0;
    Clear();
}

class VIZoneRoom {
public:
    VIZoneRoom();
    void Clear();

    int f0;
    VIBox box;                                  // 0x4
    char pad1C[0x3C - 0x1C];
    VIArray<int> array3C;                       // 0x3C
    VIArray<int> array44;                       // 0x44
    char pad4C[0x74 - 0x4C];
    int f74;
};

VIZoneRoom::VIZoneRoom()
{
    f74 = 0;
    Clear();
}

struct VISpellEffect;

class VISpellEffectSystem {
public:
    VISpellEffectSystem();

    char pad0[0x64];
    VILList list64;                             // 0x64
    VILList list70;                             // 0x70
    char pad7C[4];
    VILNode nodes[24];                          // 0x80
    char pad440[4];
    int f444;
    char pad448[0x458 - 0x448];
    VIPool<VISpellEffect *> effects;            // 0x458
};

VISpellEffectSystem::VISpellEffectSystem()
{
    f444 = 0;
}

struct VIVect3Array {
    int id;
};

class VIQueryTriList {
public:
    VIQueryTriList();

    int f0;
    int f4;
    int f8;
    VIArray<VIVect3> vertices;                  // 0xC
    VIArray<VIVect3> normals;                   // 0x14
    VIVect3 point;                              // 0x1C
    char pad28[4];
    VIVect4 planes[6];                          // 0x2C
};

VIQueryTriList::VIQueryTriList()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
}

// NONMATCHING: the stores before the id loop are scheduled differently, and
// retail reuses one register for the loop count.
#ifdef NONMATCHING
class VISpellEffectDriver {
public:
    VISpellEffectDriver();

    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int ids[8];                                 // 0x14
    char pad34[0x48 - 0x34];
    VILList list;                               // 0x48
    int f54;
    int f58;
    int f5C;
};

VISpellEffectDriver::VISpellEffectDriver()
{
    f0 = 0;
    f4 = 0;
    f10 = 0;
    f54 = 0;
    f58 = 0;
    f5C = 0;
    f8 = fC = -1;
    for (int i = 7; i >= 0; i--)
        ids[i] = -1;
}
#endif

void *operator new(unsigned int) throw();

class VIGUIDataStore;
class VIWndGenericRenderer;
enum GUIType { GUIType0, GUIType1, GUIToggle };

class VIGUIToggleDataModel {
public:
    VIGUIToggleDataModel();

    char pad[0x2C];
};

class VIGUIObject {
public:
    VIGUIObject(char const *name, GUIType type, VIWndGenericRenderer *renderer, VIGUIDataStore *store);

    char pad0[0x28];
    VIGUIToggleDataModel *model;                // 0x28
    char pad2C[0x94 - 0x2C];

    virtual void Dummy();
    virtual ~VIGUIObject();
};

class VIGUIToggleButton : public VIGUIObject {
public:
    VIGUIToggleButton(char const *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store);

    int f98;
};

VIGUIToggleButton::VIGUIToggleButton(char const *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store)
    : VIGUIObject(name, GUIToggle, renderer, store), f98(0)
{
    model = new VIGUIToggleDataModel;
}
