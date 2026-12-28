// Unit main/worldInitWorld: world setup and queries.
#include "prop.h"
#include "texture.h"
#include "world.h"
#include "vec.h"
#include "light.h"          // lightDeactivate
#include "particle.h"
#include "trigger.h"        // map::earlyInit
#include "objectlists.h"    // worldClipMotion
inline int minInt(int a, int b) { return a < b ? a : b; }

extern const char D_004636A0[];     // "water patches"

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
    worldSetFrustum(50.0f, 1.33f, 80.0f, 1.0f);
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


// Frees what the world holds on to: the textures of its entries, the water patches' links, the megatile data.
void worldFreeWorld(_worldHeader *w)
{
    int i = 0;
    if (w->numEntries > 0) {
        do {
            WorldEntry *e = &w->entries[i];
            if (e->page != 0) {
                int slot = texturePageTable[e->page];
                if (slot != -1)
                    textureFreeTexture((_texture *)(texturePageLoc[slot] + e->textureOffset));
            }
            if (e->flags & 0x80) {
                WorldEntryData *d = e->data;
                if (d->patch) {
                    d->patch->owner = 0;
                    d->patch = 0;
                }
            }
            i++;
        } while (i < w->numEntries);
    }
    if (w->f6C)
        textureFreeTexture(w->f6C);
    if (w->f7C) {
        memFree(w->f7C);
        w->f7C = 0;
    }
    if (mt_dyndat) {
        memFree(mt_dyndat);
        mt_dyndat = 0;
    }
    if (mt_throwaway) {
        memFree(mt_throwaway);
        mt_throwaway = 0;
    }
    texClearAlwaysLoadedPages();
}

// Sets the water's look (wave size, bump size, alpha, color) and, in levels with flag 8, clears the 0x80 bytes of water
// data of every entry that has bit 7 set.
void worldSetWaterProperties(_texture *t)
{
    waterTexture = t;
    worldWaterWavyness = 0.0046875f;
    worldWaterBumpAmount = 41.0f;
    worldWaterBumpRadius = 10.0f;
    worldWaterBumpTimer = 4;
    worldWaterAlpha = 0x66;
    worldWaterColor = 0x6D6B5F;
    if (levelFlags & 8) {
        for (int i = 0; i < world->numEntries; i++) {
            if (world->entries[i].flags & 0x80)
                memset(world->entries[i].data->waterBits, 0xFF, 0x80);
        }
    }
}

// Whether there is water within radius of pos (from the floor up to 60 units above): the height of the first patch is
// stored in *height when asked for.
int worldCheckForWater(_worldHeader *w, Point3 pos, float radius, float *height)
{
    PolysetHeader *found[4];
    Point3 min(pos.x - radius - 1.0f, pos.y - radius - 1.0f, pos.z - 1.0f);
    Point3 max(pos.x + radius + 1.0f, pos.y + radius + 1.0f, pos.z + 60.0f);
    worldFindWaterPatches(w, min, max, found, 2);
    if (height && found[0])
        *height = found[0]->box.min.z;
    return found[0] != 0;
}

extern signed char cutSkipMode;

#ifdef NONMATCHING
// 79/195 aligned, same frame (176), 16 bytes smaller than retail (0x30c vs 0x31c): the whole body is retail's. Retail keeps
// the found-list pointer ($a3) and the patch counter ($t7) apart and does not hoist D_00480060 out of the loop; ours
// merges them ($s0/$t6), schedules the constant loads differently and has no `nop` in the inner loop head.
// Pushes the water near pos down by `amount` with a falloff to radius (a splash): every water patch in reach has its speed
// grid raised by amount - amount * dist^2 / radius^2 at the points inside the circle (kept below 0x7FFF). Returns the
// number of patches found, or 0 during a cutscene skip.
int worldPerturbWater(_worldHeader *w, Point3 pos, float amount, float radius)
{
    PolysetHeader *found[16];
    short result = 0;
    if (cutSkipMode == 0) {
        Point3 min(pos.x - radius, pos.y - radius, pos.z - 1.0f);
        Point3 max(pos.x + radius, pos.y + radius, pos.z + 60.0f);
        worldFindWaterPatches(w, min, max, found, 16);
        int count = 0;
        for (PolysetHeader **f = found; *f; f++, count++) {
            WorldEntry *e = (WorldEntry *)*f;
            WaterPatch *patch = e->data->patch;
            if (!patch)
                continue;
            Point3 g;
            g.x = pos.y - e->doorY * 0.25f;
            float scale = 1.0f / ((int)((e->maxX - e->minX) * 0.08333333f + 0.5f) * 12.0f);
            g.z = pos.z - e->doorZ * 0.25f;
            g.y = (pos.x - e->doorX * 0.25f) * 32.0f * scale + 16.0f;
            g.x = g.x * 32.0f * scale + 16.0f;
            float r = radius * 32.0f * scale;
            int x0 = (int)(g.y - radius - 1.0f);
            int x1 = (int)(g.y + radius + 1.0f);
            int y0 = (int)(g.x - radius - 1.0f);
            int y1 = (int)(g.x + radius + 1.0f);
            if (x0 < 0)
                x0 = 0;
            if (x1 > 31)
                x1 = 31;
            if (y0 < 0)
                y0 = 0;
            if (y1 > 31)
                y1 = 31;
            float falloff = amount / (r * r);
            for (int i = x0; i <= x1; i++) {
                for (int j = y0; j <= y1; j++) {
                    float dx = i - g.y;
                    float dy = j - g.x;
                    float d = dx * dx + dy * dy;
                    if ((r * r) < d)
                        continue;
                    int v = (int)(amount - d * falloff) + patch->velocity[i][j];
                    v = minInt(0x7FFF, v);
                    patch->velocity[i][j] = v;
                }
            }
        }
        result = count;
    }
    return result;
}
#endif

// The horizontal part of a point.
static inline void setXY(Point3 &p, float x, float y)
{
    p.x = x;
    p.y = y;
}

extern int collisionFrame;
void makeCollisionList(_worldHeader *w, float minX, float minY, float maxX, float maxY, collisionPart **out, int max);
extern "C" float floorf(float);
extern "C" float ceilf(float);

#ifdef NONMATCHING
// First draft from the asm: 267/445 aligned, 0x704 vs retail's 0x714 (frame 0x550 vs 0x540). Same stack layout as retail
// (list, dir, best at 0x430, hit, r, rdir, rel, p, stop, mv); retail keeps `best` in memory (0x430) and so needs only
// $f20..$f26 where ours also uses $f27/$f28, which shifts the schedule. Moves a circle of `radius` from `from` by `delta` through the
// height grids of the polysets near it and returns the fraction (0..1) of the motion that is free; with `normal` it also
// gives the horizontal direction away from the sample that stopped it. The circle is tested against every grid sample that
// is not lower than the start (minus 12 units): `mask` bits in a sample make it a wall (height 0x7D00).
static inline void setXY(Point2 &p, float x, float y)
{
    p.x = x;
    p.y = y;
}

static inline float minXY(float a, float b) { return b < a ? b : a; }
static inline float maxXY(float a, float b) { return a < b ? b : a; }
static inline float rootOf(float x)
{
    float r = 0.0f;
    if (x > 0.0f)
        r = sqrtf(x);
    return r;
}
static inline float minRef(const float &a, const float &b) { return b < a ? b : a; }
static inline float maxRef(const float &a, const float &b) { return a < b ? b : a; }
static inline void setXYZ(Point3 &p, float x, float y, float z) { p.x = x; p.y = y; p.z = z; }
float worldClipMotion(_worldHeader *w, Point3 from, Point3 delta, float radius, int mask, Point3 *normal)
{
    collisionPart *list[256];
    Point3 dir;
    struct {
        float t;
        int pad04;
        Point2 at;
    } hit;
    Point2 r;
    Point2 rdir;
    Point2 rel;
    Point3 p;
    «c:collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (from.x < toX ? from.x : toX) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (from.y < toY ? from.y : toY) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (toX < from.x ? from.x : toX) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (toY < from.y ? from.y : toY) + radius, list, 256);¦collisionFrame++; float toX = from.x + delta.x; float toY = from.y + delta.y; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦float toX = from.x + delta.x; float toY = from.y + delta.y; collisionFrame++; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);¦collisionFrame++; float toY = from.y + delta.y; float toX = from.x + delta.x; makeCollisionList(w, (toX < from.x ? toX : from.x) - radius, (toY < from.y ? toY : from.y) - radius, (from.x < toX ? toX : from.x) + radius, (from.y < toY ? toY : from.y) + radius, list, 256);»
    delta.x *= 0.25f;
    radius *= 0.25f;
    float r2 = radius * radius;
    delta.y *= 0.25f;
    float len = sqrtf(delta.x * delta.x + delta.y * delta.y);
    float inv = 1.0f / len;
    «d:dir.x = delta.x * inv; dir.y = delta.y * inv; dir.z = delta.z * inv; ¦setXYZ(dir, delta.x * inv, delta.y * inv, delta.z * inv);¦dir.x = delta.x; dir.y = delta.y; dir.z = delta.z; dir.x *= inv; dir.y *= inv; dir.z *= inv;¦dir = delta; dir *= inv;»
    int cells = (int)ceilf(radius);
    float toZ = from.z + delta.z; float lowZ = from.z < toZ ? from.z : toZ;
    int zlo = (int)floorf(lowZ);
    hit.t = len;
    for (int i = 0; list[i]; i++) {
        collisionPart *part = list[i];
        HeightMap *map = part->map;
        int flags = part->flags;
        if (!(flags & 4) && map->maxH + part->height < zlo + 12)
            continue;
        setXY(rel, from.x - part->posX, from.y - part->posY);
        float c = part->cosine * 0.00003051851f;
        float s = part->sine * 0.00003051851f;
        if (flags & 1) {
            r.x = rel.x * c + rel.y * s;
            r.y = rel.x * s - rel.y * c;
            rdir.x = dir.x * c + dir.y * s;
            rdir.y = dir.x * s - dir.y * c;
        } else {
            r.x = rel.x * c + rel.y * s;
            r.y = -rel.x * s + rel.y * c;
            rdir.x = dir.x * c + dir.y * s;
            rdir.y = -dir.x * s + dir.y * c;
        }
        r.x *= 0.25f;
        r.y *= 0.25f;
        int hx = (int)floorf(r.x);
        int hy = (int)floorf(r.y);
        int ex = (int)floorf(r.x + rdir.x * len);
        int ey = (int)floorf(r.y + rdir.y * len);
                int xmin = (hx < ex ? hx : ex) - cells;
        int xmax = (ex < hx ? hx : ex) + cells + 1;
        int ymin = (hy < ey ? hy : ey) - cells;
        int ymax = (ey < hy ? hy : ey) + cells + 1;
int x0 = map->x0;
        int y0 = map->y0;
        int width = map->width;
        for (int y = ymin; y <= ymax; y++) {
            int row = y - y0;
            if (row < 0 || row >= map->height)
                continue;
            for (int x = xmin; x <= xmax; x++) {
                int col = x - x0;
                if (col < 0 || col >= map->width)
                    continue;
                int h = map->samples[row * width + col]; if (h & mask) h = 0x7D00; else h = (h >> 4) + part->height;
                if (h < zlo + 12)
                    continue;
                float dx = x - r.x;
                float dy = y - r.y;
                float cross = dx * rdir.y - dy * rdir.x;
                if (radius + 0.01f < fabsf(cross))
                    continue;
                float along = dx * rdir.x + dy * rdir.y;if (along < 0.0f) continue; if ((float)h < from.z + along * dir.z + 12.0f) continue; float chord = r2 - cross * cross; float back; if (chord > 0.0f) back = sqrtf(chord); else back = 0.0f; float t = along - back;
                if (t < hit.t) { hit.t = t; int fl = part->flags; int tx = x * 4; int ty = y * 4; if (fl & 1) { hit.at.x = tx * c + ty * s + part->posX; hit.at.y = tx * s - ty * c + part->posY; } else { hit.at.x = tx * c - ty * s + part->posX; hit.at.y = tx * s + ty * c + part->posY; } }
            }
        }
    }
    if (len <= hit.t)
        return 1.0f;
    if (normal) {
        normal->z = 0.0f;
        p = from + dir * hit.t;
        float nx = p.x - hit.at.x;
        float ny = p.y - hit.at.y;
        float il = 1.0f / sqrtf(nx * nx + ny * ny);
        normal->x = nx * il; normal->y = ny * il;
    }
    return hit.t * inv;
}
#endif

extern int collisionFrame;
void makeCollisionList(_worldHeader *w, float minX, float minY, float maxX, float maxY, collisionPart **out, int max);
float worldFindPointHeight(_worldHeader *w, Point3 p);

