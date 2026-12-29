// srs/VITrailFx: the material and the pool of the trails. The classes are partial.

class VIDictionary;
enum VIMaterialFillType { VIFILL_SOLID };
enum VIAlphaBlendMode { VIBLEND_NONE, VIBLEND_ADD };

class VIMaterial {
public:
    int Init(int layers);
    int SetLayerFillType(int layer, VIMaterialFillType type);
    int SetLayerModulate(int layer, int on);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    int SetDither(int on);
    int SetZWrite(int on);
    int SetZTest(int on);
};

class VIRaster {
public:
    int CreateMaterial(int hold);
    VIMaterial &Material(int index);
};

class VILNode {
public:
    VILNode *next;              // 0x00
    VILNode *previous;          // 0x04
};

class VILList {
public:
    VILList();
    ~VILList();
    void Init();
    void AddTail(VILNode *node);

    VILNode *head;              // 0x00
    VILNode *tail;              // 0x04
    VILNode *last;              // 0x08
};

class VITrailFx : public VILNode {
public:
    VITrailFx();
    ~VITrailFx();

    int unknown8[12];
};

void *operator new[](unsigned int size) throw();

extern int sMaterialHandle_0118E7D8;
extern VITrailFx *sTrailFxPool;
static VILList sFreeTrailFx;
static VILList sActiveTrailFx;
static VILList sInactiveTrailFx;

int VITrailFxInit(VIRaster &raster, VIDictionary &dictionary)
{
    sMaterialHandle_0118E7D8 = raster.CreateMaterial(0);
    if (sMaterialHandle_0118E7D8 == -1)
        return -1;
    VIMaterial &material = raster.Material(sMaterialHandle_0118E7D8);
    material.Init(1);
    material.SetLayerFillType(0, VIFILL_SOLID);
    material.SetLayerModulate(0, 1);
    material.SetDither(0);
    material.SetLayerBlendMode(0, VIBLEND_ADD);
    material.SetZWrite(0);
    material.SetZTest(1);
    sFreeTrailFx.Init();
    sActiveTrailFx.Init();
    sInactiveTrailFx.Init();
    sTrailFxPool = new VITrailFx[16];
    for (int i = 0; i < 16; i++)
        sFreeTrailFx.AddTail(&sTrailFxPool[i]);
    return 0;
}
