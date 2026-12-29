// VIScene, its world and its actors. The classes are partial.
#ifndef VISCENE_H
#define VISCENE_H

#include "vicontainers.h"
#include "vimap.h"
#include "vimath.h"

class VIScene;
class VIWorld;
class VIRaster;
class VISoundDevice;
class VIDictionary;
class VILoader;
class VICollSphere;
class VICollRay;
class VISprite;
class VIEmitterQuery;
struct VIActor;
enum VISpriteType {
    VISPRITE_SIMPLE = 1, VISPRITE_POINT, VISPRITE_SKIN, VISPRITE_HSPRITE, VISPRITE_CSPRITE, VISPRITE_NAME, VISPRITE_LOD, VISPRITE_LIGHT,
    VISPRITE_SOUND, VISPRITE_PARTICLE, VISPRITE_GROUP, VISPRITE_STREAMAUDIO, VISPRITE_FLORA, VISPRITE_EFFECTVOLUME
};
enum VIResourceType {
    VIRESOURCE_SURFACE = 1, VIRESOURCE_MATERIAL, VIRESOURCE_PALETTE, VIRESOURCE_SPRITE, VIRESOURCE_HSPRITE, VIRESOURCE_ANIMATION,
    VIRESOURCE_CSPRITE, VIRESOURCE_REFMAP, VIRESOURCE_9, VIRESOURCE_COLLBUFFER, VIRESOURCE_PRIMBUFFER, VIRESOURCE_FONT, VIRESOURCE_13,
    VIRESOURCE_SOUND, VIRESOURCE_15, VIRESOURCE_16, VIRESOURCE_17, VIRESOURCE_19 = 19, VIRESOURCE_20, VIRESOURCE_STATICLIGHTING = 22,
    VIRESOURCE_23, VIRESOURCE_24, VIRESOURCE_25, VIRESOURCE_26
};

struct VIColor32 {
    unsigned char r, g, b, a;
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() {}
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    void Set(const VIColor32 &color)
    {
        r = color.r * (1.0f / 255.0f);
        g = color.g * (1.0f / 255.0f);
        b = color.b * (1.0f / 255.0f);
        a = color.a * (1.0f / 255.0f);
    }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VICamera;

// Which actors are left out.
class VIActorFilter {
public:
    int unknown0;

    virtual int FilterActor(VIScene &scene, int actor);
};

class VIQueryTriList;
struct VIPickSegment;

class VILoader;
class VIClipStack {
public:
    int Reset();
    int CullByTop(const VISphere &sphere);
    int CullByTop(const VIBBox &box);
    int PushFrustum(VICamera &camera);
    int PushBBox(VIBBox &box);
    int PushPortal(VICamera &camera, int count, VIVect3 *corners);
    int PushPortal(VIVect3 &center, float radius, int count, VIVect3 *corners, VIPlane &plane);
    int ClipByTop(int count, VIVect3 *corners, int &outCount, VIVect3 **out);
    int GetTop(int &numCorners, VIVect3 **corners, int &numPlanes, VIPlane **planes);
    int Pop();

    int unknown0;
};

class VICollide {
public:
    int Cull(VICollSphere &sphere, VISphere &bounds);
    int Cull(VICollRay &ray, VISphere &bounds);
    int SetWorld(const VIMatrix44 &matrix);
    int ShareCollBuffer(int index);
    int ReleaseCollBuffer(int index);
};

// Which actors are left out.
class VISceneFilter {
public:
    int unknown0;
    int actor;                  // 0x04: the last one that was hit
    int sprite;                 // 0x08
    int attachment;             // 0x0C

    virtual int FilterActor(VIScene &scene, int actor);
};

class VISceneQuery {
public:
    int EndQuery();

    int limit;                  // 0x00
    VIVector<int> found;        // 0x04
    VIMultiMap<float, int> actors;  // 0x10

