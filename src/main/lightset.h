// lightSet: how every light of the game is filled in. Inline in retail, 49 times. Include it after Light is defined.
#ifndef LIGHTSET_H
#define LIGHTSET_H

void lightAdd(Light *l);

// Places the light at `at` with a colour, a radius (the falloff is 1 / radius^2) and its sort key among the world lights,
// the same for characters and for the world, and registers it.
inline void lightSet(Light *l, Point3 at, short r, short g, short b, short a, float radius, float sortKey)
{
    l->castsFloorLight = 0;
    *(Point3 *)&l->x = at;
    float falloff = 1.0f / (radius * radius);
    l->radius = radius;
    l->worldRadius = radius;
    l->intensity = falloff;
    l->worldDirZ = falloff;
    l->worldDirW = sortKey;
    l->colR = r;
    l->colG = g;
    l->colB = b;
    l->f10 = a;
    l->worldCol[0] = r;
    l->worldCol[1] = g;
    l->worldCol[2] = b;
    l->worldCol[3] = a;
    l->mode = 0;
    lightAdd(l);
}

#endif
