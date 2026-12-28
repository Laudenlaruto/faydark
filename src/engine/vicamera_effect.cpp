// srs/VICameraEffect, srs/VINameSprite, srs/VICSpriteCust and others: small functions. The classes are partial.

struct VIVect3 {
    float x, y, z;

    VIVect3 &operator=(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; return *this; }
};

struct VIColor32F {
    float r, g, b, a;

    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VICameraEffect {
public:
    void BeginManual(const VIVect3 &position, const VIVect3 &target, float seconds);

    char pad0[0x14];
    VIVect3 f14;
    VIVect3 f20;
    float progress;             // 0x2C
    float speed;                // 0x30
};

void VICameraEffect::BeginManual(const VIVect3 &position, const VIVect3 &target, float seconds)
{
    f14 = position;
    f20 = target;
    if (seconds == 0.0f) {
        speed = 0.0f;
        progress = 1.0f;
    } else {
        progress = 0.0f;
        speed = 1.0f / seconds;
    }
}

class VINameSprite {
public:
    int Clear();

    char pad0[0x30];
    float f30;
    int f34;
    char pad38[0x40 - 0x38];
    int font;                   // 0x40
    char name[0x20];            // 0x44
    VIColor32F color;           // 0x64
};

int VINameSprite::Clear()
{
    f30 = 22.0f;
    f34 = 6;
    font = -1;
    name[0] = 0;
    color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    return 0;
}

extern "C" void scePrintf(const char *format, ...);
extern int D_01190BD0;

#ifdef NONMATCHING
// 12/14 aligned.
void McErrSetMode(int mode)
{
    scePrintf("McErrSetMode (Mode = %d)\n", mode);
    D_01190BD0 = mode;
}
#endif

enum VICSpriteTextSlot { VICSpriteTextSlot0, VICSpriteTextSlot3 = 3 };
enum VICSpriteTint { VICSpriteTint0 };
class VIColor32 {
public:
    unsigned char r, g, b, a;
};

class VICSpriteCust {
public:
    static int GetRobeTexture(int robe, VICSpriteTextSlot slot);
    static VIColor32 &GetTintColor(VICSpriteTint tint);

    static int Robe[4][2];
    static VIColor32 Tints[];
};

int VICSpriteCust::GetRobeTexture(int robe, VICSpriteTextSlot slot)
{
    if (robe >= 4)
        robe = 0;
    if (slot == VICSpriteTextSlot0)
        return Robe[robe][0];
    if (slot == VICSpriteTextSlot3)
        return Robe[robe][1];
    return -1;
}

#ifdef NONMATCHING
// 4/6 aligned.
VIColor32 &VICSpriteCust::GetTintColor(VICSpriteTint tint)
{
    return Tints[tint];
}
#endif
