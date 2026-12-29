// VIScene: how much light comes in from outdoors where the camera is, and the next buffer of colours of its lighting. The classes are partial.
#include "vimath.h"
#include "vicontainers.h"
#define VISCENEFILTER_TABLE
#define VISCENEFILTER_CTOR
#include "viscenefilter.h"

class VIColor32F {
public:
    float r, g, b, a;
};

class VIPickSegment {
public:
    VIPickSegment();
    int Init(const VIVect3 &from, const VIVect3 &to);
    const VIColor32F &GetHitColor();

    int unknown0[24];
};

class VISceneOutdoorsFilter : public VISceneFilter {
public:
    VISceneOutdoorsFilter() {}
    virtual int FilterActor(VIScene &scene, int actor);
};

class VIStaticLighting {
public:
    int unknown0[2];
    VIArray<int> buffers;       // 0x08
};

class VICamera {
public:
    int unknown0[7];
    VIVect3 location;           // 0x1C
};

class VIScene {
public:
    int CalcOutdoorsIntensity(VICamera &camera);
    int GetNextColorBuffer();
    int Pick(VIPickSegment &segment, VISceneFilter &filter);

    char unknown0[0x42C];
    VIPool<VIStaticLighting *> lightings;   // 0x042C
    int lighting;               // 0x0444: -1 for none
    int colorBuffer;            // 0x0448
    int unknown44C[13];
    long time;                  // 0x0480
    char unknown488[0x1AB8 - 0x488];
    long outdoorsTime;          // 0x1AB8: 0 before the first time
    float outdoors;             // 0x1AC0
};

int VIScene::CalcOutdoorsIntensity(VICamera &camera)
{
    VIVect3 from;
    VIVect3 to;
    VIPickSegment segment;
    VISceneOutdoorsFilter filter;
    from = camera.location;
    to = from;
    to[1] -= 15.0f;
    segment.Init(from, to);
    if (Pick(segment, filter)) {
        if (outdoorsTime) {
            float step = (int)(time - outdoorsTime) * 0.001f * 0.2f;
            float change = segment.GetHitColor().a - outdoors;
            change = change < -step ? -step : change;
            change = change > step ? step : change;
            outdoorsTime = time;
            outdoors += change;
        } else {
            outdoors = segment.GetHitColor().a;
            outdoorsTime = time;
        }
    }
    return 0;
}

int VIScene::GetNextColorBuffer()
{
    if (lighting != -1) {
        VIArray<int> &buffers = lightings[lighting]->buffers;
        colorBuffer++;
        if (colorBuffer < buffers.size)
            return buffers[colorBuffer];
        return -1;
    }
    return -1;
}