#ifdef NONMATCHING
// First draft from the asm: 104/480 aligned, 0x770 vs retail's 0x728 (frame 0x510 vs 0x530). The locals follow retail's
// stack layout (from, dir, stop, chunk, list[256], then the Point2s r, rdir, rel and one offset per edge clip, 16 bytes
// apart); `from` and `dir` are the by-value parameters, modified in place as retail does. Retail also spills `w` and the
// step count to 0x4b0/0x4b4 and keeps the loop constants in $f9..$f13; the schedule of the cell walk is still far off.
// Walks a ray through the height grids of the polysets near it, 240 units of horizontal distance at a time: each polyset's
// grid is entered where the ray crosses its edge and stepped one cell at a time until a sample is above the ray, which
// gives the distance (in units of the ray's horizontal length) at which it hit. A sample whose low bits match `mask` counts
// as a wall. Returns the distance along the ray to the nearest hit, -1 when there is none within maxDist.
float worldHitscan(_worldHeader *w, Point3 from, Point3 dir, float maxDist, int mask)
{
    Point3 stop;
    Point3 chunk;
    collisionPart *list[256];
    Point2 r;
    Point2 rdir;
    Point2 rel;
    dir.x *= 0.25f;
    dir.y *= 0.25f;
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len < 0.01f) {
        if (dir.z < 0.0f)
            return from.z - worldFindPointHeight(w, from);
        return -1.0f;
    }
    float limit = maxDist * len;
    int steps = 0;
    float inv = 1.0f / len;
    float walked = 0.0f;
    collisionFrame++;
    dir *= inv;
    if (limit > 0.0f) {
        while (steps++ < 1001) {
            chunk = dir * 240.0f;
            stop = from + chunk;
            makeCollisionList(w, stop.x < from.x ? stop.x : from.x, stop.y < from.y ? stop.y : from.y,
                              from.x < stop.x ? stop.x : from.x, from.y < stop.y ? stop.y : from.y, list, 256);
            float floorZ = 1e+11f;
            float lowest = dir.z < 0.0f ? (-1e+7f) : from.z;
            for (int i = 0; list[i]; i++) {
                collisionPart *part = list[i];
                HeightMap *map = part->map;
                if (!((mask << 16) && (part->flags & 4)) && (float)(map->maxH + part->height) < lowest)
                    continue;
                rel.x = from.x - part->posX;
                rel.y = from.y - part->posY;
                float dz = from.z - part->height;
                float c = part->cosine * 0.00003051851f;
                float s = part->sine * 0.00003051851f;
                if (part->flags & 1) {
                    r.x = rel.x * c + rel.y * s;
                    r.y = rel.x * s - rel.y * c;
                    rdir.x = dir.x * c + dir.y * s;
                    rdir.y = dir.x * s - dir.y * c;
                } else {
                    r.x = rel.x * c + rel.y * s;
                    r.y = -rel.x * s + rel.y * c;
                    rdir.x = dir.x * c + dir.y * s;
                    rdir.y = -dir.x * s + dir.y * c;
                }
                int x0 = map->x0;
                int y0 = map->y0;
                int width = map->width;
                int height = map->height;
                r.x *= 0.25f;
                r.y *= 0.25f;
                float t = 0.0f;
                if (r.x < x0) {
                    if (rdir.x <= 0.01f)
                        continue;
                    float k = (x0 - r.x) / rdir.x;
                    Point2 off;
                    t = k;
                    off.x = rdir.x * k;
                    off.y = rdir.y * k;
                    r.x += off.x;
                    r.y += off.y;
                    dz += dir.z * k;
                }
                if ((float)(x0 + width) < r.x) {
                    if ((-0.01f) <= rdir.x)
                        continue;
                    float k = ((x0 + width) - r.x) / rdir.x;
                    Point2 off;
                    t += k;
                    off.x = rdir.x * k;
                    off.y = rdir.y * k;
                    r.x += off.x;
                    r.y += off.y;
                    dz += dir.z * k;
                }
                if (r.y < y0) {
                    if (rdir.y <= 0.01f)
                        continue;
                    float k = (y0 - r.y) / rdir.y;
                    Point2 off;
                    t += k;
                    off.x = rdir.x * k;
                    off.y = rdir.y * k;
                    r.x += off.x;
                    r.y += off.y;
                    dz += dir.z * k;
                }
                if ((float)(y0 + height) < r.y) {
                    if ((-0.01f) <= rdir.y)
                        continue;
                    float k = ((y0 + height) - r.y) / rdir.y;
                    Point2 off;
                    t += k;
                    off.x = rdir.x * k;
                    off.y = rdir.y * k;
                    r.x += off.x;
                    r.y += off.y;
                    dz += dir.z * k;
                }
                int outside = 0;
                int n = 1;
                unsigned int ix = (int)r.x - x0;
                int iy = (int)r.y - y0;
                for (;;) {
                    if (ix >= 0 && iy >= 0 && ix < width && iy < height) {
                        if (dz < (float)((((short)map->samples[iy * width + ix] << 16) >> 20) + (((short)map->samples[iy * width + ix] << 16) & (mask << 16)))) {
                            if (t < floorZ)
                                floorZ = t;
                            break;
                        }
                    } else if (outside++ >= 4) {
                        break;
                    }
                    t += 1.0f;
                    r.x += rdir.x;
                    r.y += rdir.y;
                    ix = (int)r.x - x0;
                    iy = (int)r.y - y0;
                    dz += dir.z;
                    if (!(n++ < 1001))
                        break;
                }
            }
            if (floorZ < 1e+10f) {
                float hit = floorZ + walked * 0.25f;
                if (hit < limit)
                    return hit * inv;
                return -1.0f;
            }
            walked += 240.0f;
            from = stop;
            if (!(walked * 0.25f < limit))
                break;
        }
    }
    return -1.0f;
}
#endif

#ifdef NONMATCHING
// 155/239 aligned, 0x3d4 vs retail's 0x3cc, same frame: retail keeps `ignore` and `ghosts` in their 0x470/0x474 stack slots
// (ours moves `ghosts` to $s7, pushing a save and shifting everything), reads the points in another order for the box and
// computes the sqrt operand with y first; the box min/max pairs come out as min.s/max.s like retail.
// Marches along the ray in steps of 240 units of horizontal distance, looks at every object in the
// box of each step and keeps the nearest one whose circle (radius, or 60 for ghosts flagged 0x40000) the ray crosses;
// returns the distance to it, or the world hit's when that is nearer, -1 when nothing was hit.
float worldHitscanWithObjects(_worldHeader *w, Point3 from, Point3 dir, float maxDist, GameObject *ignore,
                              GameObject **hit, int mask, int ghosts)
{
    if (maxDist <= 0.0f)
        return -1.0f;
    float wh = worldHitscan(w, from, dir, maxDist, mask);
    if (hit)
        *hit = 0;
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len < 0.01f)
        return -1.0f;
    float inv = 1.0f / len;
    Point3 u(dir.x * inv, dir.y * inv, dir.z * inv);
    float step = inv * 240.0f;
    dir *= step;
    Point3 cur = from;
    if (wh < 0.0f)
        maxDist = maxDist;
    else
        maxDist = wh;
    GameObject *found = 0;
    GameObject *list[256];
    short n = (int)(maxDist * len * (1.0f / 240.0f)) + 1;
    for (; n > 0; n--) {
        Point3 next(cur.x + dir.x, cur.y + dir.y, cur.z + dir.z);
        Point3 lo(next.x < cur.x ? next.x : cur.x, next.y < cur.y ? next.y : cur.y, -10000.0f);
        Point3 hi(next.x > cur.x ? next.x : cur.x, next.y > cur.y ? next.y : cur.y, 10000.0f);
        objectFindInBox(lo, hi, list, 256);
        for (int i = 0; list[i]; i++) {
            GameObject *o = list[i];
            if (o->flags & 5) {
                if (!ghosts)
                    continue;
                if (!(o->flags & 0x40000))
                    continue;
            }
            if (o == ignore)
                continue;
            float r = 60.0f;
            if (!(o->flags & 0x40000))
                r = o->radius;
            float dx = o->pos.x - from.x;
            float dy = o->pos.y - from.y;
            float side = fabsf(u.y * dx - u.x * dy);
            if (r < side)
                continue;
            float t = u.x * dx + u.y * dy - sqrtf(r * r - side * side);
            if (t < 0.0f)
                continue;
            t *= inv;
            if (!(t < maxDist))
                continue;
            maxDist = t;
            found = o;
        }
        cur = next;
    }
    if (hit)
        *hit = found;
    if (wh < 0.0f && !found)
        return -1.0f;
    return maxDist;
}
#endif

extern int drawFrameNm;
extern int frameNm;

#ifdef NONMATCHING
// 63/67 aligned, same size: only the v0/v1 numbering of the two values reloaded after the call differs (rasolve: no
// allocation order fixes it; a ?: for the final update is worse, 60/67).
// FAKEMATCH: the farm's only match adds `ps->dirFlags++; ps->dirFlags--;` after the call (a no-op that forces the reload)
// plus two dummy temporaries for ps and data.
// Draws the particle emitter a polyset stands for (its type is the low bits of dynLight, its position the polyset's x4
// y4 z4 / 4, mirrored by the flip bits of dirFlags). The emitter keeps its clock in f38 and its on/off state in the top
// bit of dynLight.
void drawWorldParticleEmitter(PolysetHeader *ps)
{
    Point3 at;
    at.x = ps->x4 * 0.25f;
    at.y = ps->y4 * 0.25f;
    at.z = ps->z4 * 0.25f;
    ParticleEmitterData *data = ps->emitter;
    data->f38 = ps->flags;
    data->f3C = ps->dynLight >> 31;
    drawParticleEmitter(at, &emitterDefs[ps->dynLight & 0x7FFFFFFF], data, frameNm, 0, (ps->dirFlags >> 16) & 1,
                        (ps->dirFlags >> 17) & 1, (ps->dirFlags >> 18) & 1);
    ps->flags = data->f38;
    if (data->f3C)
        ps->dynLight |= 0x80000000;
    else
        ps->dynLight &= 0x7FFFFFFF;
}
#endif


// The number of the dynamic light slot (of 16) the polyset uses: a polyset keeps its slot while nobody takes it; otherwise
// it takes the slot unused the longest.
int getDynamicLightNumber(PolysetHeader *ps)
{
    int slot = (ps->dynLight & 0x7FFFFFFF) - 1;
    if ((unsigned)slot >= 16) {
        int oldest = drawFrameNm;
        slot = 0;
        for (int i = 0; i < 16; i++) {
            if (DynamicLightArray[i].lastUsed < oldest) {
                oldest = DynamicLightArray[i].lastUsed;
                slot = i;
            }
        }
        PolysetHeader *prev = DynamicLightArray[slot].owner;
        if (prev)
            prev->dynLight &= 0x80000000;
        DynamicLightArray[slot].owner = ps;
        ps->dynLight = (ps->dynLight & 0x80000000) | (slot + 1);
    }
    DynamicLightArray[slot].lastUsed = drawFrameNm;
    return slot;
}

extern unsigned int eRandState;

// Draws a dynamic light polyset: the light of its slot takes the radius its type asks for (steady, random, ramping or
// flipping between a minimum and a maximum every `period` frames), and a halo sprite is drawn when asked.
void drawWorldDynamicLight(PolysetHeader *ps)
{
    Point3 at(ps->x4 * 0.25f, ps->y4 * 0.25f, ps->z4 * 0.25f);
    DynamicLightData *d = (DynamicLightData *)ps->emitter;
    unsigned slot = getDynamicLightNumber(ps);
    if (slot >= 16)
        return;
    Light *l = (Light *)DynamicLightArray[slot].light;
    int radius = (int)l->radius;
    switch (d->type) {
    case 0:
        radius = d->minRadius;
        break;
    case 1:
        if (frameNm > (int)ps->flags) {
            ps->flags = frameNm + d->period;
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            radius = d->minRadius + (int)((d->maxRadius - d->minRadius) * ((int)(eRandState >> 16) * (1.0f / 65536.0f)));
        }
        break;
    case 2:
        if (frameNm > (int)ps->flags) {
            ps->flags = frameNm + d->period;
            if ((int)ps->dynLight < 0) {
                ps->dynLight &= 0x7FFFFFFF;
                radius = d->minRadius;
            } else {
                ps->dynLight |= 0x80000000;
                radius = d->maxRadius;
            }
        }
        if (d->period) {
            int dir = 1;
            if (ps->dynLight & 0x80000000)
                dir = -1;
            radius += dir * (d->maxRadius - d->minRadius) / d->period;
        }
        break;
    case 3:
        if (frameNm > (int)ps->flags) {
            ps->flags = frameNm + d->period;
            if (radius == d->minRadius)
                radius = d->maxRadius;
            else
                radius = d->minRadius;
        }
        break;
    case 4:
        break;
    }
    if (d->type != 4) {
        if (radius > 299)
            radius = 299;
        Point3 pos = at;
        if (radius < 0)
            radius = 0;
        float r = radius;
        short c0 = d->color[0], c1 = d->color[1], c2 = d->color[2], c3 = d->color[3];
        *(Point3 *)&l->x = pos;
        l->radius = r;
        l->worldRadius = r;
        float inv = 1.0f / (r * r);
        l->worldDirW = 0.0f;
        l->colR = c0;
        l->colG = c1;
        l->colB = c2;
        l->intensity = inv;
        l->worldDirZ = inv;
        l->f10 = c3;
        l->worldCol[0] = c0;
        l->worldCol[1] = c1;
        l->worldCol[2] = c2;
        l->worldCol[3] = c3;
        l->mode = 0;
        lightAdd(l);
    }
    if (d->halo && lightHaloTexture) {
        int n = (int)(ef1Noise((int)l * 0x19660D + frameNm * 16 + 0x7EFE41) * 22.0f);
        P_FaceSprite(at, d->haloSize, d->haloSpin + (n << d->haloSpinShift), d->haloR, d->haloG, d->haloB,
                     d->haloA, lightHaloTexture, 0, 2);
    }
}

