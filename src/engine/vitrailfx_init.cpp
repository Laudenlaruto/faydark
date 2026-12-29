// srs/VITrailFx: Init, and the pool of trails. The classes are partial.
#include "vicolor.h"
#include "vilist.h"

void *operator new[](unsigned int size) throw();

class VIRaster;
class VIDictionary;

class VIVect3 {
public:
    VIVect3() { x = 0.0f; y = 0.0f; z = 0.0f; }

    float x, y, z;
};

class VIRaster {
public:
    int ReleaseMaterial(int index, VIDictionary &dictionary);
};

class VITrailFx : public VILNode {
public:
    struct SEGMENT : public VILNode {
        VIVect3 edges[2];       // 0x10
        VIColor32F colors[2];   // 0x28
        float age;              // 0x48
    };

    ~VITrailFx();
    int Init(long newID, int count, float newLife);
    int Clear();

    long id;                    // 0x10
    float life;                 // 0x18
    VILList active;             // 0x1C
    VILList unused;             // 0x28
    SEGMENT *segments;          // 0x34
};

extern VITrailFx *sTrailFxPool;
extern int sMaterialHandle_0118E7D8;

int VITrailFx::Init(long newID, int count, float newLife)
{
    Clear();
    id = newID;
    life = newLife;
    segments = new SEGMENT[count];
    for (int i = 0; i < count; i++)
        unused.AddTail(&segments[i]);
    return 0;
}

int VITrailFxClear(VIRaster &raster, VIDictionary &dictionary)
{
    if (sTrailFxPool)
        delete[] sTrailFxPool;
    if (sMaterialHandle_0118E7D8 != -1) {
        raster.ReleaseMaterial(sMaterialHandle_0118E7D8, dictionary);
        sMaterialHandle_0118E7D8 = -1;
    }
    return 0;
}
