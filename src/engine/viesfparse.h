// VIESFParse and what it fills in. The classes are partial.
#ifndef VIESFPARSE_H
#define VIESFPARSE_H

#include "vicontainers.h"
#include "vimap.h"
#include "vimath.h"

enum VIResourceType {
    VIRESOURCE_SPRITE = 4,
    VIRESOURCE_SKIN = 7,
    VIRESOURCE_REF_MAP = 8,
    VIRESOURCE_MATERIAL_PAL = 11,
    VIRESOURCE_SOUND = 14,
    VIRESOURCE_LOD_SPRITE = 15,
    VIRESOURCE_POINT_LIGHT = 16,
    VIRESOURCE_PARTICLE = 18,
    VIRESOURCE_GROUP_SPRITE = 20,
    VIRESOURCE_POINT_SPRITE = 23,
    VIRESOURCE_STREAM_AUDIO = 24
};
enum VISpriteType {
    VISPRITE_POINT = 2,
    VISPRITE_LOD = 7,
    VISPRITE_POINT_LIGHT = 8,
    VISPRITE_GROUP = 11,
    VISPRITE_STREAM_AUDIO = 12
};

class VIColor32 {
public:
    VIColor32() { r = 0; g = 0; b = 0; a = 255; }

    unsigned char r, g, b, a;
};

struct VIColor32F {
    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }

    float r, g, b, a;
};
enum VIPointType { VIPOINT_0 };

class VIObjFile {
public:
    enum FileMode { READ, WRITE, APPEND };

    VIObjFile();
    ~VIObjFile();
    int ReadBegin(unsigned short &type, unsigned short &version);
    int ReadEnd();
    int NumSubObjects();
    unsigned int ObjectVersion();
    int ObjectSize();
    int NumObjects();
    int FileType();
    int Open(const char *name, FileMode mode);
    int Close();
    int Read(int &value);
    int Read(unsigned int &value);
    int Read(float &value);
    int Read(unsigned long &value);
    int Read(unsigned char &value);
    int Read(unsigned char *bytes, int count);
    int ReadString(char *text, unsigned short size);

    char unknown0[592];
};

class VIResource {
public:
    int unknown0[2];
};

class VIDictionary {
public:
    int Add(VIResource &resource, unsigned int id, VIResourceType type, int index);
    int Find(unsigned int id, VIResourceType &type, int &index);
    int FindTyped(unsigned int id, VIResourceType type, int &index);
};

class VIMaterial;
class VIRaster;

class VIColorBuffer {
public:
    int Init(int size, VIRaster &raster);
    int Lock(VIRaster &raster);
    int Color(VIColor32 &color);
    int Unlock();
};

class VIStaticLighting {
public:
    int Init(int count);
    int ShareResources(VIRaster &raster);

    int unknown0[2];
    VIArray<int> buffers;       // 0x08
};

class VIRefMap : public VIResource {
public:
    int Add(int from, int to) { return map.Insert(from, to); }

    VIMap<int, int> map;        // 0x08
};

class VIRaster {
public:
    int CreateMaterial(int hold);
    VIMaterial *Material(int index);
    int CreateColorBuffer(int hold);
    VIColorBuffer *ColorBuffer(int index);
};

class VIZone;
class VISprite;
struct VIZoneActor;
class VISoundDevice;
struct VIResourceElem;

struct VIRadialFloraModel {
    int sprite;                 // 0x00
    int unknown4[6];
};

class VIParticleDefinition {
public:
    int unknown0[191];
    VIResource resource;        // 0x2FC
};

class VIParticleSystem {
public:
    int CreateParticleDefinition(int hold);
    VIParticleDefinition *ParticleDefinition(int index);
};

class VIScene;

struct VIZoneStaticTableElem {
    unsigned long f0;           // 0x00
    unsigned int f8;            // 0x08
    unsigned long f10;          // 0x10
    unsigned int f18;           // 0x18
};

