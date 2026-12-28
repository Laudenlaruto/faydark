// The generator that turns the megatile map into a level (unit main/megatileGenerate, 0x25C8E8...): collects the polysets, water squares and
// collision parts of every megatile and of the edging between them.
#include "light.h"
#include "texture.h"
#include "megatileinst.h"
#include "swap.h"

struct WaterPolysetData {
    int pad00;
    int pad04;
    int count;                  // 0x08
    int pad0C;
    short top[32];              // 0x10
    short bottom[32];           // 0x50
};

// The pieces of edging: for each of 33 shapes the entries of the world it takes, and its collision parts.
struct EdgingGeneral {
    struct List {
        short *list;
        int count;
    };
    short x, y;                 // 0x000: where the pieces were built
    int pad04[2];
    List entries[33];           // 0x00C
    List parts[33];             // 0x114
    int tile;                   // 0x21C: the tile whose map pictures it uses
};

// A cell of the automap.
struct MapTile {
    unsigned char kind : 5;
    unsigned char shape : 3;
    unsigned char turn : 4;
    unsigned char seen : 4;
};

struct MegatileItem {           // 0xCC bytes
    char pad00[0x86];
    short mapTiles;             // 0x86: index of its 6 by 6 map pictures
    char pad88[0xCC - 0x88];
};

struct MegatileRoot {
    char pad000[0x28];
    MegatileItem *items;        // 0x28
    char pad02C[4];
    short theme;                // 0x30
};

extern MGGlobals *mgg;
extern MegatileRoot *mgrg;
extern unsigned int eRandState;
extern int edgeoffsx[32];
extern int edgeoffsy[32];
extern int edgingoffsetsx[32];
extern int edgingoffsetsy[32];
namespace map {
extern MapTile maptiles[216][216];
}

extern "C" void longjmp(int *, int);
void deprerotate(PolysetHeader *ps);
void prerotate(PolysetHeader *ps);
void translate(PolysetHeader *ps, int x, int y, int z);
void fixboundbox(PolysetHeader *ps);
extern "C" int rand();
void rotate(PolysetHeader *ps, int turns, int x, int y);
void doWatertile(WaterPolysetData *src, WaterPolysetData *dst, int rot);

static inline bool isFloor(int cell) { return (cell & 6) == 4; }
static inline bool isEmpty(int cell) { return !(cell & 4); }

