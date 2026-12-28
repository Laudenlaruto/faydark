// objectMoveWithWorldCollision (main/GameObject), on its own.
#include "gameobject.h"
#include "vec.h"

float worldClipMotion(_worldHeader *w, Point3 from, Point3 way, float radius, int kind, Point3 *normal);

// Moves *pos along `way` through the world and slides along what is in its way, eleven pieces at the most; `normal` is that of the last thing it met.
// Returns whether it met anything.
int objectMoveWithWorldCollision(Point3 *pos, Point3 way, float radius, int kind, Point3 *normal)
{
    int met = 0;
    int left = 10;
    float rest = 1.0f;
    Point3 at = *pos;
    Point3 n;
    do {
        Point3 step;
        scaleTo(&step, &way, rest);
        float t = worldClipMotion(world, at, step, radius, kind, &n);
        rest -= t;
        Point3 done = step * t;
        at += done;
        if (rest > 0.001f) {
            float into = 0.001f - dot(n, way);
            if (into > 0.0f) {
                Point3 off = n * into;
                way += off;
            }
            met = 1;
        }
        if (left-- == 0)
            break;
    } while (rest > 0.001f);
    *pos = at;
    if (normal)
        *normal = n;
    return met;
}