struct VIResourceElem {
    unsigned long f0;           // 0x00
    unsigned int f8;            // 0x08
    unsigned int fC;            // 0x0C
};

struct VIHSpriteTrigger {
    int f0;
    int f4;
    long f8;
};

struct VIZoneRoom {
    int unknown0[15];
    VIArray<int> actors;        // 0x3C
    VIArray<int> staticLightings;   // 0x44
    int unknown4C[11];
};

class VIZoneTree {
public:
    struct Node {
        float x, y, z, distance;    // 0x00
        unsigned int front;     // 0x10
        unsigned int back;      // 0x14
    };
    struct Leaf {
        int room;               // 0x00
        unsigned int flags;     // 0x04
    };

    int Init(int numNodes, int numLeaves);

    VIArray<Node> nodes;        // 0x00
    VIArray<Leaf> leaves;       // 0x08
};

struct VIRadialFloraDist {
    unsigned int id;            // 0x00
    int unknown4[2];
    int count;                  // 0x0C
    float f10;
    float f14;
    float f18;
};

struct VIRadialFloraSet {
    int first;                  // 0x00
    int count;                  // 0x04
    int unknown8;
};

class VIZoneRadialFlora {
public:
    int Precalc(VIScene &scene);

    VIArray<VIRadialFloraModel> models; // 0x00
    VIArray<VIRadialFloraDist> distances;   // 0x08
    VIArray<VIRadialFloraSet> sets; // 0x10
    char unknown18[0x250 - 0x74 - 0x18];
};

class VIZone {
public:
    int Init();

    int unknown0[2];
    unsigned long id;           // 0x08
    unsigned long resourceID;   // 0x10
    unsigned int flags;         // 0x18
    int unknown1C;
    VIVect3 origin;             // 0x20
    VIBBox bounds;              // 0x2C
    VIZoneTree tree;            // 0x44
    VIArray<VIVect3> preTranslations;   // 0x54
    VIArray<VIZoneRoom> rooms;  // 0x5C
    VIArray<VIResourceElem> resources;  // 0x64
    VIArray<VIZoneStaticTableElem> statics; // 0x6C
    VIZoneRadialFlora flora;    // 0x74
};

class VIWorldTree {
public:
    struct Node {
        float x, y, z, distance;    // 0x00
        unsigned int front;     // 0x10
        unsigned int back;      // 0x14
    };

    int Init(int numNodes, int numLeaves);

    VIArray<Node> nodes;        // 0x00
    VIArray<int> leaves;        // 0x08
};

struct VIWorldRegion {
    unsigned char kind;
};

class VIWorld {
public:
    VIArray<VIWorldRegion> &Regions() { return regions; }
    int Init(int version, int columns, int rows, int layers, float size, const VIVect3 &origin, const VIBBox &bounds);

    int unknown0[13];
    VIWorldTree tree;           // 0x34
    int unknown44;
    VIArray<VIZone> zones;      // 0x48
    VIArray<VIWorldRegion> regions; // 0x50
};

class VIScene {
public:
    int RemoveActorsFromZone(VIZone &zone, VIArray<int> &actors);
    int RemoveAllActors();
    int UpdateActors(VIArray<int> &actors);
    int UpdateAllActors();
    int CreateSprite(VISpriteType type, int hold);
    VISprite *Sprite(int index);
    int ShareSprite(int index);
    int CreateRefMap(int hold);
    VIRefMap *RefMap(int index);
    int CreateStaticLighting(int hold);
    VIStaticLighting *StaticLighting(int index);
    int SetActorLighting(int actor, int lighting);
    int CreateActor(const VIVect3 &at, const VIVect3 &rotation, float scale, int sprite);
    int CreateStaticProxyActor(const VIVect3 &at, const VIVect3 &rotation, float scale, unsigned int id, VIColor32 &color);

    int unknown0;
    VIWorld world;              // 0x0004
    int unknown5C[315];
    VIParticleSystem particles; // 0x0548
    char unknown54C[0x4B98 - 0x54C];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
    void *f4BA4;
};

