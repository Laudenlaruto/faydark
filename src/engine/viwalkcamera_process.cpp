// VIWalkCamera: the camera that goes round the one it follows. The classes are partial.
#define VIWALKCONTROL_1A0
#define VIVECT3_COPY
#include "viwalkcontrol.h"

extern "C" {
float powf(float base, float exponent);
float fmodf(float number, float divisor);
}

#define PI 3.1415926f
#define DEGREES(n) ((n) * (3.1415926f / 180.0f))

class VIRaster;

class VIScene {
public:
    long GetTime();
    float CalcFarPlane(const VIVect3 &at);

    int unknown0[4839];
    VIRaster *raster;           // 0x4B9C
};

class VICamera {
public:
    int operator()(VIVect3 &at, VIVect3 &direction);
    int operator()(VIRaster &raster, VIVect3 &at, VIVect3 &direction, float farClip);
};

class VICameraEffect {
public:
    void Reset();
    void Update(float seconds);
    void Apply(VIVect3 &at, VIVect3 &direction);

    int unknown0;
};

enum VIWalkCameraMode { VIWALKCAMERA_0, VIWALKCAMERA_1, VIWALKCAMERA_2, VIWALKCAMERA_3 };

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
    int SetLocation(const VIVect3 &place, const VIVect3 &turn, VICamera &camera, VIScene &scene);
    int Process(VICamera &camera, VIScene &scene, int farPlane);
    int UpdateCameraPhysics(float seconds);
    int SetCamera(VICamera &camera, VIScene &scene, int farPlane);
    int InitCameraIntermediate(VIScene &scene);
    int Init(const VIVect3 &place, const VIVect3 &turn, VICamera &camera, VIScene &scene);
    int MoveCamera(VIScene &scene);
    int ClearCameraForces();

    VIWalkCameraState next;     // 0x1A0
    float orbitPower;           // 0x1F0
    float distancePower;        // 0x1F4
    VIWalkCameraState last;     // 0x1F8
    int collides;               // 0x248
    float height0;              // 0x24C: over the place, in mode 0
    float orbitRate;            // 0x250
    float distanceRate;         // 0x254
    float orbitDrag;            // 0x258
    float distanceDrag;         // 0x25C
    float nearestDistance;      // 0x260
    float farthestDistance;     // 0x264
    float orbitPitch;           // 0x268
    float highPitch;            // 0x26C
    float cameraRadius;         // 0x270
    float eyeHeight;            // 0x274
    float lookHeight;           // 0x278
    VIWalkCameraMode mode;      // 0x27C
    float turnRate;             // 0x280
    float zoomRate;             // 0x284
    float nearest;              // 0x288
    VICameraEffect effect;      // 0x28C
};

int VIWalkCamera::SetLocation(const VIVect3 &place, const VIVect3 &turn, VICamera &camera, VIScene &scene)
{
    VIWalkControl::SetLocation(place, turn, scene);
    last.time = scene.GetTime();
    last.flags = 0;
    last.orbit[0] = 0.0f;
    last.orbit[1] = orbitPitch;
    last.orbitSpeed.Set(0.0f, 0.0f, 0.0f);
    last.orbitForce.Set(0.0f, 0.0f, 0.0f);
    last.distanceSpeed = 0.0f;
    last.distanceForce = 0.0f;
    last.location = place;
    last.newAngle = 0.0f;
    last.newPitch = 0.0f;
    next = last;
    InitCameraIntermediate(scene);
    SetCamera(camera, scene, 0);
    return 0;
}

int VIWalkCamera::Process(VICamera &camera, VIScene &scene, int farPlane)
{
    VIWalkControl::Process(0, scene);
    if (mode == VIWALKCAMERA_3) {
        float pitch;
        float roll;
        VIVect3 way;
        way = next.location;
        way -= location;
        way[1] = 0.0f;
        way.HPR(&next.orbit.x, &pitch, &roll);
    }
    long left = scene.GetTime() - last.time;
    effect.Update(left * 0.001f);
    if (left == 0) {
        MoveCamera(scene);
        last = next;
    } else {
        while (left > 0) {
            long step;
            if (f004 < left) {
                step = left - f004;
                next.time = last.time + step;
            } else {
                step = interval < left ? interval : left;
                next.time = last.time + step;
                UpdateCameraPhysics((int)step * 0.001f);
                MoveCamera(scene);
            }
            left -= step;
            last = next;
        }
    }
    ClearCameraForces();
    SetCamera(camera, scene, farPlane);
    return 0;
}