extern short texmapstart;          // first cell of the level's grid of texture pages
extern short texmapend;
extern short texmap[0xC80];         // texture page of each grid cell (100 cells per row)

extern const char D_00463640[];     // "world.cc"
extern const char D_00484168[];     // "%s.tex"
extern const char D_00484170[];     // "qmt1\n"
extern const char D_00484178[];     // "qmt2\n"

#ifdef NONMATCHING
// 362/429 aligned, same frame (0x5130). Left: register numbering of the page-table loop (retail keeps the entry in a0, the
// copy in a1, firstPage in v1), the polysets/doors stores landing in the delay slots of the loop tests, the swapped a0/a1
// of the height-sample loop, and the order the emitter call's arguments are loaded. `for (int ...)` loops make the
// permuter crash (DeclList), so it hasn't been permuted yet.
// Turns a freshly loaded world file into a world: every offset in the header becomes an address, the height maps of the
// doors are marked, the level's .tex file gives the pages' places, the emitters of the level are collected (one set of
// particle data per distinct emitter), and the texture grid or the megatiles are set up. Returns the megatile offset
// (f78) for a megatiled world, else 0.
int worldInitWorld(_worldHeader *w)
{
    char texBuf[0x5040];
    char texName[112];
    if (w->tree)
        w->tree = (short *)((char *)w->tree + (int)w);
    w->entries = (WorldEntry *)((char *)w->entries + (int)w);
    if (w->gridCells) {
        short **p = (short **)((char *)w->gridCells + (int)w);
        int n = w->gridH * w->gridW;
        w->gridCells = p;
        for (int i = 0; i < n; i++) {
            *p = (short *)((int)*p + (int)w + w->f78);
            p++;
        }
    }
    if (w->polysets) {
        w->polysets = (WorldPolyset *)((char *)w->polysets + (int)w);
        WorldPolyset *ps;
        int i;
        for (i = 0, ps = w->polysets; i < w->numPolysets; i++, ps++)
            ps->map = (HeightMap *)((int)ps->map + (int)w);
    }
    if (w->pathCells)
        w->pathCells = (int *)((char *)w->pathCells + (int)w);
    if (w->f4C)
        w->f4C = (char *)w->f4C + (int)w;
    if (w->doors) {
        w->doors = (WorldDoor *)((char *)w->doors + (int)w);
        WorldPolyset *polys = w->polysets;
        WorldDoor *d = w->doors;
        for (int i = 0; i < w->numDoors; i++) {
            HeightMap *m = polys[d->polyset].map;
            unsigned short *s = (unsigned short *)m->samples;
            for (int k = 0; k < m->width * m->height; k++) {
                int v = *s;
                if (v & 1)
                    *s = (v & 0xF) + 0x7D00;
                s++;
            }
            m->maxH = 2000;
            d++;
        }
    }
    w->pages = (TexPageInfo *)((char *)w->pages + (int)w);
    int *t = (int *)texBuf;
    while ((int)t & 0x3F)
        t++;
    sprintf(texName, D_00484168, engineCurrentLevelName);
    cdLoad(texName, t, 0x5000, 0);
    t++;
    int pg = t[0];
    if (pg != 0) {
        for (int i = 0; i < w->lastPage - w->firstPage + 1; i++) {
            w->pages[i].offset = 0;
            w->pages[i].size = 0x40;
        }
        pg = t[0];
        for (int k = pg; (unsigned)(k + 2) >= 2; k = pg) {
            w->pages[k - w->firstPage].offset = t[1];
            w->pages[t[0] - w->firstPage].size = t[2];
            t += 3;
            pg = t[0];
        }
    }
    if (pg == -2)
        megatile_ramkmax = 0x3C00;
    nmParticleEmitterRecs = 0;
    for (int i = 0; i < 16; i++) {
        lightDeactivate((Light *)DynamicLightArray[i].light);
        DynamicLightArray[i].owner = 0;
        DynamicLightArray[i].lastUsed = 0;
    }
    if (w->f80)
        w->f80 = (char *)w->f80 + (int)w;
    for (int i = 0; i < w->numEntries; i++) {
        WorldEntry *e = &w->entries[i];
        ParticleEmitterData *em = (ParticleEmitterData *)((char *)e->data + (int)w);
        e->data = (WorldEntryData *)em;
        if (e->flags & 0x80)
            continue;
        if (e->flags & 0x4000) {
            if (nmParticleEmitterRecs < 16) {
                int j = 0;
                while (j < nmParticleEmitterRecs) {
                    if (*em == ParticleEmitterArray[j].data)
                        break;
                    j++;
                }
                w->entries[i].f04 = j;
                if (j == nmParticleEmitterRecs) {
                    P_UpdateParticleType((ParticleDef *)ParticleEmitterArray[j].def, em->b0, em->b1, em->b2, em->b3, em->b4, em->b5, em->b6, em->b7,
                                         em->f08, em->f0A, em->f0C, em->f0E, em->f0F, em->f10, 0);
                    ParticleEmitterArray[j].data = *em;
                    nmParticleEmitterRecs++;
                }
            }
        } else if (e->flags & 0x8000) {
            e->f04 = 0;
        }
    }
    if (w->f68 == 0.0f)
        w->f68 = 960.0f;
    if (w->f6C) {
        w->f6C = (_texture *)((char *)w->f6C + (int)w);
        textureInitTexture(w->f6C);
    }
    if (w->megatiled) {
        w->numDoors = 0;
        w->megatiled = (MegatileRoot *)((char *)w->megatiled + (int)w);
        w->doors = 0;
        megatileInit(w->megatiled, w);
        _engineCheckStack(D_00463640, 0x147);
        scePrintf(D_00484170);
        megatileGenerate(w);
        scePrintf(D_00484178);
        _engineCheckStack(D_00463640, 0x14B);
    } else {
        texmapstart = w->firstPage;
        texmapend = w->lastPage;
        if (w->flags & 1) {
            texmapstart = texmapstart / 4;
            texmapend = texmapend / 4;
        }
        for (int i = 0; i < texmapend - texmapstart + 1; i++)
            texmap[i] = texmapstart + i;
    }
    if (w->tree && *w->tree == 0x4567)
        w->tree += 1;
    map::earlyInit(w);
    return w->megatiled ? w->f78 : 0;
}
#endif

// How many 128 KB blocks the texture page of the grid cell (x, y) takes; 0 outside the grid or the level's pages.
// (n is the cell first, then its page.)
int getSegmentBlocks(_worldHeader *w, int x, int y)
{
    int n = y * 100 + x;
    if (n < texmapstart)
        return 0;
    if (n > texmapend)
        return 0;
    n = texmap[n - texmapstart];
    if (n < w->firstPage || n > w->lastPage)
        return 0;
    return (w->pages[n - w->firstPage].size + 0x1FFFF) / 0x20000;
}

extern const char D_00484180[];     // "%s.lmp"
extern const char D_00463650[];     // "segment cache"
void texLoadAlwaysLoadedPages();

// getSegmentBlocks, inlined into worldAllocateSegments.
inline int segmentBlocksAt(_worldHeader *w, int x, int y)
{
    int cell = y * 100 + x;
    if (cell < texmapstart || cell > texmapend)
        return 0;
    int first = w->firstPage;
    int page = texmap[cell - texmapstart];
    if (page < first || page > w->lastPage)
        return 0;
    return (w->pages[page - first].size + 0x1FFFF) / 0x20000;
}

#ifdef NONMATCHING
// 196/401 aligned, 0x634 vs retail's 0x644: the nine inlined cell lookups (getSegmentBlocks' early-return form; the
// nested-if form gives 0x61c) match the first one or two, then retail lays the miss paths out differently (it shares
// x + 1 in a register from the first branch's delay slot) and sums its nine terms as ((a+b)+(c+d))+((e+f)+(g+h))+i, which
// as written (0x600 and 24/401) is worse than the plain row-order sum.
// Loads the lumps of the entries flagged 0x800 and, for a level with a segment cache, sizes it:
// the cache holds the most 128 KB blocks the texture pages of any 3x3 area of the level's grid take together.
void worldAllocateSegments(_worldHeader *w)
{
    char name[0x90];
    for (int i = 0; i < w->numEntries; i++) {
        WorldEntry *e = &w->entries[i];
        if (e->flags & 0x800) {
            sprintf(name, D_00484180, (char *)e->data);
            lumpLoad(name);
        }
    }
    texLoadAlwaysLoadedPages();
    if (w->segmentBlocks && !w->f7C) {
        int most = 0;
        for (int y = 1; y < 99; y++) {
            for (int x = 1; x < 99; x++) {
                int sum = segmentBlocksAt(w, x - 1, y - 1) + segmentBlocksAt(w, x, y - 1) + segmentBlocksAt(w, x + 1, y - 1) +
                          segmentBlocksAt(w, x - 1, y) + segmentBlocksAt(w, x, y) + segmentBlocksAt(w, x + 1, y) +
                          segmentBlocksAt(w, x - 1, y + 1) + segmentBlocksAt(w, x, y + 1) + segmentBlocksAt(w, x + 1, y + 1);
                if (sum > most)
                    most = sum;
            }
        }
        w->segmentBlocks = most;
        w->f7C = memAlloc(most << 17, (char *)D_00463650);
    }
}
#endif

// Matched by the permuter farm (1 changed lines from the draft).
void worldPlotRouteProcess(int) {
    if (frameNm & 1) return;
    int tail = rqTail;
    int i = tail;
    int head = rqHead;
    if (head == tail) return;
    if (routeQueue[tail] . list . first == 0) {
        rqTail = i;
        for (;;) {
            i = (i + 1) & 0x7F;
            rqTail = i;
            if (head == i) return;
            if (routeQueue[i] . list . first != 0) break;
        }
        rqTail = i;
        tail = i;
    }
    if (head == tail) return;
    routePlot(routeQueue[tail]);
}

extern "C" float tanf(float x);
extern float worldScrz;             // distance of the screen plane
extern Point3 viewFrustum[6];       // the side planes' normals (x, y, z), unit length: left, right, top, bottom, near, far
extern Point3 clipViewFrustum[6];

// Sets the bits of mask for the clip frustum planes (whose bit is clear) that the box is completely inside.
int worldClipCubeToClipFrustum(float (*box)[2], int mask)
{
    FrustumPlane *pl = worldClipFrustum;
    signed char *s = clipFrustumNormalSign[0];
    for (int i = 0; i < 6; i++, pl++, s += 3) {
        if ((mask >> i) & 1)
            continue;
        float e = pl->d;
        e += pl->a * box[0][s[0] ^ 1];
        e += pl->b * box[1][s[1] ^ 1];
        e += pl->c * box[2][s[2] ^ 1];
        if (e >= 0.0f)
            mask |= 1 << i;
    }
    return mask;
}

extern float worldScrz;

