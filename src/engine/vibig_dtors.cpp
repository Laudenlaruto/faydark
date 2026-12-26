// Destructors of the large engine objects: scene, setup, renderer and interface.
// The classes are partial: only what the destructors touch is declared.

#include "basicstring.h"

extern "C" void __wrap_free(void *);
extern "C" int printf(const char *, ...);

template <class T> class VIArray {
public:
    ~VIArray();

    char pad[8];
};

template <class T> class VIVector {
public:
    ~VIVector();

    char pad[8];
};

template <class T> class VIPool {
public:
    ~VIPool();

    char pad[8];
};

template <class T> class VIList {
public:
    ~VIList();
    int Begin() const;
    int End() const;
    int Erase(int it);

    char pad[8];
};

class VIMatrix44 {
public:
    ~VIMatrix44();

    char pad[4];
};

class VIWorld {
public:
    ~VIWorld();

    char pad[4];
};

class VIParticleSystem {
public:
    ~VIParticleSystem();

    char pad[4];
};

class VIAtmosphere {
public:
    ~VIAtmosphere();

    char pad[4];
};

class VIQueryTriList {
public:
    ~VIQueryTriList();

    char pad[4];
};

class VISpellEffectSystem {
public:
    ~VISpellEffectSystem();

    char pad[4];
};

class VIRaster {
public:
    ~VIRaster();

    char pad[4];
};

class VICollide {
public:
    ~VICollide();

    char pad[4];
};

class VIDictionary {
public:
    ~VIDictionary();

    char pad[4];
};

class VISoundDevice {
public:
    ~VISoundDevice();

    char pad[4];
};

class VIUI {
public:
    ~VIUI();

    char pad[4];
};

class VIFader {
public:
    ~VIFader();

    char pad[4];
};

class VIPad {
public:
    ~VIPad();

    char pad[4];
};

class VIWindowManager {
public:
    ~VIWindowManager();

    char pad[4];
};

class VIWndSplash {
public:
    ~VIWndSplash();

    char pad[4];
};

class VIWndPatcher {
public:
    ~VIWndPatcher();

    char pad[4];
};

class VIWndDnas {
public:
    ~VIWndDnas();

    char pad[4];
};

class VIWndEula {
public:
    ~VIWndEula();

    char pad[4];
};

class VIWndLegal {
public:
    ~VIWndLegal();

    char pad[4];
};

struct VIActor {
    int id;
};

struct VISprite {
    int id;
};

struct VIHSpriteAnim {
    int id;
};

struct VIRefMap {
    int id;
};

struct VIStaticLighting {
    int id;
};

struct VIClipEntry {
    int id;
};

struct VIPlane {
    int id;
};

struct VIVect3 {
    int id;
};

struct VISceneDisplayElem {
    int id;
};

class VIScene {
public:
    ~VIScene();
    void Clear();

    struct VISceneOccup {
        int id;
    };

    char pad0[0x4 - 0x0];
    VIWorld world;                            // 0x4
    char pad8[0x3CC - 0x8];
    VIList<VIActor> actors;                   // 0x3CC
    char pad3D4[0x3D8 - 0x3D4];
    VIList<VISceneOccup> occups;              // 0x3D8
    char pad3E0[0x3E4 - 0x3E0];
    VIPool<VISprite *> sprites;               // 0x3E4
    char pad3EC[0x3FC - 0x3EC];
    VIPool<VIHSpriteAnim *> anims;            // 0x3FC
    char pad404[0x414 - 0x404];
    VIPool<VIRefMap *> refMaps;               // 0x414
    char pad41C[0x42C - 0x41C];
    VIPool<VIStaticLighting *> lightings;     // 0x42C
    char pad434[0x450 - 0x434];
    VIArray<int> array450;                    // 0x450
    VIVector<VISceneDisplayElem> display;     // 0x458
    char pad460[0x490 - 0x460];
    VIMatrix44 matrix490;                     // 0x490
    char pad494[0x4D0 - 0x494];
    VIMatrix44 matrix4D0;                     // 0x4D0
    char pad4D4[0x514 - 0x4D4];
    VIArray<VIClipEntry> clips;               // 0x514
    char pad51C[0x520 - 0x51C];
    VIArray<VIVect3> points520;               // 0x520
    char pad528[0x52C - 0x528];
    VIArray<VIPlane> planes;                  // 0x52C
    VIArray<VIVect3> points534;               // 0x534
    VIArray<VIVect3> points53C;               // 0x53C
    char pad544[0x548 - 0x544];
    VIParticleSystem particles;               // 0x548
    char pad54C[0x640 - 0x54C];
    VIAtmosphere atmosphere;                  // 0x640
    char pad644[0x17F0 - 0x644];
    VIQueryTriList query;                     // 0x17F0
    char pad17F4[0x1B70 - 0x17F4];
    VISpellEffectSystem effects;              // 0x1B70
};