int VIWalkCamera::UpdateCameraPhysics(float seconds)
{
    VIVect3 drag;
    drag[0] = powf(orbitDrag, seconds);
    next.orbit[0] += next.orbitForce[0] * seconds * seconds * drag[0];
    next.orbit[0] += next.orbitSpeed[0] * seconds * drag[0];
    next.orbitSpeed.AddScaled(next.orbitForce, seconds);
    next.orbitSpeed *= drag;
    if (next.flags & 1) {
        float target = next.newAngle;
        float way = target - next.orbit[0];
        if (way > PI)
            target -= 2.0f * PI;
        else if (way < -PI)
            target += 2.0f * PI;
        if (next.orbit[0] < target) {
            next.orbit[0] += turnRate * seconds;
            if (next.orbit[0] > target) {
                next.orbit[0] = target;
                next.flags &= ~1;
                state &= ~0x200;
            }
        } else if (next.orbit[0] >= target) {
            next.orbit[0] -= turnRate * seconds;
            if (next.orbit[0] <= target) {
                next.orbit[0] = target;
                next.flags &= ~1;
                state &= ~0x200;
            }
        }
    }
    next.orbit[0] = fmodf(next.orbit[0], 2.0f * PI);
    if (next.flags & 8) {
        float target = next.newPitch;
        if (next.orbit[1] < target) {
            next.orbit[1] += turnRate * seconds;
            if (next.orbit[1] > target) {
                next.orbit[1] = target;
                next.flags &= ~8;
            }
        } else if (next.orbit[1] >= target) {
            next.orbit[1] -= turnRate * seconds;
            if (next.orbit[1] <= target) {
                next.orbit[1] = target;
                next.flags &= ~8;
            }
        }
    }
    drag[0] = powf(distanceDrag, seconds);
    float change = next.distanceForce * seconds;
    next.distance += change * seconds * drag[0];
    next.distance += next.distanceSpeed * seconds * drag[0];
    next.distanceSpeed += change;
    next.distanceSpeed *= drag[0];
    if (next.flags & 2) {
        next.distance -= zoomRate * seconds;
        if (next.distance <= nearestDistance)
            next.flags &= ~2;
    } else if (next.flags & 4) {
        next.distance -= zoomRate * seconds;
        if (next.distance <= nearest) {
            next.distance = nearest;
            next.flags &= ~4;
        }
    }
    next.distance = next.distance >? nearestDistance;
    next.distance = next.distance <? farthestDistance;
    return 0;
}

int VIWalkCamera::SetCamera(VICamera &camera, VIScene &scene, int farPlane)
{
    VIVect3 at;
    VIVect3 direction;
    if (mode == VIWALKCAMERA_0) {
        at = location;
        at[1] += height0;
        direction.HPR(angles[0], angles[1], 0.0f);
    } else if (mode == VIWALKCAMERA_2) {
        at = next.location;
        direction.HPR(angles[0], angles[1], 0.0f);
    } else if (mode == VIWALKCAMERA_1 || mode == VIWALKCAMERA_3) {
        at = next.location;
        direction = location;
        direction[1] = direction[1] + lift + lookHeight;
        direction -= next.location;
    }
    VIVect3 cameraAt = at;
    VIVect3 cameraDirection = direction;
    effect.Apply(cameraAt, cameraDirection);
    if (farPlane)
        camera(*scene.raster, cameraAt, cameraDirection, scene.CalcFarPlane(at));
    else
        camera(cameraAt, cameraDirection);
    return 0;
}

int VIWalkCamera::InitCameraIntermediate(VIScene &scene)
{
    float seconds = interval * 0.001f;
    float orbit = powf(orbitDrag, seconds);
    float distance = powf(distanceDrag, seconds);
    orbitPower = (orbitRate - orbitRate * orbit) / (orbit * seconds);
    distancePower = (distanceRate - distanceRate * distance) / (distance * seconds);
    MoveCamera(scene);
    last = next;
    return 0;
}

int VIWalkCamera::Init(const VIVect3 &place, const VIVect3 &turn, VICamera &camera, VIScene &scene)
{
    InitParms();
    height0 = 1.68f;
    collides = 1;
    nearestDistance = 1.5f;
    orbitDrag = 0.01f;
    mode = VIWALKCAMERA_0;
    orbitRate = DEGREES(90.0f);
    farthestDistance = 25.0f;
    nearest = 3.0f;
    zoomRate = 23.5f;
    cameraRadius = 0.5f;
    distanceRate = 11.75f;
    distanceDrag = 0.01f;
    orbitPitch = DEGREES(30.0f);
    highPitch = DEGREES(60.0f);
    cameraRadius = 0.5f;
    eyeHeight = 1.1f;
    lookHeight = 1.68f;
    turnRate = DEGREES(180.0f);
    zoomRate = 23.5f;
    last.distance = 1.5f;
    SetLocation(place, turn, camera, scene);
    effect.Reset();
    return 0;
}
