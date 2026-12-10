// Vehicle::getClosestSeat (unit main/Vehicle), on its own: the shared Vehicle header does not declare it.
// NONMATCHING draft, 54/56 aligned: retail loads bestDist ($f20) before the loop test and puts `li s4,-1` in its delay slot; the
// permuter (5 min) found nothing.
#ifdef NONMATCHING
struct Point3 {
    float x, y, z;
};

extern const float D_00482270;
extern "C" float sqrtf(float);

class Vehicle {
public:
    char pad000[0x3C0];
    int seatKey[4];             // 0x3C0
    int seatCount;              // 0x3D0

    void getSeatPosition(int seat, Point3 *pos);
    int getClosestSeat(Point3 *from);
};

// The nearest free seat (seat 0, the driver's, is never offered), -1 when none is free.
int Vehicle::getClosestSeat(Point3 *from)
{
    float bestDist = D_00482270;
    int best = -1;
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
#endif