    virtual int FilterActor(VIScene &scene, int actor);
};

class VIEmitterQuery {
public:
    int unknown0[2];
    int actor;                  // 0x08
    int sprite;                 // 0x0C
};

class VISprite {
public:
    int id;                     // 0x00
    int users;                  // 0x04
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    float range;                // 0x30: seen from this far
    VISpriteType type;          // 0x34
    int shared;                 // 0x38: another sprite it holds, or -1

    virtual ~VISprite();
    virtual int NeedsCopy(VIScene &scene);  // 1 if every actor must have one of its own
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int QueryEmitters(VIScene &scene, const VIMatrix44 &matrix, VIEmitterQuery &query);
    virtual int QueryIntersection(const VIBBox &box, VIQueryTriList &list, VIMatrix44 &matrix, VIScene &scene);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
};

class VICamera {
public:
    const VIVect3 &Location() const { return location; }

    int unknown0[7];
    VIVect3 location;           // 0x1C
    int unknown28[2];
    int view[16];               // 0x30: a VIMatrix44
};

struct VIActor {
    void CalcObjectToWorld();

    VIMatrix44 matrix;          // 0x00
    int flags;                  // 0x40
    VIVect3 location;           // 0x44
    VIVect3 rotation;           // 0x50
    float scale;                // 0x5C
    int sprite;                 // 0x60: -1 for none
    unsigned int resource;      // 0x64: of a static actor
    int transfer;               // 0x68: -1 for none
    int lighting;               // 0x6C: -1 for none
    VIColor32F color;           // 0x70
    int stamp;                  // 0x80: of the query that saw it last
    int unknown84;
    VISphere bounds;            // 0x88
    int firstOccup;             // 0x98
    int lastOccup;              // 0x9C
};

// A door: a polygon of the room's corners, and the room behind it.
struct VIZonePortal {
    VIPlane plane;              // 0x00
    int first;                  // 0x10: of its corners
    int count;                  // 0x14
    int room;                   // 0x18: the one behind it
    unsigned int flags;         // 0x1C: 1 while one looks through it
};

struct VIZoneRoom {
    bool Exists() const { return !(flags & 1); }

    int Init(int doors, int vertices, unsigned int a, unsigned int b, VIBBox &bounds);

    unsigned int flags;         // 0x00: 1 none, 2 proxy, 4 holds its palette, 8 and 32 its tables are read, 16 its actors have sprites
    VIBBox bounds;              // 0x04
    int sprite;                 // 0x1C: -1 for none
    int stamp;                  // 0x20: of the last streaming
    int renderStamp;            // 0x24
    unsigned int spriteID;      // 0x28
    int spriteTransfer;         // 0x2C: -1 for none
    unsigned int paletteID;     // 0x30
    int paletteTransfer;        // 0x34: -1 for none
    int tableTransfer;          // 0x38: -1 for none
    VIArray<int> actors;        // 0x3C
    VIArray<int> statics;       // 0x44
    int portalCount;            // 0x4C
    int unknown50[3];
    VIZonePortal *portals;      // 0x5C
    VIVect3 *vertices;          // 0x60: the corners of all doors, one after the other
    int unknown64;
    int first;                  // 0x68: VISceneOccup
    int last;                   // 0x6C
    int unknown70[2];
};

struct VIZoneLeaf {
    int room;                   // 0x00
    unsigned int flags;         // 0x04
};

struct VIZone;

struct VISceneProxQueryVars {
    VISceneProxQueryVars() { center.Set(0.0f, 0.0f, 0.0f); radius = 0.0f; }