#ifdef NONMATCHING
// NONMATCHING: 796 of 801 rows equal, same size: only a0 and a1 are swapped where the count of the parts is read (0x25cfac).
// Puts a big piece (4 by 4 cells) wherever its pattern fits in one of the four turns: 1 = must not be free floor, 2 = must be, 3 = must be empty and
// is taken. There are two versions of the piece, of which one is picked at random.
void doBigUnitPlacement(int (*big)[216], char (*edges)[216], unsigned char (*pattern)[4][4], EdgingGeneral *eg, int setA, int setB, int &nPolysets,
                        PolysetHeader *polysets, int &nWater, WaterPolysetData *water, int &nParts, collisionPart *parts, int xA, int yA, int xB, int yB,
                        _worldHeader *world)
{
    for (int x = 0; x < (mgg->x1 - mgg->x0) * 6 + 20; x++) {
        for (int y = 0; y < (mgg->y1 - mgg->y0) * 6 + 20; y++) {
            for (int rot = 0; rot < 4; rot++) {
                for (int i = 0; i < 4; i++) {
                    for (int j = 0; j < 4; j++) {
                        switch (pattern[rot][j][i]) {
                        case 0:
                            break;
                        case 1:
                            if (isFloor(edges[x + i][y + j]))
                                goto next;
                            break;
                        case 2:
                            if (!isFloor(edges[x + i][y + j]))
                                goto next;
                            break;
                        case 3:
                            if (!isEmpty(edges[x + i][y + j]))
                                goto next;
                            break;
                        }
                    }
                }
                for (int i = 0; i < 4; i++) {
                    for (int j = 0; j < 4; j++) {
                        if (pattern[rot][j][i] == 3)
                            edges[x + i][y + j] |= 0x16;
                    }
                }
                {
                    int first = rand() % 2 != 0;
                    int set = first ? setA : setB;
                    int xo = first ? xA : xB;
                    int yo = first ? yA : yB;
                    for (int i = 0; i < eg->entries[set].count; i++) {
                        if (nPolysets == 0x5000)
                            longjmp(mgg->jmp, 0);
                        polysets[nPolysets] = ((PolysetHeader *)world->entries)[eg->entries[set].list[i]];
                        deprerotate(&polysets[nPolysets]);
                        translate(&polysets[nPolysets], xo * 30, yo * 30, 0);
                        rotate(&polysets[nPolysets], rot, 2, 2);
                        translate(&polysets[nPolysets], (x + mgg->x0 * 6) * 30 - 330, (y + mgg->y0 * 6) * 30 - 330, 0);
                        int col = (polysets[nPolysets].x4 - mgg->x0 * 2880 + 5760) / 480;
                        int row = (polysets[nPolysets].y4 - mgg->y0 * 2880 + 5760) / 480;
                        if (polysets[nPolysets].lightFlags & 0x80) {
                            if (nWater == 0x2000)
                                longjmp(mgg->jmp, 0);
                            doWatertile((WaterPolysetData *)polysets[nPolysets].emitter, &water[nWater], 0);
                            polysets[nPolysets].emitter = (ParticleEmitterData *)nWater;
                            polysets[nPolysets].dirFlags &= ~0x10000;
                            polysets[nPolysets].dirFlags &= ~0x20000;
                            polysets[nPolysets].dirFlags &= ~0x40000;
                            nWater++;
                            if (!(polysets[nPolysets].lightFlags & 8)) {
                                big[col][row] = nPolysets;
                                edges[col][row] |= 8;
                            }
                        }
                        edges[col][row] |= 0x16;
                        prerotate(&polysets[nPolysets]);
                        fixboundbox(&polysets[nPolysets]);
                        ((WorldEntry *)&polysets[nPolysets])->page = ((WorldEntry *)&polysets[nPolysets])->page * 4 + rot;
                        nPolysets++;
                    }
                    for (int i = 0; i < eg->parts[set].count; i++) {
                        int dx = xo * 120;
                        int dy = yo * 120;
                        if (nParts == 0x2000)
                            longjmp(mgg->jmp, 0);
                        parts[nParts] = world->polysets[eg->parts[set].list[i]];
                        parts[nParts].posX += dx;
                        parts[nParts].posY += dy;
                        parts[nParts].minX += dx;
                        parts[nParts].minY += dy;
                        parts[nParts].maxX += dx;
                        parts[nParts].maxY += dy;
                        switch (rot) {
                        case 0:
                            break;
                        case 1:
                            swap(parts[nParts].cosine, parts[nParts].sine);
                            parts[nParts].cosine *= -1;
                            swap(parts[nParts].posX, parts[nParts].posY);
                            swap(parts[nParts].minX, parts[nParts].minY);
                            swap(parts[nParts].maxX, parts[nParts].maxY);
                            parts[nParts].posX = 240 - parts[nParts].posX;
                            parts[nParts].minX = 240 - parts[nParts].minX;
                            parts[nParts].maxX = 240 - parts[nParts].maxX;
                            break;
                        case 2:
                            parts[nParts].cosine *= -1;
                            parts[nParts].sine *= -1;
                            parts[nParts].posX = 240 - parts[nParts].posX;
                            parts[nParts].minX = 240 - parts[nParts].minX;
                            parts[nParts].maxX = 240 - parts[nParts].maxX;
                            parts[nParts].posY = 240 - parts[nParts].posY;
                            parts[nParts].minY = 240 - parts[nParts].minY;
                            parts[nParts].maxY = 240 - parts[nParts].maxY;
                            break;
                        case 3:
                            swap(parts[nParts].cosine, parts[nParts].sine);
                            parts[nParts].sine *= -1;
                            swap(parts[nParts].posX, parts[nParts].posY);
                            swap(parts[nParts].minX, parts[nParts].minY);
                            swap(parts[nParts].maxX, parts[nParts].maxY);
                            parts[nParts].posY = 240 - parts[nParts].posY;
                            parts[nParts].minY = 240 - parts[nParts].minY;
                            parts[nParts].maxY = 240 - parts[nParts].maxY;
                            break;
                        }
                        int mx = (x + mgg->x0 * 6) * 120 - 1320;
                        int my = (y + mgg->y0 * 6) * 120 - 1320;
                        parts[nParts].posX += mx;
                        parts[nParts].posY += my;
                        parts[nParts].minX += mx;
                        parts[nParts].minY += my;
                        parts[nParts].maxX += mx;
                        parts[nParts].maxY += my;
                        if (parts[nParts].minX > parts[nParts].maxX)
                            swap(parts[nParts].minX, parts[nParts].maxX);
                        if (parts[nParts].minY > parts[nParts].maxY)
                            swap(parts[nParts].minY, parts[nParts].maxY);
                        nParts++;
                    }
                }
            next:;
            }
        }
    }
}
#endif

