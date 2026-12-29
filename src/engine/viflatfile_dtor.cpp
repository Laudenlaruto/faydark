// srs/VIFlatFile: the destructors, and finding and making a file in a directory. The classes are partial.
#include "vicontainers.h"

extern "C" {
void free(void *p);
unsigned int strlen(const char *s);
char *strtok(char *s, const char *separators);
int strcasecmp(const char *a, const char *b);
char *__wrap_strdup(const char *s);
char *strstr(const char *s, const char *wanted);
void *__wrap_malloc(unsigned int size);
void *memcpy(void *to, const void *from, unsigned int size);
int printf(const char *format, ...);
}

enum VIFlatFileType { VIFLATFILE_FILE = 1, VIFLATFILE_DIRECTORY };

class VIFlatFile {
public:
    VIFlatFile(VIFlatFileType newType);
    void Initialize(const char *newName, const char *newData, int newSize)
    {
        if (newName && newData && newSize > 0) {
            if (name)
                free(name);
            name = __wrap_strdup(newName);
            if (data)
                free(data);
            data = (char *)__wrap_malloc(newSize);
            memcpy(data, newData, newSize);
            size = newSize;
            printf("Adding flat file %s\n", newName);
        }
    }

    char *name;                 // 0x00
    char *data;                 // 0x04
    int size;                   // 0x08
    VIFlatFileType type;        // 0x0C
    virtual ~VIFlatFile();      // vtable at 0x10
};

class VIFlatFileDirectory : public VIFlatFile {
public:
    VIFlatFileDirectory() : VIFlatFile(VIFLATFILE_DIRECTORY) { parent = 0; }
    virtual ~VIFlatFileDirectory();
    VIFlatFile *FindFile(const char *path);
    VIFlatFile *MakeFile(const char *path, const char *data, int size);
    void AddFile(VIFlatFile *file)
    {
        if (file)
            files.Add(file);
    }

    void Initialize(VIFlatFileDirectory *newParent, const char *newName)
    {
        if (newName) {
            parent = newParent;
            if (name)
                free(name);
            name = __wrap_strdup(newName);
        }
    }

    VIFlatFileDirectory *parent;    // 0x14
    VIList<VIFlatFile *> files; // 0x18
};

VIFlatFile::VIFlatFile(VIFlatFileType newType)
{
    name = 0;
    data = 0;
    size = -1;
    type = newType;
}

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

VIFlatFileDirectory::~VIFlatFileDirectory()
{
    for (int i = files.Begin(); i != files.End();) {
        VIFlatFile *file = ((VIList<VIFlatFile *>::Node *)i)->item;
        int next = files.Erase(i);
        delete file;
        i = next;
    }
}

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
                } else if (file->type == VIFLATFILE_DIRECTORY) {
                    found = ((VIFlatFileDirectory *)file)->FindFile(part + strlen(part) + 1);
                    break;
                }
            }
        }
    }
    free(copy);
    return found;
}

// Makes the directories that are missing on the way to it.
VIFlatFile *VIFlatFileDirectory::MakeFile(const char *path, const char *data, int size)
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
                    found = ((VIFlatFileDirectory *)file)->MakeFile(part + strlen(part) + 1, data, size);
                    break;
                }
            }
        }
        if (!found) {
            if (!strstr(path, "/")) {
                VIFlatFile *file = new VIFlatFile(VIFLATFILE_FILE);
                file->Initialize(part, data, size);
                AddFile(file);
                found = file;
            } else {
                VIFlatFileDirectory *directory = new VIFlatFileDirectory;
                directory->Initialize(this, part);
                AddFile(directory);
                found = directory->MakeFile(part + strlen(part) + 1, data, size);
            }
        }
    }
    free(copy);
    return found;
}
