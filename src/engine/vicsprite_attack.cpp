// VICSprite: blows, death, robes and what is in the hands. The classes are partial.
#include "vicontainers.h"

enum VICSpriteAnimID {};
enum VICSpriteAttachSlot {};
enum VICSpriteTextSlot {};
enum VICSpriteArmorSlot {};
enum VICSpriteArmorSet {};
enum VICSpriteTint {};
enum VIPlaybackType { VIPLAYBACK_LOOP, VIPLAYBACK_ONCE };
enum VISpriteType { VISPRITE_HSPRITE = 4 };

class VIScene;
class VIDictionary;
class VIRaster;
struct VIColor32;

class VISoundDevice {
public:
    int Stop(int handle);
};

class VIHSpriteAnim {
public:
    int GetNumFramesPerNode() const;
};

class VIMaterial {
public:
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int SetLayerColor(int layer, const VIColor32 &color);
};

class VIRaster {
public:
    VIMaterial *GetMaterialPalEntry(int palette, int index);
};

class VICSpriteCust {
public:
    static int GetRobeTexture(int robe, VICSpriteTextSlot slot);
    static const VIColor32 &GetTintColor(VICSpriteTint tint);
};

struct VIHSpritePlay {
    int animation;              // 0x00
    int unknown4;
    long unknown8[11];
};

class VIHSprite {
public:
    int GetAttachSprite(int attach) const;
    int EraseAllPlay(VIScene &scene);
    int AddPlay(int animation, VIPlaybackType type, float speed, VIScene &scene);
    int ErasePlay(int play, VIScene &scene);
    int SetPlayFrame(int play, float frame, VIScene &scene);

    int unknown0[30];
    VIPool<VIHSpritePlay> plays;    // 0x078
    int unknown90[61];
    int animation;              // 0x184
};

class VIScene {
public:
    VISpriteType GetSpriteType(int sprite);
    VIHSprite *Sprite(int index);
    VIHSpriteAnim *Animation(int index);

    char unknown0[0x4B98];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
};

class VICSprite : public VIHSprite {
public:
    struct AnimInfo {
        float speed;            // 0x00
        VIPlaybackType type;    // 0x04
        int unknown8[8];
        int soundChannel;       // 0x28
        int unknown2C[2];
    };
    struct TextSlot {
        int flags;              // 0x00: 1 while a robe covers it
        int material;           // 0x04
        int layer;              // 0x08
        int unknownC;
        VICSpriteArmorSet set;  // 0x10
        VICSpriteTint tint;     // 0x14
    };
    struct AttachSlot {
        int weapon;             // 0x00
        int unknown4[2];
    };
    struct Playing {
        VICSpriteAnimID animation;  // 0x00
        int play;               // 0x04: -1 for none
        int unknown8;
        int sound;              // 0x0C: -1 for none
    };

    int SetAttackAction(VICSpriteAttachSlot slot, VIScene &scene);
    int SetAttackAltAction(VICSpriteAttachSlot slot, VIScene &scene);
    int SetDeath(int isDead, int now, VIScene &scene);
    int SetRobe(int wears, int robe, VICSpriteTint tint, VIScene &scene);
    int SetItemAction(int slot, VIScene &scene);
    int SetAnimSoundChannels();
    int SetAnimation(VICSpriteAnimID animation, int slot, VIScene &scene);
    int SetLocomotion(VICSpriteAnimID animation, VIScene &scene);
    int SetArmorSlot(VICSpriteArmorSlot slot, VICSpriteArmorSet set, VICSpriteTint tint, VIScene &scene);

    int f188[3];
    int skeleton;               // 0x194: 1 for two halves with animations of their own
    int f198[2];
    int palette;                // 0x1A0
    int f1A4[3];
    AnimInfo animations[64];    // 0x1B0
    int unknownEB0[34];
    TextSlot textSlots[19];     // 0x0F38
    int unknown1100[4];
    AttachSlot attachSlots[2];  // 0x1110
    int unknown1128[2];
    int leftItem;               // 0x1130
    int rightItem;              // 0x1134
    int unknown1138[12];
    int dead;                   // 0x1168
    Playing before[2];          // 0x116C
    Playing playing[2];         // 0x118C
    int unknown11AC[15];
    int lastAction;             // 0x11E8
    int nextAction;             // 0x11EC

    // One number for every action that was started.
    int StartAction(VICSpriteAnimID action, VIScene &scene)
    {
        if (skeleton == 1) {
            if (SetAnimation(action, 0, scene))
                lastAction = nextAction;
            if (SetAnimation(action, 1, scene) < 0)
                return -1;
        } else {
            if (SetAnimation(action, 0, scene))
                lastAction = nextAction;
        }
        nextAction++;
        return nextAction - 1;
    }
};

