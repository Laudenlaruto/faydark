// VILightning: where it goes, how it changes, and drawing it. The classes are partial.
#include "vimath.h"

extern "C" {
int rand(void);
void *memcpy(void *to, const void *from, unsigned int size);
}

extern int sMaterialHandle_0118F2B4;

class VIRaster {
public:
    int SetMaterial(int material);
};

struct VIBoltHarmonic {
    int f0;
    VIVect3 samples[2][17];     // 0x004
    int unknown19C[4];
};

class VIBolt {
public:
    void Reset();
    void Update(int time, VIVect3 &from, VIVect3 &to, VIMatrix44 &matrix);

    VIBoltHarmonic harmonics[3];    // 0x000
    VIVect3 points[17];         // 0x504
    VIMatrix44 matrix;          // 0x5D0
};

class VILightning {
public:
    void SetLocation(const VIVect3 &from, const VIVect3 &to);
    void Update(int ms);
    void Render(VIRaster &raster);
    void RenderBoltVertices(VIRaster &raster, VIVect3 *points, int age);

    // What was drawn some time ago: it fades.
    struct Trace {
        int count;              // 0x000
        VIVect3 points[4][17];  // 0x004
    };

    VIVect3 start;              // 0x0000
    VIVect3 end;                // 0x000C
    int unknown18[2];
    VIMatrix44 matrix;          // 0x0020: the bolt goes along one of the axes
    int time;                   // 0x0060: until the next bolts
    int boltCount;              // 0x0064
    int unknown68[2];
    VIBolt bolts[4];            // 0x0070
    float color[4];             // 0x18B0
    int maxBranchCount;         // 0x18C0
    float brightness;           // 0x18C4
    float charge;               // 0x18C8
    int traceTime;              // 0x18CC: until the next trace
    int trace;                  // 0x18D0: the newest one
    int traceCount;             // 0x18D4
    Trace traces[3];            // 0x18D8
};

void VILightning::SetLocation(const VIVect3 &from, const VIVect3 &to)
{
    VIVect3 side;
    VIVect3 up(0.0f, 1.0f, 0.0f);
    VIVect3 way;
    start = from;
    end = to;
    way = to;
    way -= from;
    side = up ^ way;
    up = way ^ side;
    side.Normalize();
    up.Normalize();
    way.Normalize();
    matrix.row[0].x = side.x;
    matrix.row[0].y = side.y;
    matrix.row[0].z = side.z;
    matrix.row[0].w = 0.0f;
    matrix.row[1].x = up.x;
    matrix.row[1].y = up.y;
    matrix.row[1].z = up.z;
    matrix.row[1].w = 0.0f;
    matrix.row[2].x = way.x;
    matrix.row[2].y = way.y;
    matrix.row[2].z = way.z;
    matrix.row[2].w = 0.0f;
    matrix.row[3].x = 0.0f;
    matrix.row[3].y = 0.0f;
    matrix.row[3].z = 0.0f;
    matrix.row[3].w = 1.0f;
}

void VILightning::Update(int ms)
{
    int i;
    time -= ms;
    traceTime = traceTime - ms >? 0;
    if (time <= 0) {
        for (i = 1; i < 4; i++)
            if (i < boltCount)
                bolts[i].Reset();
        time = rand() % 351 >? 70;
        boltCount = rand() % (maxBranchCount + 1) + 1;
        if (boltCount == 1)
            time >>= 2;
    }
    for (i = 0; i < boltCount; i++) {
        if (i == 0)
            bolts[0].Update(ms, start, end, matrix);
        else
            bolts[i].Update(ms, bolts[0].points[i * 3], end, matrix);
    }
    brightness = charge;
    charge = charge - ms * 5 * 0.001f >? 0.0f;
}

void VILightning::Render(VIRaster &raster)
{
    int i;
    raster.SetMaterial(sMaterialHandle_0118F2B4);
    if (traceTime == 0) {
        trace = (trace + 1) % 3;
        traceTime = 30;
        traceCount = traceCount + 1 <? 3;
    }
    Trace &newest = traces[trace];
    newest.count = boltCount;
    for (i = 0; i < boltCount; i++)
        memcpy(newest.points[i], bolts[i].points, sizeof(bolts[i].points));
    for (i = 0; i < traceCount; i++) {
        Trace &old = traces[(trace - i + 3) % 3];
        for (int j = 0; j < old.count; j++)
            RenderBoltVertices(raster, old.points[j], 3 - i);
    }
}
