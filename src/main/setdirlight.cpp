// setDirLight (main/Creature), on its own.
#include "gameobject.h"
#include "creature.h"
#include "vec.h"

#ifdef NONMATCHING
// 105 of 105 instructions in retail's order; eighteen registers of the scaling of the colour differ.
float ef1Noise(int seed);
void lightSetPrimaryDirectional(Point3 dir, short *colour);
void lightSetSecondaryDirectional(Point3 dir, short *colour);

// A light from far away, `az` round and `el` up, that flickers.
void setDirLight(short az, short el, short r, short g, short b, float flicker, bool secondary)
{
    short colour[4];
    colour[0] = r;
    colour[1] = g;
    colour[2] = b;
    colour[3] = 0;
    flicker *= ef1Noise(frameNm * 16 + 0x7EFE41);
    flicker = 1.0f - flicker;
    colour[2] = (int)(colour[2] * flicker);
    colour[1] = (int)(colour[1] * flicker);
    colour[0] = (int)(colour[0] * flicker);
    Point3 dir = Point3(icos(az), isin(az), 0.0f) * icos(el) + Point3(0.0f, 0.0f, isin(el));
    if (secondary)
        lightSetSecondaryDirectional(dir, colour);
    else
        lightSetPrimaryDirectional(dir, colour);
}
#endif
