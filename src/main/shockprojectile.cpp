// Unit main/ShockProjectile.
#include "gameobject.h"

// Whether obj is already one of the targets this bolt has chained to.
int ShockProjectile::alreadyChained(GameObject *obj)
{
    ShockChainLink *node = chain;
    int result = 0;
    if (node) {
        do {
            result = 1;
            if (node->target == obj)
                return result;
            node = node->next;
        } while (node);
    }
    return 0;
}
