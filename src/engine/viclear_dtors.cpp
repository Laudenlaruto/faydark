// Destructors of engine classes built on a base class or a list of members.
// The classes are partial: only what the destructors touch is declared.

class VIWnd {
public:
    char pad0[0x20];
    virtual void Dummy();
    virtual ~VIWnd();
};

class VIWindowManager : public VIWnd {
public:
    virtual ~VIWindowManager();
};

VIWindowManager::~VIWindowManager() {}

class VIWndEdit : public VIWnd {
public:
    virtual ~VIWndEdit();

    char pad24[0x1A8 - 0x24];
    char *text;                                 // 0x1A8
    int f1AC;
    char *undo;                                 // 0x1B0
};

VIWndEdit::~VIWndEdit()
{
    if (text)
        delete[] text;
    if (undo)
        delete[] undo;
}

class VISprite {
public:
    char pad0[0x3C];
    virtual void Dummy();
    virtual ~VISprite();
};

class VINameSprite : public VISprite {
public:
    virtual ~VINameSprite();
    void Clear();
};

VINameSprite::~VINameSprite()
{
    Clear();
}

class VISound {
public:
    char pad0[0xC];
    virtual void Dummy();
    virtual ~VISound();
};

class VIXm : public VISound {
public:
    virtual ~VIXm();
    void Destroy();
};

VIXm::~VIXm()
{
    Destroy();
}

class VIWave : public VISound {
public:
    virtual ~VIWave();
    void Deallocate();
};

VIWave::~VIWave()
{
    Deallocate();
}

class VIGUIObject {
public:
    char pad0[0x94];
    virtual void Dummy();
    virtual ~VIGUIObject();
};

class VIGUIStringDataModel {
public:
    ~VIGUIStringDataModel();

    char pad[0x10];
};

class VIGUIText : public VIGUIObject {
public:
    virtual ~VIGUIText();

    char pad98[0xCC - 0x98];
    VIGUIStringDataModel model;                 // 0xCC
};

VIGUIText::~VIGUIText() {}

class VIFile {
public:
    ~VIFile();

    char pad[0x230];
};

class VIObjFile {
public:
    ~VIObjFile();
    void Close();

    VIFile file;
    int open;                                   // 0x230
};

VIObjFile::~VIObjFile()
{
    if (open)
        Close();
}

template <class K, class V> class VIMap {
public:
    ~VIMap();

    char pad[8];
};

template <class T> class VIPool {
public:
    ~VIPool();

    char pad[0x18];
};

struct VILoaderTrans;

class VIESFParse {
public:
    ~VIESFParse();

    char pad[0x684 - 0x258];
};

class VILoader {
public:
    ~VILoader();
    void Clear();

    char pad0[8];
    VIObjFile file;                             // 0x8
    char pad23C[0x258 - 8 - sizeof(VIObjFile)];
    VIESFParse parse;                           // 0x258
    VIPool<VILoaderTrans> pool;                 // 0x684
    VIMap<unsigned int, int> map;              // 0x69C
};

VILoader::~VILoader()
{
    Clear();
}

class VIMatrix44 {
public:
    ~VIMatrix44();

    char pad[0x40];
};

class VILList {
public:
    ~VILList();

    char pad[0xC];
};

class VIBolt {
public:
    char pad0[0x5D0];
    VIMatrix44 matrix;                          // 0x5D0
};

class VILightning {
public:
    ~VILightning();

    char pad0[0x20];
    VIMatrix44 matrix;                          // 0x20
    char pad60[0x70 - 0x60];
    VIBolt bolts[4];                            // 0x70
};

VILightning::~VILightning() {}

class VIAtmosphere {
public:
    ~VIAtmosphere();

    char pad0[0x14];
    VILList list14;                             // 0x14
    char pad20[4];
    VILList list24;                             // 0x24
    char pad30[0x500 - 0x30];
    VIMatrix44 matrix500;                       // 0x500
    VIMatrix44 matrix540;                       // 0x540
    VIMatrix44 matrix580;                       // 0x580
    char pad5C0[0x1160 - 0x5C0];
    VILList list1160;                           // 0x1160
    char pad116C[4];
    VILList list1170;                           // 0x1170
};

VIAtmosphere::~VIAtmosphere() {}

#define MEMBER(name, size) \
    class name {           \
    public:                \
        ~name();           \
        char pad[size];    \
    };

MEMBER(VIRaster, 0x5270 - 0x610)
MEMBER(VICollide, 0x54D0 - 0x5270)
MEMBER(VIDictionary, 0x56A8 - 0x5690)
MEMBER(VISoundDevice, 0x6830 - 0x56A8)
MEMBER(VIScene, 0xB3F0 - 0x6830)
MEMBER(VIUI, 0xB448 - 0xB3F0)
MEMBER(VIFader, 0xB470 - 0xB448)
MEMBER(VIPad, 0xB4D0 - 0xB470)
MEMBER(VIKeyboard, 0xB798 - 0xB4D0)
MEMBER(VIWndGenericRenderer, 0x15408 - 0xB820)
MEMBER(VIWndEula, 0x10)

class VIStation {
public:
    ~VIStation();

    char pad0[0x610];
    VIRaster raster;                            // 0x610
    VICollide collide;                          // 0x5270
    VIMatrix44 matrix54D0;
    VIMatrix44 matrix5510;
    VIMatrix44 matrix5550;
    VIMatrix44 matrix5590;
    char pad55D0[0x5690 - 0x55D0];
    VIDictionary dictionary;                    // 0x5690
    VISoundDevice sound;                        // 0x56A8
    VIScene scene;                              // 0x6830
    VIUI ui;                                    // 0xB3F0
    VIFader fader;                              // 0xB448
    VIPad input;                                // 0xB470
    VIKeyboard keyboard;                        // 0xB4D0
    VIWindowManager windows;                    // 0xB798
    char padWm[0xB820 - 0xB798 - sizeof(VIWindowManager)];
    VIWndGenericRenderer renderer;              // 0xB820
    VIWndEula eula;                             // 0x15408
};

VIStation::~VIStation() {}
