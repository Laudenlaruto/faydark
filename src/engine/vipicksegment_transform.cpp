// VIPickSegment::Init: another line, moved into the space of a matrix. The class is partial.
#include "vimath.h"

struct VIPickHit {
    float value[4];
};

class VIPickSegment {
public:
    int Init(const VIPickSegment &segment, const VIMatrix44 &m);
    int Precalc();

    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    int unknown18[8];
    float f38;                  // 0x38
    int f3C;                    // 0x3C
    VIVect3 normal;             // 0x40
    VIPickHit hit;              // 0x4C
};

int VIPickSegment::Init(const VIPickSegment &segment, const VIMatrix44 &m)
{
    VIVect4 from;
    VIVect4 to;
    from = segment.start * m;
    to = segment.end * m;
    start[0] = from[0];
    start[1] = from[1];
    start[2] = from[2];
    end[0] = to[0];
    end[1] = to[1];
    end[2] = to[2];
    m.SubMatrixMul(segment.normal, normal);
    normal.Normalize();
    hit = segment.hit;
    if (Precalc() < 0)
        return -1;
    f38 = segment.f38;
    f3C = segment.f3C;
    return 0;
}
