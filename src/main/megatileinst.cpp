// Unit main/MegatileInst.
#include "megatileinst.h"

struct MegatileInstBank {
    int unk0;
    void *unk4;
    int unk8;
};

struct MegatileInst {
    int rot;  // 0x00
    int tile; // 0x04
};

void megatileInstInit(MegatileInst *inst, void *base)
{
    inst->tile = inst->tile + (int)base;
    inst->rot = inst->rot + (int)base;
}

void megatileBankInit(MegatileInstBank *bank, void *base)
{
    int count;
    void *entries;
    int offset = (int)base;
    int start = bank->unk0;
    count = bank->unk8;
    entries = ((char *)bank->unk4) + offset;
    bank->unk0 = start + offset;
    bank->unk4 = entries;
    if (count > 0) {
        int *e = (int *)entries;
        do {
            count -= 1;
            e[1] = e[1] + offset;
            e[0] = e[0] + offset;
            e = (int *)((char *)e + 0xC);
        } while (count != 0);
    }
}

// The index of instance `inst` in the map's instance array.
int MGWorldmap::getid(MGInst *inst) { return inst - insts; }

// The cell id slot of (x, y), moving the window until it covers the position.
int *MGWorldmap::get(int x, int y)
{
retry:
    if (x >= x0 && x < x1 && y >= y0 && y < y1)
        return &cell[(x + 64) % 32][(y + 64) % 32];
    if (spanTo(x, y))
        return &dummy;
    goto retry;
}

// The edge flag slot of (x, y) in `layer`, moving the window until it covers the position.
unsigned char *MGWorldmap::getEdge(int layer, int x, int y)
{
retry:
    if (x >= x0 && x < x1 && y >= y0 && y < y1)
        return &edge[layer][(x + 64) % 32][(y + 64) % 32];
    if (spanTo(x, y))
        return &edgeDummy;
    goto retry;
}

// The edge flag of (x, y) in `layer`, 0 outside the window.
unsigned char MGWorldmap::getEdgeSafe(int layer, int x, int y) const
{
    if (x >= x0 && x < x1 && y >= y0 && y < y1)
        return edge[layer][(x + 64) % 32][(y + 64) % 32];
    return 0;
}
