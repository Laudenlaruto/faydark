// Constructors of engine classes.
// The classes are partial: only what the constructors touch is declared.

extern "C" void *memset(void *, int, unsigned int);

class VILList {
public:
    VILList();

    char pad[0xC];
};

template <class K> class VISet {
public:
    VISet();

    char pad[0x14];
};

template <class T> class VIPool {
public:
    VIPool();

    char pad[0x18];
};

class VIWnd {
public:
    VIWnd();

    VISet<VIWnd *> children;                    // 0x0
    int f14;
    int f18;
    int f1C;

    virtual void Dummy();
    virtual ~VIWnd();
};

VIWnd::VIWnd()
{
    f14 = 0;
    f18 = 0;
    f1C = 1;
}

class VIParticleDefinition;

class VIParticleSystem {
public:
    VIParticleSystem();

    int f0;
    char pad4[4];
    char names[0x34 - 8];
    VILList list34;                             // 0x34
    VILList list40;                             // 0x40
    int f4C;
    int f50;
    VIPool<VIParticleDefinition *> definitions; // 0x54
};

// NONMATCHING: retail zeroes the 0x2C bytes at 8 inline.
#ifdef NONMATCHING
VIParticleSystem::VIParticleSystem()
{
    memset(names, 0, sizeof(names));
    f0 = 0;
    f4C = 0;
    f50 = 0;
}
#endif

struct VIParticleRange {
    VIParticleRange() { last = 0; first = 0; }

    int first;
    int last;
};

class VIParticleDefinitionEx {
public:
    VIParticleDefinitionEx();

    char pad[0x2EC];
};

class VIParticleDefinition : public VIParticleDefinitionEx {
public:
    VIParticleDefinition();

    int f2EC;
    int f2F0;
    int f2F4;
    int f2F8;
    VIParticleRange range;                      // 0x2FC
    int f304;
    int f308;
    int f30C;
};

// NONMATCHING: the scheduler orders the last seven stores differently.
#ifdef NONMATCHING
VIParticleDefinition::VIParticleDefinition()
{
    f2F4 = 1;
    f2F8 = 1;
    f308 = -1;
    f2EC = 0;
    f2F0 = 0;
    f30C = -1;
    f304 = 0;
}
#endif

class VIWndGenericRenderer;
class VIGUIDataStore;
enum GUIType { GUIText, GUIType1, GUIType2, GUIType3, GUIButton, GUIType5 };

class VIGUIObject {
public:
    char pad0[0x94];
    virtual void Dummy();
    virtual ~VIGUIObject();
};

class VIGUIText : public VIGUIObject {
public:
    VIGUIText(char const *name, GUIType type, VIWndGenericRenderer *renderer, VIGUIDataStore *store);

    virtual ~VIGUIText();

    char pad98[0x104 - 0x98];
};

class VIGUIButton : public VIGUIText {
public:
    VIGUIButton(char const *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store);

    int f104;
    int f108;
};

VIGUIButton::VIGUIButton(char const *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store)
    : VIGUIText(name, GUIButton, renderer, store)
{
    f104 = 0;
    f108 = 0;
}

enum ModelType { ModelType0 };

class VIGUIDataModel {
public:
    VIGUIDataModel(char const *name, ModelType type);
    void SetName(char const *name);
    void SetModelType(ModelType type);

    char pad0[0x24];
    virtual void Dummy();
    virtual ~VIGUIDataModel();
};

VIGUIDataModel::VIGUIDataModel(char const *name, ModelType type)
{
    SetName(name);
    SetModelType(type);
}

class VIFile {
public:
    VIFile();
    void BufferClear();

    int handle;                                 // 0x0
    int f4;
    int f8;
    int fC;
    char buffer10[0x20];                        // 0x10
    int f30;
    int f34;
    int f38;
    int f3C;
    char buffer40[0x30];                        // 0x40
    int f70;
    char pad74[0xB8 - 0x74];
    int fB8;
    int fBC;
};

// NONMATCHING: retail zeroes both buffers inline.
#ifdef NONMATCHING
VIFile::VIFile()
{
    handle = -1;
    f4 = 0;
    f8 = 0;
    memset(buffer10, 0, sizeof(buffer10));
    f30 = 0;
    f34 = 0;
    f38 = 0;
    f3C = 0;
    memset(buffer40, 0, sizeof(buffer40));
    BufferClear();
    f70 = 0;
    fB8 = 0;
    fBC = 0;
}
#endif

struct VIVect3 {
    VIVect3() { x = 0; y = 0; z = 0; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }

    float x, y, z;
};

class VIEnvRay {
public:
    VIEnvRay();

    VIVect3 start;                              // 0x0
    VIVect3 end;                                // 0xC
    VIVect3 direction;                          // 0x18
    char pad24[8];
    int f2C;
    int f30;
    int f34;
    char pad38[4];

    virtual void Dummy();
    virtual ~VIEnvRay();
};

VIEnvRay::VIEnvRay()
{
    f34 = 1;
    f30 = 0;
    f2C = 0xF;
}

class VICollBuffer {
public:
    VICollBuffer();
    void Clear();

    int f0;
    int f4;
    char pad8[0x14 - 8];
    VIVect3 low;                                // 0x14
    VIVect3 high;                               // 0x20
    char pad2C[0x58 - 0x2C];
    int f58;
};

VICollBuffer::VICollBuffer()
{
    f4 = 0;
    f0 = 0;
    f58 = 0;
    low.Set(0, 0, 0);
    high.Set(0, 0, 0);
    Clear();
}

class VIWndMessage {
public:
    VIWndMessage();

    char pad[0x470];
};

class VIUIWindow {
public:
    VIUIWindow();

    char pad[0x170];
};

class VIWndConnect : public VIWnd {
public:
    VIWndConnect();

    char pad24[4];
    VIWndMessage message;                       // 0x28
    VIUIWindow window498;                       // 0x498
    VIUIWindow window608;                       // 0x608
    int f778;
    char pad77C[0x788 - 0x77C];
    int f788;
    int f78C;
    int f790;
    int f794;
    int f798;
    int f79C;
    int f7A0;
    int f7A4;
    int f7A8;
    int f7AC;
};

VIWndConnect::VIWndConnect()
{
    f788 = -1;
    f78C = -1;
    f790 = -1;
    f794 = -1;
    f798 = -1;
    f79C = -1;
    f7A0 = -1;
    f778 = 0;
    f7A4 = 0;
    f7A8 = 0;
    f7AC = 0;
}