    int f0;
    VIScene *scene;             // 0x04
    VIVect3 center;             // 0x08
    float radius;               // 0x14
    VISceneQuery *query;        // 0x18
};

struct VIScenePickVars;
struct VIPickSegment {
    VIVect3 from;               // 0x00
    VIVect3 to;                 // 0x0C
};

struct VIScenePickVars {
    int f0;
    VIScene *scene;             // 0x04
    VISceneFilter *filter;      // 0x08
    VIPickSegment *segment;     // 0x0C
    VIRaster *raster;           // 0x10
    VIVect3 from;               // 0x14
    VIVect3 to;                 // 0x20
};

struct VISceneBBoxQueryVars {
    int f0;
    VIScene *scene;             // 0x04
    VIBBox box;                 // 0x08
    VISceneQuery *query;        // 0x20
    VIVect3 corners[8];         // 0x24
};

struct VISceneIntersectVars {
    int f0;
    VIBBox box;                 // 0x04
    VIScene *scene;             // 0x1C
    VIActorFilter *filter;      // 0x20
    VICollide *collide;         // 0x24
    VIQueryTriList *list;       // 0x28
    VIVect3 corners[8];         // 0x2C
    VISphere sphere;            // 0x8C
};

struct VISceneInsertVars {
    int f0;
    VIActor *actor;             // 0x04
    int f8;
    VIScene *scene;             // 0x0C
    VIVect3 corners[8];         // 0x10
    VISphere sphere;            // 0x70
};

struct VISceneStreamVars {
    int f0;                     // 0x00: a new number for every time
    VIScene *scene;             // 0x04
    VIDictionary *dictionary;   // 0x08
    VIRaster *raster;           // 0x0C
    int unknown10;
    VICollide *collide;         // 0x14
    VILoader *loader;           // 0x18
    int f1C;
    int f20;
};

// Things within the first distance come in, those beyond the second go out.
struct VISceneStreamRadialVars : public VISceneStreamVars {
    float f24;
    float f28;
    float f2C;                  // for the static actors
    float f30;
    float f34;
    VIVect3 location;           // 0x38
};

struct VISceneBBoxStreamVars : public VISceneStreamVars {
    VIBBox in;                  // 0x24
    VIBBox out;                 // 0x3C
    VIVect3 corners[8];         // 0x54
};

struct VISceneDisplayElem {
    int zone;                   // 0x00
    int actor;                  // 0x04: -1 for none
    int sprite;                 // 0x08
};

struct VISceneRendVars {
    int f0;
    VIScene *scene;             // 0x04
    VIWorld *world;             // 0x08
    VICamera *camera;           // 0x0C
    VIRaster *raster;           // 0x10
    VIClipStack *clip;          // 0x14
    int numCorners;             // 0x18: of what is seen through
    VIVect3 *corners;           // 0x1C
    int numPlanes;              // 0x20
    VIPlane *planes;            // 0x24
    int depth;                  // 0x28
    int unknown2C;
    int zone;                   // 0x30
    float actorDistance;        // 0x34
};

// The box around a sphere.
inline void Enclose(VIBBox &box, const VIVect3 &center, float r)
{
    VIVect3 &min = box.min;
    min = center;
    min.x -= r;
    min.y -= r;
    min.z -= r;
    VIVect3 &max = box.max;
    max = center;
    max.x += r;
    max.y += r;
    max.z += r;
}

struct VISceneVisQueryVars {
    VISceneVisQueryVars() { center.Set(0.0f, 0.0f, 0.0f); radius = 0.0f; }

    int f0;
    VIScene *scene;             // 0x04
    VIVect3 center;             // 0x08
    float radius;               // 0x14
    VISceneQuery *query;        // 0x18
    VIWorld *world;             // 0x1C
    VIClipStack *clip;          // 0x20
    int numCorners;             // 0x24
    VIVect3 *corners;           // 0x28
    int numPlanes;              // 0x2C
    VIPlane *planes;            // 0x30
    int unknown34;
    int f38;
};

struct VIZoneNode {
    VIVect3 normal;             // 0x00
    float distance;             // 0x0C
    unsigned int front;         // 0x10
    unsigned int back;          // 0x14
};

class VIZoneTree {
public:
    int Init(int numNodes, int numLeaves);
    int Clear();

    VIArray<VIZoneNode> nodes;  // 0x00
    VIArray<VIZoneLeaf> leaves; // 0x08
};

struct VIRadialFloraModel {
    int sprite;                 // 0x00
    int unknown4[6];
};

class VIZoneRadialFlora {
public:
    int Clear();
    VIArray<VIRadialFloraModel> &Models() { return models; }

