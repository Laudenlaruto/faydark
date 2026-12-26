// srs/VIHSprite: trigger lookup and sibling walk. Only the members these functions touch.
#include "vimath.h"
#include "vicontainers.h"
#include "vielements.h"

class VIHSprite {
public:
    int FindTrigger(int id, int &index);
    int Last(int i);

    char pad0[0x40];
    VIVector<VIHSpriteNode> nodes;              // 0x40
    int unknown4C[3];
    VIArray<VIHSpriteTrigger> triggers;         // 0x58
};

int VIHSprite::FindTrigger(int id, int &index)
{
    for (int i = 0; i < triggers.size; i++) {
        if (triggers[i].first == id) {
            index = i;
            return 1;
        }
    }
    return 0;
}

int VIHSprite::Last(int i)
{
    int p = 0x7FFFFFFF;
    int n = nodes[i].firstChild;
    if (n != -1) {
        p = n;
        while ((n = nodes[p].nextSibling) != -1)
            p = n;
    }
    return p;
}
