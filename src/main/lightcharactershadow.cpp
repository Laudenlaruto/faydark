// lightCharacterShadow (main/Light), on its own.
#include "light.h"
#include "vec.h"

#ifdef NONMATCHING
// 193 of 197. An object of 16 bytes lies below found[] and nothing uses it (as in runObjectsTask: a block that never runs, with a local of its own).
// Left, in the last step of the loop over the three lights (0x0013D61C to 0x0013D654): `i++` stands before the 0.0f, and min.s keeps its result where the
// value was, not where the 1.0f was. The 1.0f must be loaded before the 0.0f. The cast in `to` is only there to have i * 3 as the first operand of the sum.
inline float clamp(float v, float lo, float hi)
{
    v = v > lo ? v : lo;
    v = v < hi ? v : hi;
    return v;
}

inline float distanceSq(const Point3 &a, const Point3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

// The way from `b` to `a`.
inline void between(Point3 *way, const Point3 &a, const Point3 &b)
{
    way->x = a.x - b.x;
    way->y = a.y - b.y;
    way->z = a.z - b.z;
}

// Finds the three lights that matter most at `pos` (the nearest, less their reach) and puts down for each where it comes from and how strong it is, for
// the shadows of a character. The same three light the character itself (lightSetupForCharacter).
static const int debugTimes = 0;
void routeAddNode(Point3 p);
void lightCharacterShadow(Point3 pos, LightResult *out)
{
    if (debugTimes) {
        Point3 p(0.0f, 0.0f, 0.0f);
        routeAddNode(p);
    }
    Light *found[32];
    findLightsAtPoint(pos, found, 32);
    int first = 0x1000001F;
    int second = 0x1000001F;
    int third = 0x1000001F;
    int i;
    for (i = 0; found[i]; i++) {
        Light *l = found[i];
        int rank = (int)(distanceSq(pos, *(Point3 *)&l->x) - l->radius * l->radius) << 7 | i;
        int more = first < rank ? rank : first;
        first = first < rank ? first : rank;
        int last = second < more ? more : second;
        second = second < more ? second : more;
        third = third < last ? third : last;
    }
    found[31] = 0;
    Light *best[3];
    best[0] = found[first & 0x1F];
    saveBestList[0] = best[0];
    best[1] = found[second & 0x1F];
    saveBestList[1] = best[1];
    best[2] = found[third & 0x1F];
    saveBestList[2] = best[2];
    saveValid = 1;
    for (i = 0; i < 3; i++) {
        Light *l = best[i];
        if (!l)
            break;
        Point3 way;
        between(&way, *(Point3 *)&l->x, pos);
        float flat = sqrtf(way.x * way.x + way.y * way.y);
        float far = sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
        if (flat > 63.5f) {
            float part = 127.0f / flat;
            way.x *= part;
            way.y *= part;
        } else {
            way.x *= 2.0f;
            way.y *= 2.0f;
        }
        signed char *to = (signed char *)(i * 3 + (int)out);
        to[0] = (int)way.x;
        to[1] = (int)way.y;
        float hi = 1.0f;
        float near = (l->radius - far) / l->radius;
        near = near > 0.0f ? near : 0.0f;
        near = near < hi ? near : hi;
        near *= 126.0f;
        to[2] = (int)near;
    }
    for (; i < 3; i++)
        out->light[i][2] = 0;
    out->dirX = (int)(scene.dir0.x * 127.0f);
    out->dirY = (int)(scene.dir0.y * 127.0f);
    out->flags = 24;
}
#endif
