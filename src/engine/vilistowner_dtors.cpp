// Destructors of engine classes that empty a list or set of owned objects.
// The classes of the renderer are partial: only what the destructor touches is declared.
#pragma implementation "viwnd.h"
#pragma implementation "viguiobject.h"
#include "viwnd.h"
#include "viguicombobox.h"

extern "C" void free(void *);
extern "C" void *memset(void *, int, unsigned int);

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

VIGUIComboBox::~VIGUIComboBox()
{
    for (int it = options.Begin(); it != options.End();) {
        char *item = *(char **)it;
        int next = options.Erase(it);
        if (item)
            free(item);
        it = next;
    }
    if (action) {
        free(action);
        action = 0;
    }
}

VIWnd::~VIWnd()
{
    for (int it = children.Begin(); it != children.End();) {
        int next = children.Next(it);
        VIWnd *child = children[it];
        it = next;
        RemoveChild(child);
        delete child;
    }
}

VIGUIObject::~VIGUIObject()
{
    memset(name, 0, sizeof(name));
    type = GUITYPE_OBJECT;
    renderer = 0;
    if (model) {
        delete model;
        model = 0;
    }
    x = 0;
    y = 0;
    width = 0;
    height = 0;
}
