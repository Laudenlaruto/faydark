// WaveMaker's constructor for levels (main/Prop), on its own.
#include "gameobject.h"
#include "objectlists.h"
#include "math3d.h"
#include "vec.h"

#ifdef NONMATCHING
// 359 of 369, same size: only the nine stores of a wave's matrix differ, which retail writes from the address of the last one backwards (-0x20(a0) to 0(a0)).
void objectAddToRunList(GameObject *o);
float worldFindHeight(_worldHeader *w, Point3 at, float radius);
int worldCheckForWater(_worldHeader *w, Point3 at, float radius, float *height);
int gameLineGet(char *name);
GameLine *gameLineGetPtr(int line);
extern "C" void *memset(void *, int, unsigned int);
extern int splashInfoBits[];            // one bit for each wavelet: it hits a wall
extern unsigned char range[];           // how many steps of 24 each wavelet runs before it meets the land, 0 when it never does

inline int nearestInt(float v)
{
    if (v >= 0.0f)
        return (int)(v + 0.5f);
    return (int)(v - 0.5f);
}

inline void cross(Point3 *out, const Point3 &a, const Point3 &b)
{
    Point3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    *out = r;
}

// The waves along the line "wave" of the level: for each piece of the line how they are turned, and for a wavelet every 17 units how far it runs until the
// land rises to four under the water, and whether a wall stands there.
WaveMaker::WaveMaker(Point3 at, short h, char **tags) : GameObject(at, 0, tags)
{
    Point3 start, from, step, side;
    Point3 up(0.0f, 0.0f, 1.0f);
    int n = 0;
    Point3 front(0.0f, -1.0f, 0.0f);
    objectAddToRunList(this);
    flags |= 1;
    f764 = gameLineGetPtr(gameLineGet("wave"));
    start = f764->points[0].pos;
    start.z = worldFindHeight(world, start, 32.0f);
    worldCheckForWater(world, start, 32.0f, &f760);
    int i;
    for (i = 0; i < f764->count; i++) {
        cross(&side, f764->points[i].normal, up);
        side *= 1.0f / sqrtf(dot(side, side));
        float *m = (float *)&waves[i];
        m[0] = side.x;
        m[1] = side.y;
        m[2] = side.z;
        m[3] = -f764->points[i].normal.x;
        m[4] = -f764->points[i].normal.y;
        m[5] = -f764->points[i].normal.z;
        m[6] = up.x;
        m[7] = up.y;
        m[8] = up.z;
    }
    int pieces = f764->count - (f764->closed == 0);
    memset(splashInfoBits, 0, 504);
    for (i = 0; i < pieces; i++) {
        GameLinePoint *p = &f764->points[i];
        from = p->pos;
        step = p->dir * 17.0f;
        for (float t = 0.0f; t <= p->length; t += 17.0f) {
            Matrix33 m;
            getWaveletMat(i, t / p->length, &m);
            Point3 way;
            matTransform(&way, &m, &front);
            way *= 24.0f;
            range[n] = 0;
            Point3 q = from;
            do {
                float floor = worldFindHeight(world, q, 8.0f);
                if (f760 - floor < 4.0f) {
                    if (floor - f760 > 12.0f)
                        splashInfoBits[n >> 5] |= 1 << (n & 31);
                    break;
                }
                q += way;
                range[n]++;
            } while (range[n] < 255);
            if (range[n] == 255)
                range[n] = 0;
            n++;
            from += step;
        }
    }
    f75C = nearestInt(n * 0.1f);
    f756 = 0x4A8;
    f758 = 0;
}
#endif
