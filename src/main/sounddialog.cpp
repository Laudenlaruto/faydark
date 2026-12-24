// Unit main/soundFlushCommandBuffer: the dialog sound table.
#include "script.h"
#include "resource.h"
#include "creature.h"
#include "list.h"

extern ResourceMap globalDialogDir;

struct DialogDirEntry {         // 0x50 bytes, the table ends with an entry without a name
    char name[0x4A];
    short lang;                 // 0x4A: 0 for the default language
    char pad4C[4];
};

extern char language;
DialogDirEntry *soundGetDialogDir();

// Finds the entry of a dialog by name: the one of the current language, else the default one.
DialogDirEntry *soundFindDialog(char *name)
{
    DialogDirEntry *dir = soundGetDialogDir();
    if (!dir)
        return 0;
    int cur = -1;
    int def = -1;
    int i = 0;
    if (dir->name[0] != 0) {
        DialogDirEntry *p = dir;
        do {
            if (strcmp(name, p->name) == 0) {
                if (p->lang == 0)
                    def = i;
                if (p->lang == language)
                    cur = i;
            }
            p++;
            i++;
        } while (p->name[0] != 0);
    }
    if (cur < 0 && def < 0)
        return 0;
    if (cur < 0)
        cur = def;
    return &dir[cur];
}

// The same search in the global dialog table.
DialogDirEntry *soundFindGlobalDialog(char *name)
{
    DialogDirEntry *dir = (DialogDirEntry *)globalDialogDir.get();
    if (!dir)
        return 0;
    int cur = -1;
    int def = -1;
    int i = 0;
    if (dir->name[0] != 0) {
        DialogDirEntry *p = dir;
        do {
            if (strcmp(name, p->name) == 0) {
                if (p->lang == 0)
                    def = i;
                if (p->lang == language)
                    cur = i;
            }
            p++;
            i++;
        } while (p->name[0] != 0);
    }
    if (cur < 0 && def < 0)
        return 0;
    if (cur < 0)
        cur = def;
    return &dir[cur];
}

char *soundGetDialogFilename();
void soundStartStream(int stream, char *file, int volume, int start, int size, int a, int b, int c);

struct StreamPart {             // 0x30 bytes
    char kind;                  // 0x00
    char pad01[0x0F];
    int f10, f14, f18, f1C;     // 0x10
    int mode;                   // 0x20
    char pad24[8];
    int flags;                  // 0x2C
};

struct StreamSlot {             // 0x1C4 bytes: one of the streams the IOP plays
    char used;                  // 0x00
    char pad01[0x13];
    int active;                 // 0x14
    char pad18[4];
    int f1C;
    int mask;                   // 0x20
    int f24;
    char pad28[0x40 - 0x28];
    StreamPart part[8];         // 0x40
    int count;                  // 0x1C0
};

struct StreamRequest {          // sent to the IOP
    int stream;
    int pad[3];
};

extern StreamSlot stream[];
struct StreamPlayed {           // the reply of the IOP, 0x10 bytes per stream
    int a, b, c, played;
};

extern char gCd[];
extern StreamPlayed sbuff_007DD840[];
extern StreamRequest sbuffin;
extern "C" void *memset(void *, int, unsigned int);
extern "C" int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *receive, int rsize, void *func, void *data);

// Starts the voice of the dialog at an index.
void soundStartDialogStream(int stream, int index, int volume)
{
    DialogDirEntry *dir = soundGetDialogDir();
    if (dir) {
        int i = 0;
        if (index >= 0) {
            DialogDirEntry *p = dir;
            do {
                if (!p->name[0])
                    return;
                p++;
                i++;
            } while (!(index < i));
        }
        char *file = soundGetDialogFilename();
        char *e = (char *)(index * 0x50) + (int)dir;
        soundStartStream(stream, file, volume, *(int *)(e + 0x40), *(int *)(e + 0x90) - *(int *)(e + 0x40),
                         *(int *)(e + 0x44), *(short *)(e + 0x48), *(int *)(e + 0x4C));
    }
}

