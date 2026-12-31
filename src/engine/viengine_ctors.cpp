// Constructors of engine classes.
// The classes are partial: only what the constructors touch is declared.
#pragma implementation "viwndconnect.h"
#pragma implementation "viguibutton.h"
#include "viwndconnect.h"
#include "viguibutton.h"
#include "vilist.h"
#include "vifile.h"

extern "C" void *memset(void *, int, unsigned int);

class VIParticleDefinition;
class VIRaster;

class VIParticleSystem {
public:
    VIParticleSystem();

    int f0;
    char pad4[4];
    long f8;
    char pad10[0x34 - 0x10];
    VILList list34;                             // 0x34
    VILList list40;                             // 0x40
    int f4C;
    int f50;
    VIPool<VIParticleDefinition *> definitions; // 0x54
};

VIParticleSystem::VIParticleSystem()
{
    f50 = 0;
    f4C = 0;
    f0 = 0;
    f8 = 0;
}

// What VIParticleSystem counts the users of a definition in.
struct VIParticleShare {
    VIParticleShare() { users = 0; f0 = 0; }

    int f0;
    int users;
};

class VIParticleDefinitionEx {
public:
    enum BLENDMODE { BLENDMODE0 };

    VIParticleDefinitionEx();
    void SetBlendModeEx(BLENDMODE mode) { blendMode = mode; }
    void SetZWriteEx(bool on) { zWrite = on; }
    void SetZTestEx(bool on) { zTest = on; }
    void SetTextureConfigurationEx(int configuration) { textureConfiguration = configuration; }

    char pad[0x2EC];
    BLENDMODE blendMode;                        // 0x2EC
    bool zWrite;                                // 0x2F0
    bool zTest;                                 // 0x2F4
    int textureConfiguration;                   // 0x2F8
};

class VIParticleDefinition : public VIParticleDefinitionEx, public VIParticleShare {
public:
    VIParticleDefinition();

    VIRaster *raster;                           // 0x304
    int state;                                  // 0x308
    int texture;                                // 0x30C
};

// The same render states as the base class starts with, and no render state object or texture yet.
VIParticleDefinition::VIParticleDefinition()
{
    SetBlendModeEx(BLENDMODE0);
    SetZWriteEx(false);
    SetZTestEx(true);
    SetTextureConfigurationEx(1);
    texture = -1;
    raster = 0;
    state = -1;
}

VIGUIButton::VIGUIButton(char const *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store)
    : VIGUIText(name, GUITYPE_BUTTON, renderer, store)
{
    nextPage = 0;
    action = 0;
}

VIGUIDataModel::VIGUIDataModel(char const *name, ModelType type)
{
    SetName(name);
    SetModelType(type);
}

VIFile::VIFile()
{
    handle = -1;
    mode = 0;
    atEnd = 0;
    position = 0;
    filePosition = 0;
    limit = 0;
    length = 0;
    memory = 0;
    pieceCount = 0;
    pieces = 0;
    piece = 0;
    offset = 0;
    reading = 0;
    BufferClear();
    bufferMemory = 0;
    buffer = 0;
}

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

VIWndConnect::VIWndConnect()
{
    smap = -1;
    unknown78C = -1;
    an986 = -1;
    ppp = -1;
    pppoe = -1;
    spduart = -1;
    unknown7A0 = -1;
    child = 0;
    countdown = 0;
    restartRequired = 0;
    failing = 0;
}

VIWnd::VIWnd()
{
    parent = 0;
    app = 0;
    visible = 1;
}
