#include "resource.h"

void lumpInitNames(void *lump)
{
    LumpHeader *h = (LumpHeader *)lump;
    int i;
    LumpEntry *e = h->entries;
    for (i = 0; i < h->count; i++)
        e[i].name += (int)lump;
}

// Size of the header + name table: the last name's offset plus slack.
int lumpHeaderSize(void *lump)
{
    LumpHeader *h = (LumpHeader *)lump;
    LumpEntry *last = &h->entries[h->count - 1];
    return (int)last->name + 0x80;
}

void freeLump(void *lump)
{
    LumpHeader *h = (LumpHeader *)lump;
    LumpEntry *e;
    int n, i;
    char *dot, *ext;
    void *data;

    if (!lump)
        return;
    n = h->count;
    e = h->entries;
    for (i = 0; i < n; i++) {
        data = (void *)e[i].offset;
        dot = strrchr(e[i].name, '.');
        if (dot) {
            ext = dot + 1;
            if (strcmp(ext, D_00483FA8) == 0)
                textureFreeTexture((_texture *)data);
            else if (strcmp(ext, D_00483FB8) == 0)
                worldFreeWorld((_worldHeader *)data);
            else if (strcmp(ext, D_00483FC8) == 0)
                textRemoveText(data);
        }
    }
}

