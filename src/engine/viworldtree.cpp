// srs/VIWorldTree.

#include "vicontainers.h"

class VIWorldNode {
    int unknown0;
};

class VIWorldLeaf {
    int unknown0;
};

class VIWorldTree {
public:
    VIWorldTree();
    VIArray<VIWorldNode> nodes;
    VIArray<VIWorldLeaf> leaves;
    int f10;
};

VIWorldTree::VIWorldTree()
{
    f10 = 1;
}
