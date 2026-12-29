// Vehicle::removePassenger (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "player.h"
#include "math3d.h"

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
    virtual void vfnA0();       // 0xA0
    virtual void vfnA8();       // 0xA8: lets go of the driver's controls
    char pad_vehicle[0x328 - sizeof(GameObject)];
    float f328;                 // 0x328
    char pad32C[0x3BC - 0x32C];
    int driver;                 // 0x3BC: who sits at the wheel, -1 for nobody
    int seatKey[4];             // 0x3C0: who sits in each seat
    int seatCount;              // 0x3D0
    int passengers;             // 0x3D4
    int seatKey2[4];            // 0x3D8
    char pad3E8[0x408 - 0x3E8];
    int f408;                   // 0x408
    char pad40C[0x45C - 0x40C];
    Matrix33 orient;            // 0x45C
    void removePassenger(int who);
};

// Takes `who` out of their seat and sets them down: the driver is put 20 units ahead of the vehicle where there is room.
void Vehicle::removePassenger(int who)
{
    int found = 0;
    for (int i = 0; i < seatCount; i++) {
        if (seatKey[i] == who) {
            seatKey[i] = -1;
            found = 1;
            passengers--;
            seatKey2[i] = -1;
            player[who].creature->dismount();
            Player *p = player[who].creature;
            int isDriver = who == driver;
            p->vehicle = 0;
            if (isDriver) {
                Point3 at;
                at.x = orient.m[0] * 20.0f;
                at.y = orient.m[1] * 20.0f;
                at.z = orient.m[2] * 20.0f;
                Point3 *pp = &p->pos;
                at.x += pp->x;
                at.y += pp->y;
                at.z += pp->z;
                Point3 spot = objectFindEmptySpot(at, 0x30, 0x30, 0);
                Point3 held = spot;
                player[who].creature->pos = held;
                f408 = 0;
            }
            break;
        }
    }
    if (found) {
        if (who == driver) {
            vfnA8();
            driver = -1;
        }
        f328 = 30.0f;
    }
}
