// main/map: the automap.
#include "map.h"

void map::init(int level)
{
    iconListCount = 0;
    revealed = 0;
}

int map::isRevealed() { return revealed; }

struct Point2 {
    float x, y;
};
extern const float D_0047FF40;      // the map's scale

// Turns a world position into screen coordinates on the map.
void map::worldToMap(Point2 *in, float *x, float *y)
{
    float sc = D_0047FF40;
    *x = mapOffset[0] + in->x * 0.25f * sc;
    *y = mapOffset[1] + in->y * 0.25f * sc;
}

extern int GLISTSIZE;
extern unsigned long long *glistp;
extern unsigned long long *gstart;

// Whether the map is worth drawing: a world with a texture or megatiles, room left in the display list, and a scale of 2 or more.
int map::willDraw(_worldHeader *world, float scale)
{
    if (*(int *)((char *)world + 0x6C) == 0 && *(int *)((char *)world + 0x70) == 0)
        return 0;
    if (GLISTSIZE - (glistp - gstart) < 12000)
        return 0;
    if ((int)scale < 2)
        return 0;
    return 1;
}