// Stops a stream and tells the IOP.
void soundResetStream(int id)
{
    StreamRequest m;
    stream[id].used = 0;
    stream[id].active = 0;
    stream[id].f1C = 0;
    stream[id].count = 0;
    stream[id].mask = 0;
    stream[id].f24 = 0;
    for (int i = 0; i < 8; i++)
        memset(&stream[id].part[i], 0, 0x30);
    m.stream = id;
    sbuffin = m;
    sceSifCallRpc(gCd, 0x60, 0, &sbuffin, 0x10, sbuff_007DD840, 0x40, 0, 0);
}

struct SequenceSlot {           // 0x4C bytes: an animation whose sounds are playing
    char pad00[4];
    char active;                // 0x04
    char pad05;
    short f06;
    AnimationHeader *anim;      // 0x08
    char pad0C[0x1C];
    ListHead owner;             // 0x28
    Point3 pos;                 // 0x2C
    unsigned short id;          // 0x38
    char fixed;                 // 0x3A: 1 when it follows no object
    char paused;                // 0x3B
    char f3C;
    char pad3D[3];
    float volume;               // 0x40
    float near;                 // 0x44
    float far;                  // 0x48
};

extern SequenceSlot sequence[];
extern char soundGroupLimit[];
extern unsigned short seqIdSpinner;

// Starts the sounds of an animation, that follow an object. Returns the handle of the sequence.
int soundPlaySequence(AnimationHeader *h, GameObject *obj, float volume)
{
    int i;
    int free;
    int count;
    unsigned char type;
    if (!h)
        return -1;
    type = h->f3C;
    free = -1;
    count = 0;
    for (i = 0; i < 32; i++) {
        if (!sequence[i].active) {
            free = i;
        } else if ((unsigned char)sequence[i].anim->f3C == type) {
            count++;
            if (type != 0 && count >= soundGroupLimit[type])
                return -1;
        }
    }
    if (free == -1)
        return -1;
    sequence[free].f06 = 0;
    animAdd((AnimationState *)&sequence[free], h, 4);
    if (obj) {
        listDestroy(&sequence[free].owner);
        listOnewayLink(&sequence[free].owner, (ListHead *)obj, obj);
        sequence[free].pos = obj->pos;
        sequence[free].fixed = 0;
    } else {
        sequence[free].fixed = 1;
    }
    sequence[free].paused = gameIsPaused();
    sequence[free].id = seqIdSpinner;
    seqIdSpinner = (seqIdSpinner + 1) & 0x7F;
    sequence[free].f3C = 0;
    sequence[free].volume = volume;
    sequence[free].near = 360.0f;
    sequence[free].far = 840.0f;
    return free | (sequence[free].id << 8) | 0x8000;
}

// The same, for sounds that stay where a point is.
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume)
{
    int i;
    int free;
    int count;
    unsigned char type;
    if (!h)
        return -1;
    type = h->f3C;
    free = -1;
    count = 0;
    for (i = 0; i < 32; i++) {
        if (!sequence[i].active) {
            free = i;
        } else if ((unsigned char)sequence[i].anim->f3C == type) {
            count++;
            if (type != 0 && count >= soundGroupLimit[type])
                return -1;
        }
    }
    if (free == -1)
        return -1;
    sequence[free].f06 = 0;
    animAdd((AnimationState *)&sequence[free], h, 4);
    listDestroy(&sequence[free].owner);
    sequence[free].pos = at;
    sequence[free].fixed = 0;
    sequence[free].paused = gameIsPaused();
    sequence[free].id = seqIdSpinner;
    seqIdSpinner = (seqIdSpinner + 1) & 0x7F;
    sequence[free].f3C = 0;
    sequence[free].volume = volume;
    sequence[free].near = 360.0f;
    sequence[free].far = 840.0f;
    return free | (sequence[free].id << 8) | 0x8000;
}

// The entry at an index, when the table is long enough.
DialogDirEntry *soundFindDialog(int index)
{
    DialogDirEntry *dir = soundGetDialogDir();
    if (!dir)
        return 0;
    int i = 0;
    if (index >= 0) {
        DialogDirEntry *p = dir;
        do {
            if (p->name[0] == 0)
                return 0;
            p++;
            i++;
        } while (index >= i);
    }
    return &dir[index];
}

