// VIESFParse: animations, creatures, fonts, particles and spell effects. The classes are partial.
#include "esfparse.h"

enum VISpriteType { SPRITE_CREATURE = 5 };

class VISprite {
public:
    char pad0[8];
    VIBBox box;                 // 0x008
    VISphere sphere;            // 0x020
    float distance;             // 0x030
    char pad34[0x40 - 0x34];
};

struct VIHSpriteNode {
    char pad0[12];
    int fC;                     // 0x0C
    char pad10[256 - 16];
};

template <class T> class VIVector {
public:
    int Init(int count);
    T &operator[](int index) { return data[index]; }

    int f0, f4;
    T *data;                    // 0x08
};

class VIHSprite : public VISprite {
public:
    int Add(int parent);
    int AddRoot();
    int SetNodeBindPose(int node, const VIQuat &rotation, float scale, const VIVect3 &position);
    int SetNodeFixScale(int node, const VIVect3 &scale);

    VIVector<VIHSpriteNode> nodes;      // 0x040
    VIVector<VIMatrix44> transforms;    // 0x04C
    char pad58[0xA8 - 0x58];
    int numDistances;           // 0x0A8
    float distances[(0x180 - 0xAC) / 4];    // 0x0AC
    int animations;             // 0x180: which animation a number in the file stands for
    char pad184[0x1A0 - 0x184];
};

enum VICSpriteSkelType {};
enum VICSpriteRace { RACE_NONE = 9 };
enum VICSpriteSex { SEX_NONE = 0 };

class VICSprite : public VIHSprite {
public:
    int Init(VICSpriteSkelType skeleton, VICSpriteRace race, VICSpriteSex sex, float scale, int f44);
    int SetDefaultEntries();
    int InitTextSlots(VIRaster &raster);
    int SetAnimPriorities();
    int SetAnimSoundChannels();
    int Share(VIScene &scene, VIRaster *raster);
    int SetDefaults(VIScene &scene);
    int CalcLODOffDist(VIScene &scene);
    int CreateParticleEmitters(VIScene &scene);

    int materialPal;            // 0x1A0
    int materials;              // 0x1A4: which material a number in the file stands for
};

enum VIHSpriteAnimFormat { ANIM_FRAMES, ANIM_PACKED };
enum VIPlaybackType { PLAYBACK_LOOP };

struct VIPackQuat {
    VIPackQuat() { x = 0; y = 0; z = 0; w = 0; }

    short x, y, z, w;
};

struct VIHSpritePackFrame {
    VIPackQuat rotation;        // 0x00: in parts of 32767
    VIPackQuat location;        // 0x08: the scale and the position, in parts of 512
};

struct VIHSpriteFrame {
    VIHSpriteFrame() { rotation.x = 0.0f; rotation.y = 0.0f; rotation.z = 0.0f; rotation.w = 1.0f; scale = 1.0f; position.Set(0.0f, 0.0f, 0.0f); }

    void Unpack(const VIHSpritePackFrame &from)
    {
        rotation.x = from.rotation.x * (1.0f / 32767.0f);
        rotation.y = from.rotation.y * (1.0f / 32767.0f);
        rotation.z = from.rotation.z * (1.0f / 32767.0f);
        rotation.w = from.rotation.w * (1.0f / 32767.0f);
        scale = from.location.x * (1.0f / 512.0f);
        position.x = from.location.y * (1.0f / 512.0f);
        position.y = from.location.z * (1.0f / 512.0f);
        position.z = from.location.w * (1.0f / 512.0f);
    }

    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

class VIHSpriteAnim {
public:
    int Init(VIHSpriteAnimFormat format, int nodes, int frames, int keys, float rate, float speed, VIPlaybackType playback);
    int SetNodeRefID(int node, int id);
    int SetNodeFrame(int node, int frame, VIHSpriteFrame &value);
    int SetNodeFrame(int node, int frame, VIHSpritePackFrame &value);
    int SetKeyframe(int index, int key, float time);

