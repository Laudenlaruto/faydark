// srs/VIFrustum: the view frustum.
#include "vifrustum.h"

// The 6 face planes from the corners: each face's corners go through v, and the plane through three of them. The corners
// are copied component by component (`Set(vertex[k].x, ...)`): copying through `operator=` takes the address of each
// vertex, and GCC then keeps 8 of them in callee-saved registers where retail reads off `this` directly.
int VIFrustum::CalcPlanes()
{
    VIVect3 v[4];

#define SETV(i, k) v[i].Set(vertex[k].x, vertex[k].y, vertex[k].z)
    SETV(0, 3); SETV(1, 2); SETV(2, 1); SETV(3, 0);
    plane[0](v[2], v[1], v[0]);
    SETV(0, 6); SETV(1, 7); SETV(2, 4); SETV(3, 5);
    plane[1](v[2], v[1], v[0]);
    SETV(0, 7); SETV(1, 3); SETV(2, 0); SETV(3, 4);
    plane[2](v[2], v[1], v[0]);
    SETV(0, 2); SETV(1, 6); SETV(2, 5); SETV(3, 1);
    plane[3](v[2], v[1], v[0]);
    SETV(0, 0); SETV(1, 1); SETV(2, 5); SETV(3, 4);
    plane[4](v[2], v[1], v[0]);
    SETV(0, 7); SETV(1, 6); SETV(2, 2); SETV(3, 3);
    plane[5](v[2], v[1], v[0]);
#undef SETV
    return 0;
}

#ifdef NONMATCHING
// 38/63, 20 bytes over: the corners (VIBBox::Transform) and the plane tests are retail's; retail walks the
// planes and corners with pointers and leaves the inner loop differently.
// The box, moved by m, wholly in front of one of the planes (1): it can be culled.
int VIFrustum::Cull(const VIBBox &b, const VIMatrix44 &m) const
{
    VIVect3 c[8];
    b.Transform(m, c);
    const VIPlane *pl = plane;
    for (int i = 0; i < 6; i++, pl++) {
        int j;
        for (j = 0; j < 8; j++)
            if (c[j].x * pl->n.x + c[j].y * pl->n.y + c[j].z * pl->n.z + pl->d < 0.0f)
                break;
        if (j == 8)
            return 1;
    }
    return 0;
}
#endif

int VIFrustum::Init()
{
    return 0;
}

// A sphere of radius r at p wholly outside one of the planes (1): it can be culled.
int VIFrustum::Cull(const VIVect3 &p, float r) const
{
    const VIPlane *pl = plane;
    for (int i = 0; i < 6; i++, pl++)
        if (r < p.x * pl->n.x + p.y * pl->n.y + p.z * pl->n.z + pl->d)
            return 1;
    return 0;
}

int VIFrustum::Cull(const VISphere &s) const
{
    const VIPlane *pl = plane;
    for (int i = 0; i < 6; i++, pl++)
        if (s.r < s.c.x * pl->n.x + s.c.y * pl->n.y + s.c.z * pl->n.z + pl->d)
            return 1;
    return 0;
}

const VIPlane &VIFrustum::Plane(int i) const
{
    return plane[i];
}

void VIFrustum::SetPlane(int i, const VIPlane &p)
{
    plane[i] = p;
}

const VIVect3 &VIFrustum::Vertex(int i) const
{
    return vertex[i];
}

void VIFrustum::SetVertex(int i, const VIVect3 &v)
{
    vertex[i] = v;
}