// The size of the animation data of the dialog at an index (the lookup of soundFindDialog, inlined).
int soundGetDialogSize(int index)
{
    DialogDirEntry *dir = soundGetDialogDir();
    int i, result;
    DialogDirEntry *p;
    if (dir != 0)
        goto have;
    i = 0;
    goto tail;
have:
    i = 0;
    if (index < 0)
        goto compute;
    p = dir;
    do {
        if (!p->name[0]) {
            i = 0;
            goto tail;
        }
        p++;
        i++;
    } while (index >= i);
compute:
    i = (int)(dir + index);
tail:
    result = 0;
    if (i)
        result = *(int *)(i + 0x90) - *(int *)(i + 0x40);
    return result;
}

struct dialogDir;
char *soundGetDialogFilename();
void startDlgRandom(dialogDir *dir, char *file, int stream, char *name, int volume);
void soundStartStream(int stream, char *file, int volume, int start, int size, int a, int b, int c);
extern char D_00474630[];       // the file of the global dialogs

// Starts the voice of a dialog line, when it has any data.
void soundStartDialogStream(int stream, char *name, int volume)
{
    DialogDirEntry *d = soundFindDialog(name);
    if (d && *(int *)((char *)d + 0x90) != *(int *)((char *)d + 0x40))
        soundStartStream(stream, soundGetDialogFilename(), volume, *(int *)((char *)d + 0x40),
                         *(int *)((char *)d + 0x90) - *(int *)((char *)d + 0x40), *(int *)((char *)d + 0x44),
                         *(short *)((char *)d + 0x48), *(int *)((char *)d + 0x4C));
}

// The same for a line of the global dialogs.
void soundStartGlobalDialogStream(int stream, char *name, int volume)
{
    DialogDirEntry *d = soundFindGlobalDialog(name);
    if (d && *(int *)((char *)d + 0x90) != *(int *)((char *)d + 0x40))
        soundStartStream(stream, D_00474630, volume, *(int *)((char *)d + 0x40),
                         *(int *)((char *)d + 0x90) - *(int *)((char *)d + 0x40), *(int *)((char *)d + 0x44),
                         *(short *)((char *)d + 0x48), *(int *)((char *)d + 0x4C));
}

#ifdef NONMATCHING
// 21/30 aligned, 0x80 bytes against 0x7c: retail keeps the table in a2 and the counter in a1 (ours has them the other way
// round) and returns the table pointer without the copy; the locals that give that allocation are not found.
// The entry `index` of the global dialog table, or 0 when the table ends before it.
DialogDirEntry *soundFindGlobalDialog(int index)
{
    DialogDirEntry *dir = (DialogDirEntry *)globalDialogDir.get();
    DialogDirEntry *res = dir;
    int i = 0;
    if (dir) {
        DialogDirEntry *p = dir;
        if (index >= 0) {
            do {
                char c = p->name[0];
                p++;
                if (c == 0)
                    return 0;
                i++;
            } while (i <= index);
        }
        res = &dir[index];
    }
    return &dir[index];
}
#endif

void soundStartDialogStreamRandom(int stream, char *name, int volume)
{
    dialogDir *dir = (dialogDir *)soundGetDialogDir();
    if (dir)
        startDlgRandom(dir, soundGetDialogFilename(), stream, name, volume);
}

void soundStartGlobalDialogStreamRandom(int stream, char *name, int volume)
{
    dialogDir *dir = (dialogDir *)globalDialogDir.get();
    if (dir) {
        char *file = D_00474630;
        if (file)
            startDlgRandom(dir, file, stream, name, volume);
    }
}

// What is left of a debug listing: spins once for each part queued on the stream.
void soundPrintStream(int n)
{
    for (int i = 0; i < stream[n].count; i++)
        ;
}

extern "C" int sprintf(char *, const char *, ...);
extern char engineCurrentLevelName[];
extern const char D_004859A8[];     // "%s.lmp"
extern const char D_00474708[];     // "dialog.bin"
void *lumpQuery(char *name);
void *lumpFindResource(char *lump, char *name);

// The dialog table of the current level: the "dialog.bin" in the level's lump, or 0 without one (the loop that follows only
// counted the entries for a debug listing). Found by the permuter: the resource goes through a void * temporary and the
// first entry is read through a copy of the pointer.
DialogDirEntry *soundGetDialogDir(void)
{
    char lump[0x50];
    sprintf(lump, D_004859A8, engineCurrentLevelName);
    if (!lumpQuery(lump))
        return 0;
    void *res = lumpFindResource(lump, (char *)D_00474708);
    DialogDirEntry *dir = (DialogDirEntry *)res;
    int i = 0;
    DialogDirEntry *p = dir;
    DialogDirEntry *first = p;
    if (first->name[0] > 0) {
        p = first;
        do {
            p++;
            i++;
        } while (i < p->name[0]);
    }
    return dir;
}

