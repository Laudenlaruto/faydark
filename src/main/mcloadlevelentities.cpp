// MC_LoadLevelEntities (unit main/convertPointersToIndicies): loads a level's lump and, when the RAM slot has saved data for it,
// restores the saved entities, floor info and map over the lump's defaults.
struct LoadRec {
    char name[0x14];
    int size;
};

struct WorldInfo {
    char pad00[0x70];
    int tiled;
};

struct map {
    static void readMap(unsigned char *p);
};

struct LumpHeader;
struct LumpEntry {
    int a;
    char *data;
    int size;
};

extern LoadRec D_00839850[];
extern char D_00839AD8[];
extern char loadBuffer[];
extern char D_00485AB8[];
extern char D_00474C98[];
extern char D_00474CA8[];
extern char D_00474CB8[];
extern char D_00485AC0[];
extern signed char keepPlayerPositions;
extern signed char gotPlayerStartThisLevel;
extern signed char mcDisableStartupScript;
extern WorldInfo *world;

extern "C" int strcmp(const char *a, const char *b);
extern "C" int sprintf(char *dst, const char *fmt, ...);
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);
LumpHeader *lumpLoad(char *name);
LumpEntry *lumpFind(void *lump, char *name);
void scriptSetScript(void *script);
int scriptStart(char *name);
void objectPutSaveData(char *buf, int filter);
int floorPutSaveInfo(char *buf);
void megatileEntitize(char *buf, int filter);

#ifdef NONMATCHING
// NONMATCHING: 74/162 aligned (0x240 vs 0x288). Retail keeps the record index/offset sum in s2/s4 and re-derives the slot via
// (idx*3)<<3 after the strcmp loop (bnez falls through to the "found" index, not a flag); the save-data block copies the two
// size words with lwl/lwr through stack temporaries (0x50/0x54) and re-adds them for each memcpy. Not reproduced here.
void MC_LoadLevelEntities(char *level, char *name)
{
    char path[0x50];
    int total = 0;
    int i = 0;
    LoadRec *r = D_00839850;
    int found = 0;
    int hit;
    void *lump;
    int idx;

    for (; i < 0x1A && r->name[0] != 0; i++, r++) {
        if (strcmp(r->name, name) == 0) {
            found = 1;
            break;
        }
        total += r->size;
    }
    idx = found ? i : i;
    hit = D_00839850[idx].name[0] != 0;
    sprintf(path, D_00485AB8, level);
    lump = lumpLoad(path);
    if (lump != 0 && lumpFind(lump, D_00474C98) != 0 && lumpFind(lump, D_00474C98)->size != 0)
        scriptSetScript(lumpFind(lump, D_00474C98)->data);
    else
        scriptSetScript(0);
    if (keepPlayerPositions) {
        keepPlayerPositions = 0;
        gotPlayerStartThisLevel = 3;
    } else {
        gotPlayerStartThisLevel = 0;
    }
    if (!mcDisableStartupScript)
        scriptStart(D_00474CA8);
    if (hit) {
        int sz0, sz1;
        char *src = D_00839AD8;
        sz0 = *(int *)(src + total);
        memcpy(loadBuffer, src + total + 8, sz0);
        sz1 = *(int *)(src + total + sz0 + 8);
        memcpy(loadBuffer + sz0, src + total + sz0 + 0x10, sz1);
        map::readMap((unsigned char *)(src + total + sz0 + sz1 + 0x10));
        objectPutSaveData(loadBuffer, 0);
        floorPutSaveInfo(loadBuffer + sz0);
    }
    if (lump) {
        if (world->tiled)
            megatileEntitize(lumpFind(lump, D_00474CB8)->data, hit);
        else
            objectPutSaveData(lumpFind(lump, D_00474CB8)->data, hit);
    }
    if (!mcDisableStartupScript)
        scriptStart(D_00485AC0);
}
#endif
