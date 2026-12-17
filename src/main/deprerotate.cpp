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

// A 32 by 32 bit square of water cells kept as two 32-row halves of 16 bits.
struct WaterPolysetData {
    int pad00;
    int pad04;
    int count;                  // 0x08
    int pad0C;
    short top[32];              // 0x10: bit 15 - x of row y is the cell (x, y)
    short bottom[32];           // 0x50
};

// Turns the water squares of src into dst, rotated a quarter turn per step of rot (0 copies, 1 to 3 rotate), through two
// 32 by 32 byte grids.
void doWatertile(WaterPolysetData *src, WaterPolysetData *dst, int rot)
{
    char in[32][32];
    char out[32][32];
    dst->count = 0;
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 16; x++) {
            in[x][y] = (src->top[y] >> (15 - x)) & 1;
            in[x + 16][y] = (src->bottom[y] >> (15 - x)) & 1;
        }
        dst->top[y] = 0;
        dst->bottom[y] = 0;
    }
    switch (rot) {
    case 0:
        for (int j = 0; j < 32; j++)
            for (int k = 0; k < 32; k++)
                out[j][k] = in[j][k];
        break;
    case 1:
        for (int j = 0; j < 32; j++)
            for (int k = 0; k < 32; k++)
                out[31 - k][j] = in[j][k];
        break;
    case 2:
        for (int j = 0; j < 32; j++)
            for (int k = 0; k < 32; k++)
                out[31 - j][31 - k] = in[j][k];
        break;
    case 3:
        for (int j = 0; j < 32; j++)
            for (int k = 0; k < 32; k++)
                out[k][31 - j] = in[j][k];
        break;
    }
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 16; x++) {
            if (out[x][y])
                dst->top[y] |= 1 << (15 - x);
            if (out[x + 16][y])
                dst->bottom[y] |= 1 << (15 - x);
        }
    }
}

#ifdef NONMATCHING
struct DirBits {
    unsigned low : 16;
    unsigned negx : 1;
    unsigned negz : 1;
    unsigned swapxy : 1;
    unsigned rest : 13;
};

// 110/253 aligned, size 0x3d8 vs 0x3f4: retail frame is 64 bytes (ours 80, from the DirBits copy) and it enters the switch through
// case 1 first; the bit twiddling matches the shape of retail but not its register use.
// Turns the polyset a quarter turn per step of rot (1 to 3) inside a tile of cx by cy cells: its position and bounding box
// are swapped and mirrored, and its light direction (dirFlags bits, or yaw and pitch) follows.
void rotate(PolysetHeader *ps, int rot, int cx, int cy)
{
    switch (rot) {
    case 1: {
        swap(ps->x4, ps->y4);
        swap(ps->box.min.x, ps->box.min.y);
        swap(ps->box.max.x, ps->box.max.y);
        int v = cy * 15;
        float f = v * 8;
        ps->x4 = (v << 5) - ps->x4;
        ps->box.min.x = f - ps->box.min.x;
        ps->box.max.x = f - ps->box.max.x;
        break;
    }
    case 2: {
        float fx = cx * 0x78;
        float fy = cy * 0x78;
        ps->x4 = cx * 0x1E0 - ps->x4;
        ps->y4 = cy * 0x1E0 - ps->y4;
        ps->box.max.x = fx - ps->box.max.x;
        ps->box.min.x = fx - ps->box.min.x;
        ps->box.max.y = fy - ps->box.max.y;
        ps->box.min.y = fy - ps->box.min.y;
        break;
    }
    case 3: {
        swap(ps->x4, ps->y4);
        swap(ps->box.min.x, ps->box.min.y);
        swap(ps->box.max.x, ps->box.max.y);
        int v = cx * 15;
        float f = v * 8;
        ps->y4 = (v << 5) - ps->y4;
        ps->box.min.y = f - ps->box.min.y;
        ps->box.max.y = f - ps->box.max.y;
        break;
    }
    }
    if (ps->lightFlags & 1) {
        DirBits d = *(DirBits *)&ps->dirFlags;
        int odd = d.swapxy + d.negx + d.negz;
        switch (rot) {
        case 1:
        case 3: {
            d.swapxy = !d.swapxy;
            int t = d.negx;
            d.negx = d.negz;
            d.negz = t;
            *(DirBits *)&ps->dirFlags = d;
            if ((rot == 1) ? !(odd & 1) : (odd & 1))
                d.negz = !d.negz;
            else
                d.negx = !d.negx;
            *(DirBits *)&ps->dirFlags = d;
            break;
        }
        case 2:
            d.negx = !d.negx;
            d.negz = !d.negz;
            *(DirBits *)&ps->dirFlags = d;
            break;
        }
    } else {
        switch (rot) {
        case 1:
            swap(ps->yaw, ps->pitch);
            ps->yaw = -ps->yaw;
            break;
        case 2:
            ps->yaw = -ps->yaw;
            ps->pitch = -ps->pitch;
            break;
        case 3:
            swap(ps->yaw, ps->pitch);
            ps->pitch = -ps->pitch;
            break;
        }
    }
}
#endif