int VICSprite::SetAttackAction(VICSpriteAttachSlot slot, VIScene &scene)
{
    if ((unsigned int)slot >= 2)
        return -1;
    int action;
    if (attachSlots[0].weapon == 2 || attachSlots[0].weapon == 4 || attachSlots[0].weapon == 6) {
        switch (attachSlots[0].weapon) {
        case 2:
            action = 26;
            break;
        case 4:
            action = 42;
            break;
        case 6:
            action = 29;
            break;
        default:
            return -1;
        }
    } else {
        switch (attachSlots[slot].weapon) {
        case 11:
            if (slot == 0)
                action = 23;
            else
                action = 22;
            break;
        case 1:
            if (slot == 0)
                action = 25;
            else
                action = 24;
            break;
        case 3:
            if (slot == 0)
                action = 41;
            else
                action = 40;
            break;
        case 5:
            if (slot == 0)
                action = 28;
            else
                action = 27;
            break;
        case 7:
            action = 31;
            break;
        case 9:
            action = 33;
            break;
        case 8:
            if (slot == 0)
                action = 35;
            else
                action = 32;
            break;
        case 10:
            action = 36;
            break;
        default:
            return -1;
        }
    }
    return StartAction((VICSpriteAnimID)action, scene);
}

int VICSprite::SetAttackAltAction(VICSpriteAttachSlot slot, VIScene &scene)
{
    if ((unsigned int)slot >= 2)
        return -1;
    int action;
    if (attachSlots[0].weapon == 2 || attachSlots[0].weapon == 4 || attachSlots[0].weapon == 6 || attachSlots[0].weapon == 9) {
        switch (attachSlots[0].weapon) {
        case 2:
            action = 42;
            break;
        case 4:
            action = 29;
            break;
        case 6:
            action = 26;
            break;
        case 9:
            action = 33;
            break;
        default:
            return -1;
        }
    } else {
        switch (attachSlots[slot].weapon) {
        case 1:
            if (slot == 0)
                action = 41;
            else
                action = 40;
            break;
        case 3:
            if (slot == 0)
                action = 28;
            else
                action = 27;
            break;
        case 5:
        case 11:
            if (slot == 0)
                action = 25;
            else
                action = 24;
            break;
        case 7:
            action = 31;
            break;
        case 8:
            if (slot == 0)
                action = 35;
            else
                action = 32;
            break;
        case 10:
            action = 36;
            break;
        default:
            return -1;
        }
    }
    return StartAction((VICSpriteAnimID)action, scene);
}

#ifdef NONMATCHING
// 114/115: retail has bltzl where ours has bltz.
int VICSprite::SetDeath(int isDead, int now, VIScene &scene)
{
    VISoundDevice *sound = scene.sound;
    dead = isDead;
    if (!isDead)
        return 0;
    int i;
    if (now) {
        for (i = 0; i < 2; i++) {
            if (playing[i].play != -1) {
                if (ErasePlay(playing[i].play, scene) < 0)
                    return -1;
                if (sound && playing[i].sound != -1) {
                    sound->Stop(playing[i].sound);
                    playing[i].sound = -1;
                }
                playing[i].play = -1;
                playing[i].animation = (VICSpriteAnimID)0;
            }
            if (before[i].play != -1) {
                if (ErasePlay(before[i].play, scene) < 0)
                    return -1;
                if (sound && before[i].sound != -1) {
                    sound->Stop(before[i].sound);
                    before[i].sound = -1;
                }
                before[i].play = -1;
                before[i].animation = (VICSpriteAnimID)0;
            }
        }
    }
    if (SetLocomotion((VICSpriteAnimID)14, scene) < 0)
        return -1;
    if (now) {
        for (i = 0; i < 2; i++) {
            if (playing[i].play != -1)
                SetPlayFrame(playing[i].play, scene.Animation(plays[playing[i].play].animation)->GetNumFramesPerNode() - 1, scene);
        }
    }
    return 0;
}
#endif

int VICSprite::SetRobe(int wears, int robe, VICSpriteTint tint, VIScene &scene)
{
    VIRaster *raster = scene.raster;
    if (!raster)
        return -1;
    int i;
    if (wears) {
        for (i = 0; i < 5; i++) {
            if (textSlots[i].material != -1) {
                VIMaterial *material = raster->GetMaterialPalEntry(palette, textSlots[i].material);
                if (material) {
                    int texture = VICSpriteCust::GetRobeTexture(robe, (VICSpriteTextSlot)i);
                    if (texture >= 0) {
                        textSlots[i].flags |= 1;
                        material->SetLayerTexture(textSlots[i].layer, texture, *raster, *scene.dictionary);
                        material->SetLayerColor(textSlots[i].layer, VICSpriteCust::GetTintColor(tint));
                    }
                }
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (textSlots[i].flags & 1) {
                textSlots[i].flags &= ~1;
                SetArmorSlot((VICSpriteArmorSlot)i, textSlots[i].set, textSlots[i].tint, scene);
            }
        }
    }
    return 0;
}

int VICSprite::SetItemAction(int slot, VIScene &scene)
{
    int attach = -1;
    int action = playing[slot].animation;
    if (action == 25 || action == 28 || action == 35 || action == 41)
        attach = leftItem;
    else if (action == 24 || action == 27 || action == 32 || action == 40 || action == 31 || action == 33)
        attach = rightItem;
    if (attach == -1)
        return 0;
    {
        int index = GetAttachSprite(attach);
        if (scene.GetSpriteType(index) == VISPRITE_HSPRITE) {
            VIHSprite *item = scene.Sprite(index);
            if (item->EraseAllPlay(scene) < 0)
                return -1;
            if (item->AddPlay(item->animation, VIPLAYBACK_ONCE, animations[action].speed, scene) < 0)
                return -1;
        }
    }
    return 0;
}
