// Vehicle::scalePatchLimit (unit main/Vehicle), on its own: the shared Vehicle header does not declare it.
extern "C" float sqrtf(float);

struct Point3 {
    float x, y, z;
};

class Vehicle {
public:
    char pad000[0x2FC];
    float patchBase;            // 0x2FC
    char pad300[0x66C - 0x300];
    float wheelAxis[4][3];      // 0x66C: per wheel (12 bytes each)
    float scalePatchLimit(int wheel, Point3 *dir);
};

// How far a patch limit scales for a direction: the base plus the rest weighted by how well dir lines up with the wheel's axis.
float Vehicle::scalePatchLimit(int wheel, Point3 *dir)
{
    Point3 d = *dir;
    float base = patchBase;
    float rest = 1.0f - base;
    float inv = 1.0f / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    d.x *= inv;
    d.y *= inv;
    d.z *= inv;
    Point3 *axis = (Point3 *)&wheelAxis[wheel];
    double dot = axis->x * d.x + axis->y * d.y + axis->z * d.z;
    if (dot < 0)
        dot = -dot;
    return base + rest * (float)dot;
}
