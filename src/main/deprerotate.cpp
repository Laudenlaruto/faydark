// Unit main/deprerotate.
#include "light.h"
#include "swap.h"

extern "C" double floor(double);

// Undoes prerotate: flips and swaps the polyset's position back as dirFlags says, or rotates it back by yaw/pitch
// (the cosine and sine, scaled by 32767) when it is not directional.
void deprerotate(PolysetHeader *ps)
{
    if (ps->lightFlags & 2)
        return;
    if (ps->lightFlags & 1) {
        int flags = ps->dirFlags;
        if (flags & 0x10000)
            ps->x4 = -ps->x4;
        if (flags & 0x20000)
            ps->y4 = -ps->y4;
        if (flags & 0x40000) {
            int y = ps->y4;
            int x = ps->x4;
            ps->y4 = x;
            ps->x4 = y;
        }
    } else {
        float x = ps->x4;
        float y = ps->y4;
        float c = ps->yaw * 3.051850945e-05f;
        float s = ps->pitch * 3.051850945e-05f;
        float nx = x * c - y * s;
        float ny = x * s + y * c;
        ps->x4 = (int)floor(nx + 0.5f);
        ps->y4 = (int)floor(ny + 0.5f);
    }
}

// Applies the polyset's rotation to its position: flips and swaps it as dirFlags says, or rotates it by yaw/pitch
// (the cosine and sine, scaled by 32767) when it is not directional.
void prerotate(PolysetHeader *ps)
{
    if (ps->lightFlags & 2)
        return;
    if (ps->lightFlags & 1) {
        int flags = ps->dirFlags;
        if (flags & 0x40000) {
            int y = ps->y4;
            int x = ps->x4;
            ps->x4 = y;
            ps->y4 = x;
        }
        if (flags & 0x10000)
            ps->x4 = -ps->x4;
        if (flags & 0x20000)
            ps->y4 = -ps->y4;
    } else {
        int ix = ps->x4;
        float x = ix;
        float y = ps->y4;
        float c = ps->yaw * 3.051850945e-05f;
        float s = ps->pitch * 3.051850945e-05f;
        float nx = x * c + y * s;
        float ny = -ix * s + y * c;
        ps->x4 = (int)floor(nx + 0.5f);
        ps->y4 = (int)floor(ny + 0.5f);
    }
}

// Moves the polyset by (x, y, z) quarter units: its position by 16 times that and its bounding box by 4 times.
void translate(PolysetHeader *ps, int x, int y, int z)
{
    float dx = x * 4;
    float dy = y * 4;
    float dz = z * 4;
    ps->x4 += x * 16;
    ps->y4 += y * 16;
    ps->z4 += z * 16;
    ps->box.min.x += dx;
    ps->box.min.y += dy;
    ps->box.min.z += dz;
    ps->box.max.x += dx;
    ps->box.max.y += dy;
    ps->box.max.z += dz;
}

// Puts the corners of the polyset's bounding box in order again (min below max on x and y) after a rotation.
void fixboundbox(PolysetHeader *ps)
{
    if (ps->box.min.x > ps->box.max.x)
        swap(ps->box.min.x, ps->box.max.x);
    if (ps->box.min.y > ps->box.max.y)
        swap(ps->box.min.y, ps->box.max.y);
}
