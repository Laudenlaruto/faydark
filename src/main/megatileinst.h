// Megatile world map (unit main/MegatileInst).
#pragma once

// One placed megatile instance (28900 bytes: sizeof makes MGWorldmap::getid's divide a multiply by 0x241B1209).
struct MGInst {
    char pad000[0x70E4];
};

// The map of placed megatiles: a 32x32 window of cell ids and of edge flags (two layers) over the area x0..x1, y0..y1;
// outside it spanTo moves the window.
class MGWorldmap {
public:
    int cell[32][32];                   // 0x0000
    unsigned char edge[2][32][32];      // 0x1000
    int x0;                             // 0x1800
    int x1;                             // 0x1804
    int y0;                             // 0x1808
    int y1;                             // 0x180C
    int dummy;                          // 0x1810: what get returns when the cell can't be had
    unsigned char edgeDummy;            // 0x1814: the same for getEdge
    char pad1815[3];
    MGInst *insts;                      // 0x1818

    int spanTo(int x, int y);
    int *get(int x, int y);
    unsigned char *getEdge(int layer, int x, int y);
    unsigned char getEdgeSafe(int layer, int x, int y) const;
    int getid(MGInst *inst);
};
