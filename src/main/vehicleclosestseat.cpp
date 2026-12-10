// Vehicle::getClosestSeat (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"

extern "C" float sqrtf(float);

class Vehicle {
public:
    char pad000[0x3C0];
    int seatKey[4];             // 0x3C0: who sits in each seat, -1 for nobody
    int seatCount;              // 0x3D0
    void getSeatPosition(int seat, Point3 *out);
    int getClosestSeat(Point3 *from);
};

// The free passenger seat (never the driver's) nearest to `from` on the ground plane, or -1 when none is free.
int Vehicle::getClosestSeat(Point3 *from)
{
    int best = -1;
    float bestDist = 100000.0f;
    for (int i = 1; i < seatCount; i++) {
        if (seatKey[i] == -1) {
            Point3 p;
            getSeatPosition(i, &p);
            float dx = p.x - from->x;
            float dy = p.y - from->y;
            float d = sqrtf(dx * dx + dy * dy);
            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }
    return best;
}
