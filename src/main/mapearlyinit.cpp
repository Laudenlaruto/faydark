// map::earlyInit (main/map), on its own.
#include "map.h"
#include "world.h"

namespace map {
// Two bytes a tile, 216 tiles a row: the second byte's high nibble is how much of the tile has been seen.
struct Tile {
    unsigned char kind, seen;
};
extern Tile maptiles[216][216];
}

extern "C" void *memcpy(void *, const void *, unsigned int);

// The map as it lies in the level: where it is, how large, and its tiles row by row.
struct MapHeader {
    short x, y;
    short width, height;
    map::Tile tiles[1];
};

// Takes the map of a level, if it has one.
void map::earlyInit(_worldHeader *world)
{
    if (*(int *)((char *)world + 0x6C) == 0) {
        mapwidth = 0;
        mapheight = 0;
        return;
    }
    MapHeader *h = *(MapHeader **)((char *)world + 0x80);
    if (!h) {
        mapwidth = 0;
        mapheight = 0;
        return;
    }
    if (*(int *)((char *)world + 0x70))
        return;
    mapOffset[0] = h->x;
    mapOffset[1] = h->y;
    mapwidth = h->width;
    mapheight = h->height;
    Tile *from = h->tiles;
    for (int i = 0; i < mapheight; i++) {
        memcpy(maptiles[i], from, h->width * 2);
        from += h->width;
    }
    for (int i = 0; i < mapheight; i++) {
        for (int j = 0; j < mapwidth; j++) {
        }
    }
}
