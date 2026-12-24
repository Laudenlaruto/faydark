// Vehicle::addPassenger (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 128/132 aligned, one instruction over: retail shares one `li a1,1` for the seatKey2 and f408 stores and the vfnA0
// argument; we load the stored 1 into a2 and the argument 1 again into a1 (getClosestSeat is inlined, as in retail).
#ifdef NONMATCHING
#include "player.h"
#include "math3d.h"

extern "C" float sqrtf(float);
extern "C" void *memset(void *, int, unsigned);
extern int frameNm;

struct PlayerSlot {
    char pad0000[0x5570];
    Player *creature;           // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];

class Vehicle : public GameObject {
public:
    virtual void vfn88();       // 0x88
    virtual void vfn90();       // 0x90
    virtual void vfn98();       // 0x98
    virtual void vfnA0(int on); // 0xA0: hands the driver the controls
    char pad_vehicle[0x3BC - sizeof(GameObject)];
    int driver;                 // 0x3BC: who sits at the wheel, -1 for nobody
    int seatKey[4];             // 0x3C0: who sits in each seat
    int seatCount;              // 0x3D0
    int passengers;             // 0x3D4
    int seatKey2[4];            // 0x3D8
    char pad3E8[0x3EC - 0x3E8];
    int boardedFrame[4];        // 0x3EC: frame each player got in
    int f3FC;
    char pad400[0x408 - 0x400];
    int f408;                   // 0x408
    char pad40C[0x864 - 0x40C];
    int locked;                 // 0x864
    void getSeatPosition(int seat, Point3 *out);
    int getClosestSeat(Point3 *from);
    void addPassenger(int who);
};

inline int Vehicle::getClosestSeat(Point3 *from)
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

// Seats `who` (-1 empties every seat): at the wheel if it is free, otherwise in the free seat nearest to them.
void Vehicle::addPassenger(int who)
{
    if (who == -1) {
        passengers = 0;
        int none = -1;
        for (int i = 3; i >= 0; i--)
            seatKey[i] = none;
        memset(boardedFrame, 0, 0x10);
        return;
    }
    int seat;
    if (driver == -1 && locked == 0)
        seat = 0;
    else
        seat = getClosestSeat(&player[who].creature->pos);
    seatKey[seat] = who;
    passengers++;
    seatKey2[seat] = 1;
    if (driver == -1 && locked == 0) {
        f408 = 1;
        driver = who;
        vfnA0(1);
    }
    boardedFrame[who] = frameNm;
    Player *p = player[who].creature;
    p->f530 = (int)this;
    p->f578 = (PlayerState)0x10;
}
#endif
