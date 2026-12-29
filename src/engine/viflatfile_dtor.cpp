// srs/VIFlatFile: the destructors, and finding a file in a directory. The classes are partial.
#include "vicontainers.h"

extern "C" {
void free(void *p);
unsigned int strlen(const char *s);
char *strtok(char *s, const char *separators);
int strcasecmp(const char *a, const char *b);
char *__wrap_strdup(const char *s);
}

enum VIFlatFileType { VIFLATFILE_FILE = 1, VIFLATFILE_DIRECTORY };

class VIFlatFile {
public:
    char *name;                 // 0x00
    char *data;                 // 0x04
    int size;                   // 0x08
    VIFlatFileType type;        // 0x0C
    virtual ~VIFlatFile();      // vtable at 0x10
};

class VIFlatFileDirectory : public VIFlatFile {
public:
    virtual ~VIFlatFileDirectory();
    VIFlatFile *FindFile(const char *path);

    int f14;
    VIList<VIFlatFile *> files; // 0x18
};

VIFlatFile::~VIFlatFile()
{
    if (name) {
        free(name);
        name = 0;
    }
    if (data) {
        free(data);
        data = 0;
    }
    size = -1;
    type = (VIFlatFileType)0;
}

// Not exact, and not listed: it stands here because the description of the type (__tf...) comes with it, and that is exact.
// 54/72: this and the list are in each other's register.
VIFlatFileDirectory::~VIFlatFileDirectory()
{
    int i = files.Begin();
    while (i != files.End()) {
        VIFlatFile *file = ((VIList<VIFlatFile *>::Node *)i)->item;
        i = files.Erase(i);
        delete file;
    }
}

#ifdef NONMATCHING
// 72 of 78: retail does not repeat the loop's test at its end.
VIFlatFile *VIFlatFileDirectory::FindFile(const char *path)
{
    if (!path)
        return 0;
    char *copy = __wrap_strdup(path);
    VIFlatFile *found = 0;
    char *part = strtok(copy, "/");
    if (part) {
        for (int i = files.Begin(); i != files.End(); i = files.Next(i)) {
            VIFlatFile *file = ((VIList<VIFlatFile *>::Node *)i)->item;
            if (file && file->name && strcasecmp(part, file->name) == 0) {
                if (file->type == VIFLATFILE_FILE) {
                    found = file;
                    break;
                }
                if (file->type == VIFLATFILE_DIRECTORY) {
                    found = ((VIFlatFileDirectory *)file)->FindFile(part + strlen(part) + 1);
                    break;
                }
            }
        }
    }
    free(copy);
    return found;
}
#endif
