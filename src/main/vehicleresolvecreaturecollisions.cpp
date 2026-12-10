// Vehicle::resolveCreatureCollisions (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft: moves the body spheres, finds the creatures they overlap, pushes them out and hurts the ones in the way;
// control flow follows retail, the register allocation has not been worked on.
#ifdef NONMATCHING
#include "math3d.h"

extern "C" float sqrtf(float);
extern "C" float atan2f(float, float);
int iatan2(float y, float x);
class GameObject;
struct ListHead;
void listDestroy(ListHead *head);
void *listOnewayLink(ListHead *a, ListHead *b, void *obj);
void objectUpdateInGrid(GameObject *o);
int objectMoveWithWorldCollision(Point3 *pos, Point3 delta, float radius, int mode, Point3 *hit);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
extern int objectIgnoreFlags;
extern int frameNm;
extern const float D_00482220;
extern const float D_00482224;

struct HurtThunk {
    short adj;                  // 0x00: this adjustment
    short pad02;
    void (*fn)(void *self, float amount); // 0x04
};

struct HurtVtable {
    char pad00[0x10];
    HurtThunk hurt;             // 0x10
};

struct Victim {
    char pad00[0x0C];
    unsigned flags;             // 0x0C
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
    char pad20[0x28 - 0x20];
    unsigned char hp;           // 0x28
    char pad29[0x48 - 0x29];
    HurtVtable *vt;             // 0x48
    char pad4C[0x2EC - 0x4C];
    short heading;              // 0x2EC
    short pad2EE;
    char pad2F0[0x2F4 - 0x2F0];
    float push;                 // 0x2F4
    char pad2F8[0x530 - 0x2F8];
    int f530;                   // 0x530
};

struct Sphere {
    char pad00[0x10];
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
    char pad20[0x50 - 0x20];
    float offset;               // 0x50
};

struct Node {
    Node *next;                 // 0x00
    char pad04[0x0C - 0x04];
    Victim *obj;                // 0x0C
};

class Vehicle {
public:
    char pad000[0x8];
    char pad008[0x10 - 0x8];
    Point3 pos;                 // 0x10
    char pad01C[0x468 - 0x1C];
    Point3 fwd;                 // 0x468
    char pad474[0x838 - 0x474];
    Sphere *spheres[4];         // 0x838
    char pad848[0x858 - 0x848];
    Node *hitList;              // 0x858
    int sphereCount;            // 0x85C
    Point3 getParticleVelocity(Point3 *at);
    void resolveCreatureCollisions();
};

// Keeps the body spheres on the body, then pushes every creature that overlaps one of them out of the way and hurts the ones the
// vehicle runs into at speed.
void Vehicle::resolveCreatureCollisions()
{
    GameObject *found[64];
    Point3 lo;
    Point3 hi;
    Point3 d;
    Point3 dir;
    Point3 vel;
    Point3 vdir;
    Point3 move;
    for (int i = 0; i < sphereCount; i++) {
        Sphere *s = spheres[i];
        if (s) {
            s->pos.x = pos.x + fwd.x * s->offset;
            s->pos.y = pos.y + fwd.y * s->offset;
            s->pos.z = pos.z + fwd.z * s->offset;
            objectUpdateInGrid((GameObject *)s);
        }
    }
    int saved = objectIgnoreFlags;
    objectIgnoreFlags = 1;
    for (int i = 0; i < sphereCount; i++) {
        Sphere *s = spheres[i];
        if (!s)
            continue;
        lo.x = s->pos.x - s->radius;
        lo.y = s->pos.y - s->radius;
        lo.z = s->pos.z - s->radius;
        hi.x = s->pos.x + s->radius;
        hi.y = s->pos.y + s->radius;
        hi.z = s->pos.z + s->radius;
        objectFindInBox(lo, hi, found, 64);
        for (GameObject **g = found; *g; g++) {
            Victim *v = (Victim *)*g;
            if ((v->flags & 0x40) && v->f530)
                continue;
            if (v == (Victim *)s)
                continue;
            int k;
            for (k = 0; k < sphereCount; k++)
                if ((Sphere *)v == spheres[k])
                    break;
            if (k != sphereCount)
                continue;
            d.x = v->pos.x - s->pos.x;
            d.y = v->pos.y - s->pos.y;
            float dist = sqrtf(d.x * d.x + d.y * d.y);
            if (!(dist + D_00482220 < s->radius + v->radius))
                continue;
            Node *n = hitList;
            while (n && n->obj != (Victim *)*g)
                n = n->next;
            if (n)
                continue;
            listOnewayLink((ListHead *)&hitList, (ListHead *)&hitList, *g);
            if (v->flags & 0x200)
                continue;
            if (!(D_00482220 < __builtin_fabsf(dist)))
                continue;
            float k2 = (v->radius + s->radius - dist) / dist;
            move.x = d.x * k2;
            move.y = d.y * k2;
            move.z = 0.0f;
            objectMoveWithWorldCollision(&v->pos, move, s->radius, 1, 0);
            objectUpdateInGrid(*g);
        }
    }
    objectIgnoreFlags = saved;
    for (Node *n = hitList; n; n = n->next) {
        Victim *v = n->obj;
        d.x = v->pos.x - pos.x;
        d.y = v->pos.y - pos.y;
        d.z = 0.0f;
        float inv = 1.0f / sqrtf(d.x * d.x + d.y * d.y);
        d.x *= inv;
        d.y *= inv;
        d.z *= inv;
        vel = getParticleVelocity(&v->pos);
        vel.z = 0.0f;
        float speed = sqrtf(vel.x * vel.x + vel.y * vel.y);
        float is = 1.0f / speed;
        vel.x *= is;
        vel.y *= is;
        vel.z *= is;
        float dot = d.x * vel.x + d.y * vel.y + d.z * vel.z;
        if (!(0.0f < dot))
            continue;
        speed *= dot;
        if (!(4.0f < speed))
            continue;
        if (v->flags & 0x20) {
            v->push = (speed - 4.0f) * D_00482224 / (float)v->hp;
            v->heading = iatan2(d.y, d.x);
        }
        if (v->flags & 0x40)
            continue;
        if (frameNm & 7)
            continue;
        HurtThunk *t = &v->vt->hurt;
        t->fn((char *)v + t->adj, (float)(int)((speed - 4.0f) * 256.0f) / (float)v->hp);
    }
    listDestroy((ListHead *)&hitList);
}
#endif
