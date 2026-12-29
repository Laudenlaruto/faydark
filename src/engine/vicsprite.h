// VICSprite: a character. The classes are partial.
#ifndef VICSPRITE_H
#define VICSPRITE_H

#include "vimath.h"
#include "vicontainers.h"

enum VISpriteType { VISPRITE_SIMPLE = 1, VISPRITE_HSPRITE = 4, VISPRITE_CSPRITE = 5, VISPRITE_NAME = 6 };
enum VIResourceType { VIRESOURCE_FONT = 12 };
enum VIPlaybackType { VIPLAYBACK_LOOP, VIPLAYBACK_ONCE };
enum VICSpriteAnimID { VICSPRITE_IDLE };
enum VICSpriteAttachSlot {};
enum VICSpriteAttackType { VICSPRITE_ATTACK_NONE = 11 };
enum VICSpriteNodeID {};
enum VICSpriteTextSlot {};
enum VICSpriteArmorSlot { VICSPRITE_HELM = 5 };
enum VICSpriteArmorSet { VICSPRITE_ARMOR_NONE };
enum VICSpriteTint { VICSPRITE_TINT_NONE };
enum VICSpriteNameColor {};
enum VICSpriteSkelType {};
enum VICSpriteRace {};
enum VICSpriteSex {};

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    void Set(const VIColor32 &color)
    {
        r = color.r * (1.0f / 255.0f);
        g = color.g * (1.0f / 255.0f);
        b = color.b * (1.0f / 255.0f);
        a = color.a * (1.0f / 255.0f);
    }
};

class VIScene;
class VISprite;
class VIDictionary;
class VIRaster;
class VICamera;
class VICollide;
class VISoundDevice;
struct VITrailFx;
#ifdef VICSPRITE_EVENTS          // for the files that play its sounds and animations
enum VISOUNDCLASS { VISOUNDCLASS_0 };
#endif

void VITrailFxEnd(VITrailFx *trail);

class VIResource {
public:
    int id;                     // 0x00
    int users;                  // 0x04
};

class VIDictionary {
public:
    int FindTyped(unsigned int id, VIResourceType type, int &index);
    int Remove(VIResource &resource);
};

class VISoundDevice {
public:
    int Stop(int handle);
    int ShareSound(int sound);
    int ReleaseSound(int sound, VIDictionary &dictionary);
#ifdef VICSPRITE_EVENTS
    int Play(int sound, int priority, VISOUNDCLASS soundClass);
    int IsPlaying(int handle);
    void SetPan(int handle, float pan);
    void SetVolume(int handle, float volume);
    void SetPitch(int handle, int pitch);
#endif
};

class VIMaterial {
public:
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int SetLayerColor(int layer, const VIColor32 &color);

    int unknown0[2];
    int layers;                 // 0x08
};

class VIMaterialPal;

class VIRaster {
public:
    VIMaterial *GetMaterialPalEntry(int palette, int index);
    int GetMaterialPalSize(int palette);
    VIMaterialPal *MaterialPal(int palette);
    int CopyMaterialPal(int palette, int hold);
    int ShareMaterialPal(int palette);
    int ReleaseMaterialPal(int palette, VIDictionary &dictionary);
    int ShareSurface(int surface);
    int ReleaseSurface(int surface, VIDictionary &dictionary);
};

class VIParticleDefinition;

class VIParticleSystem {
public:
    VIParticleDefinition *ParticleDefinition(int index);
    int ShareParticleDefinition(int index);
    int ReleaseParticleDefinition(int index, VIDictionary &dictionary);

    int unknown0[24];
};

class VIParticleEmitter {
public:
    int Create(VIParticleSystem *system, VIParticleDefinition *definition);
    void Destroy();

    long unknown0[130];
};

class VIHSpriteAnim {
public:
    VIPlaybackType GetPlayMode() const;
    float GetPlaySpeed() const;
    int GetNumFramesPerNode() const;
};

class VIScene {
public:
    int CreateSprite(VISpriteType type, int hold);
    int CopySprite(int sprite, int hold);
    VISpriteType GetSpriteType(int sprite);
    VISprite *Sprite(int index);
    int ShareSprite(int index);
    int ReleaseSprite(int index);
    VIHSpriteAnim *Animation(int index);
    int ShareAnimation(int index);
    int ReleaseAnimation(int index);
    int ShareRefMap(int index);
    int ReleaseRefMap(int index);
    long GetTime();

    int unknown0[338];
    VIParticleSystem particles; // 0x0548
    int unknown5A8[4476];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
};

class VISprite : public VIResource {
public:
    void CopyBounds(const VISprite &sprite)
    {
        bounds = sprite.bounds;
        sphere = sprite.sphere;
        f30 = sprite.f30;
        type = sprite.type;
    }

    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    float f30;                  // 0x30
    VISpriteType type;          // 0x34
    int shared;                 // 0x38