    VIArray<VIRadialFloraModel> models; // 0x00
    int unknown8[5];
};

struct VIResourceElem {
    unsigned long place;        // 0x00: in the file
    unsigned int size;          // 0x08
    unsigned int id;            // 0x0C
};

struct VIZoneStaticTableElem {
    unsigned long table;        // 0x00: its place in the file, -1 for none
    unsigned int tableSize;     // 0x08
    unsigned long second;       // 0x10
    unsigned int secondSize;    // 0x18
};

struct VIZone {
    int Load(unsigned int resource, int kind, VILoader &loader, int priority);
    int Init();
    int Clear();
    int ResetToProxy(VIScene &scene);
    int Find(unsigned int resource, unsigned long &place, unsigned int &size);
    int FindLeaf(const VIVect3 &at) const;
    int SetPretranslations(VIRaster &raster, VICamera &camera);
    int RenderRoom(int room, VISceneRendVars &vars);
    int RenderThroughPortals(int room, VISceneRendVars &vars);
    int QueryThroughPortals(int room, VISceneVisQueryVars &vars);
    int Stream(int node, VISceneStreamRadialVars &vars);
    int StreamLeaf(int leaf, VISceneStreamRadialVars &vars);
    int Stream(int node, VISceneBBoxStreamVars &vars);
    int StreamLeaf(int leaf, VISceneBBoxStreamVars &vars);
    int Stream(VISceneStreamRadialVars &vars);
    int Stream(VISceneBBoxStreamVars &vars);
    int QueryVisibleRoom(int room, VISceneVisQueryVars &vars);
    int StreamRoomIn(int room, VISceneStreamVars &vars);
    int StreamRoomHalt(int room, VISceneStreamVars &vars);
    int StreamRoomOut(int room, VISceneStreamVars &vars);
    int StreamRoomStaticsIn(int room, VISceneStreamVars &vars);
    int StreamRoomStaticsHalt(int room, VISceneStreamVars &vars);
    int StreamRoomStaticsOut(int room, VISceneStreamVars &vars);
    VIArray<VIZoneRoom> &Rooms() { return rooms; }
    VIArray<VIVect3> &PreTranslations() { return preTranslations; }
    VIZoneRadialFlora &Flora() { return flora; }
    VIArray<VIResourceElem> &Resources() { return resources; }

    int flags;                  // 0x000
    unsigned long id;           // 0x008
    unsigned long resourceID;   // 0x010
    unsigned int size;          // 0x018: in the file
    int transfer;               // 0x01C: -1 for none
    VIVect3 origin;             // 0x020
    VIBBox bounds;              // 0x02C
    VIZoneTree tree;            // 0x044
    VIArray<VIVect3> preTranslations;   // 0x054
    VIArray<VIZoneRoom> rooms;  // 0x05C
    VIArray<VIResourceElem> resources;  // 0x064
    VIArray<VIZoneStaticTableElem> statics; // 0x06C
    VIZoneRadialFlora flora;    // 0x074
    float toWorld[4][4];        // 0x090
    VIVect3 translations[32];   // 0x0D0
};

class VIAtmosphere {
public:
    enum SKYTYPE { SKY_NONE };

    int SetResources(VIScene &scene);
    int SetDefaultSky(SKYTYPE type, bool now);
    int SetPlaneOfSky(int plane);

    int unknown0[1167];
};

// The four profiles of the ground around a place, and how much of each.
struct VITerrainProfileBlend {
    int profile[4];             // 0x00
    float weight[4];            // 0x10
};

struct VITerrainProfile {
#ifdef VIWORLD_CTOR
    VITerrainProfile() { color.Set(0.0f, 0.0f, 0.0f, 0.0f); }
#endif

    int unknown0[2];
    VIColor32F color;           // 0x08
    VIAtmosphere::SKYTYPE sky;  // 0x18
    int unknown1C[3];
};

struct VIWorldRegion {
    unsigned char kind;
};

struct VIWorldNode : public VIZoneNode {
};

struct VIWorldLeaf {
    int zone;
};

class VIWorldTree {
public:
#ifdef VIWORLD_CTOR
    VIWorldTree();
#endif
    int Init(int numNodes, int numLeaves);

