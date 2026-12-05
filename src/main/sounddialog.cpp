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