    int pad0[2];
    VIHSpriteAnimFormat format; // 0x08
};

enum VISpellEventType {
    SPELLEVENT_1 = 1,
    SPELLEVENT_EMITTER = 3,
    SPELLEVENT_PLAYEREMITTER = 8,
    SPELLEVENT_SPRITE = 9,
    SPELLEVENT_PLAYERSPRITE = 11
};

struct VISpellEvent {
    VISpellEventType type;      // 0x00
    int f4;
    int resource;               // 0x08: a particle definition or a sprite
    int fC;
    int f10;
    float f14, f18, f1C, f20, f24, f28;
};

class VISpellEventList {
public:
    int Create(int count, VIScene *scene);

    int f0, f4;
    VISpellEvent *events;       // 0x08
};

class VISpellEffect {
public:
    int Create(VIScene *scene);

    char pad0[0xC];
    VISpellEventList lists[3];  // 0x0C
};

class VISpellEffectSystem {
public:
    int CreateSpellEffect(int permanent);
    VISpellEffect *SpellEffect(int index);

    int pad0;
};

class VIParticleSystem {
public:
    int ShareParticleDefinition(int index);

    int pad0;
};

template <class K, class V> class VIMap {
public:
    int Init(int count);
    int Insert(const K &key, const V &value);
};

class VIRefMap {
public:
    int Add(int from, int to) { return map.Insert(from, to); }

    int pad0[2];
    VIMap<int, int> map;        // 0x08
};

class VIScene {
public:
    int CreateRefMap(int permanent);
    VIRefMap *RefMap(int index);
    int CreateSprite(VISpriteType type, int permanent);
    VISprite *Sprite(int index);
    int ShareSprite(int index);
    int CreateAnimation(int permanent);
    VIHSpriteAnim *Animation(int index);

    char pad0[0x548];
    VIParticleSystem particles; // 0x0548
    char pad54C[0x1B70 - 0x54C];
    VISpellEffectSystem spellEffects;   // 0x1B70
    char pad1B74[0x4B9C - 0x1B74];
    VIRaster *raster;           // 0x4B9C
};

enum VIBitDepth { DEPTH_4, DEPTH_8, DEPTH_16, DEPTH_24, DEPTH_32 };

class VIRFont {
public:
    int Init(VIRaster &raster, VIDictionary &dictionary, int chars, unsigned char *widths, int height, VIBitDepth depth, int f14);
    int Lock(VIRaster &raster);
    int Unlock(VIRaster &raster);
    int IsPalettized();
    int Palette(int &colors, VIPixelStore &store, unsigned char **to);
    VIPixelStore PixelStore();
    int BeginChar(unsigned short c, int &pitch, unsigned char **to);
    int EndChar();
};

class VIColor32F {
public:
    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }

    float r, g, b, a;
};

class VIParticleAttributes {
public:
    void SetFriction(float value);
    void SetBirthrate(float value);
    void SetBirthrateVar(float value);
    void SetLifespan(float value);
    void SetLifespanVar(float value);
    void SetVelocity(float value);
    void SetVelocityVar(float value);
    void SetStartSize(float value);
    void SetStartSizeVar(float value);
    void SetEndSize(float value);
    void SetEndSizeVar(float value);
    void SetInheritVelocity(float value);
    void SetDeltaSpawn(float value);
    void SetStartColorVar(const VIColor32F &value);
    void SetEndColorVar(const VIColor32F &value);
    void SetGradientColor(int index, const VIColor32F &value);
    void SetGradientRepeat(float value);
    void SetInnerOffset(const VIVect3 &value);
    void SetInnerHprVar(const VIVect3 &value);
    void SetOuterOffset(const VIVect3 &value);
    void SetOuterHprVar(const VIVect3 &value);
    void SetNozzleAxis(const VIVect3 &value);
    void SetNozzleHprVar(const VIVect3 &value);
    void SetGravityOn(int on);
};

