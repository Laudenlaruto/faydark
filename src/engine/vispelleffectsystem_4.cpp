// srs/VISpellEffectSystem.
#include "vilist.h"


class VISpellEffectSystem {
public:
    VILNode *NewPlayback();
    char unknown0[0x64];
    VILList used;
    VILList free;
};

VILNode *VISpellEffectSystem::NewPlayback()
{
    VILNode *node = free.RemHead();
    if (node)
        used.AddTail(node);
    return node;
}