#ifdef NONMATCHING
// First draft, 14/49 aligned, 0xa8 bytes against 0xcc: retail walks the parts with a pointer and works the slot address out a
// second time for the tail; the expressions that give that are not found.
// The first part of a stream (from the start) that has flag 8 set decides whether the preload is done.
int soundGetStreamPreloadDone(int n)
{
    StreamSlot *s = &stream[n];
    int i = 0;
    if (!(s->part[0].flags & 8)) {
        i = 1;
        while (i < 8 && !(s->part[i].flags & 8))
            i++;
    }
    if (i == 8)
        return 1;
    if (s->f24 > 0xC800)
        return 1;
    return s->part[i].f14 == 0;
}
#endif

#ifdef NONMATCHING
// First draft: retail addresses the count through its own pointer (t1) and the part through two bases (stream and stream+0xC);
// the expressions that give that addressing are not found.
// Queues a fade-out part (mode 2) at the end of a stream's list, when there is room.
void soundFadeStream(int n)
{
    StreamSlot *s = &stream[n];
    int c = s->count;
    if (c < 8) {
        StreamPart *p = &s->part[c];
        p->kind = 0;
        p->mode = 2;
        p->f10 = 0;
        p->f18 = 0;
        p->f1C = 0;
        p->f14 = 0;
        s->count++;
    }
}
#endif

void soundClearStreamQue(int n)
{
    StreamSlot *s = &stream[n];
    int i = 0;
    if (s->count > 0) {
        StreamPart *q = s->part;
        do {
            StreamPart *arg = q;
            q++;
            memset(arg, 0, 0x30);
            i++;
        } while (i < s->count);
    }
    s->f24 = s->count = 0;
}

// Clears the first flag 8 of the parts of a stream.
void soundContinueStream(int n)
{
    StreamSlot *s = &stream[n];
    for (int i = 0; i < s->count; i++) {
        if (s->part[i].flags & 8) {
            s->part[i].flags &= ~8;
            return;
        }
    }
}

int soundAllFlags(int n)
{
    int m = 0;
    if (stream[n].active)
        m = stream[n].mask;
    for (int j = 0; j < stream[n].count; j++)
        m |= stream[n].part[j].flags;
    return m;
}

int soundReallyAllFlags(int n)
{
    int m = stream[n].mask;
    for (int j = 0; j < stream[n].count; j++)
        m |= stream[n].part[j].flags;
    return m;
}


// How much of a stream the IOP has played so far.
int soundGetStreamAmountPlayed(int n)
{
    if (!*(char *)&stream[n])
        return 0;
    StreamPlayed *first = sbuff_007DD840;
    char *last = (char *)&sbuffin;
    char *mid = gCd;
    sceSifCallRpc(mid, 0x50, 0, last, 0, first, 0x40, 0, 0);
    return first[n].played;
}

void pan(Point3 at, float near, float far, float *left, float *right);
void soundChangeVolume(int sound, float left, float right);

// Sets the volume of a sound from where it is on the screen.
void soundPan2D(int sound, Point3 *at, float scale)
{
    float vol[8];
    Point3 c;
    if (sound != -1) {
        c = *at;
        pan(c, scale * 360.0f, scale * 840.0f, &vol[0], &vol[1]);
        soundChangeVolume(sound, vol[0], vol[1]);
    }
}

struct SoundChannel {
    char pad00[0x24];
    int priority;               // 0x24
};

struct SoundEntry {             // 0x10 bytes
    int a;
    SoundChannel *channel;
    int b;
    int c;
};

extern int nmSounds;
extern SoundEntry soundList[];

// Gives the sounds of a range the highest priority, so that they are dropped first.
void clearEffectMemory(int lo, int hi)
{
    for (int i = 0; i < nmSounds; i++) {
        SoundChannel *c = soundList[i].channel;
        if (c->priority <= hi && soundList[i].b >= lo)
            c->priority = 0x5000;
    }
}
