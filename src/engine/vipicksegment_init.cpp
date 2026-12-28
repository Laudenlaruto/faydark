// VIPickSegment: a line to pick things with. The class is partial.

class VIVect3 {
public:
    VIVect3() { x = 0.0f; y = 0.0f; z = 0.0f; }
    VIVect3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    VIVect3(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; }
    VIVect3 &operator=(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; return *this; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    float x, y, z;
};

class VIVect4 {
public:
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }

    float x, y, z, w;
};

class VIPickSegment {
public:
    int Init(const VIVect3 &from, const VIVect3 &to);
    int Precalc();
    VIVect3 GetHitNormal();

    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    char pad18[64 - 24];
    VIVect3 normal;             // 0x40
    VIVect4 plane;              // 0x4C
};

int VIPickSegment::Init(const VIVect3 &from, const VIVect3 &to)
{
    start = from;
    end = to;
    normal.Set(0.0f, 0.0f, 0.0f);
    plane.Set(0.0f, 0.0f, 0.0f, 1.0f);
    return Precalc() < 0 ? -1 : 0;
}

VIVect3 VIPickSegment::GetHitNormal()
{
    return normal;
}