#ifdef NONMATCHING
// 75/76: one addu has its operands swapped (lo*12 + base vs base + lo*12).
LumpEntry *lumpFindByPrefix(void *lump, char *prefix)
{
    LumpHeader *h = (LumpHeader *)lump;
    LumpEntry *base = h->entries;
    LumpEntry *e;
    int count = h->count;
    int lo = 0;
    int hi = count - 1;
    int last = hi;
    int mid, cmp;

    for (;;) {
        mid = (lo + hi) >> 1;
        if (mid < 0)
            cmp = 1;
        else if (mid > last)
            cmp = -1;
        else
            cmp = strcmp(prefix, base[mid].name);
        if (lo >= hi) {
            if (strncmp(prefix, (e = &base[lo])->name, strlen(prefix)) == 0)
                return e;
            if (lo + 1 < count) {
                if (strncmp(prefix, (++e)->name, strlen(prefix)) == 0)
                    return e;
            }
            return 0;
        }
        if (cmp > 0)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
}
#endif

void issueCommand(void)
{
    switch (command.type) {
    case 2:
        enginePushBorderColor(0xFFFFFF);
        while (!sceCdReadIOPm(command.lsn, command.sectors, (void *)command.dest, &CDmode)) {
            engineSyncVBlank();
            if (powerOffMode)
                for (;;)
                    ;
        }
        enginePopBorderColor();
        break;
    case 1:
        enginePushBorderColor(0xFFFFFF);
        while (!sceCdRead(command.lsn, command.sectors, (void *)command.dest, &CDmode)) {
            engineSyncVBlank();
            if (powerOffMode)
                for (;;)
                    ;
        }
        enginePopBorderColor();
        break;
    }
}

void cdInit(void)
{
    sceCdlFILE file;

    CDmode.trycount = 200;
    CDmode.spindlctrl = 0;
    CDmode.datapattern = 0;
    sceCdReadDvdDualInfo(&isDual, &dualLayer2Start);
    if (isDual)
        CDmode.spindlctrl = 0;
    if (sceCdSearchFile(&file, D_004633E0))
        loadDirectory(&layer0Dir, file.lsn, (file.size + 0x7FF) >> 11);
    sceCdStInit(0x28, 3, ((unsigned int)sceSifAllocIopHeap(0x14800) + 0x7FF) & ~0x7FF);
}

void *lumpFindResource(char *lumpName, char *name)
{
    LumpHeader *lump = 0;
    LumpEntry *e;
    int i;

    for (i = 0; i < nmLumps; i++) {
        if (strcmp(lumps[i].name, lumpName) == 0) {
            if (lumps[i].flags & 1) {
                if (strcmp((char *)lumps[i].data, name) == 0)
                    return (char *)lumps[i].data + 0x100;
            } else {
                lump = (LumpHeader *)lumps[i].data;
                break;
            }
        }
    }
    if (!lump) {
        lump = lumpLoad(lumpName);
        if (!lump)
            return 0;
    }
    e = lumpSearch(lump, name);
    if (e)
        return (void *)e->offset;
    return 0;
}

void lumpRename(char *from, char *to)
{
    int i;
    for (i = 0; i < nmLumps; i++) {
        if (strcmp(lumps[i].name, from) == 0)
            strcpy(lumps[i].name, to);
    }
}

void lumpLock(int level)
{
    int i;
    for (i = 0; i < nmLumps; i++) {
        if (lumps[i].lock < level)
            lumps[i].lock = level;
    }
    soundLock(level);
}

void lumpSetDiscardable(char *name)
{
    if (strcmp(name, discardable) == 0)
        return;
    if (discardable[0]) {
        lumpUnload(lumpQuery(discardable));
        discardable[0] = 0;
    }
    strcpy(discardable, name);
}

void lumpCheck(void)
{
    int i;
    for (i = 0; i < nmLumps; i++)
        ;
}

void lumpClear(int level)
{
    discardable[0] = 0;
    soundClear(level);
    while (nmLumps > 0 && lumps[nmLumps - 1].lock <= level)
        lumpUnload(lumps[nmLumps - 1].data);
    resourceFrame++;
}

int lumpAdd(void *data, const char *name)
{
    int r;
    Lump *l;

    ASSERT(data);
    r = initLump(data);
    l = &lumps[nmLumps++];
    strcpy(l->name, name);
    l->flags = 0;
    l->data = data;
    l->size = 0;
    l->soundSize = 0;
    l->lock = 0;
    l->allocated = 0;
    return r;
}

LumpEntry *lumpFind(void *lump, char *name)
{
    LumpHeader *h = (LumpHeader *)lump;
    LumpEntry *e = h->entries;
    int lo = 0;
    int hi = h->count - 1;
    int last = hi;
    int mid, cmp;

    for (;;) {
        mid = (lo + hi) >> 1;
        if (mid < 0)
            cmp = 1;
        else if (mid > last)
            cmp = -1;
        else
            cmp = strcmp(name, e[mid].name);
        if (cmp == 0)
            return &e[mid];
        if (lo >= hi)
            return 0;
        if (cmp > 0)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
}

LumpEntry *lumpFindByType(void *lump, char *type, int n)
{
    LumpHeader *h = (LumpHeader *)lump;
    LumpEntry *base = h->entries;
    LumpEntry *e = base;
    int count = h->count;
    int i;
    char *dot;

    for (i = 0; i < count; i++) {
        dot = strrchr((e++)->name, '.');
        if (dot && strcmp(type, dot + 1) == 0) {
            if (--n == -1)
                break;
        }
    }
    if (i == count)
        return 0;
    return &base[i];
}

int cdCheckForFileInCurrentLayer(char *name)
{
    char buf[80];
    char *p;
    int i;

    sprintf(buf, D_00484000, name);
    for (p = buf; *p; p++)
        *p = toupper(*p);
    for (i = 0; i < currentLayerDir->count; i++) {
        if (strcmp(buf, currentLayerDir->entries[i].name) == 0)
            break;
    }
    return i != currentLayerDir->count;
}

void cdEndStream(void)
{
    if (streamPaused) {
        sceCdStResume();
        streaming = 1;
        streamPaused = 0;
    }
    sceCdStStop();
    streaming = 0;
    streamOutput = 0;
    streamSizeLeft = 0;
}

void cdClear(void)
{
    cdWait();
    if (streaming || streamPaused)
        sceCdStStop();
    streamPaused = 0;
    cdBusy = 0;
    streaming = 0;
}

int cdIsBusy(void)
{
    return cdBusy || streaming;
}

int cdIsBusyStreamingNonwithstanding(void)
{
    return cdBusy;
}

void cdWait(void)
{
    enginePushBorderColor(0xFFFFFF);
    cdSync();
    enginePopBorderColor();
    if (streaming) {
        sceCdStPause();
        streaming = 0;
        streamPaused = 1;
    }
}

void lumpSitrepMemReport(void)
{
    int i;
    for (i = 0; i < nmLumps; i++)
        scePrintf(D_00463448, lumps[i].name);
}

void lumpUnusedReport(void)
{
}

void *lumpQuery(char *name)
{
    int i;
    for (i = 0; i < nmLumps; i++) {
        if (strcmp(lumps[i].name, name) == 0 && !(lumps[i].flags & 1))
            break;
    }
    if (i < nmLumps)
        return lumps[i].data;
    return 0;
}

void cdStartStream(char *name, int offset)
{
    int size;
    int lsn;

    streamOutput = 0;
    streamSizeLeft = 0;
    if (!cdDirectoryLookup(name, &lsn, &size, 0)) {
        scePrintf(D_004633F0, name);
        return;
    }
    streaming = 1;
    enginePushBorderColor(0xFFFFFF);
    while (!sceCdStStart(lsn + (offset >> 11), &CDmode)) {
        engineSyncVBlank();
        if (powerOffMode)
            for (;;)
                ;
    }
    enginePopBorderColor();
}

void cdStreamLoadAsync(char *buf, char *result, int size)
{
    if (streamPaused) {
        sceCdStResume();
        streaming = 1;
        streamPaused = 0;
    }
    cdResult = result;
    *result = 0;
    streamOutput = buf;
    streamSizeLeft = size;
    cdBusy = 1;
}

void cdStreamLoad(char *buf, int size)
{
    char result;

    if (streamPaused) {
        sceCdStResume();
        streaming = 1;
        streamPaused = 0;
    }
    cdBusy = 1;
    streamOutput = buf;
    streamSizeLeft = size;
    cdResult = &result;
    result = 0;
    enginePushBorderColor(0xFFFFFF);
    cdSync();
    enginePopBorderColor();
}

void cdLoadAsyncIOP(char *name, int iopAddr, char *result, int size, int offset)
{
    int fsize;
    int lsn;

    if (!cdDirectoryLookup(name, &lsn, &fsize, 0)) {
        scePrintf(D_004633F0, name);
        ASSERT(0);
        return;
    }
    if (!size)
        size = fsize;
    cdResult = result;
    *result = 0;
    command.dest = iopAddr;
    command.lsn = lsn + (offset >> 11);
    command.sectors = (size + 0x7FF) >> 11;
    command.type = 2;
    issueCommand();
    cdBusy = 1;
}

void cdLoadIOP(char *name, int iopAddr, int size, int offset)
{
    char result;
    int fsize;
    int lsn;

    if (!cdDirectoryLookup(name, &lsn, &fsize, 0)) {
        scePrintf(D_004633F0, name);
        ASSERT(0);
    } else {
        if (!size)
            size = fsize;
        command.type = 2;
        command.lsn = lsn + (offset >> 11);
        command.sectors = (size + 0x7FF) >> 11;
        command.dest = iopAddr;
        cdResult = &result;
        *cdResult = 0;
        issueCommand();
        cdBusy = 1;
    }
    enginePushBorderColor(0xFFFFFF);
    cdSync();
    enginePopBorderColor();
}

void cdLoadAsync(char *name, void *dest, char *result, int size, int offset)
{
    int fsize;
    int lsn;

    cdWait();
    if (!cdDirectoryLookup(name, &lsn, &fsize, 0)) {
        scePrintf(D_004633F0, name);
        *(int *)0 = 2;
        return;
    }
    if (!size)
        size = fsize;
    cdResult = result;
    *result = 0;
    command.type = 1;
    command.lsn = lsn + (offset >> 11);
    command.sectors = (size + 0x7FF) >> 11;
    command.dest = (int)dest;
    issueCommand();
    cdBusy = 1;
}

ResourceMap::ResourceMap(char *lump, char *name)
{
    frame = -1;
    this->name = name;
    this->lump = lump;
}

void *ResourceMap::get()
{
    if (frame != resourceFrame) {
        data = lumpFindResource(lump, name);
        frame = resourceFrame;
    }
    return data;
}

#ifdef NONMATCHING
// search loop keeps different register copies of nmLumps
void lumpUnload(void *data)
{
    int n = nmLumps;
    int i, j;
    char *dot, *ext;
    void *res;

    for (i = 0; i < n; i++) {
        if (lumps[i].data == data)
            break;
    }
    if (i == n)
        return;
    if (lumps[i].flags & 1) {
        dot = strrchr((char *)data, '.');
        if (dot) {
            ext = dot + 1;
            res = (char *)data + 0x100;
            if (strcmp(ext, D_00483FA8) == 0)
                textureFreeTexture((_texture *)res);
            else if (strcmp(ext, D_00483FB8) == 0)
                worldFreeWorld((_worldHeader *)res);
            else if (strcmp(ext, D_00483FC8) == 0)
                textRemoveText(res);
        }
    } else {
        freeLump(data);
    }
    if (lumps[i].allocated)
        memFree(data);
    n = nmLumps;
    for (j = i; j < n - 1; j++)
        lumps[j] = lumps[j + 1];
    nmLumps = n - 1;
}
#endif

#ifdef NONMATCHING
// first draft, structure differs
void loadDirectory(directory *dir, int lsn, int sectors)
{
    unsigned char raw[0x900];
    char name[64];
    unsigned char *buf = (unsigned char *)(((int)raw + 0xFF) & ~0xFF);
    unsigned char *rec;
    int s, off, j, k, start, size;

    dir->count = 0;
    for (s = 0; s < sectors; s++) {
        sceCdRead(lsn + s, 1, buf, &CDmode);
        sceCdSync(0);
        for (off = 0; buf[off]; off += buf[off]) {
            rec = buf + off;
            k = 0;
            for (j = off + 33; j <= off + 32 + rec[32]; j++)
                name[k++] = buf[j];
            name[k] = 0;
            start = buf[off + 2] + (buf[off + 3] << 8) + (buf[off + 4] << 16) + (buf[off + 5] << 24);
            size = buf[off + 10] + (buf[off + 11] << 8) + (buf[off + 12] << 16) + (buf[off + 13] << 24);
            strcpy(dir->entries[dir->count].name, name);
            dir->entries[dir->count].lsn = start;
            dir->entries[dir->count].size = size;
            dir->count++;
        }
    }
}
#endif

#ifdef NONMATCHING
// first draft, 12 bytes too long
int cdDirectoryLookup(char *name, int *lsn, int *size, int)
{
    char buf[80];
    sceCdlFILE file1;
    sceCdlFILE file0;
    directory *other;
    char *p;
    int i;

    sprintf(buf, D_00484000, name);
    for (p = buf; *p; p++)
        *p = toupper(*p);
    for (i = 0; i < currentLayerDir->count; i++) {
        if (strcmp(buf, currentLayerDir->entries[i].name) == 0)
            break;
    }
    if (isDual && i == currentLayerDir->count) {
        if (currentLayerDir == &layer0Dir) {
            int found;
            cdWait();
            found = sceCdLayerSearchFile(&file1, D_004633E0, 1);
            other = &layer1Dir;
            if (layer1Dir.count == 0 && found)
                loadDirectory(&layer1Dir, file1.lsn, (file1.size + 0x7FF) >> 11);
        } else {
            other = &layer0Dir;
            cdWait();
            sceCdLayerSearchFile(&file0, D_004633E0, 0);
        }
        for (i = 0; i < other->count; i++) {
            if (strcmp(buf, other->entries[i].name) == 0)
                break;
        }
        if (i < other->count) {
            currentLayerDir = other;
            CDmode.spindlctrl = 0;
        }
    }
    if (i == currentLayerDir->count)
        return 0;
    if (lsn) {
        *lsn = currentLayerDir->entries[i].lsn;
        if (currentLayerDir == &layer1Dir)
            *lsn += dualLayer2Start;
    }
    if (size)
        *size = currentLayerDir->entries[i].size;
    return 1;
}
#endif

void cdLoad(char *name, void *dest, int size, int offset)
{
    char result;
    int fsize;
    int lsn;

    cdWait();
    if (!cdDirectoryLookup(name, &lsn, &fsize, 0)) {
        scePrintf(D_004633F0, name);
        *(int *)0 = 2;
    } else {
        if (!size)
            size = fsize;
        command.lsn = lsn + (offset >> 11);
        command.sectors = (size + 0x7FF) >> 11;
        cdResult = &result;
        *cdResult = 0;
        command.type = 1;
        command.dest = (int)dest;
        issueCommand();
        cdBusy = 1;
    }
    enginePushBorderColor(0xFFFFFF);
    cdSync();
    enginePopBorderColor();
}

int lumpMemoryReport(void)
{
    int i;
    int total = 0;

    for (i = 0; i < nmLumps; i++) {
        if (lumps[i].flags & 1)
            scePrintf(D_00463400, lumps[i].name, lumps[i].size >> 10, (char *)lumps[i].data);
        else
            scePrintf(D_00463418, lumps[i].name, lumps[i].size >> 10);
        if (lumps[i].soundSize)
            scePrintf(D_00463428, lumps[i].soundSize >> 10);
        else
            scePrintf(D_00484020);
        total += lumps[i].size;
    }
    scePrintf(D_00463438, total >> 10);
    return total;
}

// Initialise one member of a freshly loaded lump according to its extension.
// Returns how many bytes of the member can be given back to the heap.
int initFile(char *name, void *data, int size)
{
    int unused = 0;
    char *dot = strrchr(name, '.');
    char *ext;

    if (!dot)
        return 0;
    ext = dot + 1;
    if (strcmp(ext, D_00483F98) == 0) {
        animInitAnimation((AnimationHeader *)data);
    } else if (strcmp(ext, D_00483FA0) == 0) {
        modelInitModel(data);
    } else if (strcmp(ext, D_00483FA8) == 0) {
        textureInitTexture((_texture *)data);
    } else if (strcmp(ext, D_00483FB0) == 0) {
        fontInitFont((Font *)data);
    } else if (strcmp(ext, D_00483FB8) == 0) {
        int used = worldInitWorld((_worldHeader *)data);
        if (used)
            unused = size - used;
    } else if (strcmp(ext, D_00483FC0) == 0) {
        unused = size - 0x40;
        soundAddSound(name, (_vagHeader *)data, noNewVags);
    } else if (strcmp(ext, D_00483FC8) == 0) {
        textAddText(data);
    } else if (strcmp(ext, D_00483FD0) == 0) {
    }
    return unused;
}

#ifdef NONMATCHING
// 108/109: one beqz vs beqzl (sceCdGetError check); permuter found the size split
// Called every frame: advances the current disc request or stream, and
// registers an asynchronously loaded lump once its data has arrived.
void cdProcess(void)
{
    char busy = cdBusy;
    void *lump;

    if (busy == 1) {
        if (!streaming) {
            if (sceCdSync(1) == 0) {
                if (sceCdGetError())
                    issueCommand();
                else {
                    *cdResult = busy;
                    cdBusy = 0;
                }
            }
        } else if (streamSizeLeft > 0) {
            unsigned int err = 0;
            int read = sceCdStRead(streamSizeLeft >> 11, (unsigned int *)streamOutput, 0, &err) << 11;
            streamSizeLeft -= read;
            streamOutput += read;
            if (streamSizeLeft == 0) {
                *cdResult = busy;
                cdBusy = 0;
            }
        }
    }
    lump = lumpLoadLump;
    if (lump && lumpLoadCompletionFlag) {
        int size = lumpLoadSize;
        int soundFree = soundGetFreeRam();
        char *name = lumpLoadName;
        size = size - initLump(lump);
        size = size + 0x100;
        memRealloc(lump, size);
        lumps[nmLumps].size = size;
        lumps[nmLumps].soundSize = soundFree - soundGetFreeRam();
        lumps[nmLumps].flags = 0;
        lumps[nmLumps].lock = 0;
        strcpy(lumps[nmLumps].name, name);
        lumpLoadLump = 0;
        lumps[nmLumps].data = lump;
        lumps[nmLumps].allocated = 1;
        nmLumps++;
        lumpLoadCompletionFlag = 0;
    }
}
#endif

#ifdef NONMATCHING
// 87/163: the inlined lumpQuery loop compiles with an extra entry check and v0/v1 swapped
// Load a whole lump from disc (if not already resident) and return it.
LumpHeader *lumpLoad(char *name)
{
    void *lump;
    int lsn, size;

    lump = lumpQueryInline(name);
    if (lump)
        return (LumpHeader *)lump;
    if (!cdDirectoryLookup(name, &lsn, &size, 0)) {
        scePrintf(D_00463458);
        ASSERT(0);
    } else {
        // boss sound banks may not take new sound memory outside their own level
        if (strcmp(name, D_00463470) == 0 && strcmp(engineCurrentLevelName, D_00484030) != 0)
            noNewVags = 1;
        if (strcmp(name, D_00463480) == 0 && strcmp(engineCurrentLevelName, D_00463490) != 0)
            noNewVags = 1;
        lump = memAlloc(((size + 0x7FF) & ~0x7FF) + 0x100, lumps[nmLumps].name);
        cdLoad(name, lump, 0, 0);
        lumpLoadLump = lump;
        lumpLoadSize = size;
        lumpLoadCompletionFlag = 1;
        strcpy(lumpLoadName, name);
        cdProcess();
        noNewVags = 0;
    }
    return (LumpHeader *)lumpQueryInline(name);
}
#endif
