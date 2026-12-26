// srs/VIHSprite: sibling walk. Only the members these functions touch.
#include "vimath.h"
#include "vicontainers.h"
#include "vielements.h"

class VIHSprite {
public:
    int Last(int i);

    char pad0[0x40];
    VIVector<VIHSpriteNode> nodes;              // 0x40
};

int VIHSprite::Last(int i)
{
    int p = 0x7FFFFFFF;
    int n = nodes[i].firstChild;
    if (n != -1) {
        do {
            p = n;
            n = nodes[p].nextSibling;
        } while (n != -1);
    }
    return p;
}
