// Destructors of engine classes that empty a list or set of owned objects.
// The classes are partial: only what the destructors touch is declared.

#include "vicontainers.h"
#include "vimap.h"

extern "C" void free(void *);
extern "C" void *memset(void *, int, unsigned int);

class VIMatrix44 {
public:
    ~VIMatrix44();

    char pad[0x40];
};

struct VIMaterial {
    int id;
};
class VISurface;
class VIPrimBuffer;
class VIColorBuffer;
class VIMaterialPal;
class VIRFont;
struct VIRasterMaterialLRU {
    int id;
};

class VIRaster {
public:
    ~VIRaster();
    void Close();

    char pad0[0x44B0];
    VIMatrix44 matrix44B0;                      // 0x44B0
    VIMatrix44 matrix44F0;                      // 0x44F0
    char pad4530[0x4B78 - 0x4530];
    VIPool<VIPrimBuffer *> primPool;            // 0x4B78
    VIList<VIPrimBuffer *> primList;            // 0x4B90
    VIPool<VIColorBuffer *> colorPool;          // 0x4B9C
    VIPool<VISurface *> surfacePool;            // 0x4BB4
    VIList<VISurface *> surfaces;               // 0x4BCC
    VIList<VIMaterial> materials;               // 0x4BD8
    VIPool<VIMaterialPal *> palettes;           // 0x4BE4
    VIPool<VIRasterMaterialLRU> lru;            // 0x4BFC
    char pad4C14[0x4C34 - 0x4C14];
    VIPool<VIRFont *> fonts;                    // 0x4C34
};

VIRaster::~VIRaster()
{
    Close();
}

class VIFlatFile {
public:
    char *data;                                 // 0x0
    char *names;                                // 0x4
    int handle;                                 // 0x8
    int size;                                   // 0xC

    virtual ~VIFlatFile()
    {
        if (data) {
            free(data);
            data = 0;
        }
        if (names) {
            free(names);
            names = 0;
        }
        handle = -1;
        size = 0;
    }
    virtual void Dummy();
};

class VIFlatFileDirectory : public VIFlatFile {
public:
    virtual ~VIFlatFileDirectory();

    char pad14[4];
    VIList<VIFlatFile *> files;                 // 0x18
};

// Retail keeps this in s2 and the list address in s3 (swapped here).
#ifdef NONMATCHING
VIFlatFileDirectory::~VIFlatFileDirectory()
{
    for (int it = files.Begin(); it != files.End();) {
        VIFlatFile *file = *(VIFlatFile **)it;
        it = files.Erase(it);
        delete file;
    }
}
#endif

class VIGUIDataModel {
public:
    char pad0[0x24];
    virtual ~VIGUIDataModel();
};

class VIGUIObject {
public:
    char data[0x20];                            // 0x0
    int f20;
    int f24;
    VIGUIDataModel *model;                      // 0x28
    char pad2C[4];
    short h30;
    short h32;
    char pad34[6];
    short h3A;
    short h3C;
    char pad3E[0x94 - 0x3E];

    virtual void Dummy();
    virtual ~VIGUIObject();
};

class VIGUIStringDataModel {
public:
    ~VIGUIStringDataModel();

    char pad[0x30];
};

class VIGUIText : public VIGUIObject {
public:
    virtual ~VIGUIText() {}

    char pad98[0xCC - 0x98];
    VIGUIStringDataModel strings;               // 0xCC
};

class VIGUIComboBox : public VIGUIText {
public:
    virtual ~VIGUIComboBox();

    char padFC[0x104 - 0xFC];
    VIList<char *> items;                       // 0x104
    char pad110[0x12C - 0x110];
    char *buffer;                               // 0x12C
};

VIGUIComboBox::~VIGUIComboBox()
{
    for (int it = items.Begin(); it != items.End();) {
        char *item = *(char **)it;
        int next = items.Erase(it);
        if (item)
            free(item);
        it = next;
    }
    if (buffer) {
        free(buffer);
        buffer = 0;
    }
}

class VIWnd {
public:
    VISet<VIWnd *> children;                    // 0x0
    char pad14[0x20 - sizeof(VISet<VIWnd *>)];

    virtual ~VIWnd();
    void RemoveChild(VIWnd *child);
    VIWnd *Child(int i)
    {
        VISet<VIWnd *>::Node *node = &children.nodes[i];
        return node->key;
    }
};

VIWnd::~VIWnd()
{
    for (int it = children.Begin(); it != children.End();) {
        int next = children.Next(it);
        VIWnd *child = Child(it);
        it = next;
        RemoveChild(child);
        delete child;
    }
}

class VIGUISelectionGrid {
public:
    int columns;                                // 0x0
    int rows;                                   // 0x4
    int f8;
    int fC;
    char **items;                               // 0x10

    virtual void Dummy();
    virtual ~VIGUISelectionGrid();

    void Clear()
    {
        if (items) {
            for (int i = 0; i < columns; i++) {
                if (items[i]) {
                    delete[] items[i];
                    items[i] = 0;
                }
            }
            delete[] items;
        }
        rows = -1;
        columns = -1;
        f8 = 0;
        fC = 0;
        items = 0;
    }
};

// NONMATCHING: the inner loop is laid out differently.
// Not exact, and not listed: it stands here because the description of the type (__tf...) comes with it, and that is exact.
VIGUISelectionGrid::~VIGUISelectionGrid()
{
    Clear();
}

VIGUIObject::~VIGUIObject()
{
    memset(data, 0, sizeof(data));
    f20 = 0;
    f24 = 0;
    if (model) {
        delete model;
        model = 0;
    }
    h30 = 0;
    h32 = 0;
    h3A = 0;
    h3C = 0;
}
