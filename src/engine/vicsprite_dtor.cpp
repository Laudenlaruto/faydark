// VICSprite destructor.

class VICSpritePartEmitter;

struct VIColor32 {
    unsigned char r, g, b, a;
    VIColor32(int ar, int ag, int ab, int aa) { r = ar; g = ag; b = ab; a = aa; }
};

extern "C" {
unsigned int VIHashRefID(const char *name);
unsigned int VIHashResourceID(const char *name);
}

template <class T>
class VIArray {
public:
    ~VIArray();

    char pad[8];
};

class VISpriteLayout {
public:
    char pad0[0x3C];
};

class VIHSprite : public VISpriteLayout {
public:
    virtual void Dummy();
    virtual ~VIHSprite();
};

class VICSprite : public VIHSprite {
public:
    virtual void Dummy();
    virtual ~VICSprite();
    void Clear();

    static const unsigned int PrimSoundRefID;
    static const unsigned int PrimSoundBPURefID;
    static const unsigned int PrimSoundBPLRefID;
    static const unsigned int SecSoundRefID;
    static const unsigned int SecSoundBPURefID;
    static const unsigned int SecSoundBPLRefID;
    static const unsigned int Particle1RefID;
    static const unsigned int Particle1BPURefID;
    static const unsigned int Particle1BPLRefID;
    static const unsigned int Particle2RefID;
    static const unsigned int Particle2BPURefID;
    static const unsigned int Particle2BPLRefID;
    static unsigned int FontResourceID;
    static VIColor32 NameColors[3];

    char pad40[0x11C8];
    VIArray<VICSpritePartEmitter> mEmitters;
};

const unsigned int VICSprite::PrimSoundRefID = VIHashRefID("Primary Sound");
const unsigned int VICSprite::PrimSoundBPURefID = VIHashRefID("Primary Sound_BPU");
const unsigned int VICSprite::PrimSoundBPLRefID = VIHashRefID("Primary Sound_BPL");
const unsigned int VICSprite::SecSoundRefID = VIHashRefID("Secondary Sound");
const unsigned int VICSprite::SecSoundBPURefID = VIHashRefID("Secondary Sound_BPU");
const unsigned int VICSprite::SecSoundBPLRefID = VIHashRefID("Secondary Sound_BPL");
const unsigned int VICSprite::Particle1RefID = VIHashRefID("Particle 1");
const unsigned int VICSprite::Particle1BPURefID = VIHashRefID("Particle 1_BPU");
const unsigned int VICSprite::Particle1BPLRefID = VIHashRefID("Particle 1_BPL");
const unsigned int VICSprite::Particle2RefID = VIHashRefID("Particle 2");
const unsigned int VICSprite::Particle2BPURefID = VIHashRefID("Particle 2_BPU");
const unsigned int VICSprite::Particle2BPLRefID = VIHashRefID("Particle 2_BPL");
unsigned int VICSprite::FontResourceID = VIHashResourceID("Arial");
VIColor32 VICSprite::NameColors[3] = { VIColor32(212, 192, 111, 255), VIColor32(100, 175, 220, 255), VIColor32(90, 255, 80, 255) };

VICSprite::~VICSprite()
{
    Clear();
}