    virtual ~VISprite();
    virtual int NeedsCopy(VIScene &scene);
};

class VISimpleSprite : public VISprite {
public:
    int GetMaterialPal() const;
    int SetMaterialPal(int palette, VIDictionary &dictionary, VIRaster &raster);
};

class VINameSprite : public VISprite {
public:
    int Init(const char *text, int font, const VIColor32F &color, VIRaster *raster);
    int SetName(const char *text);
    int SetColor(const VIColor32F &color);
};

class VICSpriteCust {
public:
    static int HairNull;
    static int GetHairTexture(int hair);
    static int GetArmorSetTexture(VICSpriteRace race, VICSpriteArmorSet set, VICSpriteTextSlot slot);
    static int GetHelm(VICSpriteArmorSet set);
    static const VIColor32 &GetTintColor(VICSpriteTint tint);
};

struct VIHSpriteAttachment {
    int sprite;                 // 0x00
    int node;                   // 0x04
};

struct VIHSpritePlay {
    int animation;              // 0x00
    int unknown4;
    long unknown8[11];
};

struct VIHSpritePlayNode {
    int unknown0[11];
};

struct VIHSpriteNode {
    int unknown0[64];
};

struct VIHSpriteTrigger {
#ifdef VICSPRITE_EVENTS
    unsigned int id;            // 0x00
    int unknown4[3];
#else
    int unknown0[2];
#endif
};

struct VIHSpriteFrame {
    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

class VIHSprite : public VISprite {
public:
    VIHSprite();
    int Init();
    int Clear();
    int Attach(int sprite, int node, VIScene &scene);
    int AttachSkin(int sprite, VIScene &scene);
    int Detach(int attach, VIScene &scene);
    int EraseAllPlay(VIScene &scene);
    int AddPlay(int animation, VIPlaybackType type, float speed, VIScene &scene);
    int SetPlayFrame(int play, float frame, VIScene &scene);
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
#ifdef VICSPRITE_EVENTS
    int HasTripped(int i);
    int ResetTrigger(int i);
    int FindTrigger(int id, int &index);
    int IsBlendComplete(int i, VIScene &scene);
    int ErasePlay(int index, VIScene &scene);
    int FreezePlayback(int index, VIScene &scene);
    int IsPlaybackStopped(int i);
    int StopPlayback(int play, VIScene &scene);
    int AddInterpolatedPlay(int animation, VIPlaybackType type, float speed, int time, VIScene &scene);
    int AddInterpolatedPlayWithSync(int animation, int with, int time, VIScene &scene);
#endif

    VIVector<VIHSpriteNode> nodes;      // 0x040
    VIVector<VIMatrix44> matrices;      // 0x04C
    VIArray<VIHSpriteTrigger> triggers; // 0x058
    VIPool<VIHSpriteAttachment> attachments;    // 0x060
    VIPool<VIHSpritePlay> plays;        // 0x078
    VIPool<VIHSpritePlayNode> playNodes;    // 0x090
    VIQuat rotation;            // 0x0A8
    int unknownB8[6];
    float scale;                // 0x0D0
    VIVect3 center;             // 0x0D4
    VIVect3 blendCenter;        // 0x0E0
    VIHSpriteFrame from;        // 0x0EC
    VIHSpriteFrame transform;   // 0x10C
    int unknown12C[21];
    int refMap;                 // 0x180
    int animation;              // 0x184
    int unknown188[2];
};

#ifdef VICSPRITE_EVENTS
struct VICSpritePartEmitter {
    int definition;             // 0x000: -1 for none
    int unknown4[3];
    int emitter[248];           // 0x010: a VIParticleEmitter
    // enums, by the order of the copies in VICSprite::Copy
    enum BIND { BIND_NONE, BIND_EVENT } bound;  // 0x3F0: BIND_EVENT if an event of an animation starts it
    int unknown3F4;
    int unknown3F8;
    enum KIND { KIND0 } unknown3FC;
    VICSpriteAnimID animation;  // 0x400
    unsigned int trigger;       // 0x404
    int unknown408[2];
    long started;               // 0x410
    int unknown418[2];
};
#else
struct VICSpritePartEmitter {
    int definition;             // 0x00: -1 for none
    int unknown4[3];
    VIParticleEmitter emitter;  // 0x10
};
#endif

class VICSprite : public VIHSprite {
public:
    // What the two halves of the body play, and what is heard.
    struct AnimInfo {
        int animation[2];       // 0x00: -1 for none
        float speed;            // 0x08
        VIPlaybackType type;    // 0x0C
        int priority[2];        // 0x10
        int sound[2];           // 0x18: -1 for none
        float f20[2];
        float f28[2];
        int soundChannel;       // 0x30
    };
    struct TextSlot {
        unsigned int flags;     // 0x00: 1 while a robe covers it
        int material;           // 0x04: -1 for none
        int layer;              // 0x08
        int texture;            // 0x0C
        VICSpriteArmorSet set;  // 0x10
        VICSpriteTint tint;     // 0x14
    };
    struct Item {
        int node;               // 0x00: -1 for none
        VICSpriteAttackType type;   // 0x04
        int sprite;             // 0x08: -1 for none
    };
    struct Playing {
        VICSpriteAnimID animation;  // 0x00
        int play;               // 0x04: -1 for none
        VIPlaybackType f8;
        int sound;              // 0x0C: -1 for none
    };
    struct Sound {
        int sound;              // 0x00: -1 for none
        float volume;           // 0x04
        int handle;             // 0x08: -1 for none
    };