// 1800.0 f24; before that D_0048007C was f24). What is left is when the constants are loaded: retail loads 1.0 early and
// 1800.0 only after the first call, ours the other way round (a local for 1.0 or for only one of the planes is worse).
// Takes the camera (position and orientation) and builds the view matrices of the world, of the characters and of the
// world's own objects (scaled by 4) from it.
void worldSetViewMatricies(Point3 *pos, Matrix34 *cam)
{
    worldCameraPos = *pos;
    Matrix34 m = *cam;
    matTrans(&m, -pos->x, -pos->y, -pos->z);
    worldCameraMatrix = m;
    float screenZ = worldScrz;
    Matrix44 v;
    matMakeViewMatrix(&v, 0.99999995f, 0.46666664f, screenZ, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    matMul(&worldViewMatrix, &m, &v);
    matMakeCharViewMatrix(&v, 0.99999995f, 0.46666664f, screenZ, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    matMul((Matrix44 *)worldCharViewMatrix, &m, &v);
    matMakeWorldViewMatrix(&v, 0.99999995f, 0.46666664f, screenZ, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    matScale(&m, 4.0f);
    matMul(&worldWorldViewMatrix, &m, &v);
    worldTransformFrustum(&worldCameraMatrix);
}


// Box around the entries of a door, pulled in by 48 units on every side; both corners are zero for a negative door.
void worldFindDoorBoundingBox(_worldHeader *w, int door, Point3 *outMin, Point3 *outMax)
{
    if (door < 0) {
        outMin->x = outMin->y = outMin->z = 0.0f;
        outMax->x = outMax->y = outMax->z = 0.0f;
        return;
    }
    Point3 min(1e+6f, 1e+6f, 1e+6f);
    Point3 max((-1e+6f), (-1e+6f), (-1e+6f));
    for (int i = 0; i < w->doors[door].count; i++) {
        WorldEntry *e = &w->entries[w->doors[door].first + i];
        if (e->minX < min.x)
            min.x = e->minX;
        if (e->minY < min.y)
            min.y = e->minY;
        if (e->minZ < min.z)
            min.z = e->minZ;
        if (max.x < e->maxX)
            max.x = e->maxX;
        if (max.y < e->maxY)
            max.y = e->maxY;
        if (max.z < e->maxZ)
            max.z = e->maxZ;
    }
    min.x += 48.0f;
    min.y += 48.0f;
    min.z += 48.0f;
    max.x -= 48.0f;
    max.y -= 48.0f;
    max.z -= 48.0f;
    *outMin = min;
    *outMax = max;
}

#ifdef NONMATCHING
// 136 instructions, same size (0x238), 117/136 aligned: both normalising loops are retail's; the 18 plane stores come out
// in another order (retail: 0x38, 0x18, 0x2C, 0x14, 0x1C, 0x20, 0x24, 0x28, 0x0, ...; ours moves 0xC and 0x14 up), so the
// register assignment of the constants follows. src/perm/worldSetFrustum__Fffff.cpp steers the farm over the store order.
// Sets the view volumes: fov (degrees) gives the screen distance and, with the aspect factors, the side planes of the view
// frustum (extended by one degree) and of the clip frustum (clipFov).
void worldSetFrustum(float fov, float aspectX, float clipFov, float aspectY)
{
    float k = 0.017453291f;
    worldScrz = 477.5f / tanf(fov * k * 0.5f);
    float t = tanf((fov + 1.0f) * k * 0.5f);
    viewFrustum[2].x = 0.0f;
    float tx = t * aspectX;
    viewFrustum[4].z = -1.0f;
    float ty = t * aspectY;
    viewFrustum[2].z = ty;
    viewFrustum[1].z = tx;
    viewFrustum[2].y = 1.0f;
    viewFrustum[3].z = ty;
    viewFrustum[3].x = 0.0f;
    viewFrustum[4].z = viewFrustum[3].y = -1.0f;
    viewFrustum[0].x = 1.0f;
    viewFrustum[0].y = 0.0f;
    viewFrustum[0].z = tx;
    viewFrustum[1].x = -1.0f;
    viewFrustum[1].y = 0.0f;
    viewFrustum[4].x = 0.0f;
    viewFrustum[4].y = 0.0f;
    viewFrustum[5].x = 0.0f;
    viewFrustum[5].y = 0.0f;
    viewFrustum[5].z = 1.0f;
    Point3 *p = viewFrustum;
    for (int n = 5; n >= 0; n--) {
        float inv = 1.0f / sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        *p *= inv;
        p++;
    }
    float t2 = tanf(clipFov * 0.017453291f * 0.5f);
    float tx2 = t2 * aspectX;
    clipViewFrustum[2].x = 0.0f;
    clipViewFrustum[4].z = -1.0f;
    clipViewFrustum[1].z = tx2;
    clipViewFrustum[2].y = 1.0f;
    clipViewFrustum[2].z = t2;
    clipViewFrustum[3].x = 0.0f;
    clipViewFrustum[3].y = -1.0f;
    clipViewFrustum[3].z = t2;
    clipViewFrustum[0].x = 1.0f;
    clipViewFrustum[0].y = 0.0f;
    clipViewFrustum[0].z = tx2;
    clipViewFrustum[1].x = -1.0f;
    clipViewFrustum[1].y = 0.0f;
    clipViewFrustum[4].x = 0.0f;
    clipViewFrustum[4].y = 0.0f;
    clipViewFrustum[5].x = 0.0f;
    clipViewFrustum[5].y = 0.0f;
    clipViewFrustum[5].z = 1.0f;
    p = clipViewFrustum;
    for (int n = 5; n >= 0; n--) {
        float inv = 1.0f / sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
        *p *= inv;
        p++;
    }
}
#endif

#ifdef NONMATCHING
// 182/289 aligned, same size (0x484): the structure is retail's (a local `vf` for the base of viewFrustum made the
// difference, 164 -> 182, and `o` declared before `d` gives retail's frame). What is left is register numbering: retail
// keeps -translation in $f0/$f7/$f1 where ours uses $f6/$f7/$f0, reads the half-frustum mode (lb) after the rotated offset
// is computed, and numbers the three plane addresses of the first loop a0/a1/a2.
// Turns the view and clip frustums (side planes in camera space) into world space planes for the camera matrix: each plane's
// normal is rotated, its distance is taken from the camera's position, and the far planes are pushed out to farClip and the
// near plane back by 18. frustumNormalSign (and the clip one) record which sign each normal component has. In the half
// frustum modes (1 and 3: no left plane, 2 and 3: no right plane) the side normals are made straight ahead for the
// transform and put back afterwards.
void worldTransformFrustum(Matrix34 *cam)
{
    Point3 o;
    Point3 d = Point3(-cam->m[9], -cam->m[10], -cam->m[11]);
    o.x = d.x * cam->m[0] + d.y * cam->m[1] + d.z * cam->m[2];
    o.y = d.x * cam->m[3] + d.y * cam->m[4] + d.z * cam->m[5];
    o.z = d.x * cam->m[6] + d.y * cam->m[7] + d.z * cam->m[8];
    Point3 *vf = viewFrustum;
    Point3 saved0 = vf[0];
    Point3 saved1 = vf[1];
    if (halfFrustumMode != 0) {
        if (halfFrustumMode == 1 || halfFrustumMode == 3) {
            vf[0].x = 1.0f;
            vf[0].y = 0.0f;
            vf[0].z = 0.0f;
        }
        if ((unsigned char)(halfFrustumMode - 2) < 2) {
            vf[1].x = -1.0f;
            vf[1].y = 0.0f;
            vf[1].z = 0.0f;
        }
    }
    for (int i = 0; i < 6; i++) {
        worldFrustum[i].a = vf[i].x * cam->m[0] + vf[i].y * cam->m[1] + vf[i].z * cam->m[2];
        worldFrustum[i].b = vf[i].x * cam->m[3] + vf[i].y * cam->m[4] + vf[i].z * cam->m[5];
        worldFrustum[i].c = vf[i].x * cam->m[6] + vf[i].y * cam->m[7] + vf[i].z * cam->m[8];
        worldFrustum[i].d = -(worldFrustum[i].a * o.x + worldFrustum[i].b * o.y + worldFrustum[i].c * o.z);
    }
    vf[0] = saved0;
    vf[1] = saved1;
    worldFrustum[4].d += farClip;
    worldFrustum[5].d -= 18.0f;
    for (int i = 0; i < 6; i++) {
        frustumNormalSign[i][0] = worldFrustum[i].a > 0.0f;
        frustumNormalSign[i][1] = worldFrustum[i].b > 0.0f;
        frustumNormalSign[i][2] = worldFrustum[i].c > 0.0f;
    }
    for (int i = 0; i < 6; i++) {
        float a = clipViewFrustum[i].x * cam->m[0] + clipViewFrustum[i].y * cam->m[1] + clipViewFrustum[i].z * cam->m[2];
        worldClipFrustum[i].a = a;
        float b = clipViewFrustum[i].x * cam->m[3] + clipViewFrustum[i].y * cam->m[4] + clipViewFrustum[i].z * cam->m[5];
        worldClipFrustum[i].b = b;
        float c = clipViewFrustum[i].x * cam->m[6] + clipViewFrustum[i].y * cam->m[7] + clipViewFrustum[i].z * cam->m[8];
        worldClipFrustum[i].c = c;
        worldClipFrustum[i].d = -(a * o.x + b * o.y + c * o.z);
    }
    worldClipFrustum[4].d += farClip;
    worldClipFrustum[5].d -= 18.0f;
    for (int i = 0; i < 6; i++) {
        clipFrustumNormalSign[i][0] = worldClipFrustum[i].a > 0.0f;
        clipFrustumNormalSign[i][1] = worldClipFrustum[i].b > 0.0f;
        clipFrustumNormalSign[i][2] = worldClipFrustum[i].c > 0.0f;
    }
}
#endif

// Tests the box (min and max per axis) against the planes whose bit is clear in mask: 0 when it is outside one of them,
// else mask with the bits set of the planes the box is completely inside.
int worldClipCubeToFrustum(float (*box)[2], int mask)
{
    signed char *base = &frustumNormalSign[0][0];
    signed char *s = base + 2;
    FrustumPlane *pl = worldFrustum;
    for (int i = 0; i < 6; i++, s += 3, pl++) {
        if ((mask >> i) & 1)
            continue;
        float pd = pl->d;
        float d = pd;
        d += pl->a * box[0][s[-2]];
        d += pl->b * box[1][s[-1]];
        d += pl->c * box[2][s[0]];
        float e = pd;
        e += pl->a * box[0][s[-2] ^ 1];
        e += pl->b * box[1][s[-1] ^ 1];
        e += pl->c * box[2][s[0] ^ 1];
        if (d < 0.0f)
            return 0;
        if (e >= 0.0f)
            mask |= 1 << i;
    }
    return mask;
}


// The door nearest to the point (within 80 units) that has not been taken yet, which it takes; -1 when none. A door's
// position is turned by its angle (the other way round when its first entry is mirrored, bit 6) before measuring.
int worldFindClosestDoor(_worldHeader *w, Point3 pos)
{
    float best = 6400.0f;
    int found = -1;
    for (int i = 0; i < w->numDoors; i++) {
        WorldDoor *d = &w->doors[i];
        Point3 at;
        float c = d->cosine * 0.00003051851f;
        float s = d->sine * 0.00003051851f;
        Point3 *pa = &at;
        pa->x = d->x * 0.25f;
        at.y = d->y * 0.25f;
        at.z = d->z * 0.25f;
        Point3 r;
        if (w->entries[d->first].flags & 0x40) {
            r.x = at.x * c + at.y * s;
            r.y = at.x * s - at.y * c;
        } else {
            r.x = at.x * c - at.y * s;
            r.y = at.x * s + at.y * c;
        }
        r.z = at.z;
        float dx = pos.x - r.x;
        float dy = pos.y - r.y;
        float dz = pos.z - r.z;
        float dist = dx * dx + dy * dy + dz * dz;
        if (best < dist)
            continue;
        best = dist;
        found = i;
    }
    if (found < 0)
        return -1;
    if (w->doors[found].flags & 1)
        return -1;
    w->doors[found].flags |= 1;
    return found;
}

extern "C" float floorf(float);

#ifdef NONMATCHING
// 97/161 aligned, 0x280 vs retail's 0x284: the logic is retail's (entries' position/angle fields identified); retail
// keeps the address of `pos` in a callee-saved register (move s3,sp; the loop reads pos through it) where ours
// addresses pos directly off sp, so the prologue and the loop's register numbers shift.
// Moves door `door` to `pos` turned by `heading`: each of its entries gets the rotated position (the other way round
// for a mirrored one, bit 6) and the door's angle turned by heading, both clamped to 16 bits.
void worldMoveDoor(_worldHeader *w, int door, Point3 pos, short heading)
{
    if (door < 0)
        return;
    pos *= 4.0f;
    float k = 32767.0f;
    float s = isin(heading);
    float c = icos(heading);
    float dc = w->doors[door].cosine;
    float ds = w->doors[door].sine;
    float rc = (c * dc * 0.00003051851f - s * ds * 0.00003051851f) * k;
    float rs = (s * dc * 0.00003051851f + c * ds * 0.00003051851f) * k;
    int ncos = (int)floorf(rc + 0.5f);
    int nsin = (int)floorf(rs + 0.5f);
    if (ncos > 0x7FFF)
        ncos = 0x7FFF;
    if (ncos < -0x8000)
        ncos = -0x8000;
    if (nsin > 0x7FFF)
        nsin = 0x7FFF;
    if (nsin < -0x8000)
        nsin = -0x8000;
    for (int i = 0; i < w->doors[door].count; i++) {
        float z = w->doors[door].z + pos.z;
        WorldEntry *e = &w->entries[w->doors[door].first + i];
        float x = w->doors[door].x + pos.x;
        float y = w->doors[door].y + pos.y;
        if (e->flags & 0x40) {
            e->doorX = (int)(x * c - y * s);
            e->doorY = (int)(x * s + y * c);
        } else {
            e->doorY = (int)(-s * x + y * c);
            e->doorX = (int)(x * c + y * s);
        }
        e->doorSin = nsin;
        e->doorZ = (int)z;
        e->doorCos = ncos;
    }
}
#endif

#ifdef NONMATCHING
// 41/43 aligned, 0xa4 vs retail's 0xac: only retail's 16-byte stack frame (addiu sp,-16 / +16, nothing stored) is missing.
// FAKEMATCH: an unused `float v[3];` local (as in the upstream C) gives exactly retail; the sign pointer is `base + 2`
// addressed -2/-1/0, as written here. A dummy variable, so not listed.
// 1 when the box is on the inner side of every plane of the frustum, else 0.
int worldClipCubeToFrustumOnce(float (*box)[2])
{
    signed char *base = &frustumNormalSign[0][0];
    signed char *s = base + 2;
    FrustumPlane *pl = worldFrustum;
    for (int i = 0; i < 6; i++) {
        float d = pl->d + pl->a * box[0][s[-2]] + pl->b * box[1][s[-1]] + pl->c * box[2][s[0]];
        pl++;
        s += 3;
        if (d < 0.0f)
            return 0;
    }
    return 1;
}
#endif

// Queues a request to plot a route from `from` to within radius of `to` for obj, which gets msg_route(0) at once when
// the queue is full. The route will be written to buf.
void worldPlotRouteCloseTo(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *obj, RouteBuffer *buf, int flag)
{
    if (((rqHead + 1) & 0x7F) == rqTail) {
        obj->msg_route(0);
        return;
    }
    if (radius < 24.0f)
        radius = 24.0f;
    routeQueue[rqHead].world = w;
    routeQueue[rqHead].from = from;
    routeQueue[rqHead].to = to;
    routeQueue[rqHead].radius = radius;
    listOnewayLink(&routeQueue[rqHead].list, &obj->list00, obj);
    routeQueue[rqHead].buffer = buf;
    routeQueue[rqHead].flag = flag;
    routeQueue[rqHead].f2C = 0;
    rqHead = (rqHead + 1) & 0x7F;
}

// Queues a request to plot a route to a spot from which `to` can be shot (f2C = 1); obj gets msg_route(0) when the queue
// is full.
void worldPlotRouteCanShoot(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *obj, RouteBuffer *buf, int flag)
{
    if (((rqHead + 1) & 0x7F) == rqTail) {
        obj->msg_route(0);
        return;
    }
    routeQueue[rqHead].world = w;
    routeQueue[rqHead].from = from;
    routeQueue[rqHead].to = to;
    routeQueue[rqHead].radius = radius;
    listOnewayLink(&routeQueue[rqHead].list, &obj->list00, obj);
    routeQueue[rqHead].buffer = buf;
    routeQueue[rqHead].flag = flag;
    routeQueue[rqHead].f2C = 1;
    rqHead = (rqHead + 1) & 0x7F;
}

// The same for a spot from which `to` cannot be shot (f2C = 2).
void worldPlotRouteCantShoot(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *obj, RouteBuffer *buf, int flag)
{
    if (((rqHead + 1) & 0x7F) == rqTail) {
        obj->msg_route(0);
        return;
    }
    routeQueue[rqHead].world = w;
    routeQueue[rqHead].from = from;
    routeQueue[rqHead].to = to;
    routeQueue[rqHead].radius = radius;
    listOnewayLink(&routeQueue[rqHead].list, &obj->list00, obj);
    routeQueue[rqHead].buffer = buf;
    routeQueue[rqHead].flag = flag;
    routeQueue[rqHead].f2C = 2;
    rqHead = (rqHead + 1) & 0x7F;
}


// Takes one use off the route grid cells under a circle of radius t (plus a margin).
void worldRemoveFromPaths(_worldHeader *w, Point3 p, float t)
{
    int wd = w->pathWidth;
    float s = 0.041666665f;
    int x0 = (int)((p.x - (t + 5.0f)) * s + 1.0f) - w->pathX;
    int x1 = (int)((p.x + t + 5.0f) * s + 1.0f) - w->pathX;
    int y1 = (int)((p.y + t + 5.0f) * s + 1.0f) - w->pathY;
    int y0 = (int)((p.y - (t + 5.0f)) * s + 1.0f) - w->pathY;
    for (int x = x0; x < x1; x++) {
        for (int y = y0; y < y1; y++) {
            int *cell = &w->pathCells[x + y * wd];
            int v = *cell;
            int users = v >> 16;
            if (users > 0)
                users = (short)(users - 1);
            *cell = (v & 0xFFFF) | (users << 16);
        }
    }
}

// Marks the route grid cells under a circle of radius t (plus a margin) as used once more (at most 16 users per cell).
void worldAddToPaths(_worldHeader *w, Point3 p, float t)
{
    int wd = w->pathWidth;
    float s = 0.041666665f;
    int x0 = (int)((p.x - (t + 5.0f)) * s + 1.0f) - w->pathX;
    int x1 = (int)((p.x + t + 5.0f) * s + 1.0f) - w->pathX;
    int y1 = (int)((p.y + t + 5.0f) * s + 1.0f) - w->pathY;
    int y0 = (int)((p.y - (t + 5.0f)) * s + 1.0f) - w->pathY;
    for (int x = x0; x < x1; x++) {
        for (int y = y0; y < y1; y++) {
            int *cell = &w->pathCells[x + y * wd];
            int v = *cell;
            int users = v >> 16;
            if (users < 16)
                users = (short)(users + 1);
            *cell = (v & 0xFFFF) | (users << 16);
        }
    }
}


// Projects a world position to the 640 x 480 screen: out = (x, y, depth) in camera space, then pixels.
void worldWorldToScreen(Point3 *out, Point3 *in)
{
    matTransform(out, &worldCameraMatrix, in);
    out->x = out->x * 1.820951f / out->z * 320.0f + 320.0f;
    out->y = out->y * 2.0f / out->z * 240.0f + 240.0f;
}

#ifdef NONMATCHING
// 59/152 aligned (it was 70 before the pointer idiom below, but the size went from 0x238 to 0x258 of retail's 0x270 and
// the dir/move accesses now go through pointers like retail's $s1/$s4): the logic is retail's. Retail keeps the direction
// (and a copy of it) in memory at sp+0x30/0x40 and the step vector at sp+0x50, and the mask in its own saved register; it
// numbers the saved float registers radius $f21, stepLen $f22 (ours the other way), which shifts everything after.
// Whether something of the given radius can walk from `from` to `to` (only x and y count): the way is tried in steps of up
// to 24 units (twice the radius at most); a step that is blocked is retried once with a short step of 3, and a second block
// ends it.
int worldCanPass(_worldHeader *w, Point3 from, Point3 to, float radius, int mask)
{
    int retry = 0;
    float stepLen = 24.0f < radius + radius ? 24.0f : radius + radius;
    Point3 cur = from;
    Point3 dir(to.x - from.x, to.y - from.y, 0.0f);
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    float inv = 1.0f / len;
    dir *= inv;
    Point3 unit = dir;
    if (12.0f < len) {
        do {
            cur.z = worldFindStandHeight(w, cur, radius);
            float s = retry ? 3.0f : stepLen;
            s = len < s ? len : s;
            Point3 move = dir * s;
            float t = worldClipMotion(w, cur, move, radius, mask, 0);
            if (t < 1.0f) {
                if (retry)
                    return 0;
                retry = 1;
            } else {
                if (retry) {
                    retry++;
                    if (retry >= 21)
                        retry = 0;
                }
                len -= stepLen;
                cur += move;
            }
        } while (12.0f < len);
    }
    return 1;
}
#endif

#ifdef NONMATCHING
// 65/129 aligned, 0x1f8 vs 0x204: the logic is retail's. Retail keeps w, the two boxes and the stack in registers one
// number higher, does not hoist w->entries out of the leaf loop (it reloads it every entry) and counts the leaf's
// entries in a different register than the entry pointer.
// Walks the world's tree of boxes and collects (up to maxFound - 1, then a 0) the water entries whose box touches the
// box min..max. A tree node is a halfword header: bit 15 set = split node (bit 14 = it has children, the low 12 bits the
// axis), otherwise a leaf with that many entry numbers after it.
void worldFindWaterPatches(_worldHeader *w, Point3 min, Point3 max, PolysetHeader **found, int maxFound)
{
    short *stack[16];
    int sp = 1;
    *found = 0;
    stack[0] = w->tree;
    while (sp > 0) {
        short *n = stack[--sp];
        short h = *n;
        if (h & 0x8000) {
            int axis = *(unsigned short *)n & 0xFFF;
            if (h & 0x4000) {
                short *p = n + 1;
                float lo = (p[0] | p[1] << 16) << 2;
                p += 2;
                float hi = (p[0] | p[1] << 16) << 2;
                p += 6;
                if ((&min.x)[axis] <= lo)
                    stack[sp++] = p + 1;
                if (hi <= (&max.x)[axis])
                    stack[sp++] = p + *p;
            }
        } else {
            unsigned short *ids = (unsigned short *)n + 1;
            for (int k = h; k != 0; k--) {
                WorldEntry *e = &w->entries[*ids++];
                if (!(e->flags & 0x80))
                    continue;
                if (max.x < e->minX || min.x > e->maxX || max.y < e->minY || min.y > e->maxY || max.z < e->minZ ||
                    min.z > e->maxZ)
                    continue;
                *found++ = (PolysetHeader *)e;
                if (--maxFound == 1)
                    goto done;
            }
        }
    }
done:
    *found = 0;
}
#endif

#ifdef NONMATCHING
// 41/108 aligned, 0x19c vs retail's 0x1bc. Retail walks the grid with a pointer that starts at the tile's word 2
// and is advanced by 8 per tile, whose final value it spills to the stack at the end of every patch (a local we
// don't have); it keeps the loop constants in registers and reads waterPatch once per patch, not per tile.
// Clears the pool, links the patches into a list and sets up each patch's grid of packet tags.
void waterInit()
{
    memset(waterPatch, 0, nmWaterPatches * sizeof(WaterPatch));
    waterList = waterPatch;
    waterPatch[0].next = &waterPatch[1];
    int i;
    for (i = 1; i < nmWaterPatches - 1; i++) {
        waterPatch[i].prev = &waterPatch[i - 1];
        waterPatch[i].next = &waterPatch[i + 1];
    }
    waterListBack = &waterPatch[i];
    waterListBack->prev = &waterPatch[i - 1];
    for (int n = 0; n < nmWaterPatches; n++)
        waterPatch[n].f1294 = 0xFFFE7960;
    for (int n = 0; n < nmWaterPatches; n++) {
        int j = 0;
        do {
            WaterTile *t = &waterPatch[n].tile[j];
            t->tag = j == 0 ? 0 : 0x14000038;
            t->f04 = 0;
            if (j == 32) {
                t->f08 = 0;
                t->f0C = 0;
            } else {
                int v = ((j + 1) % 3) * 0x12C;
                t->f08 = v | 0x04000000;
                t->f0C = v | 0x60000000 | 0x01200000;
            }
            j++;
        } while (j < 33);
    }
}
#endif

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

// Forgets the animated parts, the route queue and the dynamic lights.
void worldClear()
{
    routeClearStart = 0;
    rqTail = 0;
    rqHead = 0;
    worldWaterRainTimer = 0;
    routeEnable = 1;
    for (int i = 0; i < 64; i++) {
        worldAnimation[i].f28 = 0;
        worldAnimation[i].active = 0;
    }
    for (int i = 0; i < 16; i++) {
        lightDeactivate((Light *)DynamicLightArray[i].light);
        DynamicLightArray[i].owner = 0;
        DynamicLightArray[i].lastUsed = 0;
    }
}

#ifdef NONMATCHING
// 76/149 aligned (23 identical), 0x24c vs retail's 0x264: the logic is retail's. Retail keeps the route grid's outer loop
// counting up (ours counts down), reloads the entries pointer only before the first and the fifth door-entry store, and
// re-reads the door fields from memory at every store; spelling the door as `w->doors[i]` each time (no `d` local)
// brought the size from 0x234 to 0x24c, but retail still keeps the door pointer in a register ($a3) and ours does not.
// Puts the world back as the level file had it: route grid cells keep only their flag byte, the water data and the
// bit-11 entries are released, every door is untaken and back at its own position and angle with its polyset's
// collision on, the animated parts are cleared and the water look is the default.
void worldReset(_worldHeader *w)
{
    int height = w->pathHeight;
    int width = w->pathWidth;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            w->pathCells[y * width + x] = (unsigned char)w->pathCells[y * width + x];
        }
    }
    for (int i = 0; i < w->numEntries; i++) {
        WorldEntry *e = &w->entries[i];
        if (e->flags & 0x80) {
            WorldEntryData *data = e->data;
            if (data->patch) {
                data->patch->owner = 0;
                data->patch = 0;
            }
        }
        if (e->flags & 0x800)
            e->f04 = 0;
    }
    for (int i = 0; i < w->numDoors; i++) {
        w->doors[i].flags &= ~1;
        for (int k = 0; k < w->doors[i].count; k++) {
            w->entries[w->doors[i].first + k].doorX = w->doors[i].x;
            w->entries[w->doors[i].first + k].doorY = w->doors[i].y;
            w->entries[w->doors[i].first + k].doorZ = w->doors[i].z;
            w->entries[w->doors[i].first + k].doorCos = w->doors[i].cosine;
            w->entries[w->doors[i].first + k].doorSin = w->doors[i].sine;
            w->polysets[w->doors[i].polyset].flags &= ~2;
        }
    }
    for (int i = 0; i < 64; i++) {
        worldAnimation[i].f28 = 0;
        worldAnimation[i].active = 0;
    }
    worldWaterWavyness = 0.0234375f;
    worldWaterBumpAmount = 41.0f;
    worldWaterBumpRadius = 4.0f;
    worldWaterBumpTimer = 6;
    worldWaterAlpha = 0x62;
    worldWaterColor = 0x808080;
    worldWaterWavyness2 = 0;
    worldWaterAlpha2 = 0;
    worldWaterColor2 = 0;
}
#endif

extern int collisionFrame;          // bumped by each query: marks the parts already listed

#ifdef NONMATCHING
// 95/154 aligned, 0x268 vs retail's 0x254: the logic is retail's (the grid and the part boxes identified). Retail loads
// the grid origin (0x08) before the row count and subtracts in the order y0, x1, y1, x0 with the clamps interleaved;
// the list loop is rotated differently (retail reads each index with `lh` twice, ours extends a `lhu` copy).
// Lists (ended by a null) in `out` up to max - 1 parts of the world that touch the box and have collision on, each
// once, going through the grid cells the box covers.
void makeCollisionList(_worldHeader *w, float minX, float minY, float maxX, float maxY, collisionPart **out, int max)
{
    float k = 0.00625f;
    int x0 = (int)floorf(minX * k);
    int y0 = (int)floorf(minY * k);
    int x1 = (int)floorf(maxX * k);
    int y1 = (int)floorf(maxY * k);
    y0 -= w->gridY;
    x1 -= w->gridX;
    y1 -= w->gridY;
    x0 -= w->gridX;
    int yEnd = w->gridH - 1;
    int yStart = y0 >= 0 ? y0 : 0;
    if (y1 > yEnd)
        y1 = yEnd;
    int xEnd = w->gridW - 1;
    if (x1 > xEnd)
        x1 = xEnd;
    if (x0 < 0)
        x0 = 0;
    int n = 0;
    for (int y = yStart; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            short *list = w->gridCells[y * w->gridW + x];
            if (*list == -1)
                continue;
            do {
                collisionPart *p = &w->polysets[*list];
                list++;
                if (p->frame == collisionFrame || (p->flags & 2) || maxX < p->minX || maxY < p->minY ||
                    p->maxX < minX || p->maxY < minY)
                    continue;
                p->frame = collisionFrame;
                out[n++] = p;
                if (n == max - 1)
                    goto done;
            } while (*list != -1);
        }
    }
done:
    out[n] = 0;
}
#endif


