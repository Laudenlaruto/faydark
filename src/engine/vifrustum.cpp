// srs/VIFrustum: the view frustum.
#include "vifrustum.h"

#ifdef NONMATCHING
// 51/223, 76 bytes over: the corners and calls are retail's; retail loads a face's four corners before storing
// any of them into v (ours interleaves loads and stores).
// The 6 face planes from the corners: each face's corners go through v, and the plane through three of them.
void VIFrustum::CalcPlanes()
{
    VIVect3 v[4];

    v[0] = vertex[3]; v[1] = vertex[2]; v[2] = vertex[1]; v[3] = vertex[0];
    plane[0](v[2], v[1], v[0]);
    v[0] = vertex[6]; v[1] = vertex[7]; v[2] = vertex[4]; v[3] = vertex[5];
    plane[1](v[2], v[1], v[0]);
    v[0] = vertex[7]; v[1] = vertex[3]; v[2] = vertex[0]; v[3] = vertex[4];
    plane[2](v[2], v[1], v[0]);
    v[0] = vertex[2]; v[1] = vertex[6]; v[2] = vertex[5]; v[3] = vertex[1];
    plane[3](v[2], v[1], v[0]);
    v[0] = vertex[0]; v[1] = vertex[1]; v[2] = vertex[5]; v[3] = vertex[4];
    plane[4](v[2], v[1], v[0]);
    v[0] = vertex[7]; v[1] = vertex[6]; v[2] = vertex[2]; v[3] = vertex[3];
    plane[5](v[2], v[1], v[0]);
}
#endif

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
