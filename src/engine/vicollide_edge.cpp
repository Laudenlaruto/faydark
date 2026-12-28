// VICollide: a moving sphere against the edge between two points: a line against a cylinder, then the end point. The classes are partial.
#define VIVECT3_CROSS
#include "vimath.h"

class VICollSphere {
public:
    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    VIVect3 delta;              // 0x18
    VIVect3 direction;          // 0x24
    float length;               // 0x30
    float inverseLength;        // 0x34
    int unknown38[3];
    float time;                 // 0x44: when it hits, 0 to 1
    int unknown48;
    VIVect3 normal;             // 0x4C
    float radius;               // 0x58
    float inverseRadius;        // 0x5C
};

class VICollide {
public:
    int Collide(VICollSphere &sphere, VIVect3 &a, VIVect3 &b);
    int Collide(VICollSphere &sphere, VIVect3 &point);
};

#ifdef NONMATCHING
// Same size and the same instructions but for a few places in the schedule; the registers of the zero and of the distance (f21, f22)
// and of the plane and of the direction (s3, s4) are swapped.
int VICollide::Collide(VICollSphere &sphere, VIVect3 &a, VIVect3 &b)
{
    VIVect3 axis, at, moment;
    VIPlane plane;
    int hit = 0;
    int inside = 0;

    axis.Set(b.x - a.x, b.y - a.y, b.z - a.z);
    plane.n.Cross(sphere.direction, axis);
    float square = plane.n.Dot(plane.n);
    if (square > 0.0f) {
        float inverse = 1.0f / sqrtf(square);
        plane.n *= inverse;
        plane.d = -plane.n.Dot(a);
        float distance = sphere.start.Dot(plane.n) + plane.d;
        if (distance > -sphere.radius && distance < sphere.radius) {
            at = sphere.start;
            at -= a;
            moment.Cross(at, axis);
            float t = -moment.Dot(plane.n) * inverse;
            if (t > 0.0f) {
                if (axis.Normalize()) {
                    at.Cross(plane.n, axis);
                    t += sqrtf(sphere.radius * sphere.radius - distance * distance) / sphere.direction.Dot(at);
                    if (t < 0.0f) {
                        inside = 1;
                        t = 0.0f;
                    }
                    t *= sphere.inverseLength;
                    if (t < sphere.time) {
                        at = sphere.delta;
                        at *= t;
                        at += sphere.start;
                        float along = axis.Dot(at);
                        if (along - a.Dot(axis) > 0.0f && along - b.Dot(axis) < 0.0f) {
                            VIVect3 &normal = sphere.normal;
                            normal = at;
                            normal -= a;
                            float off = normal.Dot(axis);
                            normal.x -= axis.x * off;
                            normal.y -= axis.y * off;
                            normal.z -= axis.z * off;
                            if (!inside)
                                normal *= sphere.inverseRadius;
                            else
                                normal.Normalize();
                            sphere.time = t;
                            hit = 1;
                        }
                    }
                }
            }
            if (Collide(sphere, a))
                hit = 1;
        }
    } else {
        hit = Collide(sphere, a) != 0;
    }
    return hit;
}
#endif
