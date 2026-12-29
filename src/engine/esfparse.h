// VIESFParse as far as the larger functions need it: the parser of the engine's object files. The classes are partial.
#ifndef ENGINE_ESFPARSE_H
#define ENGINE_ESFPARSE_H

#define VIBBOX_CTOR
#include "vimath.h"

extern "C" float powf(float x, float y);

enum VIResourceType {
    RESOURCE_TEXTURE = 1,
    RESOURCE_SPRITE = 4,
    RESOURCE_ANIMATION = 6,
    RESOURCE_REF_MAP = 8,
    RESOURCE_CSPRITE = 9,
    RESOURCE_PRIM_BUFFER = 0xB,
    RESOURCE_FONT = 0xC,
    RESOURCE_COLL_BUFFER = 0xD,
    RESOURCE_SPELL_EFFECT = 0x15,
    RESOURCE_FLORA = 0x19
};

class VIResource;
class VIScene;

class VIObjFile {
public:
    int ReadBegin(unsigned short &type, unsigned short &version);
    int ReadEnd();
    int NumSubObjects();
    unsigned int ObjectVersion();
    int Read(char &value);
    int Read(signed char &value);
    int Read(unsigned char &value);
    int Read(short &value);
    int Read(unsigned short &value);
    int Read(int &value);
    int Read(unsigned int &value);
    int Read(float &value);
    int Read(unsigned char *data, int size);
};

class VIDictionary {
public:
    int Find(unsigned int id, VIResourceType &type, int &index);
    int Add(VIResource &resource, unsigned int id, VIResourceType type, int index);
};

struct VIVect2S16 {
    short x, y;
    VIVect2S16() { x = 0; y = 0; }
};
struct VIVect3S16 {
    short x, y, z;
    VIVect3S16() { x = 0; y = 0; z = 0; }
};
struct VIVect3S8 {
    signed char x, y, z;
    VIVect3S8() { x = 0; y = 0; z = 0; }
};
struct VIColor32 {
    unsigned char r, g, b, a;
    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
};
struct VIVect4U8 {
    unsigned char x, y, z, w;
    VIVect4U8() { x = 0; y = 0; z = 0; w = 0; }
};
struct VIVect4S8 {
    signed char x, y, z, w;
    VIVect4S8() { x = 0; y = 0; z = 0; w = 0; }
};

class VIPrimBuffer;
class VIRFont;

class VIRaster {
public:
    int CreatePrimBuffer(int permanent);
    VIPrimBuffer *PrimBuffer(int index);
    int ShareMaterialPal(int index);
    int SharePrimBuffer(int index);
    int CreateFont(int permanent);
    VIRFont *Font(int index);
};

enum VICollBufferType { COLLBUFFER_V, COLLBUFFER_PACKV, COLLBUFFER_PACKVG, COLLBUFFER_PACKVGF };

class VICollBuffer {
public:
    int Init(VICollBufferType type, int groups, int strips, int vertices);
    int Lock();
    int Unlock();
    int SetPacking(int at);
    int BeginPrimGroup();
    int EndPrimGroup();
    int Begin(int material);
    int End();
    int VertexGroup(signed char group);
    int FloraType(signed char type);
    int Vertex(VIVect3 &v);
    int Vertex(VIVect3S16 &v);
    int CalcBVolumes(int numGroups, VIVect3 *groups);

    int pad0[2];
    int type;                   // 0x08
};

class VICollide {
public:
    int CreateCollBuffer(int permanent);
    VICollBuffer *CollBuffer(int index);
    int ShareCollBuffer(int index);
};

enum VIPrimBufferType {
    PRIMBUFFER_VUNC,
    PRIMBUFFER_VUNCBW = 1,
    PRIMBUFFER_PACKVUNC = 2,
    PRIMBUFFER_VUNBW = 3,
    PRIMBUFFER_PACKVUNCG = 4,
    PRIMBUFFER_PACKVUNBW = 5,
    PRIMBUFFER_VUNCG = 6,
    PRIMBUFFER_VU = 7,
    PRIMBUFFER_PACKVU = 8
};

