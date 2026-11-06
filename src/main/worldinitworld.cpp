// Unit main/worldInitWorld: world setup and queries.
#include "prop.h"
#include "texture.h"
#include "world.h"
#include "vec.h"

extern const char D_004636A0[];     // "water patches"

extern const float D_004800C4;
extern float farClip;
void worldSetFrustum(float, float, float, float);
void worldSetDoorCollision(_worldHeader *w, int door, int on);

float worldQueryLightMap(_worldHeader *header, Point3 pos)
{
    return 1.0f;
}

void worldInit()
{
    farClip = 1800.0f;
    worldSetFrustum(50.0f, D_004800C4, 80.0f, 1.0f);
}

// Doors nobody took stay shut: their collision is switched back on.
void worldDeactivateUntakenDoors(_worldHeader *w)
{
    int i = 0;
    if (w->numDoors > 0) {
        do {
            if ((w->doors[i].flags & 1) == 0)
                worldSetDoorCollision(w, i, 0);
            i++;
        } while (i < w->numDoors);
    }
}

// Turns the collision of a door's polyset on (on != 0) or off.
void worldSetDoorCollision(_worldHeader *w, int door, int on)
{
    if (door < 0)
        return;
    if (on)
        w->polysets[w->doors[door].polyset].flags &= 0xFFFD;
    else
        w->polysets[w->doors[door].polyset].flags |= 2;
}

// Lights (on != 0) or clears the flash flag of the entries of a door.
void worldSetDoorFlash(_worldHeader *w, int door, int on)
{
    if (door < 0)
        return;
    for (int i = 0; i < w->doors[door].count; i++) {
        WorldEntry *e = &w->entries[w->doors[door].first + i];
        if (on)
            e->flags |= 0x100;
        else
            e->flags &= ~0x100;
    }
}

// The point the view is centered on: 600 units along the camera's view direction.
void worldSetViewCenter()
{
    worldViewCenter = worldCameraPos + Point3(worldCameraMatrix.m[2], worldCameraMatrix.m[5], worldCameraMatrix.m[8]) * 600.0f;
}

// (Re)allocates the pool of water patches: n patches, none when n is 0.
void worldAllocateWaterPatches(int n)
{
    if (waterPatch) {
        memFree(waterPatch);
        waterPatch = 0;
        nmWaterPatches = 0;
    }
    if (n) {
        waterPatch = (WaterPatch *)memAlloc(n * sizeof(WaterPatch), (char *)D_004636A0);
        nmWaterPatches = n;
        waterInit();
    }
}