class VIParticleMotif : public VIParticleAttributes {
public:
    void SetName(const char *name);
};

class VIParticleDefinitionEx : public VIParticleAttributes {
public:
    enum BLENDMODE {};
    VIParticleMotif *CreateMotif();
};

class VIParticleDefinition : public VIParticleDefinitionEx {
public:
    void SetBlendMode(BLENDMODE mode);
    void SetZWrite(bool on);
    void SetZTest(bool on);
    void SetTexture(int texture, VIRaster &raster, VIDictionary &dictionary);
    void SetTextureConfiguration(int configuration);
};

// Small functions of the unit that retail expands here (listed from the files they stand in).
inline int VIESFParse::ParseSurface()
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x1000)
        return -1;
    int result = ParseSurfaceObj();
    if (result < 0)
        return -1;
    return result;
}

inline int VIESFParse::ParseSurfaceArray()
{
    unsigned short type;
    unsigned short version;
    int i;

    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x1001)
        return -1;
    for (i = 0; i < file->NumSubObjects(); i++) {
        if (ParseSurface() < 0) {
            return -1;
        }
    }
    return file->ReadEnd() < 0 ? -1 : 0;
}

inline int VIESFParse::ParseMaterialPal()
{
    unsigned short type;
    unsigned short version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x1110)
        return -1;
    return ParseMaterialPalObj();
}

inline int VIESFParse::ParseHSpriteAnim()
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x2600)
        return -1;
    int result = ParseHSpriteAnimObj();
    if (result < 0)
        return -1;
    return result;
}