    const VIArray<VIWorldNode> &Nodes() const { return nodes; }

    VIArray<VIWorldNode> nodes; // 0x00
    VIArray<VIWorldLeaf> leaves;    // 0x08
};

class VIWorld {
public:
#ifdef VIWORLD_CTOR
    VIWorld();
#endif
    int QueryProximal(VISceneProxQueryVars &vars);
    int Pick(VIScenePickVars &vars);
    int Stream(VISceneStreamRadialVars &vars);
    int Stream(VISceneBBoxStreamVars &vars);
    int QueryVolume(VISceneBBoxQueryVars &vars);
    int QueryIntersection(VISceneIntersectVars &vars);
    int InsertActor(VISceneInsertVars &vars);
    int Init(int numZones, int newColumns, int newRows, int newLayers, float newSize, const VIVect3 &newOrigin, const VIBBox &newBounds);
    int SetProfiles();
    int CalcProfileBlend(const VIVect3 &at, VITerrainProfileBlend &blend);
    int StreamLeaf(int leaf, VISceneStreamRadialVars &vars);
    int StreamLeaf(int leaf, VISceneBBoxStreamVars &vars);
    int RenderByPortals(VISceneRendVars &vars);
    int RenderByFrustum(VISceneRendVars &vars);
    int QueryVisible(VISceneVisQueryVars &vars);
    int QueryVisibleBySphere(VISceneVisQueryVars &vars);
    int QueryVisibleWithPortals(VISceneVisQueryVars &vars);
    bool IsEmpty() const { if (tree.nodes.size || tree.leaves.size) return false; return true; }
    int FindLeaf(const VIVect3 &at, int &zone, int &leaf) const;

    VIBBox bounds;              // 0x00
    int columns;                // 0x18
    int rows;                   // 0x1C
    float size;                 // 0x20
    VIVect3 origin;             // 0x24
    int layers;                 // 0x30
    VIWorldTree tree;           // 0x34
    int unknown44;
    VIArray<VIZone> zones;      // 0x48
    VIArray<VIWorldRegion> regions; // 0x50
    VITerrainProfile profiles[22];  // 0x58
};


class VILoader {
public:
    int CompleteAll(VIScene &scene);
    int Process(VIScene &scene);
    int AllComplete();
    int Release(int transfer, VIScene &scene);
    int Load(int priority, unsigned long offset, unsigned int size, int kind);
    int Load(int priority, unsigned int resource, unsigned long offset, unsigned int size, int kind);
    int IsComplete(int transfer);
};

class VIResource {
public:
    VIResource() { users = 0; id = 0; }

    int id;                     // 0x00
    int users;                  // 0x04
};

class VIHSpriteAnim : public VIResource {
public:
    ~VIHSpriteAnim();
};

class VIStaticLighting : public VIResource {
public:
    VIArray<int> colors;        // 0x08
};

class VIRefMap : public VIResource {
public:
    VIMap<int, int> map;        // 0x08
};

enum VIMaterialFillType { VIFILL_TEXTURE };
enum VIAlphaBlendMode { VIBLEND_SUBTRACT = 3 };
enum VIMaterialWrapMode { VIWRAP_CLAMP = 3 };

class VIMaterial {
public:
    int Init(int layers);
    int SetLayerFillType(int layer, VIMaterialFillType type);
    int SetLayerModulate(int layer, int modulate);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    int SetLayerTextureLODBias(int layer, float bias);
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int SetLayerWrapMode(int layer, VIMaterialWrapMode mode);
    int SetZWrite(int write);
    int SetZTest(int test);
    int SetDither(int dither);
};

class VISoundDevice {
public:
    int Stop(int handle);
    int ShareSound(int index);
    int ReleaseSound(int index, VIDictionary &dictionary);
};

class VISceneSoundTrackState {
public:
    int Clear();