// The highest height of the polysets under a point (looked up in each polyset's own height grid, turned by its angle), 0 when there are none.
float worldFindPointHeight(_worldHeader *w, Point3 p)
{
    float k = 0.00625f;
    int gx = (int)floorf(p.x * k);
    int gy = (int)floorf(p.y * k);
    gx -= w->gridX;
    gy -= w->gridY;
    if (gx < 0 || gy < 0 || gx >= w->gridW || gy >= w->gridH)
        return 0.0f;
    int best = -1000000;
    short *list = w->gridCells[gy * w->gridW + gx];
    for (int i = 0; list[i] != -1; i++) {
        collisionPart *part = &w->polysets[list[i]];
        int flags = part->flags;
        if (flags & 2)
            continue;
        if (p.x < part->minX || p.y < part->minY || part->maxX < p.x || part->maxY < p.y)
            continue;
        HeightMap *map = part->map;
        Point3 d;
        Point3 r;
        setXY(d, p.x - part->posX, p.y - part->posY);
        float c = part->cosine * 0.00003051851f;
        float s = part->sine * 0.00003051851f;
        if (flags & 1) {
            r.x = d.x * c + d.y * s;
            r.y = d.x * s - d.y * c;
        } else {
            r.x = d.x * c + d.y * s;
            r.y = -d.x * s + d.y * c;
        }
        r.x *= 0.25f;
        r.y *= 0.25f;
        int hx = (int)floorf(r.x);
        int hy = (int)floorf(r.y);
        int x0 = map->x0;
        int y0 = map->y0;
        int width = map->width;
        int row = hy - y0;
        if (row < 0 || row > map->height - 1)
            continue;
        int col = hx - x0;
        if (col < 0 || col > width - 1)
            continue;
        int v = (map->samples[row * width + col] >> 4) + part->height;
        best = best < v ? v : best;
    }
    return best >= -100000 ? (float)best : 0.0f;
}