#ifdef NONMATCHING
// NONMATCHING: 687 of 731 rows equal, same size: only the copy of the map picture (0x25dbc0..0x25dca0) is scheduled differently: retail
// has the address of maptiles in a register of its own.
// Puts the edging pieces on every cell that touches a solid one (bit 2 of `edges` without bit 4).
void makeLayer(int (*big)[216], char (*edges)[216], EdgingGeneral *eg, int &nPolysets, PolysetHeader *polysets, int &nWater, WaterPolysetData *water,
               int &nParts, collisionPart *parts, _worldHeader *world)
{
    MapTile (*pictures)[6][6] = (MapTile (*)[6][6])world->f80;
    for (int x = 1; x < (mgg->x1 - mgg->x0) * 6 + 23; x++) {
        for (int y = 1; y < (mgg->y1 - mgg->y0) * 6 + 23; y++) {
            if (edges[x][y] & 4)
                continue;
            if ((edges[x - 1][y + 1] & 0x14) == 4 || (edges[x + 1][y + 1] & 0x14) == 4 || (edges[x + 1][y - 1] & 0x14) == 4 ||
                (edges[x - 1][y - 1] & 0x14) == 4 || (edges[x][y + 1] & 0x14) == 4 || (edges[x + 1][y] & 0x14) == 4 ||
                (edges[x][y - 1] & 0x14) == 4 || (edges[x - 1][y] & 0x14) == 4) {
                int set = 0;
                if (mgrg->theme != 3) {
                    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                    set = ((eRandState >> 16) & 1) * 16;
                }
                for (int i = 0; i < eg->entries[set].count; i++) {
                    if (nPolysets == 0x5000)
                        longjmp(mgg->jmp, 0);
                    polysets[nPolysets] = ((PolysetHeader *)world->entries)[eg->entries[set].list[i]];
                    deprerotate(&polysets[nPolysets]);
                    int dx = (-eg->x * 6 - edgeoffsx[set]) * 30;
                    int dy = (-eg->y * 6 + edgeoffsy[set]) * 30 - 150;
                    translate(&polysets[nPolysets], dx, dy, 0);
                    translate(&polysets[nPolysets], (x + mgg->x0 * 6) * 30 - 360, (y + mgg->y0 * 6) * 30 - 360, 0);
                    int col = (polysets[nPolysets].x4 - mgg->x0 * 2880 + 5760) / 480;
                    int row = (polysets[nPolysets].y4 - mgg->y0 * 2880 + 5760) / 480;
                    if (polysets[nPolysets].lightFlags & 0x80) {
                        if (nWater == 0x2000)
                            longjmp(mgg->jmp, 0);
                        doWatertile((WaterPolysetData *)polysets[nPolysets].emitter, &water[nWater], 0);
                        polysets[nPolysets].emitter = (ParticleEmitterData *)nWater;
                        polysets[nPolysets].dirFlags &= ~0x10000;
                        polysets[nPolysets].dirFlags &= ~0x20000;
                        polysets[nPolysets].dirFlags &= ~0x40000;
                        nWater++;
                        if (!(polysets[nPolysets].lightFlags & 8)) {
                            big[col][row] = nPolysets;
                            edges[col][row] |= 8;
                        }
                    }
                    prerotate(&polysets[nPolysets]);
                    fixboundbox(&polysets[nPolysets]);
                    ((WorldEntry *)&polysets[nPolysets])->page *= 4;
                    nPolysets++;
                    edges[col][row] |= 0x16;
                    MapTile *from = &pictures[mgrg->items[eg->tile].mapTiles][edgingoffsetsy[set]][edgingoffsetsx[set]];
                    MapTile *to = &map::maptiles[row][col];
                    to->kind = from->kind;
                    to->turn = from->turn;
                    to->shape = from->shape;
                }
                for (int i = 0; i < eg->parts[set].count; i++) {
                    if (nParts == 0x2000)
                        longjmp(mgg->jmp, 0);
                    parts[nParts] = world->polysets[eg->parts[set].list[i]];
                    int dx = (-eg->x * 6 - edgeoffsx[set]) * 120;
                    int dy = (-eg->y * 6 + edgeoffsy[set]) * 120 - 600;
                    parts[nParts].posX += dx;
                    parts[nParts].posY += dy;
                    parts[nParts].minX += dx;
                    parts[nParts].minY += dy;
                    parts[nParts].maxX += dx;
                    parts[nParts].maxY += dy;
                    int mx = (x + mgg->x0 * 6) * 120 - 1440;
                    int my = (y + mgg->y0 * 6) * 120 - 1440;
                    parts[nParts].posX += mx;
                    parts[nParts].posY += my;
                    parts[nParts].minX += mx;
                    parts[nParts].minY += my;
                    parts[nParts].maxX += mx;
                    parts[nParts].maxY += my;
                    nParts++;
                }
            }
        }
    }
    for (int x = 0; x < (mgg->x1 - mgg->x0) * 6 + 24; x++) {
        for (int y = 0; y < (mgg->y1 - mgg->y0) * 6 + 24; y++) {
            if (edges[x][y] & 0x10)
                edges[x][y] &= ~0x12;
        }
    }
}
#endif
