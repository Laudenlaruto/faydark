// Vehicle::checkWallCollision (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"

struct V3 {
    float x, y, z;
};
struct WallHit {
    V3 pos;                     // 0x0: where the line hit the wall
    char pad0C[0x18 - 0xC];
    V3 normal;                 // 0x18
    char pad24[0x3C - 0x24];
    int index;                  // 0x3C: the edge of the wall that was hit
};
struct WallVert {
    V3 pos;
    char pad[0x40 - 0xC];
};
struct WallPoly {
    char pad00[4];
    int count;                  // 0x4
    int closed;                 // 0x8: zero for an open edge list
    char pad0C[0x14 - 0xC];
    WallVert *verts;            // 0x14
};
struct WallPacket {
    WallPoly *poly;             // 0x0
    WallHit *hit;               // 0x4
    int pad[4];
};
struct VCall {
    short adj;
    short pad;
    void (*fn)(void *self, V3 *a, V3 *b);
};

extern float D_004821C0;
extern float D_004821C4;
int gameLineRayCollision(Point3 *a, Point3 *b, WallPacket *out, int max);

class Vehicle {
public:
    char pad000[0x10];
    V3 pos;                     // 0x10
    char pad01C[0x48 - 0x1C];
    char *vt;                   // 0x48
    char pad4C[0x6E - 0x4C];
    signed char hitTimer;       // 0x6E
    char pad6F[0x1C4 - 0x6F];
    V3 floorBox[4];             // 0x1C4: the corners of the collision box
    char pad1F4[0x224 - 0x1F4];
    V3 topBox[4];               // 0x224
    char pad254[0x4A4 - 0x254];
    V3 lastPos;                 // 0x4A4
    V3 getParticleVelocity(Point3 *at);
    int impulse(Point3 *at, Point3 *normal, Point3 *vel, float restitution, int a, int b);
    int checkWallCollision();
};

#ifdef NONMATCHING
// NONMATCHING draft, 96/303 aligned (0x4bc vs 0x4d4): retail starts with an empty 25-step loop padded with five nops (not reproducible)
// and keeps different values in the saved registers; the packet and wall structs are unit-private.
// Moves the corners of the collision box against the walls: the corners that went through a wall bounce off it, then the points where
// the box edges cross a wall are checked against the box. Returns 1 on a bounce (and rings the hit callback), else 0.
int Vehicle::checkWallCollision()
{
    WallPacket pk[8];
    V3 vel, hit, norm, saved;
    V3 pts[8];
    int idx[8];
    int n = 0;
    int i, k, m, c;

    for (i = 0; i < 25; i++)
        ;
    saved = lastPos;
    for (i = 0; i < 4; i++) {
        if (gameLineRayCollision((Point3 *)&floorBox[i], (Point3 *)&pos, pk, 8)) {
            V3 v = getParticleVelocity((Point3 *)&floorBox[i]);
            vel = v;
            norm = pk[0].hit->normal;
            hit = floorBox[i];
            V3 d;
            d.x = floorBox[i].x - pos.x;
            d.y = floorBox[i].y - pos.y;
            d.z = floorBox[i].z - pos.z;
            if (norm.x * d.x + norm.y * d.y + norm.z * d.z < 0.0f) {
                if (impulse((Point3 *)&hit, (Point3 *)&norm, (Point3 *)&vel, D_004821C0, 0, 1))
                    goto bounced;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        int j = (i != 3) ? i + 1 : 0;
        int cnt = gameLineRayCollision((Point3 *)&floorBox[j], (Point3 *)&floorBox[i], pk, 8);
        for (k = 0; k < cnt; k++) {
            WallPoly *p = pk[k].poly;
            pts[n] = pk[k].hit->pos;
            idx[n] = i;
            n++;
            if (p->closed != 0 || pk[k].hit->index < p->count - 1) {
                pts[n] = p->verts[(pk[k].hit->index + 1) % p->count].pos;
                idx[n] = i;
                n++;
            }
        }
    }
    for (m = 0; m < n; m++) {
        for (c = 0; c < 4; c++) {
            if (distanceToPlane((Point3 *)&floorBox[c], (Point3 *)&topBox[c], (Point3 *)&pts[m]) > 0.0f)
                break;
        }
        if (c == 4) {
            V3 v = getParticleVelocity((Point3 *)&pts[m]);
            V3 nn;
            vel = v;
            nn.x = -topBox[idx[m]].x;
            nn.y = -topBox[idx[m]].y;
            nn.z = -topBox[idx[m]].z;
            norm = nn;
            hit = pts[m];
            if (impulse((Point3 *)&hit, (Point3 *)&norm, (Point3 *)&vel, D_004821C4, 0, 1))
                goto bounced;
        }
    }
    return 0;
bounced:
    if (hitTimer == 0) {
        VCall *e = (VCall *)(vt + 0xD0);
        e->fn((char *)this + e->adj, &saved, &norm);
        hitTimer = 0x3C;
    }
    return 1;
}
#endif
