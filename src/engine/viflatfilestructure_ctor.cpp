// VIFlatFileStructure: the root directory, "/".
#include "vicontainers.h"

extern "C" {
char *strdup(const char *s);
void free(void *p);
}
#define strdup __wrap_strdup
extern "C" char *__wrap_strdup(const char *s);

class VIFlatFile {
public:
    VIFlatFile() : name(0), f4(0), f8(-1), type(2) {}
    void SetName(const char *newName)
    {
        if (newName) {
            if (name)
                free(name);
            name = strdup(newName);
        }
    }

    char *name;                 // 0x00
    int f4;
    int f8;
    int type;                   // 0x0C
    virtual void Update();
};

class VIFlatFileDirectory : public VIFlatFile {
public:
    VIFlatFileDirectory() { f14 = 0; }
    virtual void Update();

    int f14;
    VIList<VIFlatFile *> files; // 0x18
};

class VIFlatFileStructure {
public:
    VIFlatFileStructure();

    VIFlatFileDirectory root;
};

VIFlatFileStructure::VIFlatFileStructure()
{
    root.SetName("/");
}