class VIResourceDir : public VIArray<VIResourceElem> {
};

class VIHSprite {
public:
    int AttachSkin(int sprite, VIScene &scene);
    int Attach(int sprite, int node, VIScene &scene);

    int unknown0[22];
    VIArray<VIHSpriteTrigger> triggers; // 0x58
};

struct VICSpritePartEmitter {
    int definition;             // 0x000: -1 for none
    int unknown4[251];
    int node;                   // 0x3F0
    int flags;                  // 0x3F4
    int f3F8;
    int f3FC;
    int f400;
    int f404;
    int f408;
    int unknown40C[5];
};

class VICSprite : public VIHSprite {
public:
    struct TextSlot {
        int unknown0[2];
        int material;           // 0x08
        int layer;              // 0x0C
        int unknown10[2];
    };
    struct AttachSlot {
        int node;               // 0x00
        int unknown4[2];
    };

    char pad60[3856 - 96];
    int skins[1];               // 0x0F10
    int nodes[8];               // 0x0F14: by VICSpriteNodeID
    TextSlot textSlots[19];     // 0x0F34
    int unknown10FC[4];
    AttachSlot attachSlots[3];  // 0x110C
    int unknown1130[48];
    int contSound;              // 0x11F0: -1 for none
    float contSoundVolume;      // 0x11F4
    int unknown11F8[4];
    VIArray<VICSpritePartEmitter> partEmitters; // 0x1208
};

class VILODSprite {
public:
    struct Level {
        float distance;         // 0x00
        int sprite;             // 0x04
    };

    int unknown0[2];
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    float radius;               // 0x30
    int unknown34[4];
    int count;                  // 0x44
    Level levels[5];            // 0x48
};

class VIGroupSprite {
public:
    struct Member {
        int sprite;             // 0x00
        float f4, f8, fC, f10, f14, f18, f1C;
    };

    int unknown0[2];
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    int unknown30[4];
    int count;                  // 0x40
    Member members[1];          // 0x44
};

class VIPointLight {
public:
    // A light at its actor's place. (Init() leaves the middle of the sphere as it is.)
    int InitCentered(float radius, const VIColor32F &newColor)
    {
        sphere.r = radius;
        sphere.c.Set(0.0f, 0.0f, 0.0f);
        const VISphere &s = sphere;
        VIVect3 &min = bounds.min;
        min = s.c;
        {
            float r = s.r;
            min.x -= r;
            min.y -= r;
            min.z -= r;
        }
        VIVect3 &max = bounds.max;
        max = s.c;
        {
            float r = s.r;
            max.x += r;
            max.y += r;
            max.z += r;
        }
        color = newColor;
        return 0;
    }

    int unknown0[2];
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    int unknown30[4];
    VIColor32F color;           // 0x40
};

struct VIAdpcmInfo {
    int channels;               // 0x00
    int blocks;                 // 0x04
    int rate;                   // 0x08
    float volume;               // 0x0C
    float pitch;                // 0x10
    int loop;                   // 0x14
};

class VIStreamAudioSprite {
public:
    int Init(const VIBBox &box);

    int unknown0[16];
    int f40;
    int f44;
    char name[128];             // 0x48
};

class VIPointSprite {
public:
    int Init(VIPointType type);
};

