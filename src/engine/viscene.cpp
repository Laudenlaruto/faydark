// Small accessors of srs/VIScene. The classes are partial: only the members these functions touch.

#include "vicontainers.h"

class VIVect3;
class VIBBox;
class VIActor;
enum VIPersonalLightMode {};
enum VIRadialFloraMode {};
enum VISceneBBoxDrawStyle {};

// The part of VIWorld that VIScene embeds at 0x4.
class VIWorld {
public:
    int GetTerrainProfile(int row, int col) const;
    int CalcTerrainProfile(const VIVect3 &pos) const;
    int CalcTerrainCell(const VIVect3 &pos, int &row, int &col) const;
    int CalcTerrainCellBVolume(int row, int col, VIBBox &box) const;

    char bbox;              // 0x00
    char pad1[0x18 - 0x1];
    int rows;               // 0x18
    int cols;               // 0x1C
    float gridSize;         // 0x20
    char pad24[0x30 - 0x24];
    int cells;              // 0x30: terrain cells per world grid cell, each way
};

// What an actor handle points to.
struct VISceneActorData {
    char pad0[0x40];
    int flags;              // 0x40: 1 hidden, 2 bbox shown, 4 proxy, 8 static, 0x10 no collision, 0x20 silent
    int location[3];        // 0x44
    int hpr[3];             // 0x50
    float scale;            // 0x5C
    int sprite;             // 0x60
    int pad64[8];
    int id;                 // 0x84
};

class VIScene {
public:
    long long GetTime();
    void ClearShadowQueue();
    int GetNullSprite();
    int GetLightUISprite();
    int GetSoundUISprite();
    int GetParticleUISprite();
    int GetPointUISprite();
    int GetStreamAudioUISprite();
    int GetRadialFloraMode() const;
    int GetWorldGridNumRows();
    int GetWorldGridNumCols();
    float GetWorldGridSize();
    char *GetWorldBBox();
    int GetActorBBoxDrawStyle() const;
    int SetTime(long time);
    int Sprite(int i);
    int SetLightUISprite(int sprite);
    int SetSoundUISprite(int sprite);
    int SetParticleUISprite(int sprite);
    int SetPointUISprite(int sprite);
    int SetStreamAudioUISprite(int sprite);
    int Animation(int i);
    int RefMap(int i);
    int StaticLighting(int i);
    int SetPersonalLightMode(VIPersonalLightMode mode);
    int SetRadialFloraMode(VIRadialFloraMode mode);
    int GetTerrainGridNumRows() const;
    int GetTerrainGridNumCols() const;
    float GetTerrainGridSize() const;
    int GetTerrainProfile(int row, int col) const;
    int GetTerrainProfile(const VIVect3 &pos) const;
    int GetTerrainGridCell(const VIVect3 &pos, int &row, int &col) const;
    int GetTerrainGridCellBVolume(int row, int col, VIBBox &box) const;
    int GetNumActors() const;
    int IsActorProxy(int actor);
    int IsActorStatic(int actor);
    int *GetActorLocation(int actor) const;
    int *GetActorHPR(int actor) const;
    float GetActorScale(int actor) const;
    int GetActorSprite(int actor) const;
    int GetActorSpritePtr(int actor) const;
    int SetActorVisibility(int actor, int on);
    int IsActorVisible(int actor);
    int SetActorBBoxVisibility(int actor, int on);
    int IsActorBBoxVisible(int actor);
    int SetActorCollideable(int actor, int on);
    int IsActorCollideable(int actor);
    int SetActorAudible(int actor, int on);
    int IsActorAudible(int actor);
    int SetActorID(int actor, int id);
    int GetActorID(int actor);
    int SetActorBBoxDrawStyle(VISceneBBoxDrawStyle style);

    int unknown0;
    VIWorld world;                  // 0x004
    char pad38[0x3CC - 0x4 - sizeof(VIWorld)];
    VIList<VIActor> actors;         // 0x3CC
    char pad3D0[0x3E4 - 0x3CC - sizeof(VIList<VIActor>)];
    VIPool<int> sprites;            // 0x3E4
    VIPool<int> animations;         // 0x3FC
    VIPool<int> refMaps;            // 0x414
    VIPool<int> staticLightings;    // 0x42C
    char pad444[0x464 - 0x42C - sizeof(VIPool<int>)];
    int f464;
    int f468;
    int f46C;
    int f470;
    int f474;
    int f478;
    char pad47C[0x480 - 0x47C];
    long long f480;
    char pad488[0x1A88 - 0x488];
    int f1A88;
    char pad1A8C[0x2A14 - 0x1A8C];
    int personalLightMode;          // 0x2A14
    char pad2A18[0x2A78 - 0x2A18];
    int f2A78;
    char pad2A7C[0x4B94 - 0x2A7C];
    int f4B94;
};

long long VIScene::GetTime()
{
    return f480;
}

void VIScene::ClearShadowQueue()
{
    f1A88 = 0;
}

int VIScene::GetNullSprite()
{
    return f464;
}

int VIScene::GetLightUISprite()
{
    return f46C;
}

int VIScene::GetSoundUISprite()
{
    return f468;
}

int VIScene::GetParticleUISprite()
{
    return f470;
}

int VIScene::GetPointUISprite()
{
    return f474;
}

int VIScene::GetStreamAudioUISprite()
{
    return f478;
}