    int f0;
    int unknown4;
    long f8;
    int f10;
    int f14;
    int transfer;               // 0x18: -1 for none
    int handle;                 // 0x1C: -1 for none
    int f20;
    int sound;                  // 0x24: -1 for none
};

class VISceneSoundTrack {
public:
    int stopped;                // 0x00
    int unknown4[7];
    int underwater;             // 0x20: a sound
    int handle;                 // 0x24: -1 for none
    int unknown28[4];
    VISceneSoundTrackState states[2];   // 0x38
};

class VIRaster {
public:
    int Cull(VIPickSegment &segment, VISphere &sphere);
    int SetModelView(const VIMatrix44 &matrix);
    int SetStaticLighting(const VIColor32F &color);
    int ReleaseMaterialPal(int index, VIDictionary &dictionary);
    int ShareMaterialPal(int index);
    int ShareSurface(int index);
    int ReleaseSurface(int index, VIDictionary &dictionary);
    int ShareMaterial(int index);
    int ReleaseMaterial(int index, VIDictionary &dictionary);
    int SharePrimBuffer(int index);
    int ReleasePrimBuffer(int index, VIDictionary &dictionary);
    int ShareFont(int index);
    int ReleaseFont(int index, VIDictionary &dictionary);
    int CreateMaterial(int hold);
    VIMaterial *Material(int index);
    int SetPreTranslations(int count, VIVect3 *translations, const VIVect3 &from);
};

class VIDictionary {
public:
    int Find(unsigned int id, VIResourceType &type, int &index);
    int FindTyped(unsigned int id, VIResourceType type, int &index);
    int Remove(VIResource &resource);
};

class VIScene {
public:
    struct VISceneOccup {
        short zone;                 // 0x00
        short room;                 // 0x02
        int actor;                  // 0x04
        int next;                   // 0x08: of the same actor
        int previous;               // 0x0C
        int nextInRoom;             // 0x10
        int previousInRoom;         // 0x14
    };

