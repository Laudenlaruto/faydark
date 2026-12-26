// Constructors of the loader, two sprites and the camera effect. The classes
// are partial: only what the constructors touch is declared.

class VIObjFile {
public:
    VIObjFile();

    char pad[0x250];
};

class VIESFParse {
public:
    VIESFParse();

    char pad[0x428];
};

struct VILoaderTrans;

template <class T> class VIPool {
public:
    VIPool();

    char pad[0x18];
};

template <class K, class V> class VIMap {
public:
    VIMap();

    char pad[0x14];
};

class VILoader {
public:
    VILoader();

    int f0;
    int f4;
    VIObjFile file;                             // 0x8
    VIESFParse parse;                           // 0x258
    int f680;
    VIPool<VILoaderTrans> transactions;         // 0x684
    VIMap<unsigned int, int> map;               // 0x69C
    int f6B0;
    char pad6B4[4];
    int f6B8;
    int f6BC;
    int f6C0;
};

VILoader::VILoader()
{
    f0 = 0;
    f4 = 0;
    f680 = -1;
    f6BC = 0;
    f6C0 = 0;
    f6B8 = 0;
    f6B0 = 0;
}

class VISprite {
public:
    VISprite();

    char pad0[0x34];
    int type;                                   // 0x34
    int f38;

    virtual void Dummy();
};

class VISoundSprite : public VISprite {
public:
    VISoundSprite();

    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    float f54;
};

// NONMATCHING: the member stores are scheduled in another order.
#ifdef NONMATCHING
VISoundSprite::VISoundSprite()
{
    f54 = 1.0f;
    type = 9;
    f40 = -1;
    f48 = 0x10000000;
    f50 = 1;
    f44 = -1;
    f4C = 0;
}
#endif

struct VIVect3 {
    VIVect3() { x = 0; y = 0; z = 0; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }

    float x, y, z;
};

struct VIGroupMember {
    int f0;
    VIVect3 low;                                // 0x4
    int f10;
    VIVect3 high;                               // 0x14
};

class VIGroupSprite : public VISprite {
public:
    VIGroupSprite();

    char pad40[4];
    VIGroupMember members[5];                   // 0x44
};

VIGroupSprite::VIGroupSprite()
{
    type = 11;
}

class VICameraEffect {
public:
    VICameraEffect();
    void Reset();

    char pad0[0x14];
    VIVect3 low;                                // 0x14
    VIVect3 high;                               // 0x20
    float f2C;
    float f30;
};

VICameraEffect::VICameraEffect()
{
    Reset();
    f2C = 0;
    f30 = 0;
}
