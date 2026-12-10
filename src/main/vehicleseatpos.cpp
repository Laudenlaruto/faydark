// Vehicle::getSeatPosition (unit main/Vehicle), on its own: the shared Vehicle header does not declare the seat offsets.
#include "math3d.h"

void matRot(Matrix33 *m, int axis, short ang);

// What sits in a seat: its turn angles (degrees) and where it sits relative to the seat.
struct Rider {
    char pad000[0x118];
    float angle;                // 0x118
    float tilt;                 // 0x11C
    Point3 offset;              // 0x120
};

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x45C - 0x1C];
    Matrix33 orient;            // 0x45C
    char pad480[0x78C - 0x480];
    Point3 seatOffset[4];       // 0x78C: per seat, relative to the vehicle
    char pad7BC[0x828 - 0x7BC];
    Rider *riders[4];           // 0x828: per seat
    void getSeatPosition(int seat, Point3 *out);
};

// Where a seat is in the world: its offset turned by the vehicle's orientation, plus the rider's own offset turned by the
// rider's angles on top of it.
static inline void addTo(Point3 *a, Point3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void Vehicle::getSeatPosition(int seat, Point3 *out)
{
    Point3 p;
    if (riders[seat]) {
        Point3 body;
        Matrix33 m = orient;
        matTransform(&body, &m, &seatOffset[seat]);
        matRot(&m, 2, (short)(int)(riders[seat]->angle * 0.0055555553f * 32767.0f));
        matRot(&m, 0, (short)(int)(riders[seat]->tilt * 0.0055555553f * 32767.0f));
        matTransform(&p, &m, &riders[seat]->offset);
        addTo(&p, &body);
    } else {
        matTransform(&p, &orient, &seatOffset[seat]);
    }
    Point3 *at = &pos;
    out->x = at->x + p.x;
    out->y = at->y + p.y;
    out->z = at->z + p.z;
}
