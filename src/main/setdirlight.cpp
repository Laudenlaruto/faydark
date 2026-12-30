// setDirLight (main/Creature), on its own.
#include "gameobject.h"
#include "creature.h"
#include "vec.h"

#ifdef NONMATCHING
// All 105 instructions in retail's order; thirteen float and integer registers of the scaling of the colour differ. Retail has 1 - flicker in a register
// of its own ($f2, that of the 1.0), but with a variable for it the constant is loaded two instructions too early (15 rows more).
// Tried: all orders of the reads and the writes, short/int/float for the parts, 1 - flicker as a variable, in place and as two statements.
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
    float red = colour[0];
    float green = colour[1];
    float blue = colour[2];
    colour[2] = (int)(blue * flicker);
    colour[1] = (int)(green * flicker);
    colour[0] = (int)(red * flicker);
    Point3 dir = Point3(icos(az), isin(az), 0.0f) * icos(el) + Point3(0.0f, 0.0f, isin(el));
    if (secondary)
        lightSetSecondaryDirectional(dir, colour);
    else
        lightSetPrimaryDirectional(dir, colour);
}
#endif