int VIESFParse::ParseHSpriteHierarchy(VIHSprite &sprite)
{
    unsigned short type, version;
    int numNodes;
    int parent;
    VIQuat rotation;
    float scale;
    VIVect3 position;
    VIVect3 fixScale;
    int i;

    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x2400)
        return -1;
    if (version) {
        file->Read(sprite.numDistances);
        for (i = 0; i < sprite.numDistances; i++)
            file->Read(sprite.distances[i]);
    }
    file->Read(numNodes);
    if (sprite.nodes.Init(numNodes) < 0)
        return -1;
    if (sprite.transforms.Init(numNodes) < 0)
        return -1;
    for (i = 0; i < numNodes; i++) {
        int node;
        file->Read(parent);
        if (parent != -1) {
            node = sprite.Add(parent);
            if (node < 0)
                return -1;
        } else {
            node = sprite.AddRoot();
            if (node < 0)
                return -1;
        }
        file->Read(rotation.x);
        file->Read(rotation.y);
        file->Read(rotation.z);
        file->Read(rotation.w);
        file->Read(scale);
        file->Read(position.x);
        file->Read(position.y);
        file->Read(position.z);
        if (sprite.SetNodeBindPose(node, rotation, scale, position) < 0)
            return -1;
        if (version)
            file->Read(sprite.nodes[node].fC);
        if (version > 1) {
            file->Read(fixScale.x);
            file->Read(fixScale.y);
            file->Read(fixScale.z);
        } else {
            fixScale[0] = fixScale[1] = fixScale[2] = 1.0f;
        }
        if (sprite.SetNodeFixScale(node, fixScale) < 0)
            return -1;
    }
    return file->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseHSpriteAnimArray()
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x2610)
        return -1;
    int count = file->NumSubObjects();
    for (int i = 0; i < count; i++) {
        if (ParseHSpriteAnim() < 0)
            return -1;
    }
    return file->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseHSpriteAnimObj()
{
    int value, numNodes, numFrames, numKeys;
    float rate, speed;
    int id;
    int key;
    float time;
    int index;
    unsigned int resource;
    VIResourceType found;
    int playback;
    VIHSpriteAnimFormat format;
    int i, j;

    if (progress)
        progress(progressData);
    file->Read(resource);
    if (file->ObjectVersion() > 1) {
        file->Read(value);
        format = (VIHSpriteAnimFormat)value;
    } else {
        format = ANIM_FRAMES;
    }
    file->Read(numNodes);
    file->Read(numFrames);
    if (file->ObjectVersion() > 2)
        file->Read(numKeys);
    else
        numKeys = 0;
    file->Read(rate);
    if (file->ObjectVersion() > 0) {
        file->Read(speed);
        file->Read(playback);
    } else {
        speed = 1.0f;
        playback = 0;
    }
    if (resource && dictionary->Find(resource, found, index)) {
        if (found != RESOURCE_ANIMATION)
            return -1;
        file->ReadEnd();
        return index;
    }

    index = scene->CreateAnimation(permanent);
    if (index < 0)
        return -1;
    VIHSpriteAnim *animation = scene->Animation(index);
    if (resource && dictionary->Add(*(VIResource *)animation, resource, RESOURCE_ANIMATION, index) < 0)
        return -1;
    if (animation->Init(format, numNodes, numFrames, numKeys, rate, speed, (VIPlaybackType)playback) < 0)
        return -1;

    switch (format) {
    case ANIM_FRAMES: {
        if (animation->format != ANIM_FRAMES)
            return -1;
        VIHSpriteFrame frame;
        for (i = 0; i < numNodes; i++) {
            file->Read(id);
            if (animation->SetNodeRefID(i, id) < 0)
                return -1;
            for (j = 0; j < numFrames; j++) {
                file->Read(frame.rotation.x);
                file->Read(frame.rotation.y);
                file->Read(frame.rotation.z);
                file->Read(frame.rotation.w);
                file->Read(frame.scale);
                file->Read(frame.position.x);
                file->Read(frame.position.y);
                file->Read(frame.position.z);
                if (animation->SetNodeFrame(i, j, frame) < 0)
                    return -1;
            }
        }
        break;
    }
    case ANIM_PACKED:
        switch (animation->format) {
        case ANIM_PACKED: {
            VIHSpritePackFrame frame;
            for (i = 0; i < numNodes; i++) {
                file->Read(id);
                if (animation->SetNodeRefID(i, id) < 0)
                    return -1;
                for (j = 0; j < numFrames; j++) {
                    file->Read(frame.rotation.x);
                    file->Read(frame.rotation.y);
                    file->Read(frame.rotation.z);
                    file->Read(frame.rotation.w);
                    file->Read(frame.location.x);
                    file->Read(frame.location.y);
                    file->Read(frame.location.z);
                    file->Read(frame.location.w);
                    if (animation->SetNodeFrame(i, j, frame) < 0)
                        return -1;
                }
            }
            break;
        }
        case ANIM_FRAMES: {
            VIHSpritePackFrame packed;
            VIHSpriteFrame frame;
            for (i = 0; i < numNodes; i++) {
                file->Read(id);
                if (animation->SetNodeRefID(i, id) < 0)
                    return -1;
                for (j = 0; j < numFrames; j++) {
                    file->Read(packed.rotation.x);
                    file->Read(packed.rotation.y);
                    file->Read(packed.rotation.z);
                    file->Read(packed.rotation.w);
                    file->Read(packed.location.x);
                    file->Read(packed.location.y);
                    file->Read(packed.location.z);
                    file->Read(packed.location.w);
                    frame.Unpack(packed);
                    if (animation->SetNodeFrame(i, j, frame) < 0)
                        return -1;
                }
            }
            break;
        }
        default:
            return -1;
        }
        break;
    default:
        return -1;
    }

    for (i = 0; i < numKeys; i++) {
        file->Read(key);
        file->Read(time);
        animation->SetKeyframe(i, key, time);
    }
    if (file->ReadEnd() < 0)
        return -1;
    return index;
}

