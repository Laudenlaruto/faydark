// drawObjectsTask (main/GameObject), on its own.
#include "net.h"
#include "gameobject.h"
#include "objectlists.h"
#include "world.h"

#ifdef NONMATCHING
// 301 of 463. Retail has 16 bytes on its stack before stack[] that nothing uses (sp to sp + 0x10), as runObjectsTask, lightCharacterShadow and lightSetupForCharacter have; time[] stands for them here. Left: retail keeps the 1 for modelClippingOn in fp (0x0013FB60) and n on the stack (0x2F0), ours n in fp; all other differences are registers that follow from it.
extern int glistp, gstart, GLISTSIZE;
extern char objectDrawEnable;
extern char modelClippingOn;
extern ListHead ghostObjectGrid[120][120];
int worldClipCubeToFrustum(float (*cube)[2], int state);
int worldClipCubeToClipFrustum(float (*cube)[2], int state);

// A box: from and to for each axis.
struct Cube {
    float v[3][2];
};

// A part of the grid of the world (cells of 256 units) that is to be drawn, and which sides of what the camera sees it may still cross.
struct Region {
    int sides;
    short x0, y0, x1, y1;
};

// The box of the cells `x0` to `x1`, `y0` to `y1`.
inline Cube cubeOf(int x0, int y0, int x1, int y1)
{
    Cube c;
    c.v[0][0] = (x0 << 8) - 0x3C60;
    c.v[0][1] = (x1 << 8) - 0x3AA0;
    c.v[1][0] = (y0 << 8) - 0x3C60;
    c.v[1][1] = (y1 << 8) - 0x3AA0;
    c.v[2][1] = worldCameraPos.z;
    c.v[2][0] = worldCameraPos.z - 840.0f;
    return c;
}

// The box round an object.
inline Cube cubeOf(GameObject *o)
{
    Cube c;
    c.v[0][0] = o->pos.x - (unsigned char)o->c28;
    c.v[0][1] = o->pos.x + (unsigned char)o->c28;
    c.v[1][0] = o->pos.y - (unsigned char)o->c28;
    c.v[1][1] = o->pos.y + (unsigned char)o->c28;
    c.v[2][0] = o->pos.z;
    c.v[2][1] = o->pos.z + (unsigned char)o->c29;
    return c;
}

inline bool displayListFull() { return GLISTSIZE - ((glistp - gstart) >> 3) < 3000; }

// Draws all objects that the camera may see. The grid is halved again and again, until a part lies outside, or is a single cell whose objects are drawn.
void drawObjectsTask()
{
    if (!objectDrawEnable)
        return;
    int time[4];
    Region stack[32];
    Region *p = stack;
    p->sides = 0x8000;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 119;
    p->y1 = 119;
    p++;
    int n = 1;
    while (n > 0) {
        p--;
        n--;
        int sides = p->sides;
        int x0 = p->x0, y0 = p->y0, x1 = p->x1, y1 = p->y1;
        if (sides != 0x803F) {
            Cube cube = cubeOf(x0, y0, x1, y1);
            sides = worldClipCubeToFrustum(cube.v, sides);
            if (!sides)
                continue;
        }
        if (x0 < x1 || y0 < y1) {
            if (x1 - x0 > y1 - y0) {
                int mid = (x0 + x1) >> 1;
                p->x0 = x0;
                p->y0 = y0;
                p->x1 = mid;
                p->y1 = y1;
                p->sides = sides;
                p++;
                n += 2;
                p->x0 = mid + 1;
                p->y0 = y0;
                p->x1 = x1;
                p->y1 = y1;
                p->sides = sides;
                p++;
            } else {
                int mid = (y0 + y1) >> 1;
                p->x0 = x0;
                p->y0 = y0;
                p->x1 = x1;
                p->y1 = mid;
                p->sides = sides;
                p++;
                n += 2;
                p->x0 = x0;
                p->y0 = mid + 1;
                p->x1 = x1;
                p->y1 = y1;
                p->sides = sides;
                p++;
            }
        } else if (sides != 0x803F) {
            for (ListSafeIterator it(&objectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                __listNode *l = it.back;
                GameObject *o = (GameObject *)l->object;
                if (o->flags & 2)
                    continue;
                Cube cube = cubeOf(o);
                int s = worldClipCubeToFrustum(cube.v, sides);
                if (!s)
                    continue;
                if (displayListFull())
                    return;
                if (worldClipCubeToClipFrustum(cube.v, s) == 0x803F)
                    modelClippingOn = 0;
                else
                    modelClippingOn = 1;
                ((GameObject *)l->object)->msg_draw();
            }
            for (ListSafeIterator it(&ghostObjectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                __listNode *l = it.back;
                GameObject *o = (GameObject *)l->object;
                if (o->flags & 2)
                    continue;
                Cube cube = cubeOf(o);
                if (!worldClipCubeToFrustum(cube.v, sides))
                    continue;
                if (displayListFull())
                    return;
                ((GameObject *)l->object)->msg_draw();
            }
        } else {
            modelClippingOn = 0;
            for (ListSafeIterator it(&objectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                __listNode *l = it.back;
                GameObject *o = (GameObject *)l->object;
                if (o->flags & 2)
                    continue;
                if (displayListFull())
                    return;
                o->msg_draw();
            }
            for (ListSafeIterator it(&ghostObjectGrid[y0][x0], objectIgnoreFlags); it.back; it.next()) {
                __listNode *l = it.back;
                GameObject *o = (GameObject *)l->object;
                if (o->flags & 2)
                    continue;
                if (displayListFull())
                    return;
                o->msg_draw();
            }
        }
    }
    modelClippingOn = 1;
    for (ListSafeIterator it(&alwaysDrawList, objectIgnoreFlags); it.back; it.next()) {
        __listNode *l = it.back;
        if (displayListFull())
            return;
        ((GameObject *)l->object)->msg_draw();
    }
    modelClippingOn = 0;
}
#endif