    int QueryProximalActors(const VISphere &sphere, VISceneQuery &query);
    int Pick(VIPickSegment &segment, VISceneFilter &filter);
    int StreamFillCache(const VIVect3 &location, VILoader &loader, int a);
    int StreamFillCache(const VIBBox &box, VILoader &loader, int a);
    int StreamClearCache(VILoader &loader, int a);
    int ReleaseSprite(int index);
    int ReleaseRefMap(int index);
    int UpdateActors();
    int UpdateActors(VIArray<int> &actors);
    int UpdateActor(int actor);
    int CreateActor(const VIVect3 &at, const VIVect3 &rotation, float scale, int sprite);
    int CreateStaticProxyActor(const VIVect3 &at, const VIVect3 &rotation, float scale, unsigned int resource, VIColor32 &color);
    int CalcActorBBox(int actor, VIBBox &box) const;
    int SetActorSprite(int actor, int sprite);
    int ReplaceProxyActor(int actor, int sprite);
    int ReleaseActor(int actor);
    int ShareSprite(int index);
    int CreateRefMap(int hold);
    int GetActorSprite(int actor) const;
    int ReleaseStaticLighting(int index);
    int CreateSprite(VISpriteType type, int hold);
    int ShareResource(unsigned int id);
    int ReleaseResource(unsigned int id);
    int ShareAnimation(int index);
    int ReleaseAnimation(int index);
    int ShareRefMap(int index);
    int ShareStaticLighting(int index);
    int StopSoundTrack(VILoader &loader, int unused);
    int SetSky(VICamera &camera, int now);
    int SetSky();
    int QueryVisibleActors(const VISphere &sphere, VISceneQuery &query);
    int Stream(const VIVect3 &location, VILoader &loader, int priority);
    int RasterSprite(VICamera &camera, int sprite, unsigned int flags);
    int RasterActor(VICamera &camera, int actor, VIClipStack &clip);
    int StreamInCompleteActor(int actor, VISceneStreamVars &vars);
    int StreamHaltStaticActor(int actor, VISceneStreamVars &vars);
    int StreamOutStaticActor(int actor, VISceneStreamVars &vars);
    int ReplaceProxyRooms(VIZone &zone);
    int ReplaceStaticProxyActors(VIZone &zone);
    int QueryVolumeActor(int actor, VIBBox &box, VISceneQuery &query);
    int QueryIntersectionActor(int actor, VIBBox &box, VIActorFilter &filter, VIQueryTriList &list);
    int PickActor(VIPickSegment &segment, VISceneFilter &filter, int actor);
    int QueryVisibleActor(int actor, VISphere &sphere, VISceneQuery &query);
    int QueryActorsInVolume(const VIBBox &box, VISceneQuery &query);
    int QueryIntersection(VIBBox &box, VIActorFilter &filter, VIQueryTriList &list);
    int RemoveActorsFromZone(VIZone &zone, VIArray<int> &actors);
    int ReleaseStatic(VIZone &zone, VILoader &loader);
    int StreamInStaticActor(int actor, VIZone &zone, VISceneStreamVars &vars);
    // Makes the actor's sprite a copy if it cannot be shared.
    void UseSprite(VIActor *actor, int index)
    {
        if (sprites[index]->NeedsCopy(*this) == 1) {
            int copy = sprites[index]->Copy(*this, raster, sound, *collide, 0);
            actor->sprite = copy;
            sprites[copy]->shared = index;
            ++sprites[index]->users;
        }
        ++sprites[actor->sprite]->users;
    }
    int UpdateProxyActor(int actor);
    int InsertActor(int actor, int zone, int room);
    int RemoveActor(int actor);
    int CollideActor(VICollSphere &sphere, VISceneFilter &filter, int actor);
    int CollideActor(VICollRay &ray, VISceneFilter &filter, int actor);
    int QueryProximalActor(int actor, VISphere &sphere, VISceneQuery &query);
    int QueryEmittersAtLocation(const VICamera &camera, VIEmitterQuery &query);
    int QueryEmittersAtLocationActor(int actor, const VICamera &camera, VIEmitterQuery &query);
    int QueryEmittersActor(int actor, const VICamera &camera, const VISphere &sphere, VIEmitterQuery &query);

    int unknown0;
    VIWorld world;              // 0x0004
    VIList<VIActor> actors;     // 0x03CC
    VIList<VISceneOccup> occups;    // 0x03D8
    VIPool<VISprite *> sprites; // 0x03E4
    VIPool<VIHSpriteAnim *> animations; // 0x03FC
    VIPool<VIRefMap *> refMaps; // 0x0414
    VIPool<VIStaticLighting *> staticLightings; // 0x042C
    int lighting;               // 0x0444
    int f448;
    int f44C;
    int unknown450[2];
    VIVector<VISceneDisplayElem> display;   // 0x0458
    int unknown464[7];
    long time;                  // 0x0480
    int unknown488[2];
    VIMatrix44 f490;            // 0x0490
    VIMatrix44 view;            // 0x04D0
    VIClipStack clip;           // 0x0510
    int unknown514[12];
    int stamp;                  // 0x0544: one more after every query
    int unknown548[62];
    VIAtmosphere atmosphere;    // 0x0640
    float shadowRange;          // 0x187C: squared
    int shadowMaterial;         // 0x1880
    int shadowTexture;          // 0x1884: -1 for none
    int shadowed[128];          // 0x1888: actors that throw a shadow
    int numShadowed;            // 0x1A88
    int unknown1A8C;
    VISceneSoundTrack soundTrack;   // 0x1A90
    char unknown1B18[0x2A48 - 0x1B18];
    float streamNear[2];        // 0x2A48
    float streamFar[2];         // 0x2A50
    float f2A58;
    float usedNear[2];          // 0x2A5C
    float usedFar[2];           // 0x2A64
    int unknown2A6C;
    long widened;               // 0x2A70: when it last came to stream from further away
    char unknown2A78[0x4B98 - 0x2A78];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
    VICollide *collide;         // 0x4BA4
};

#endif