// Does not match yet (retail works out the address of Insert's second argument anew in every round), but it has to stand here: the
// delay slots of ParseCSpriteObj depend on what is defined above it.
int VIESFParse::ParseRefMap()
{
    unsigned short type, version;
    int index;
    unsigned int id;
    VIResourceType found;
    int count;
    int from, to;

    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x5000)
        return -1;
    file->Read(id);
    file->Read(count);
    if (id && dictionary->Find(id, found, index)) {
        if (found != RESOURCE_REF_MAP)
            return -1;
        file->ReadEnd();
        return index;
    }
    index = scene->CreateRefMap(permanent);
    if (index < 0)
        return -1;
    VIRefMap *references = scene->RefMap(index);
    if (id && dictionary->Add(*(VIResource *)references, id, RESOURCE_REF_MAP, index) < 0)
        return -1;
    if (references->map.Init(count) < 0)
        return -1;
    for (int i = 0; i < count; i++) {
        file->Read(from);
        file->Read(to);
        if (references->Add(from, to) < 0)
            return -1;
    }
    if (file->ReadEnd() < 0)
        return -1;
    return index;
}

int VIESFParse::ParseCSpriteObj()
{
    unsigned short type, version;
    int index;
    int value;
    unsigned int id;
    VIResourceType found;
    VIBBox box;
    float scale;
    int f44;
    VICSpriteSkelType skeleton;
    VICSpriteRace race;
    VICSpriteSex sex;

    if (file->ReadBegin(type, version) < 0)
        return -1;
    file->Read(id);
    file->Read(box.min.x);
    file->Read(box.min.y);
    file->Read(box.min.z);
    file->Read(box.max.x);
    file->Read(box.max.y);
    file->Read(box.max.z);
    if (version > 0) {
        file->Read(value);
        skeleton = (VICSpriteSkelType)value;
    } else {
        skeleton = (VICSpriteSkelType)0;
    }
    if (version > 1)
        file->Read(scale);
    else
        scale = 1.0f;
    if (version > 2) {
        file->Read(value);
        race = (VICSpriteRace)value;
        file->Read(value);
        sex = (VICSpriteSex)value;
    } else {
        race = RACE_NONE;
        sex = SEX_NONE;
    }
    if (version > 3)
        file->Read(f44);
    else
        f44 = 1;
    if (file->ReadEnd() < 0)
        return -1;
    if (id && dictionary->Find(id, found, index)) {
        if (found != RESOURCE_CSPRITE)
            return -1;
        file->ReadEnd();
        return index;
    }

    index = scene->CreateSprite(SPRITE_CREATURE, permanent);
    if (index < 0)
        return -1;
    VICSprite *sprite = (VICSprite *)scene->Sprite(index);
    if (sprite->Init(skeleton, race, sex, scale, f44) < 0)
        return -1;
    if (id && dictionary->Add(*(VIResource *)sprite, id, RESOURCE_CSPRITE, index) < 0)
        return -1;
    sprite->box = box;
    sprite->sphere.Init(box);

    if (raster) {
        if (file->ObjectVersion() < 3) {
            if (ParseSurfaceArray() < 0)
                return -1;
        }
        sprite->materialPal = ParseMaterialPal();
        if (sprite->materialPal < 0)
            return -1;
        sprite->materials = ParseRefMap();
        if (sprite->materials < 0)
            return -1;
    } else {
        if (file->ObjectVersion() < 3) {
            file->ReadBegin(type, version);
            file->ReadEnd();
        }
        file->ReadBegin(type, version);
        file->ReadEnd();
        file->ReadBegin(type, version);
        file->ReadEnd();
    }
    if (file->ObjectVersion() > 3) {
        if (ParseSoundArray() < 0)
            return -1;
    }
    if (ParseCSpriteSpriteArray() < 0)
        return -1;
    if (ParseHSpriteAnimArray() < 0)
        return -1;
    if (ParseHSpriteHierarchy(*sprite) < 0)
        return -1;
    sprite->animations = ParseRefMap();
    if (sprite->animations < 0)
        return -1;
    if (file->ObjectVersion() > 3) {
        if (ParseHSpriteTriggers(*sprite) < 0)
            return -1;
    }
    if (ParseCSpriteSkinList(*sprite) < 0)
        return -1;
    if (ParseCSpritePlayList(*sprite) < 0)
        return -1;
    if (file->ObjectVersion() > 1) {
        if (ParseCSpriteNodeIDList(*sprite) < 0)
            return -1;
    }
    if (file->ObjectVersion() > 0) {
        if (ParseCSpriteASlotList(*sprite) < 0)
            return -1;
    }
    if (file->ObjectVersion() > 4) {
        if (ParseCSpriteTSlotList(*sprite) < 0)
            return -1;
    }
    if (file->ObjectVersion() > 5) {
        if (ParseCSpriteContSound(*sprite) < 0)
            return -1;
    }
    if (file->ObjectVersion() > 6) {
        if (ParseCSpritePartDefinitions() < 0)
            return -1;
    }
    if (file->ObjectVersion() > 6) {
        if (ParseCSpritePartEmitters(*sprite) < 0)
            return -1;
    }
    if (sprite->SetDefaultEntries() < 0)
        return -1;
    if (raster)
        sprite->InitTextSlots(*raster);
    if (sprite->SetAnimPriorities() < 0)
        return -1;
    if (sprite->SetAnimSoundChannels() < 0)
        return -1;
    if (sprite->Share(*scene, raster) < 0)
        return -1;
    if (sprite->SetDefaults(*scene) < 0)
        return -1;
    if (sprite->CalcLODOffDist(*scene) < 0)
        return -1;
    if (sprite->CreateParticleEmitters(*scene) < 0)
        return -1;
    return file->ReadEnd() < 0 ? -1 : index;
}

