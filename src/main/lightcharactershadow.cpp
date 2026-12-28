// lightCharacterShadow (main/Light), on its own.
#include "light.h"
#include "vec.h"

inline float clamp(float v, float lo, float hi)
{
    v = v > lo ? v : lo;
    v = v < hi ? v : hi;
    return v;
}

// Finds the three lights that matter most at `pos` (the nearest, less their reach) and puts down for each where it comes from and how strong it is, for
// the shadows of a character. The same three light the character itself (lightSetupForCharacter).
void lightCharacterShadow(Point3 pos, LightResult *out)
{
    Point3 off;
    Light *found[32];
    findLightsAtPoint(pos, found, 32);
    int first = 0x1000001F;
    int second = 0x1000001F;
    int third = 0x1000001F;
    int i;
    for (i = 0; found[i]; i++) {
        off = pos - *(Point3 *)&found[i]->x;
        int rank = (int)(dot(off, off) - found[i]->radius * found[i]->radius) << 7 | i;
        int more = first < rank ? rank : first;
        first = first < rank ? first : rank;
        rank = second < more ? more : second;
        second = second < more ? second : more;
        third = third < rank ? third : rank;
    }
    found[31] = 0;
    Light *best[3];
    saveBestList[0] = best[0] = found[first & 0x1F];
    saveBestList[1] = best[1] = found[second & 0x1F];
    saveBestList[2] = best[2] = found[third & 0x1F];
    saveValid = 1;
    for (i = 0; i < 3; i++) {
        if (!best[i])
            break;
        Point3 way = *(Point3 *)&best[i]->x - pos;
        float flat = sqrtf(way.x * way.x + way.y * way.y);
        float far = sqrtf(dot(way, way));
        if (flat > 63.5f) {
            float part = 127.0f / flat;
            way.x *= part;
            way.y *= part;
        } else {
            way.x *= 2.0f;
            way.y *= 2.0f;
        }
        out->light[i][0] = (int)way.x;
        out->light[i][1] = (int)way.y;
        out->light[i][2] = (int)(clamp((best[i]->radius - far) / best[i]->radius, 0.0f, 1.0f) * 126.0f);
    }
    for (; i < 3; i++)
        out->light[i][2] = 0;
    out->dirX = (int)(scene.dir0.x * 127.0f);
    out->dirY = (int)(scene.dir0.y * 127.0f);
    out->flags = 24;
}
