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
