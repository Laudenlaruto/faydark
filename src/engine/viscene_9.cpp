// srs/VIScene. The class is partial: only the members these functions touch.

#include "vimath.h"

class VIScene {
public:
    int GetWorldGridOffset(int x, int z, VIVect3 &offset) const;
    char unknown0[0x1C];
    int f1C;
    int f20;
    float gridSize; // 0x24
};

int VIScene::GetWorldGridOffset(int x, int z, VIVect3 &offset) const
{
    if (f1C == 1 && f20 == 1) {
        offset.x = 0.0f; offset.y = 0.0f; offset.z = 0.0f;
    } else {
        offset.x = x * gridSize;
        offset.y = 0.0f;
        offset.z = z * gridSize;
    }
    return 0;
}
