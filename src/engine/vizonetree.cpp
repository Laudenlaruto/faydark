// srs/VIZoneTree.

#include "vicontainers.h"

class VIZoneNode {
    int unknown0;
};

class VIZoneLeaf {
    int unknown0;
};

class VIZoneTree {
public:
    VIZoneTree();
    VIArray<VIZoneNode> nodes;
    VIArray<VIZoneLeaf> leaves;
};

VIZoneTree::VIZoneTree()
{
}