VIScene::~VIScene()
{
    Clear();
}

class VISetup {
public:
    ~VISetup();

    VIRaster raster;                          // 0x0
    char pad4[0x4C60 - 0x4];
    VICollide collide;                        // 0x4C60
    char pad4C64[0x4EC0 - 0x4C64];
    VIMatrix44 matrix4EC0;                    // 0x4EC0
    char pad4EC4[0x4F00 - 0x4EC4];
    VIMatrix44 matrix4F00;                    // 0x4F00
    char pad4F04[0x4F40 - 0x4F04];
    VIMatrix44 matrix4F40;                    // 0x4F40
    char pad4F44[0x4F80 - 0x4F44];
    VIMatrix44 matrix4F80;                    // 0x4F80
    char pad4F84[0x5080 - 0x4F84];
    VIDictionary dictionary;                  // 0x5080
    char pad5084[0x5098 - 0x5084];
    VISoundDevice sound;                      // 0x5098
    char pad509C[0x6220 - 0x509C];
    VIScene scene;                            // 0x6220
    char padUI[0xADE0 - 0x6220 - sizeof(VIScene)];
    VIUI ui;                                  // 0xADE0
    char padADE4[0xAE38 - 0xADE4];
    VIFader fader;                            // 0xAE38
    char padAE3C[0xAE58 - 0xAE3C];
    VIPad input;                              // 0xAE58
    char padAE5C[0xAF64 - 0xAE5C];
    VIWindowManager windows;                  // 0xAF64
    char padAF68[0xAFE8 - 0xAF68];
    VIWndSplash splash;                       // 0xAFE8
    char padAFEC[0xD5B0 - 0xAFEC];
    VIWndPatcher patcher;                     // 0xD5B0
    char padD5B4[0x12060 - 0xD5B4];
    VIWndDnas dnas;                           // 0x12060
    char pad12064[0x12D68 - 0x12064];
    VIWndEula eula;                           // 0x12D68
    char pad12D6C[0x15390 - 0x12D6C];
    VIWndLegal legal;                         // 0x15390
};

VISetup::~VISetup() {}

class Encryptor {
public:
    String key;                                 // 0x0
    String text;                                // 0x4
    String result;                              // 0x8

    virtual void Dummy();
    virtual ~Encryptor();
};

// NONMATCHING: retail has bnez where this build emits bnezl.
#ifdef NONMATCHING
Encryptor::~Encryptor() {}
#endif

class VIUDPSocket {
public:
    ~VIUDPSocket();

    char pad[0x48];
};

namespace RealmService {

class RealmGatewayAPI {
public:
    char pad0[8];

    virtual void Dummy();
    virtual ~RealmGatewayAPI();
};

}

class VIRealmInterface : public RealmService::RealmGatewayAPI {
public:
    virtual ~VIRealmInterface();

    char padC[0xD44 - 0xC];
    VIUDPSocket socket;                         // 0xD44
    char padD8C[0x10BC - 0xD8C];
    String names[100];                          // 0x10BC
    String values[100];                         // 0x124C
};

VIRealmInterface::~VIRealmInterface() {}

class VIGUIObject {
public:
    char pad0[0x94];
    virtual ~VIGUIObject();
};

class VIGUISelectionGrid {
public:
    int columns;                                // 0x0
    int rows;                                   // 0x4
    int f8;
    int fC;
    char **items;                               // 0x10

    virtual ~VIGUISelectionGrid()
    {
        if (items) {
            for (int i = 0; i < columns; i++) {
                if (items[i]) {
                    delete[] items[i];
                    items[i] = 0;
                }
            }
            delete[] items;
        }
        rows = -1;
        columns = -1;
        f8 = 0;
        fC = 0;
        items = 0;
    }
};

class VIGUIPage {
public:
    char pad0[0x40];
    VIList<VIGUIObject *> objects;              // 0x40
    char pad48[0x4C - 0x40 - sizeof(VIList<VIGUIObject *>)];
    VIGUISelectionGrid grid;                    // 0x4C
    char pad64[0x68 - 0x4C - sizeof(VIGUISelectionGrid)];
    VIGUIObject *popup;                         // 0x68
    char pad6C[0x78 - 0x6C];

    virtual ~VIGUIPage();
    void InternalInit();
};

// NONMATCHING: retail keeps this in s3 and the list address in s4 (swapped here).
#ifdef NONMATCHING
VIGUIPage::~VIGUIPage()
{
    printf("Page destructor for %s\n", this);
    for (int it = objects.Begin(); it != objects.End();) {
        VIGUIObject *object = *(VIGUIObject **)it;
        it = objects.Erase(it);
        delete object;
    }
    if (popup) {
        delete popup;
        popup = 0;
    }
    InternalInit();
}
#endif