int VIESFParse::ParseCSpriteSpriteArray()
{
    unsigned short type, version;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (type != 0x2800)
        return -1;
    int count = file->NumSubObjects();
    for (int i = 0; i < count; i++) {
        if (ParseSubSprite() < 0)
            return -1;
    }
    return file->ReadEnd() < 0 ? -1 : 0;
}

int VIESFParse::ParseFontObj()
{
    unsigned short type, version;
    unsigned int id;
    VIResourceType found;
    int numChars, height;
    int f14 = 1;
    VIPixelStore store;
    int numColors, paletteSize;
    int size, pitch;
    unsigned char *to = 0;
    int index;
    int value;
    int i, j;

    if (file->ReadBegin(type, version) < 0)
        return -1;
    file->Read(id);
    file->Read(numChars);
    file->Read(height);
    file->Read(value);
    VIBitDepth depth = (VIBitDepth)value;
    if (version)
        file->Read(f14);
    if (file->ReadEnd() < 0)
        return -1;
    if (id && dictionary->Find(id, found, index)) {
        if (found != RESOURCE_FONT)
            return -1;
        file->ReadEnd();
        return index;
    }

    index = raster->CreateFont(permanent);
    if (index < 0)
        return -1;
    VIRFont *font = raster->Font(index);
    unsigned char *widths = new unsigned char[numChars];
    if (!widths)
        return -1;
    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (file->Read(widths, numChars) < 0)
        return -1;
    if (file->ReadEnd() < 0)
        return -1;
    if (font->Init(*raster, *dictionary, numChars, widths, height, depth, f14) < 0)
        return -1;
    if (id && dictionary->Add(*(VIResource *)font, id, RESOURCE_FONT, index) < 0)
        return -1;
    if (font->Lock(*raster) < 0)
        return -1;

    if (file->ReadBegin(type, version) < 0)
        return -1;
    if (depth == DEPTH_4 || depth == DEPTH_8) {
        file->Read(numColors);
        if (file->Read(colors, numColors * 4) < 0)
            return -1;
        if (font->IsPalettized()) {
            if (font->Palette(paletteSize, store, &to) < 0)
                return -1;
            if (Convert32(store, colors, to, numColors < paletteSize ? numColors : paletteSize) < 0)
                return -1;
        }
    }
    store = font->PixelStore();
    for (i = 0; i < numChars; i++) {
        unsigned short c;
        if (progress)
            progress(progressData);
        file->Read(c);
        file->Read(size);
        if (font->BeginChar(c, pitch, &to) < 0)
            return -1;
        for (j = 0; j < height; j++) {
            unsigned char line[256];
            if (file->Read(line, size) < 0)
                return -1;
            switch (depth) {
            case DEPTH_4:
                if (Convert4(store, line, to, widths[i]) < 0)
                    return -1;
                break;
            case DEPTH_8:
                if (Convert8(store, line, to, widths[i]) < 0)
                    return -1;
                break;
            case DEPTH_16:
                if (Convert16(store, line, to, widths[i]) < 0)
                    return -1;
                break;
            case DEPTH_24:
                if (Convert24(store, line, to, widths[i]) < 0)
                    return -1;
                break;
            case DEPTH_32:
                if (Convert32(store, line, to, widths[i]) < 0)
                    return -1;
                break;
            default:
                return -1;
            }
            to += pitch;
        }
        if (font->EndChar() < 0)
            return -1;
    }
    if (file->ReadEnd() < 0)
        return -1;
    if (font->Unlock(*raster) < 0)
        return -1;
    delete[] widths;
    return 0;
}

