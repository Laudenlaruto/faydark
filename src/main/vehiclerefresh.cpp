// Vehicle::refreshSettings (unit main/Vehicle), on its own: the shared Vehicle header does not declare it.
struct VEntry {                 // a vtable entry: the delta to add to `this`, then the function
    short delta;
    short index;
    void (*fn)(void *);
};

extern const float D_00482288;
extern const float D_0048228C;

class Vehicle {
public:
    char pad000[0x29C];
    float mass;                 // 0x29C
    float invMass;              // 0x2A0
    char pad2A4[0x374 - 0x2A4];
    float baseMass;             // 0x374
    float sizeX, sizeY, sizeZ;  // 0x378
    char pad384[0x4BC - 0x384];
    float inertiaA;             // 0x4BC
    float inertiaB;             // 0x4C0
    float inertiaC;             // 0x4C4
    float invInertiaA;          // 0x4C8
    float invInertiaB;          // 0x4CC
    float invInertiaC;          // 0x4D0
    void refreshSettings();
    void buildCollisionInfo();
};

// Reloads the mass and the box inertia (and their inverses) from the vehicle's base settings.
void Vehicle::refreshSettings()
{
    VEntry *e = (VEntry *)(*(char **)((char *)this + 0x48) + 0xE0);
    e->fn((char *)this + e->delta);
    float x = sizeX * D_00482288;
    float y = sizeY * D_00482288;
    float z = sizeZ * D_00482288;
    mass = baseMass;
    float x2 = x * x;
    float y2 = y * y;
    float z2 = z * z;
    float zy = z2 + y2;
    invMass = 1.0f / baseMass;
    float b = baseMass * (x2 + y2) * D_0048228C;
    float c = baseMass * (x2 + z2) * D_0048228C;
    float a = baseMass * zy * D_0048228C;
    inertiaB = b;
    inertiaC = c;
    float invA = 1.0f / a;
    inertiaA = a;
    invInertiaB = 1.0f / b;
    invInertiaC = 1.0f / c;
    invInertiaA = invA;
    buildCollisionInfo();
}
