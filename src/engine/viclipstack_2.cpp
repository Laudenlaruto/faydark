// srs/VIClipStack: popping a level. A partial class.

struct VIClipStackEntry {
    int planes;                     // 0x00
    int unknown4;
    int points;                     // 0x08
    int unknownC;
};

class VIClipStack {
public:
    int Pop();

    int depth;                      // 0x00
    int unknown4;
    VIClipStackEntry *entries;      // 0x08
    int numPoints;                  // 0x0C
    int unknown10[2];
    int numPlanes;                  // 0x18
};

int VIClipStack::Pop()
{
    int n = depth - 1;
    numPoints -= entries[n].points;
    numPlanes -= entries[n].planes;
    depth = n;
    return 0;
}