int VIESFParse::ParseParticleDefinition(VIObjFile &from, VIParticleDefinition &definition)
{
    float value;
    int number;
    int numMotifs;
    unsigned int texture;
    VIColor32F color;
    VIVect3 vect;
    char name[32];
    VIResourceType found;
    int index;
    int version = from.ObjectVersion();

    from.Read(texture);
    from.Read(number);
    definition.SetBlendMode((VIParticleDefinitionEx::BLENDMODE)number);
    from.Read(number);
    definition.SetZWrite(number != 0);
    from.Read(number);
    definition.SetZTest(number != 0);
    from.Read(number);
    definition.SetTextureConfiguration(number);
    from.Read(numMotifs);
    if (texture && dictionary && dictionary->Find(texture, found, index)) {
        if (found != RESOURCE_TEXTURE)
            return -1;
        definition.SetTexture(index, *raster, *dictionary);
    }

    for (int i = 0; i < numMotifs + 1; i++) {
        VIParticleAttributes *attributes;
        if (i == 0) {
            attributes = &definition;
        } else {
            VIParticleMotif *motif = definition.CreateMotif();
            from.Read((unsigned char *)name, sizeof(name));
            motif->SetName(name);
            attributes = motif;
        }
        from.Read(value);
        attributes->SetFriction(value);
        from.Read(value);
        attributes->SetBirthrate(value);
        from.Read(value);
        attributes->SetBirthrateVar(value);
        from.Read(value);
        attributes->SetLifespan(value);
        from.Read(value);
        attributes->SetLifespanVar(value);
        from.Read(value);
        attributes->SetVelocity(value);
        from.Read(value);
        attributes->SetVelocityVar(value);
        from.Read(value);
        attributes->SetStartSize(value);
        from.Read(value);
        attributes->SetStartSizeVar(value);
        from.Read(value);
        attributes->SetEndSize(value);
        from.Read(value);
        attributes->SetEndSizeVar(value);
        from.Read(value);
        attributes->SetInheritVelocity(value);
        from.Read(value);
        attributes->SetDeltaSpawn(value);
        from.Read((unsigned char *)&color, sizeof(color));
        attributes->SetStartColorVar(color);
        from.Read((unsigned char *)&color, sizeof(color));
        attributes->SetEndColorVar(color);
        for (int j = 0; j < 32; j++) {
            from.Read((unsigned char *)&color, sizeof(color));
            attributes->SetGradientColor(j, color);
        }
        from.Read(value);
        attributes->SetGradientRepeat(value);
        from.Read((unsigned char *)&vect, sizeof(vect));
        attributes->SetInnerOffset(vect);
        from.Read((unsigned char *)&vect, sizeof(vect));
        attributes->SetInnerHprVar(vect);
        from.Read((unsigned char *)&vect, sizeof(vect));
        attributes->SetOuterOffset(vect);
        from.Read((unsigned char *)&vect, sizeof(vect));
        attributes->SetOuterHprVar(vect);
        from.Read((unsigned char *)&vect, sizeof(vect));
        attributes->SetNozzleAxis(vect);
        from.Read((unsigned char *)&vect, sizeof(vect));
        attributes->SetNozzleHprVar(vect);
        if (version > 0) {
            from.Read(number);
            attributes->SetGravityOn(number);
        } else {
            attributes->SetGravityOn(0);
        }
    }
    from.ReadEnd();
    return 0;
}