extern "C" float ceilf(float);

// The height of the highest floor within radius of pos that is at most 12 units above it (looked up in the height grids of the polysets near
// it), -1000000 when there is none.
float worldFindStandHeight(_worldHeader *w, Point3 pos, float radius)
{
    collisionPart *list[64];
    Point3 d;
    Point3 r;
    collisionFrame++;
    makeCollisionList(w, pos.x - radius, pos.y - radius, pos.x + radius, pos.y + radius, list, 64);
    radius *= 0.25f;
    int cells = (int)ceilf(radius);
    radius *= radius;
    int best = -1000000;
    for (int i = 0; list[i]; i++) {
        collisionPart *part = list[i];
        HeightMap *map = part->map;
        if (!(best < map->maxH + part->height))
            continue;
        if (pos.z + 12.0f < map->minH + part->height)
            continue;
        setXY(d, pos.x - part->posX, pos.y - part->posY);
        float c = part->cosine * 0.00003051851f;
        float s = part->sine * 0.00003051851f;
        int flags = part->flags;
        if (flags & 1) {
            r.x = d.x * c + d.y * s;
            r.y = d.x * s - d.y * c;
        } else {
            r.x = d.x * c + d.y * s;
            r.y = -d.x * s + d.y * c;
        }
        r.x *= 0.25f;
        r.y *= 0.25f;
        int hx = (int)floorf(r.x);
        int hy = (int)floorf(r.y);
        int x0 = map->x0;
        int y0 = map->y0;
        int width = map->width;
        int xmin = hx - cells;
        int xmax = hx + cells + 1;
        int ymin = hy - cells;
        int ymax = hy + cells + 1;
        for (int y = ymin; y <= ymax; y++) {
            int row = y - y0;
            if (row < 0 || row >= map->height)
                continue;
            for (int x = xmin; x <= xmax; x++) {
                int col = x - x0;
                if (col < 0 || col >= map->width)
                    continue;
                int h = (map->samples[row * width + col] >> 4) + part->height;
                if (!(best < h))
                    continue;
                if (pos.z + 12.0f < h)
                    continue;
                float dx = x - r.x;
                float dy = y - r.y;
                if (dx * dx + dy * dy < radius) {
                    best = h;
                    if (!(best < map->maxH + part->height))
                        goto nextPart;
                }
            }
        }
    nextPart:;
    }
    return best;
}


