// lightFloorSprite (main/Light), on its own.
#include "light.h"
#include "vec.h"

inline float clamp(float v, float lo, float hi)
{
    v = v > lo ? v : lo;
    v = v < hi ? v : hi;
    return v;
}

// The colour of what lies on the floor at `pos`: the lights that reach the floor, the scene's light where the map lets it through, and the ambient light.
unsigned lightFloorSprite(Point3 pos)
{
    Light *found[32];
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    findLightsAtPoint(pos, found, 32);
    for (int i = 0; found[i]; i++) {
        Light *l = found[i];
        if (!l->castsFloorLight)
            continue;
        Point3 way = *(Point3 *)&l->x - pos;
        float far2 = dot(way, way);
        float part = 1.0f / sqrtf(far2);
        float bright = (l->radius * l->radius - far2) * l->intensity;
        if (!l->castsFloorLight)
            bright *= 0.25f;
        bright = clamp(bright * (way.z * part), 0.0f, 1.0f);
        r += l->colR * bright;
        g += l->colG * bright;
        b += l->colB * bright;
    }
    float bright = scene.dir0.z;
    if (world)
        bright *= worldQueryLightMap(world, pos);
    bright = bright > 0.0f ? bright : 0.0f;
    r += scene.colC[0] * bright;
    g += scene.colC[1] * bright;
    b += scene.colC[2] * bright;
    r += scene.ambient[0];
    g += scene.ambient[1];
    b += scene.ambient[2];
    r = clamp(r, 0.0f, 255.0f);
    g = clamp(g, 0.0f, 255.0f);
    b = clamp(b, 0.0f, 255.0f);
    return (int)r | (int)g << 8 | (int)b << 16;
}
