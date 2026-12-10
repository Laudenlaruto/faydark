// Vehicle::backupJustForces (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
struct Point3 {
    float x, y, z;
};

class Vehicle {
public:
    char pad000[0x2A0];
    float step;                 // 0x2A0
    char pad2A4[0x4A4 - 0x2A4];
    Point3 pos;                 // 0x4A4: stepped back by the force added since the last backup
    Point3 spin;                // 0x4B0
    char pad4BC[0x4C8 - 0x4BC];
    Point3 inertia;             // 0x4C8
    char pad4D4[0x7C8 - 0x4D4];
    Point3 torqueAcc;           // 0x7C8
    Point3 forceAcc;            // 0x7D4
    char pad7E0[0x874 - 0x7E0];
    int backedUp;               // 0x874
    void backupJustForces();
};

#ifdef NONMATCHING
// 9/65 aligned, 0x108 vs 0x104: retail keeps the force * step temp in registers (stored to the stack, not reloaded) and
// loads the 1/60 constant once up front; with pointer helpers the temp is reloaded, with by-value helpers the frame grows
static inline void scale(Point3 *out, Point3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static inline void sub(Point3 *a, Point3 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

// Takes back what the accumulated force and torque did to position and spin, once, and clears them.
void Vehicle::backupJustForces()
{
    if (!backedUp) {
        Point3 f, d;
        scale(&f, &forceAcc, step);
        scale(&d, &f, 0.016666666f);
        backedUp = 1;
        sub(&pos, &d);
        forceAcc.z = 0;
        float tx = torqueAcc.x * inertia.x * 0.016666666f;
        float ty = torqueAcc.y * inertia.y * 0.016666666f;
        float tz = torqueAcc.z * inertia.z * 0.016666666f;
        torqueAcc.z = 0;
        torqueAcc.y = 0;
        torqueAcc.x = 0;
        spin.x -= tx;
        spin.y -= ty;
        spin.z -= tz;
        forceAcc.y = 0;
        forceAcc.x = 0;
    }
}
#endif
