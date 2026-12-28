// MC_LoadLevelEntities (unit main/convertPointersToIndicies): loads a level's lump and, when the RAM slot has saved data for it,
// restores the saved entities, floor info and map over the lump's defaults.
struct PackRec {
    char name[0x14];
    int size;
};
struct SaveTail {               // the end of a save: which levels it holds, then their data
    PackRec rec[26];
    char data[4];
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

extern char ramSlot[];
extern char D_00839AD8[];
extern char loadBuffer[];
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

void MC_LoadLevelEntities(char *level, char *name)
{
    char path[0x50];
    int size[2];
    SaveTail *t = (SaveTail *)&ramSlot[0x1B610];
    int total = 0;
    int i;
    for (i = 0; i < 26 && t->rec[i].name[0] && strcmp(t->rec[i].name, name) != 0; i++)
        total += t->rec[i].size;
    int saved = t->rec[i].name[0] != 0;
    sprintf(path, "%s.lmp", level);
    LumpHeader *lump = lumpLoad(path);
    if (lump && lumpFind(lump, "script.scr") && lumpFind(lump, "script.scr")->size)
        scriptSetScript(lumpFind(lump, "script.scr")->data);
    else
        scriptSetScript(0);
    if (keepPlayerPositions) {
        keepPlayerPositions = 0;
        gotPlayerStartThisLevel = 3;
    } else {
        gotPlayerStartThisLevel = 0;
    }
    if (!mcDisableStartupScript)
        scriptStart("preStart");
    if (saved) {
        memcpy(&size[0], &D_00839AD8[total], 4);
        memcpy(loadBuffer, &D_00839AD8[total + 8], size[0]);
        memcpy(&size[1], &D_00839AD8[total + size[0] + 8], 4);
        memcpy(loadBuffer + size[0], &D_00839AD8[total + size[0] + 16], size[1]);
        map::readMap((unsigned char *)&D_00839AD8[total + (size[0] + size[1]) + 16]);
        objectPutSaveData(loadBuffer, 0);
        floorPutSaveInfo(loadBuffer + size[0]);
    }
    if (lump) {
        if (world->tiled)
            megatileEntitize(lumpFind(lump, "objects.ob")->data, saved);
        else
            objectPutSaveData(lumpFind(lump, "objects.ob")->data, saved);
    }
    if (!mcDisableStartupScript)
        scriptStart("start");
}