// Whether a point of the height grids within radius of pos is flagged (bit 0 of its sample): 1.0 when there is one, else 0.
float worldTestForbidden(_worldHeader *w, Point3 pos, float radius)
{
    collisionPart *list[64];
    Point3 d;
    Point3 r;
    collisionFrame++;
    makeCollisionList(w, pos.x - radius, pos.y - radius, pos.x + radius, pos.y + radius, list, 64);
    radius *= 0.25f;
    int cells = (int)ceilf(radius);
    radius *= radius;
    int best = -1000000;
    for (int i = 0; list[i]; i++) {
        collisionPart *part = list[i];
        HeightMap *map = part->map;
        if (!(best < map->maxH + part->height))
            continue;
        setXY(d, pos.x - part->posX, pos.y - part->posY);
        float c = part->cosine * 0.00003051851f;
        float s = part->sine * 0.00003051851f;
        int flags = part->flags;
        if (flags & 1) {
            r.x = d.x * c + d.y * s;
            r.y = d.x * s - d.y * c;
        } else {
            r.x = d.x * c + d.y * s;
            r.y = -d.x * s + d.y * c;
        }
        r.x *= 0.25f;
        r.y *= 0.25f;
        int hx = (int)floorf(r.x);
        int hy = (int)floorf(r.y);
        int x0 = map->x0; int y0 = map->y0; int width = map->width;
        int xmin = hx - cells;
        int xmax = hx + cells + 1;
        int ymin = hy - cells;
        int ymax = hy + cells + 1;
        for (int y = ymin; y <= ymax; y++) {
            int row = y - y0;
            if (row < 0 || row >= map->height)
                continue;
            for (int x = xmin; x <= xmax; x++) {
                int col = x - x0;
                if (col < 0 || col >= map->width)
                    continue;
                short sample = map->samples[row * width + col];
                if (sample & 1) {
                    float dx = x - r.x;
                    float dy = y - r.y;
                    if (dx * dx + dy * dy < radius)
                        return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

// Same as worldFindStandHeight without the 12-unit ceiling over pos.z and the lower bound of the height range: the highest floor near pos at
// all, -1000000 when there is none.
float worldFindHeight(_worldHeader *w, Point3 pos, float radius)
{
    collisionPart *list[64];
    Point3 d;
    Point3 r;
    collisionFrame++;
    makeCollisionList(w, pos.x - radius, pos.y - radius, pos.x + radius, pos.y + radius, list, 64);
    radius *= 0.25f;
    int cells = (int)ceilf(radius);
    radius *= radius;
    int best = -1000000;
    for (int i = 0; list[i]; i++) {
        collisionPart *part = list[i];
        HeightMap *map = part->map;
        if (!(best < map->maxH + part->height))
            continue;
        setXY(d, pos.x - part->posX, pos.y - part->posY);
        float c = part->cosine * 0.00003051851f;
        float s = part->sine * 0.00003051851f;
        int flags = part->flags;
        if (flags & 1) {
            r.x = d.x * c + d.y * s;
            r.y = d.x * s - d.y * c;
        } else {
            r.x = d.x * c + d.y * s;
            r.y = -d.x * s + d.y * c;
        }
        r.x *= 0.25f;
        r.y *= 0.25f;
        int hx = (int)floorf(r.x);
        int hy = (int)floorf(r.y);
        int x0 = map->x0;
        int y0 = map->y0;
        int width = map->width;
        int xmin = hx - cells;
        int xmax = hx + cells + 1;
        int ymin = hy - cells;
        int ymax = hy + cells + 1;
        for (int y = ymin; y <= ymax; y++) {
            int row = y - y0;
            if (row < 0 || row >= map->height)
                continue;
            for (int x = xmin; x <= xmax; x++) {
                int col = x - x0;
                if (col < 0 || col >= map->width)
                    continue;
                int h = (map->samples[row * width + col] >> 4) + part->height;
                if (!(best < h))
                    continue;
                float dx = x - r.x;
                float dy = y - r.y;
                if (dx * dx + dy * dy < radius) {
                    best = h;
                    if (!(best < map->maxH + part->height))
                        goto nextPart;
                }
            }
        }
    nextPart:;
    }
    return best;
}


// A water polyset: the entries of its four neighbours (-1 for none) and its patch.
struct WaterPolysetData {
    short neighbor[4];              // 0x00: the left, right, previous and next polyset
    WaterPatch *patch;              // 0x08
};

#ifdef NONMATCHING
// 119/157 aligned, same size (0x27c): the whole body is retail's. Retail keeps a copy of `w` in $a3 for the four neighbour
// lookups and reuses $a2/$a0 as the entry index (ours uses $v1 and leaves `w` in $a0), and hoists `10 - y` before `y < 10`
// where we hoist the compare first. A local `entries` pointer or an inline lookup helper made it worse (85 and 119/161).
// Resets the water of a patch: every point takes the average of its own old height and of the neighbouring patches' edge
// heights that are within 10 points of it (weighted by how close they are), and its speed is cleared.
void smoothPatch(_worldHeader *w, WaterPolysetData *ps)
{
    WaterPatch *left = 0;
    if (ps->neighbor[0] != -1)
        left = w->entries[ps->neighbor[0]].data->patch;
    WaterPatch *right = 0;
    if (ps->neighbor[1] != -1)
        right = w->entries[ps->neighbor[1]].data->patch;
    WaterPatch *prev = 0;
    if (ps->neighbor[2] != -1)
        prev = w->entries[ps->neighbor[2]].data->patch;
    WaterPatch *next = 0;
    if (ps->neighbor[3] != -1)
        next = w->entries[ps->neighbor[3]].data->patch;
    WaterPatch *p = ps->patch;
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 32; x++) {
            float sum = 0.0f;
            float weight = 0.0f;
            if (x < 10 && left) {
                float k = (10 - x) * 0.1f;
                sum = left->tile[y].height[31] * k;
                weight = k;
            }
            if (y < 10 && prev) {
                float k = (10 - y) * 0.1f;
                float v = prev->tile[31].height[x] * k;
                weight += k;
                sum += v;
            }
            if (x >= 22 && right) {
                float k = (x - 21) * 0.1f;
                float v = right->tile[y].height[0] * k;
                weight += k;
                sum += v;
            }
            if (y >= 22 && next) {
                float k = (y - 21) * 0.1f;
                float v = next->tile[0].height[x] * k;
                weight += k;
                sum += v;
            }
            if (weight < 1.0f)
                weight = 1.0f;
            p->velocity[y][x] = 0;
            p->tile[y].height[x] = (int)(sum / weight);
        }
    }
}
#endif

extern "C" void waterStep(short *height, short *velocity, char *bits);      // retail's static helper: one step of the water

extern ParticleDef rainSplashParticle asm("rainSplashParticle_006EBAF0");   // retail data without a name yet
extern ParticleDef droplet;
extern unsigned long long *glistp;
void drawAddToList(void *list, int priority, _texture *tex, _drawRecord *rec, int flag);

#ifdef NONMATCHING
// First draft from the asm: 127/476 aligned, 0x738 vs retail's 0x788. Retail writes the packet words strictly in source
// order and keeps `ps`, `w` and the priority in $s2/$s4/$s5; the packet is built here with raw pointer arithmetic until
// a shared packet type exists (compare modelSetupCharacterWorld). `patch->owner` is a polyset here, a world entry in
// worldFreeWorld: both start with the pointer to the water data. Draws the water patch of a water polyset: the patch is taken from
// the back of the patch list when the polyset has none (and smoothed), or moved to the front when it has one; then a
// packet is built at glistp (a GIF block with the alpha and colour of the water, then the view matrix of the patch, then a
// REF tag to the patch's height rows) and queued with drawAddToList. In levels with flag 0x10 a raindrop splash and a
// droplet are now and then added on the polyset (1 time in 300 frames).
void drawWaterPatch(_worldHeader *w, PolysetHeader *ps, int priority)
{
    WaterPolysetData *data = (WaterPolysetData *)ps->emitter;
    WaterPatch *patch = data->patch;
    if (!patch) {
        patch = waterListBack;
        waterListBack = patch->prev;
        waterListBack->next = 0;
        if (patch->owner)
            patch->owner->data->patch = 0;
        patch->next = waterList;
        patch->owner = (WorldEntry *)ps;
        waterList->prev = patch;
        waterList = patch;
        patch->prev = 0;
        patch->f1294 = frameNm;
        data->patch = patch;
        patch->world = w;
        smoothPatch(w, data);
        patch = data->patch;
    } else {
        patch->f1294 = frameNm;
        if (patch->prev) {
            if (patch->next)
                patch->next->prev = patch->prev;
            else
                waterListBack = patch->prev;
            patch->prev->next = patch->next;
            patch->next = waterList;
            waterList->prev = patch;
            waterList = patch;
            patch->prev = 0;
        }
    }
    unsigned long long *start = glistp;
    ((unsigned *)start)[2] = 0x11000000;
    int alt = ps->lightFlags & 0x1000;
    char *q = (char *)start + 12;
    while (((int)q & 0xF) != 0xC)
        *q++ = 0;
    char *gif = q + 4;
    char *top = q;
    *(unsigned long long *)(q + 4) = (0x10000000ULL << 32) | 0x8000;
    *(unsigned long long *)(q + 0xC) = 0xE;
    *(unsigned long long *)(q + 0x1C) = 0x3F;
    *(unsigned long long *)(q + 0x14) = 0;
    *(unsigned *)q = 0x50000000;
    *(unsigned long long *)(q + 0x2C) = 6;
    *(unsigned long long *)(q + 0x24) = 0;
    *(unsigned long long *)(q + 0x3C) = 0x47;
    *(unsigned long long *)(q + 0x34) = 0x71001;
    int alpha = alt ? worldWaterAlpha2 : worldWaterAlpha;
    if (alpha < 0)
        *(unsigned long long *)(q + 0x44) = ((unsigned long long)-alpha << 32) | 0x68;
    else
        *(unsigned long long *)(q + 0x44) = ((unsigned long long)alpha << 32) | 0x64;
    *(unsigned long long *)(q + 0x4C) = 0x42;
    char *p = q + 0x54;
    *(unsigned long long *)p = 0x61;
    *(unsigned long long *)(p + 8) = 0x14;
    *(unsigned long long *)(p + 0x18) = 1;
    *(unsigned long long *)(p + 0x10) = alt ? worldWaterColor2 : worldWaterColor;
    float width = floorf(ps->box.max.x - ps->box.min.x + 0.5f);
    char *e = p + 0x20;
    *(unsigned long long *)gif |= (((e - gif) >> 3) - 2) >> 1;
    *(unsigned *)top |= ((e - top) - 4) >> 4;
    *(unsigned *)e = priority | 0x04000000;
    *(unsigned *)(p + 0x24) = 0x6C054000;
    char *cur = p + 0x28;
    Matrix34 flat;
    memset(&flat, 0, sizeof flat);
    flat.m[2] = alt ? worldWaterWavyness2 : worldWaterWavyness;
    flat.m[6] = 1.0f;
    flat.m[4] = 1.0f;
    Matrix34 place = flat;
    place.m[9] = floorf(ps->box.min.x + 0.5f);
    place.m[10] = floorf(ps->box.min.y + 0.5f);
    place.m[11] = ps->z4 * 0.25f;
    Matrix44 view;
    matMul(&view, &place, (Matrix44 *)worldCharViewMatrix);
    *(Matrix44 *)cur = view;
    cur += 0x40;
    float scaled = width * 0.033333332f;
    *(unsigned *)(cur) = 0x803E;
    *(unsigned *)(cur + 4) = 0x20AE4000;
    *(unsigned long long *)(cur + 8) = ((unsigned long long)*(unsigned *)&scaled << 32) | 0x43;
    *(unsigned *)(cur + 0x10) = 0x14000036;
    cur += 0x14;
    while ((int)cur & 0xF)
        *cur++ = 0;
    unsigned long long tag = ((unsigned long long)((int)patch + 0x40) << 32) | 0xA1 | 0x30000000;
    *start = (((cur - (char *)start) >> 3) - 2 >> 1) | 0x10000000;
    char *next = cur + 0x10;
    *(unsigned long long *)cur = tag;
    *(unsigned long long *)(cur + 8) = 0;
    if (((tag >> 28) & 3) == 1) {
        *(unsigned long long *)cur = (tag & 0x8FFFFFFF) | 0x60000000;
    } else {
        *(unsigned long long *)next = 0x60000000;
        *(unsigned long long *)(next + 8) = 0;
        next = cur + 0x20;
    }
    unsigned long long *list = glistp;
    glistp = (unsigned long long *)next;
    drawAddToList(list, 3, waterTexture, 0, 0);
    if ((levelFlags & 0x10) && !gameIsPaused()) {
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        if ((eRandState >> 16) % 300 == 0) {
            Point3 at(ps->box.min.x, ps->box.min.y, ps->box.min.z);
            Point3 hi(ps->box.max.x, ps->box.max.y, ps->box.max.z);
            Point3 span(hi.x - at.x, hi.y - at.y, hi.z - at.z);
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            float r = (eRandState >> 16) * (1.0f / 65536.0f);
            Point3 off(span.x * r, span.y * r, span.z * r);
            at.x += off.x;
            at.y += off.y;
            worldPerturbWater(w, at, 1.5e+3f, 6.0f);
            Point3 vel(0.0f, 0.0f, 0.0f);
            at.z = worldFindHeight(w, at, 6.0f);
            P_AddParticle(&rainSplashParticle, &at, &vel, 0.0f);
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            at.z = at.z + (eRandState >> 16) * (1.0f / 65536.0f) * 80.0f + 24.0f;
            P_AddParticle(&droplet, &at, &vel, 0.0f);
        }
    }
}
#endif

#ifdef NONMATCHING
// 190/321 aligned (147/316 identical), 0x50c vs retail's 0x4f8: the rain bump loop and the first loop match up to register
// numbers (it needs `waterPatch[i]` spelled out each time, a local patch pointer gives 101/316). In the edge-copy loop retail
// reloads `waterPatch` every iteration and copies with `lhu`/`sh` through plain halfword pointers (stride 0x50 / 0x40 bytes),
// so those are probably `unsigned short *` walks rather than struct member copies; ours hoists `waterPatch` out.
// Runs the water: patches nobody asked for in 200 frames are given back; a random raindrop bump
// is added now and then (every random number of frames) to every patch, each patch takes one step, and the edges of
// neighbouring patches are made to meet (heights and speeds of the border rows are copied both ways).
void worldRunWater(_worldHeader *w)
{
    if (gameIsPaused())
        return;
    for (int i = 0; i < nmWaterPatches; i++) {
        if (!waterPatch[i].owner)
            continue;
        if (frameNm - waterPatch[i].f1294 >= 200) {
            waterPatch[i].owner->data->patch = 0;
            waterPatch[i].owner = 0;
            continue;
        }
        if (worldWaterRainTimer-- < 0) {
            float r = worldWaterBumpRadius;
            float amount = worldWaterBumpAmount;
            float rr = r * r;
            float falloff = amount / rr;
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            int cx = (eRandState >> 16) % 20 + 6;
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            int cy = (eRandState >> 16) % 20 + 6;
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            worldWaterRainTimer = (int)(eRandState >> 16) % worldWaterBumpTimer;
            int x0 = (int)(cx - r);
            int x1 = (int)(cx + r + 1.0f);
            int y0 = (int)(cy - r);
            int y1 = (int)(cy + r + 1.0f);
            if (x0 < 0)
                x0 = 0;
            if (x1 > 31)
                x1 = 31;
            if (y0 < 0)
                y0 = 0;
            if (y1 > 31)
                y1 = 31;
            for (int y = y0; y <= y1; y++) {
                for (int x = x0; x <= x1; x++) {
                    float d = (x - cx) * (x - cx) + (y - cy) * (y - cy);
                    if (rr < d)
                        continue;
                    int v = (int)(amount - d * falloff) + waterPatch[i].velocity[y][x];
                    if (v > 0x7FFF)
                        v = 0x7FFF;
                    waterPatch[i].velocity[y][x] = v;
                }
            }
        }
        waterStep(waterPatch[i].tile[0].height, &waterPatch[i].velocity[0][0], waterPatch[i].owner->data->waterBits);
    }
    for (int i = 0; i < nmWaterPatches; i++) {
        if (!waterPatch[i].owner)
            continue;
        WaterPolysetData *d = (WaterPolysetData *)waterPatch[i].owner->data;
        if (d->neighbor[0] != -1) {
            WaterPatch *n = waterPatch[i].world->entries[d->neighbor[0]].data->patch;
            if (n) {
                for (int k = 0; k < 32; k++)
                    waterPatch[i].tile[k].height[0] = n->tile[k].height[30];
                for (int k = 0; k < 32; k++)
                    n->tile[k].height[31] = waterPatch[i].tile[k].height[1];
                for (int k = 0; k < 32; k++)
                    waterPatch[i].velocity[k][0] = n->velocity[k][30];
                for (int k = 0; k < 32; k++)
                    n->velocity[k][31] = waterPatch[i].velocity[k][1];
            }
        }
        if (d->neighbor[2] != -1) {
            WaterPatch *n = waterPatch[i].world->entries[d->neighbor[2]].data->patch;
            if (n) {
                for (int k = 0; k < 32; k++)
                    waterPatch[i].tile[0].height[k] = n->tile[30].height[k];
                for (int k = 0; k < 32; k++)
                    n->tile[31].height[k] = waterPatch[i].tile[1].height[k];
                for (int k = 0; k < 32; k++)
                    waterPatch[i].velocity[0][k] = n->velocity[30][k];
                for (int k = 0; k < 32; k++)
                    n->velocity[31][k] = waterPatch[i].velocity[1][k];
            }
        }
    }
}
#endif

void texCacheData(_texture *t, int page);
extern signed char worldLastDrawSucceded;

// A node of the walk of worldPrecacheWorld: the tree node, the planes of the frustum still to be tested, its box.
struct PrecacheNode {
    short *node;                    // 0x00
    int mask;                       // 0x04
    float box[3][2];                // 0x08
};

#ifdef NONMATCHING
// 117/281 aligned, 0x430 vs retail's 0x464, same frame (688): the stack (16 nodes of 0x20 bytes, popped first) and the leaf
// test with an aggregate-initialised `float box[3][2]` (which gives retail's staging copy) are retail's. The split node is
// decoded with a moving pointer in retail (`lh 2(s1); addiu s1,s1,4`); a `short *p` walk gave 75/281 and a bigger frame.
// Walks the tree of boxes of the world against the frustum of cam and asks the texture cache for
// the page of every visible entry that is not loaded yet; a page that is not even on the level's list marks the last draw
// as failed. Nodes: see worldFindWaterPatches; the 0x803F mask means "inside every plane", which needs no more clipping.
void worldPrecacheWorld(_worldHeader *w, Matrix34 *cam)
{
    if (!w)
        return;
    worldTransformFrustum(cam);
    PrecacheNode stack[16];
    stack[0].node = w->tree;
    stack[0].mask = 0x8000;
    stack[0].box[0][0] = -100000.0f;
    stack[0].box[0][1] = 100000.0f;
    stack[0].box[1][0] = -100000.0f;
    stack[0].box[1][1] = 100000.0f;
    stack[0].box[2][0] = -60.0f;
    stack[0].box[2][1] = 780.0f;
    int sp = 1;
    while (sp-- > 0) {
        PrecacheNode *e = &stack[sp];
        short *n = e->node;
        short h = n[0];
        if (h & 0x8000) {
            int mask = e->mask;
            int axis = (unsigned short)h & 0xFFF;
            int planeLo = ((unsigned short)n[3] | n[4] << 16);
            if (mask == 0x803F) {
                stack[sp + 1].mask = 0x803F;
                stack[sp + 1].node = n + 9 + n[9];
                e->node = n + 10;
                sp += 2;
            } else {
                float planeHi = ((unsigned short)n[1] | n[2] << 16) * 4;
                e->box[2][0] = ((unsigned short)n[5] | n[6] << 16) * 4;
                e->box[2][1] = ((unsigned short)n[7] | n[8] << 16) * 4;
                float oldHi = e->box[axis][1];
                e->box[axis][1] = planeHi;
                int lowMask = worldClipCubeToFrustum(e->box, mask);
                e->box[axis][1] = oldHi;
                float oldLo = e->box[axis][0];
                e->box[axis][0] = planeLo * 4;
                int highMask = worldClipCubeToFrustum(e->box, mask);
                if (lowMask) {
                    if (highMask) {
                        stack[sp + 1] = *e;
                        e->box[axis][0] = oldLo;
                        e->mask = lowMask;
                        e->node = n + 10;
                        e->box[axis][1] = planeHi;
                        stack[sp + 1].mask = highMask;
                        stack[sp + 1].node = n + 9 + n[9];
                        sp += 2;
                    } else {
                        e->box[axis][0] = oldLo;
                        e->mask = lowMask;
                        sp += 1;
                        e->node = n + 10;
                        e->box[axis][1] = planeHi;
                    }
                } else if (highMask) {
                    sp += 1;
                    e->mask = highMask;
                    e->node = n + 9 + n[9];
                }
            }
        } else {
            int mask = e->mask;
            for (int i = 0; i < h; i++) {
                WorldEntry *entry = &w->entries[(unsigned short)n[1 + i]];
                float box[3][2] = {{entry->minX, entry->maxX}, {entry->minY, entry->maxY}, {entry->minZ, entry->maxZ}};
                if ((mask == 0x803F || worldClipCubeToFrustum(box, mask)) && !(entry->flags & 0xC880)) {
                    int page = entry->page;
                    if (page != 0) {
                        int slot = texturePageTable[page];
                        if (slot != -1) {
                            _texture *tex = (_texture *)(texturePageLoc[slot] + entry->textureOffset);
                            if (tex && (tex->flags & 0x100) && tex->data == 0)
                                texCacheData(tex, page);
                        } else {
                            worldLastDrawSucceded = 0;
                        }
                    }
                }
            }
        }
    }
    worldTransformFrustum(&worldCameraMatrix);
}
#endif

extern char worldDrawEnable;
extern char modelClippingOn;
extern int GLISTSIZE;
extern unsigned long long *gstart;
extern unsigned long long *glistp;
void drawWorldPolyset(_worldHeader *w, PolysetHeader *ps, int clip);

#ifdef NONMATCHING
// 71/337 aligned, 0x50c vs retail's 0x544 (frame 720 vs 736): the animation loop, the stack setup and the tree walk follow
// worldPrecacheWorld's draft (same open differences); the frame is 16 bytes short (retail keeps the zero vector for
// animAdvanceAnimationTime at sp+0x10, below the node stack at sp+0x20).
// Same walk as worldPrecacheWorld, but a visible entry is drawn (drawWorldPolyset, with a flag
// when it still crosses the clip frustum) while the display list has room; with drawing off it only asks for its texture.
// First the world's animated textures advance (not while paused). Gives up when less than 3000 words of display list are left.
void worldDrawWorld(_worldHeader *w)
{
    worldLastDrawSucceded = 1;
    if (!w)
        return;
    if (!gameIsPaused()) {
        for (int i = 0; i < 64 && worldAnimation[i].active; i++) {
            Point3 v(0.0f, 0.0f, 0.0f);
            animAdvanceAnimationTime((AnimationState *)&worldAnimation[i], 1.0f, &v, 0, 0);
        }
    }
    PrecacheNode stack[16];
    stack[0].node = w->tree;
    stack[0].mask = 0x8000;
    stack[0].box[0][0] = -100000.0f;
    stack[0].box[0][1] = 100000.0f;
    stack[0].box[1][0] = -100000.0f;
    stack[0].box[1][1] = 100000.0f;
    stack[0].box[2][0] = -60.0f;
    stack[0].box[2][1] = 780.0f;
    int sp = 1;
    while (sp-- > 0) {
        short *n = stack[sp].node;
        short h = n[0];
        if (h & 0x8000) {
            int mask = stack[sp].mask;
            int axis = (unsigned short)h & 0xFFF;
            int planeLo = ((unsigned short)n[3] | n[4] << 16);
            if (mask == 0x803F) {
                stack[sp + 1].mask = 0x803F;
                stack[sp + 1].node = n + 9 + n[9];
                stack[sp].node = n + 10;
                sp += 2;
            } else {
                stack[sp].box[axis][1] = ((unsigned short)n[1] | n[2] << 16) * 4;
                stack[sp].box[2][0] = ((unsigned short)n[5] | n[6] << 16) * 4;
                stack[sp].box[2][1] = ((unsigned short)n[7] | n[8] << 16) * 4;
                float oldHi = stack[sp].box[axis][1];
                int lowMask = worldClipCubeToFrustum(stack[sp].box, mask);
                stack[sp].box[axis][1] = oldHi;
                float oldLo = stack[sp].box[axis][0];
                stack[sp].box[axis][0] = planeLo * 4;
                int highMask = worldClipCubeToFrustum(stack[sp].box, mask);
                if (lowMask) {
                    if (highMask) {
                        stack[sp + 1] = stack[sp];
                        stack[sp].box[axis][0] = oldLo;
                        stack[sp].mask = lowMask;
                        stack[sp].node = n + 10;
                        stack[sp + 1].mask = highMask;
                        stack[sp + 1].node = n + 9 + n[9];
                        sp += 2;
                    } else {
                        stack[sp].box[axis][0] = oldLo;
                        stack[sp].mask = lowMask;
                        sp += 1;
                        stack[sp].node = n + 10;
                    }
                } else if (highMask) {
                    sp += 1;
                    stack[sp].mask = highMask;
                    stack[sp].node = n + 9 + n[9];
                }
            }
        } else {
            for (int i = 0; i < h; i++) {
                WorldEntry *entry = &w->entries[(unsigned short)n[1 + i]];
                int clip = 0;
                if ((stack[sp].mask) != 0x803F) {
                    float box[3][2] = {{entry->minX, entry->maxX}, {entry->minY, entry->maxY}, {entry->minZ, entry->maxZ}};
                    int inside = worldClipCubeToFrustum(box, (stack[sp].mask));
                    if (!inside)
                        continue;
                    clip = worldClipCubeToClipFrustum(box, inside) != 0x803F;
                }
                if (worldDrawEnable) {
                    if (GLISTSIZE - (glistp - gstart) < 3000)
                        return;
                    drawWorldPolyset(w, (PolysetHeader *)entry, clip);
                } else if (!(entry->flags & 0xC880)) {
                    int page = entry->page;
                    if (page != 0) {
                        int slot = texturePageTable[page];
                        if (slot != -1) {
                            _texture *tex = (_texture *)(texturePageLoc[slot] + entry->textureOffset);
                            if (tex && (tex->flags & 0x100) && tex->data == 0) {
                                worldLastDrawSucceded = 0;
                                texCacheData(tex, page);
                            }
                        } else {
                            worldLastDrawSucceded = 0;
                        }
                    }
                }
            }
        }
    }
    modelClippingOn = 0;
}
#endif

void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0,
            unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1, float width);

#ifdef NONMATCHING
// 84/209 aligned, 0x324 vs retail's 0x344 (frame 352 vs 368): the cell window and the first instructions are retail's.
// Retail needs every saved register for the loop and the line call, and spills the caller-saved temporaries with `sq`/`lq`
// around P_Line; its two direction tables and the stack Point3s are laid out as sp+0x20/0x40/0x60..0x90.
// A debug view of the
// route grid: around the point (3 cells each way) every cell shows, for each of its 8 neighbour directions whose bit is set
// in the cell, a 6-unit white line from the cell's corner (cells are 24 units, drawn 180 units up).
void worldDrawRouteData(_worldHeader *w, Point3 pos)
{
    int gx = (int)(pos.x * (1.0f / 24.0f) - w->pathX + 0.5f);
    int gy = (int)(pos.y * (1.0f / 24.0f) - w->pathY + 0.5f);
    for (int y = gy - 3; y <= gy + 3; y++) {
        for (int x = gx - 3; x <= gx + 3; x++) {
            Point3 corner((x + w->pathX) * 24, (y + w->pathY) * 24, 180.0f);
            int bits = w->pathCells[y * w->pathWidth + x];
            float dirX[8] = {-1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f};
            float dirY[8] = {-1.0f, -1.0f, -1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f};
            for (int b = 0; b < 8; b++) {
                if (!((bits >> b) & 1))
                    continue;
                Point3 d(dirX[b], dirY[b], 0.0f);
                Point3 step(d.x * 6.0f, d.y * 6.0f, 0.0f);
                Point3 to(corner.x + step.x, corner.y + step.y, corner.z + step.z);
                P_Line(corner, to, 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
            }
        }
    }
}
#endif

void worldPlotRouteSetEnable(int enable) { routeEnable = enable; }
void worldSetHalfFrustumMode(int mode) { halfFrustumMode = mode; }
void worldSetLightHaloTexture(_texture *t) { lightHaloTexture = t; }
int ReportParticleEmitterTweekValues() { return 1; }
int CopyParticleEmitterValues() { return 1; }
int DynamicLightReportTweekValues() { return 1; }
int CopyDynamicLightValues() { return 1; }

void worldRunWater(_worldHeader *w);

void worldRunWaterTask()
{
    if (world)
        worldRunWater(world);
}

void worldReleaseDoor(_worldHeader *w, int door)
{
    if (door >= 0)
        w->doors[door].flags &= 0xFFFE;
}

int worldGetDoorHeight(_worldHeader *w, int door)
{
    if (door < 0)
        return 0;
    return w->polysets[w->doors[door].polyset].height;
}

void worldSetDoorHeight(_worldHeader *w, int door, float h)
{
    if (door >= 0)
        w->polysets[w->doors[door].polyset].height = (int)h;
}

void worldSetFarClip(float f)
{
    if (f > 1800.0f)
        f = 1800.0f;
    farClip = f;
}
