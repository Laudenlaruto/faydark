// VIWalkCamera: a way round what stands between the camera and the one it follows. The classes are partial.
#define VIWALKCONTROL_1A0
#include "viwalkcontrol.h"
#include "viwalkcollide.h"

extern "C" float fmodf(float number, float divisor);

#define PI 3.1415926f

class VIWalkCameraFilter : public VISceneFilter {
public:
    virtual int Accept(int what);
};

// Where the camera is and how it moves. The next one is worked out from the last one.
struct VIWalkCameraState {
    long time;                  // 0x00
    int flags;                  // 0x08: 1: it turns, 2: no way, 4: too near, 8: it pitches
    VIVect3 orbit;              // 0x0C: the angles round the one it follows
    VIVect3 orbitSpeed;         // 0x18
    VIVect3 orbitForce;         // 0x24
    float distance;             // 0x30
    float distanceSpeed;        // 0x34
    float distanceForce;        // 0x38
    VIVect3 location;           // 0x3C
    float newAngle;             // 0x48
    float newPitch;             // 0x4C
};

class VIWalkCamera : public VIWalkControl {
public:
    int FindOrbitAngle(float angle, VIScene &scene, float &found);
    int FindBestOrbitAngle(float angle, VIScene &scene, float &found);

    VIWalkCameraState next;     // 0x1A0
    int unknown1F0[2];
    VIWalkCameraState last;     // 0x1F8
    int unknown248[10];
    float cameraRadius;         // 0x270
    float eyeHeight;            // 0x274
};

// The first of eight directions where nothing is in the way. 0: there is none.
int VIWalkCamera::FindOrbitAngle(float angle, VIScene &scene, float &found)
{
    int i;
    VIVect3 from;
    VIVect3 to;
    VIVect3 direction;
    float angles[8];
    VICollSphere sphere;
    VIWalkCameraFilter filter;
    angles[0] = angle;
    angles[1] = fmodf(angle + PI / 4.0f, 2.0f * PI);
    angles[2] = fmodf(angle - PI / 4.0f, 2.0f * PI);
    angles[3] = fmodf(angle + PI / 2.0f, 2.0f * PI);
    angles[4] = fmodf(angle - PI / 2.0f, 2.0f * PI);
    angles[5] = fmodf(angle + 3.0f * PI / 4.0f, 2.0f * PI);
    angles[6] = fmodf(angle - 3.0f * PI / 4.0f, 2.0f * PI);
    angles[7] = fmodf(angle + PI, 2.0f * PI);
    found = angles[0];
    for (i = 0; i < 8; i++) {
        from = lastLocation;
        from[1] += eyeHeight;
        direction.HPR(angles[i], -last.orbit[1], 0.0f);
        to = lastLocation;
        to[1] += eyeHeight;
        to.AddScaled(direction, last.distance);
        from[1] += lastLift;
        to[1] += lastLift;
        if (sphere.Init(from, to, cameraRadius) < 0)
            return -1;
        filter.Init(sceneMask);
        if (!scene.Collide(sphere, filter)) {
            found = angles[i];
            break;
        }
    }
    return i != 8;
}

// The first of eight directions where nothing is in the way, or the one where it is the farthest away.
int VIWalkCamera::FindBestOrbitAngle(float angle, VIScene &scene, float &found)
{
    VIVect3 from;
    VIVect3 to;
    VIVect3 direction;
    float angles[8];
    int best = -1;
    float farthest = 0.0f;
    int i;
    VICollSphere sphere;
    VIWalkCameraFilter filter;
    angles[0] = angle;
    angles[1] = fmodf(angle + PI / 4.0f, 2.0f * PI);
    angles[2] = fmodf(angle - PI / 4.0f, 2.0f * PI);
    angles[3] = fmodf(angle + PI / 2.0f, 2.0f * PI);
    angles[4] = fmodf(angle - PI / 2.0f, 2.0f * PI);
    angles[5] = fmodf(angle + 3.0f * PI / 4.0f, 2.0f * PI);
    angles[6] = fmodf(angle - 3.0f * PI / 4.0f, 2.0f * PI);
    angles[7] = fmodf(angle + PI, 2.0f * PI);
    for (i = 0; i < 8; i++) {
        from = lastLocation;
        from[1] += eyeHeight;
        direction.HPR(angles[i], -last.orbit[1], 0.0f);
        to = lastLocation;
        to[1] += eyeHeight;
        to.AddScaled(direction, last.distance);
        from[1] += lastLift;
        to[1] += lastLift;
        if (sphere.Init(from, to, cameraRadius) < 0)
            return -1;
        filter.Init(sceneMask);
        if (!scene.Collide(sphere, filter)) {
            best = i;
            break;
        }
        if (best == -1 || sphere.GetHitDistance() > farthest) {
            farthest = sphere.GetHitDistance();
            best = i;
        }
    }
    found = angles[best];
    return 0;
}