    struct Look {
        Look() { f18 = 0.0f; f1C = 0.0f; at.Set(0.0f, 0.0f, 0.0f); up.Set(0.0f, 0.0f, 0.0f); }
        void Set(const VIVect3 &newAt, const VIVect3 &newUp, float a, float b) { at = newAt; up = newUp; f18 = a; f1C = b; }

        VIVect3 at;             // 0x00
        VIVect3 up;             // 0x0C
        float f18;
        float f1C;
    };

    int Init(VICSpriteSkelType newSkeleton, VICSpriteRace newRace, VICSpriteSex newSex, float newScale, int holds);
    int Clear();
    int SetDefaults(VIScene &scene);
    int SetAnimPriorities();
    int SetAnimSoundChannels();
    int SetName(const char *name, VICSpriteNameColor color, VIScene &scene);
    int SetArmorSlot(VICSpriteArmorSlot slot, VICSpriteArmorSet set, VICSpriteTint tint, VIScene &scene);
    int SetHair(int hair, int length, int tail, VIScene &scene);
    int SetHelm(VICSpriteArmorSet set, VICSpriteTint tint, VIScene &scene);
    int AttachItem(int sprite, VICSpriteAttachSlot slot, VICSpriteAttackType type, int item, VIScene &scene);
    int DetachItem(VICSpriteAttachSlot slot, VIScene &scene);
    int CreateParticleEmitters(VIScene &scene);
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    int Share(VIScene &scene, VIRaster *raster);

#ifdef VICSPRITE_EVENTS
    int Process(VICamera &camera, const VIVect3 &at, VIScene &scene);
    int SetAnimation(VICSpriteAnimID animation, int half, VIScene &scene);
    int SetItemAction(int slot, VIScene &scene);
    int SetDefaultEntries();
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    int CalcVolumeAndPan(VICamera &camera, const VIVect3 &at, float &volume, float &pan);

    // BPU and BPL: of the upper and the lower half of the body
    static const unsigned int PrimSoundRefID, PrimSoundBPURefID, PrimSoundBPLRefID;
    static const unsigned int SecSoundRefID, SecSoundBPURefID, SecSoundBPLRefID;
    static const unsigned int Particle1RefID, Particle1BPURefID, Particle1BPLRefID;
    static const unsigned int Particle2RefID, Particle2BPURefID, Particle2BPLRefID;

#endif
    VIArray<VICSpritePartEmitter> &Emitters() { return emitters; }
    const float &AnimSpeed(VICSpriteAnimID id) const { return animations[id].speed; }
    const VIPlaybackType &AnimType(VICSpriteAnimID id) const { return animations[id].type; }

    static unsigned int FontResourceID;
    static VIColor32 NameColors[3];

    int flags;                  // 0x0190: 1 if it holds items
    VICSpriteSkelType skeleton; // 0x0194: 1 for two halves with animations of their own
    VICSpriteRace race;         // 0x0198
    VICSpriteSex sex;           // 0x019C
    int palette;                // 0x01A0
    int bonds;                  // 0x01A4: a VIRefMap
    AnimInfo animations[66];    // 0x01A8
    int skin;                   // 0x0F10
    int nodeIDs[9];             // 0x0F14: 3 for the name, 8 for the helm
    TextSlot textSlots[19];     // 0x0F38
#ifdef VICSPRITE_HAIR           // for the file that copies the three at once
    struct Hair { int hair, length, tail; } hair;   // 0x1100
#else
    int hair;                   // 0x1100
    int hairLength;             // 0x1104
    int hairTail;               // 0x1108
#endif
    Item items[3];              // 0x110C
    int attached[6];            // 0x1130: the items, 3 the skin, 4 the name, 5 the helm
    Look look;                  // 0x1148
    int dead;                   // 0x1168
    Playing before[2];          // 0x116C
    Playing playing[2];         // 0x118C
    int unknown11AC;
    long blink;                 // 0x11B0
    long f11B8;
    int f11C0;
    VIColor32F f11C4;
    int unknown11D4;
    long f11D8;
    VITrailFx *trail;           // 0x11E0
    int f11E4;
    int lastAction;             // 0x11E8
    int nextAction;             // 0x11EC
    Sound sound;                // 0x11F0
    long f1200;
    VIArray<VICSpritePartEmitter> emitters; // 0x1208
};

#endif
