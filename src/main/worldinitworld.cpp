// Unit main/worldInitWorld: world setup and queries.
#include "prop.h"
#include "texture.h"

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
