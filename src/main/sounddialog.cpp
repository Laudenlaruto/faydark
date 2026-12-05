// Unit main/soundFlushCommandBuffer: the dialog sound table.
#include "script.h"
#include "resource.h"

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

struct StreamPart {             // 0x30 bytes
    char pad00[0x2C];
    int flags;                  // 0x2C
};

struct StreamSlot {             // 0x1C4 bytes
    char pad00[0x14];
    int active;                 // 0x14
    char pad18[8];
    int mask;                   // 0x20
    int f24;
    char pad28[0x40 - 0x28];
    StreamPart part[7];         // 0x40
    char pad190[0x1C0 - 0x40 - 7 * 0x30];
    int count;                  // 0x1C0
};

extern StreamSlot stream[];
extern "C" void *memset(void *, int, unsigned int);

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

struct StreamPlayed {           // the reply of the IOP, 0x10 bytes per stream
    int a, b, c, played;
};
extern char gCd[];
extern StreamPlayed sbuff_007DD840[];
extern char sbuffin[];
extern "C" int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *receive, int rsize, void *func, void *data);

// How much of a stream the IOP has played so far.
int soundGetStreamAmountPlayed(int n)
{
    if (!*(char *)&stream[n])
        return 0;
    StreamPlayed *first = sbuff_007DD840;
    char *last = sbuffin;
    char *mid = gCd;
    sceSifCallRpc(mid, 0x50, 0, last, 0, first, 0x40, 0, 0);
    return first[n].played;
}
