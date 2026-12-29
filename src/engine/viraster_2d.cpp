// VIRaster::Begin2D: from here on, what is drawn has its place on the screen. The class is partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 *to, const VIMatrix44 *from);

struct _sceDmaTag;

#define SPR_MODELVIEW ((VIMatrix44 *)0x70000000)
#define SPR_PROJECTION ((VIMatrix44 *)0x70000040)

class VIRaster {
public:
    int Begin2D();
    int UploadRasterMicro(_sceDmaTag **tag);
    int Store2D();

    int unknown0[4472];
    int matricesChanged;        // 0x45E0
    int unknown45E4[400];
    _sceDmaTag *dmaTag;         // 0x4C24
    int unknown4C28[9];
    int micro;                  // 0x4C4C: 1: the one for rasters is loaded
};

int VIRaster::Begin2D()
{
    VIMatrix44 matrix;
    if (micro != 1)
        UploadRasterMicro(&dmaTag);
    Store2D();
    matrix.Identity();
    sceVu0CopyMatrix(SPR_MODELVIEW, &matrix);
    matrix.row[3].z = -0.999999f;
    sceVu0CopyMatrix(SPR_PROJECTION, &matrix);
    matricesChanged = 1;
    return 0;
}
