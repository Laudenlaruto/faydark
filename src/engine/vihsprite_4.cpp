// srs/VIHSprite.

struct VIHSpriteTrigger {
    int id;
    int unknown4[3];
};

#include "vicontainers.h"

class VIHSprite {
public:
    int FindTrigger(int id, int &index);
    char unknown0[0x58];
    VIArray<VIHSpriteTrigger> triggers;
};

int VIHSprite::FindTrigger(int id, int &index)
{
    VIArray<VIHSpriteTrigger> &list = triggers;
    for (int i = 0; i < list.size; i++) {
        if (list[i].id == id) {
            index = i;
            return 1;
        }
    }
    return 0;
}