class VIESFParse {
public:
    int Parse(const char *name, VIScene &scene);
    int Parse(VIObjFile &file, VIScene &scene);
    int ParseZoneResource(VIObjFile &file, int zone, VIScene &scene);
    int ParseSprite(const char *name, VIScene &scene);
    int ParseSound(const char *name, VIScene &scene);
    int ParseResourceFile(const char *name, int skip, VIScene &scene, VIResourceDir &directory);
    int ParseResourceDir(int skip, VIResourceDir &directory);
    int ParseZoneResource();
    int ParseColorBuffer();
    int ParseRefMap();
    int ParseCSpritePartEmitters(VICSprite &sprite);
    int ParseZoneFloraSets(VIZoneRadialFlora &flora);
    int ParseActorObj();
    int ParseLODSpriteObj();
    int ParseGroupSpriteObj();
    int ParsePointLightObj();
    int ParseStreamAudioSpriteObj();
    int ParseSimpleSpriteObj();
    int ParseHSpriteObj();
    int ParseCSpriteObj();
    int ParseSoundSpriteObj();
    int ParseParticleSpriteObj();
    int ParseFloraSpriteObj();
    int ParseEffectVolumeSpriteObj();
    int ParseSurfaceObj();
    int ParseParticleDefinition(VIObjFile &file, VIParticleDefinition &definition);
    int ParseStaticLightingObj(VIArray<int> &actors);
    int ParseSurfaces(VIArray<int> &surfaces);
    int ParseMaterial();
    int ParseMaterial(VIMaterial *material);
    int ParseHSpriteTriggers(VIHSprite &sprite);
    int ParseHSpriteAnimArray();
    int ParseHSpriteAttachments(VIHSprite &sprite);
    int ParseHSpriteSpriteArray();
    int ParseCSpriteSkinList(VICSprite &sprite);
    int ParseCSpriteNodeIDList(VICSprite &sprite);
    int ParseCSpriteASlotList(VICSprite &sprite);
    int ParseCSpriteTSlotList(VICSprite &sprite);
    int ParseCSpriteContSound(VICSprite &sprite);
    int ParseCSpritePartDefinitions();
    int ParseCSpriteSpriteArray();
    int ParseZoneBaseObj();
    int ParseZonePreTranslations(VIZone &zone);
    int ParseZoneRooms(VIZone &zone);
    int ParseZoneStaticTable(VIArray<VIZoneStaticTableElem> &table);
    int ParseZoneFloraSpriteArray(VIZoneRadialFlora &flora);
    int ParseZoneRoomActorsObj();
    int ParseZoneRoomStaticLightingsObj();
    int ParseWorldObj(int justBase);
    int ParseWorldBase(VIWorld &world);
    int ParseWorldRegions(VIWorld &world);
    int ParseResourceDirObj(int skip, VIResourceDir &directory);
    int ParseResourceTable(VIArray<VIResourceElem> &table);
    int ParseLODSpriteSpriteArray();
    int ParseLODSpriteLevels(VILODSprite &sprite);
    int ParseSkinLODSpriteLevels(VILODSprite &sprite);
    int ParseSkinLODSpriteSpriteArray();
    int ParseGroupSpriteSpriteArray();
    int ParseGroupSpriteMembers(VIGroupSprite &sprite);
    int ParsePointSpriteObj();
    int ParseSubSprite();
    int ParseSound();
    int ParseSoundArray();

    int ParseAdpcmObj();
    int ParseXmObj();
    int ParseObject();
    int ParseSprite();
    int ParseSurface();
    int ParseSimpleSubSpriteObj();
    int ParseSkinSubSpriteObj();
    int ParseSkinLODSpriteObj();
    int ParseHSpriteAnimObj();
    int ParseHSpriteAnim();
    int ParseParticleDefinition();
    int ParseParticleDefinitionObj();
    int ParseStaticLighting(VIArray<int> &actors);
    int ParseZoneActor();
    int ParseZoneFlora();
    int ParseZoneRoom(VIZoneRoom &room);
    int ParseZoneTree(VIZoneTree &tree);
    int ParseWorldBaseHeader(VIWorld &world);
    int ParseWorldTree(VIWorldTree &tree);
    int ParseWorldZoneProxies(VIWorld &world);
    int ParseWorldZones(VIWorld &world);

    int hold;                   // 0x00
    void (*progress)(void *);   // 0x04
    void *progressData;         // 0x08
    VIRaster *raster;           // 0x0C
    VISoundDevice *sound;       // 0x10
    void *f14;
    VIScene *scene;             // 0x18
    VIZone *zone;               // 0x1C, or the world
    VIDictionary *dictionary;   // 0x20
    VIObjFile *file;            // 0x24
};

#endif