int VIScene::GetRadialFloraMode() const
{
    return f4B94;
}

int VIScene::GetWorldGridNumRows()
{
    return world.rows;
}

int VIScene::GetWorldGridNumCols()
{
    return world.cols;
}

float VIScene::GetWorldGridSize()
{
    return world.gridSize;
}

char *VIScene::GetWorldBBox()
{
    return &world.bbox;
}

int VIScene::GetActorBBoxDrawStyle() const
{
    return f2A78;
}

int VIScene::SetTime(long time)
{
    f480 = time;
    return 0;
}

int VIScene::Sprite(int i)
{
    return sprites[i];
}

int VIScene::SetLightUISprite(int sprite)
{
    f46C = sprite;
    return 0;
}

int VIScene::SetSoundUISprite(int sprite)
{
    f468 = sprite;
    return 0;
}

int VIScene::SetParticleUISprite(int sprite)
{
    f470 = sprite;
    return 0;
}

int VIScene::SetPointUISprite(int sprite)
{
    f474 = sprite;
    return 0;
}

int VIScene::SetStreamAudioUISprite(int sprite)
{
    f478 = sprite;
    return 0;
}

int VIScene::Animation(int i)
{
    return animations[i];
}

int VIScene::RefMap(int i)
{
    return refMaps[i];
}

int VIScene::StaticLighting(int i)
{
    return staticLightings[i];
}

int VIScene::SetPersonalLightMode(VIPersonalLightMode mode)
{
    personalLightMode = mode;
    return 0;
}

int VIScene::SetRadialFloraMode(VIRadialFloraMode mode)
{
    f4B94 = mode;
    return 0;
}

int VIScene::GetTerrainGridNumRows() const
{
    return world.cells * world.rows;
}

int VIScene::GetTerrainGridNumCols() const
{
    return world.cells * world.cols;
}

float VIScene::GetTerrainGridSize() const
{
    return world.gridSize / world.cells;
}

int VIScene::GetTerrainProfile(int row, int col) const
{
    return world.GetTerrainProfile(row, col);
}

int VIScene::GetTerrainProfile(const VIVect3 &pos) const
{
    return world.CalcTerrainProfile(pos);
}

int VIScene::GetTerrainGridCell(const VIVect3 &pos, int &row, int &col) const
{
    return world.CalcTerrainCell(pos, row, col);
}

int VIScene::GetTerrainGridCellBVolume(int row, int col, VIBBox &box) const
{
    return world.CalcTerrainCellBVolume(row, col, box);
}

int VIScene::GetNumActors() const
{
    return actors.Size();
}

int VIScene::IsActorProxy(int actor)
{
    return (((VISceneActorData *)actor)->flags >> 2) & 1;
}

int VIScene::IsActorStatic(int actor)
{
    return (((VISceneActorData *)actor)->flags >> 3) & 1;
}

int *VIScene::GetActorLocation(int actor) const
{
    return ((VISceneActorData *)actor)->location;
}

int *VIScene::GetActorHPR(int actor) const
{
    return ((VISceneActorData *)actor)->hpr;
}

float VIScene::GetActorScale(int actor) const
{
    return ((VISceneActorData *)actor)->scale;
}

int VIScene::GetActorSprite(int actor) const
{
    return ((VISceneActorData *)actor)->sprite;
}

int VIScene::GetActorSpritePtr(int actor) const
{
    return sprites[((VISceneActorData *)actor)->sprite];
}

int VIScene::SetActorVisibility(int actor, int on)
{
    if (on)
        ((VISceneActorData *)actor)->flags &= ~0x1;
    else
        ((VISceneActorData *)actor)->flags |= 0x1;
    return 0;
}

int VIScene::SetActorBBoxVisibility(int actor, int on)
{
    if (on)
        ((VISceneActorData *)actor)->flags |= 0x2;
    else
        ((VISceneActorData *)actor)->flags &= ~0x2;
    return 0;
}

int VIScene::SetActorCollideable(int actor, int on)
{
    if (on)
        ((VISceneActorData *)actor)->flags &= ~0x10;
    else
        ((VISceneActorData *)actor)->flags |= 0x10;
    return 0;
}

int VIScene::SetActorAudible(int actor, int on)
{
    if (on)
        ((VISceneActorData *)actor)->flags &= ~0x20;
    else
        ((VISceneActorData *)actor)->flags |= 0x20;
    return 0;
}

int VIScene::IsActorVisible(int actor)
{
    return (((VISceneActorData *)actor)->flags ^ 1) & 1;
}

int VIScene::IsActorBBoxVisible(int actor)
{
    return (((VISceneActorData *)actor)->flags >> 1) & 1;
}

int VIScene::IsActorCollideable(int actor)
{
    return !((((VISceneActorData *)actor)->flags >> 4) & 1);
}

int VIScene::IsActorAudible(int actor)
{
    return !((((VISceneActorData *)actor)->flags >> 5) & 1);
}

int VIScene::SetActorID(int actor, int id)
{
    ((VISceneActorData *)actor)->id = id;
    return 0;
}

int VIScene::GetActorID(int actor)
{
    return ((VISceneActorData *)actor)->id;
}

int VIScene::SetActorBBoxDrawStyle(VISceneBBoxDrawStyle style)
{
    f2A78 = style;
    return 0;
}