int VIESFParse::ParseSpellEffectObj()
{
    unsigned short type, version;
    int id;
    VIResourceType found;
    int index;
    int count;
    int i, j;
    int objectVersion = file->ObjectVersion();

    if (file->ReadBegin(type, version) < 0)
        return -1;
    file->Read(id);
    if (file->ReadEnd() < 0)
        return -1;
    if (id && dictionary->Find(id, found, index)) {
        if (found != RESOURCE_SPELL_EFFECT)
            return -1;
        file->ReadEnd();
        return index;
    }

    int begun = 0;
    if (objectVersion > 0) {
        if (file->ReadBegin(type, version) < 0)
            return -1;
        if (type == 0xC230) {
            if (scene->raster) {
                int objects = file->NumSubObjects();
                for (i = 0; i < objects; i++) {
                    if (ParseObject() < 0)
                        return -1;
                }
            }
            if (file->ReadEnd() < 0)
                return -1;
        } else {
            begun = 1;
        }
    }
    index = scene->spellEffects.CreateSpellEffect(permanent);
    if (index == -1)
        return -1;
    VISpellEffect *effect = scene->spellEffects.SpellEffect(index);
    if (!effect)
        return -1;
    if (effect->Create(scene) < 0)
        return -1;
    if (id && dictionary->Add(*(VIResource *)effect, id, RESOURCE_SPELL_EFFECT, index) < 0)
        return -1;
    if (!begun) {
        if (file->ReadBegin(type, version) < 0)
            return -1;
    }

    for (i = 0; i < 3; i++) {
        VISpellEventList *list;
        switch (i) {
        case 0:
            list = &effect->lists[0];
            break;
        case 1:
            list = &effect->lists[1];
            break;
        case 2:
            list = &effect->lists[2];
            break;
        }
        file->Read(count);
        list->Create(count, scene);
        for (j = 0; j < count; j++) {
            VISpellEvent &event = list->events[j];
            file->Read((unsigned int &)event.type);
            file->Read(event.f4);
            file->Read(event.resource);
            file->Read(event.fC);
            file->Read(event.f10);
            file->Read(event.f14);
            file->Read(event.f18);
            file->Read(event.f1C);
            file->Read(event.f20);
            file->Read(event.f24);
            file->Read(event.f28);
            if (objectVersion < 2 && event.type == SPELLEVENT_1)
                event.fC = 5000;
            switch (event.type) {
            case SPELLEVENT_EMITTER:
            case SPELLEVENT_PLAYEREMITTER:
                if (scene->raster) {
                    if (event.resource != -1 && event.resource != 0) {
                        if (dictionary->Find(event.resource, found, index)) {
                            event.resource = index;
                            scene->particles.ShareParticleDefinition(event.resource);
                        } else {
                            return -1;
                        }
                    } else {
                        event.resource = -1;
                    }
                } else {
                    event.resource = -1;
                }
                break;
            case SPELLEVENT_SPRITE:
            case SPELLEVENT_PLAYERSPRITE:
                if (scene->raster) {
                    if (dictionary->Find(event.resource, found, index)) {
                        event.resource = index;
                        scene->ShareSprite(event.resource);
                    } else {
                        return -1;
                    }
                } else {
                    event.resource = -1;
                }
                break;
            }
        }
    }
    if (file->ReadEnd() < 0)
        return -1;
    if (file->ReadEnd() < 0)
        return -1;
    return index;
}
