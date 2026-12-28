// VICSprite: its face, animations and items. The classes are partial.

class VIRaster;
class VIDictionary;
enum VICSpriteAnimID {};
enum VICSpriteAttachSlot {};
enum VICSpriteRace {};

class VIMaterial {
public:
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int GetLayerTexture(int layer);
};

class VIRaster {
public:
    VIMaterial *GetMaterialPalEntry(int palette, int index);
};

class VICSpriteCust {
public:
    static int GetFaceTexture(int face, int sex, VICSpriteRace race, VIDictionary &dictionary);
};

class VISprite;

class VIScene {
public:
    int ReleaseSprite(int sprite);
    int GetSpriteType(int sprite);
    VISprite *Sprite(int sprite);

    char pad0[19352];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
};

class VISkinSprite {
public:
    void SetVisible(int visible);
};

class VILODSprite {
public:
    void SetVisible(int visible);
};

class VIHSprite {
public:
    int Detach(int index, VIScene &scene);
    int GetAttachSprite(int index) const;

    char pad0[400];
};

class VICSprite : public VIHSprite {
public:
    int SetFace(int face, VIScene &scene);
    int SetAction(VICSpriteAnimID animation, VIScene &scene);
    int SetLocomotion(VICSpriteAnimID animation, VIScene &scene);
    int SetAnimation(VICSpriteAnimID animation, int channel, VIScene &scene);
    int DetachItem(VICSpriteAttachSlot slot, VIScene &scene);
    int SetSkinsVisible(int visible, VIScene &scene);
    int InitTextSlots(VIRaster &raster);

    struct TextSlot {
        int unknown0[2];
        int material;           // 0x08: -1 for none
        int layer;              // 0x0C
        int texture;            // 0x10
        int unknown14;
    };

    struct Item {
        int unknown0;
        int type;               // 0x04
        int sprite;             // 0x08: -1 for none
    };

    int flags;                  // 0x0190
    int skeleton;               // 0x0194
    VICSpriteRace race;         // 0x0198
    int sex;                    // 0x019C
    int palette;                // 0x01A0
    char pad1A4[3892 - 420];
    TextSlot textSlots[19];     // 0x0F34: the face is number 7
    char pad10FC[4364 - 4348];
    Item items[3];              // 0x110C
    int attached[4];            // 0x1130
    char pad1140[4584 - 4416];
    int previousAnimation;      // 0x11E8
    int animation;              // 0x11EC
};

int VICSprite::SetFace(int face, VIScene &scene)
{
    VIRaster *raster = scene.raster;
    if (!raster)
        return -1;
    if (textSlots[7].material != -1) {
        VIMaterial *material = raster->GetMaterialPalEntry(palette, textSlots[7].material);
        if (material) {
            int texture = VICSpriteCust::GetFaceTexture(face, sex, race, *scene.dictionary);
            if (texture >= 0)
                material->SetLayerTexture(textSlots[7].layer, texture, *raster, *scene.dictionary);
        }
    }
    return 0;
}

int VICSprite::SetAction(VICSpriteAnimID id, VIScene &scene)
{
    if (skeleton == 1) {
        if (SetAnimation(id, 0, scene))
            previousAnimation = animation;
        if (SetAnimation(id, 1, scene) < 0)
            return -1;
    } else {
        if (SetAnimation(id, 0, scene))
            previousAnimation = animation;
    }
    int number = animation;
    animation = number + 1;
    return number;
}

int VICSprite::SetLocomotion(VICSpriteAnimID id, VIScene &scene)
{
    if (skeleton == 1) {
        if (SetAnimation(id, 0, scene))
            previousAnimation = animation;
        if (SetAnimation(id, 1, scene) < 0)
            return -1;
    } else {
        if (SetAnimation(id, 0, scene))
            previousAnimation = animation;
    }
    animation++;
    return 0;
}

int VICSprite::DetachItem(VICSpriteAttachSlot slot, VIScene &scene)
{
    if (attached[slot] != -1) {
        if (Detach(attached[slot], scene) < 0)
            return -1;
        attached[slot] = -1;
    }
    if (items[slot].sprite != -1) {
        scene.ReleaseSprite(items[slot].sprite);
        items[slot].sprite = -1;
    }
    items[slot].type = 11;
    return 0;
}

// Exact, but only as a loop that runs once: retail has set the numbers 3 and 7 in saved registers before the first call.
// Accepted by the project's owner, 2026-12-28.
int VICSprite::SetSkinsVisible(int visible, VIScene &scene)
{
    if (visible)
        flags |= 2;
    else
        flags &= ~2;
    for (int slot = 3; slot < 4; slot++) {
        if (attached[slot] != -1) {
            int sprite = GetAttachSprite(attached[slot]);
            switch (scene.GetSpriteType(sprite)) {
            case 3:
                ((VISkinSprite *)scene.Sprite(sprite))->SetVisible(visible);
                break;
            case 7:
                ((VILODSprite *)scene.Sprite(sprite))->SetVisible(visible);
                break;
            }
        }
    }
    return 0;
}

#ifdef NONMATCHING
// 21/42: retail counts an offset up beside the pointer.
int VICSprite::InitTextSlots(VIRaster &raster)
{
    for (int i = 0; i < 19; i++) {
        if (textSlots[i].material != -1) {
            VIMaterial *material = raster.GetMaterialPalEntry(palette, textSlots[i].material);
            textSlots[i].texture = material->GetLayerTexture(textSlots[i].layer);
        }
    }
    return 0;
}
#endif