class VIPrimBuffer {
public:
    int Init(VIRaster &raster, VIPrimBufferType type, int vertices, int strips, int materials);
    int Lock();
    int Unlock();
    int SetPacking(int at, int uv, int normal);
    int BeginMaterial(int material);
    int EndMaterial();
    int Begin(int vertices);
    int End();
    int UV0(VIVect2 &uv);
    int UV0(VIVect2S16 &uv);
    int Normal(VIVect3 &n);
    int Normal(VIVect3S8 &n);
    int Color(VIColor32 &c);
    int Bones(VIVect4U8 &bones);
    int Weights(VIVect4 &weights);
    int Weights(VIVect4S8 &weights);
    int VertexGroup(short group);
    int Vertex(VIVect3 &v);
    int Vertex(VIVect3S16 &v);
    int CalcBVolumes(int numGroups, VIVect3 *groups);

    int pad0[2];
    int type;                   // 0x08
};

// What the groups of a zone's vertices are moved by.
struct VIPreTranslations {
    int Size() const { return count; }
    VIVect3 *Data() const { return data; }

    int count;                  // 0x00
    VIVect3 *data;              // 0x04
};

class VIZone {
public:
    char pad0[0x54];
    VIPreTranslations preTranslations;  // 0x54
};

class VIHSprite;
class VICSprite;
class VIParticleDefinition;
enum VIPixelStore {};

template <class T> class VIArray;

class VIESFParse {
public:
    int ParseObject();
    int ParseSurfaceArray();
    int ParseSurface();
    int ParseSurfaceObj();
    int ParseMaterialPal();
    int ParseMaterialPalObj();
    int ParsePrimBuffer();
    int ParsePrimBufferObjV0();
    int ParseSkinPrimBuffer();
    int ParseSkinPrimBufferObjV0();
    int ParseFloraPrimBuffer();
    int ParseCollBuffer();
    int ParseSimpleSpriteObj();
    int ParseFloraSpriteObj();
    int ParseSpellEffectObj();
    int ParseFontObj();
    int ParseHSpriteAnimObj();
    int ParseHSpriteAnimArray();
    int ParseHSpriteAnim();
    int ParseSubSprite();
    int ParseHSpriteHierarchy(VIHSprite &sprite);
    int ParseHSpriteTriggers(VIHSprite &sprite);
    int ParseCSpriteObj();
    int ParseCSpriteSpriteArray();
    int ParseCSpriteSkinList(VICSprite &sprite);
    int ParseCSpritePlayList(VICSprite &sprite);
    int ParseCSpriteNodeIDList(VICSprite &sprite);
    int ParseCSpriteASlotList(VICSprite &sprite);
    int ParseCSpriteTSlotList(VICSprite &sprite);
    int ParseCSpriteContSound(VICSprite &sprite);
    int ParseCSpritePartDefinitions();
    int ParseCSpritePartEmitters(VICSprite &sprite);
    int ParseSoundArray();
    int ParseRefMap();
    int ParseParticleDefinition(VIObjFile &from, VIParticleDefinition &definition);
    int Convert4(VIPixelStore &store, unsigned char *from, unsigned char *to, int count);
    int Convert8(VIPixelStore &store, unsigned char *from, unsigned char *to, int count);
    int Convert16(VIPixelStore &store, unsigned char *from, unsigned char *to, int count);
    int Convert24(VIPixelStore &store, unsigned char *from, unsigned char *to, int count);
    int Convert32(VIPixelStore &store, unsigned char *from, unsigned char *to, int count);

    int permanent;              // 0x00
    void (*progress)(void *);   // 0x04
    void *progressData;         // 0x08
    VIRaster *raster;           // 0x0C
    int f10;
    VICollide *collide;         // 0x14
    VIScene *scene;             // 0x18
    VIZone *zone;                // 0x1C
    VIDictionary *dictionary;   // 0x20
    VIObjFile *file;            // 0x24
    unsigned char colors[1024]; // 0x28: a palette
};

#endif
