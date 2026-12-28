// Vehicle::checkWallCollision (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"
#include "vehicleobject.h"

struct LinePoint {              // line.cpp
    Point3 pos;
    Point3 dir;                 // 0x0C
    Point3 normal;              // 0x18
    char pad24[0x3C - 0x24];
    int index;                  // 0x3C
};
struct Line {
    char *name;
    int count;                  // 0x04
    int closed;                 // 0x08
    char pad0C[0x14 - 0xC];
    LinePoint *points;          // 0x14
};
struct gameLineCollisionPacket {
    Line *line;                 // 0x00
    LinePoint *point;           // 0x04
    Point3 pos;                 // 0x08
    int pad14;
};
int gameLineRayCollision(Point3 *a, Point3 *b, gameLineCollisionPacket *out, int max);

static inline Point3 operator-(const Point3 &a) { return Point3(-a.x, -a.y, -a.z); }

class Vehicle : public VehicleObject {
public:
    char pad4C[0x6E - 0x4C];
    signed char hitTimer;       // 0x6E
    char pad6F[0x1C4 - 0x6F];
    Point3 floorBox[4];         // 0x1C4: the corners of the collision box
    char pad1F4[0x224 - 0x1F4];
    Point3 topBox[4];           // 0x224: the directions of its sides
    char pad254[0x4A4 - 0x254];
    Point3 lastPos;             // 0x4A4
    Point3 getParticleVelocity(Point3 *at);
    int impulse(Point3 *at, Point3 *vel, Point3 *normal, float bounce, int keepBackup, int flat);
    int checkWallCollision();
};

int Vehicle::checkWallCollision()
{
    gameLineCollisionPacket hits[8];
    Point3 vel;
    Point3 at;
    Point3 normal;
    int n = 0;
    Point3 points[50];
    Point3 before;
    int side[50];
    int i;
    int k;

    before = lastPos;
    for (i = 0; i < 4; i++) {
        if (gameLineRayCollision(&floorBox[i], &pos, hits, 8)) {
            vel = getParticleVelocity(&floorBox[i]);
            normal = hits[0].point->normal;
            at = floorBox[i];
            Point3 d = floorBox[i] - pos;
            if (dot(normal, d) < 0.0f && impulse(&at, &normal, &vel, 0.15f, 0, 1))
                goto bounced;
        }
    }
    for (i = 0; i < 4; i++) {
        int next = i != 3 ? i + 1 : 0;
        int count = gameLineRayCollision(&floorBox[next], &floorBox[i], hits, 8);
        for (k = 0; k < count; k++) {
            points[n] = hits[k].point->pos;
            side[n] = i;
            n++;
            if (hits[k].line->closed || hits[k].point->index < hits[k].line->count - 1) {
                LinePoint *p = &hits[k].line->points[(hits[k].point->index + 1) % hits[k].line->count];
                points[n] = p->pos;
                side[n] = i;
                n++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        for (k = 0; k < 4; k++)
            if (distanceToPlane(&floorBox[k], &topBox[k], &points[i]) > 0.0f)
                break;
        if (k == 4) {
            vel = getParticleVelocity(&points[i]);
            normal = -topBox[side[i]];
            at = points[i];
            if (impulse(&at, &normal, &vel, 0.15f, 0, 1))
                goto bounced;
        }
    }
    return 0;

bounced:
    if (hitTimer == 0) {
        hitWall(&before, &normal);
        hitTimer = 60;
    }
    return 1;
}
