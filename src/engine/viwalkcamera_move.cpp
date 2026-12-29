// VIWalkCamera::MoveCamera: takes the camera round what is between it and the one it follows.
#include "viwalkcontrol.h"
#include "viwalkcollide.h"

class VIWalkCameraFilter : public VISceneFilter {
public:
    virtual int Accept(int what);
};

enum VIWalkCameraMode { VIWALKCAMERA_0, VIWALKCAMERA_1, VIWALKCAMERA_2, VIWALKCAMERA_3 };

class VIWalkCamera : public VIWalkControl {
public:
    int MoveCamera(VIScene &scene);
    int FindOrbitAngle(float angle, VIScene &scene, float &found);

    int cameraState;            // 0x1A8: 1: it turns, 2: no way, 4: too near, 8: it pitches
    VIVect3 orbit;              // 0x1AC
    int unknown1B8[6];
    float distance;             // 0x1D0
    int unknown1D4[2];
    VIVect3 cameraPosition;     // 0x1DC
    float newAngle;             // 0x1E8
    float newPitch;             // 0x1EC
    int unknown1F0[22];
    int collides;               // 0x248
    int unknown24C[7];
    float orbitPitch;           // 0x268
    float highPitch;            // 0x26C
    float cameraRadius;         // 0x270
    float eyeHeight;            // 0x274
    int unknown278;
    VIWalkCameraMode mode;      // 0x27C
    int unknown280[2];
    float nearest;              // 0x288
};

static inline void SubtractScaled(VIVect3 &v, const VIVect3 &w, float s) { v.x -= w.x * s; v.y -= w.y * s; v.z -= w.z * s; }

int VIWalkCamera::MoveCamera(VIScene &scene)
{
    VICollSphere sphere;
    VIWalkCameraFilter filter;
    VIVect3 from;
    VIVect3 to;
    VIVect3 direction;

    if (mode == VIWALKCAMERA_3) {
        if (!((cameraState & 1) || (cameraState & 4) || (cameraState & 8))) {
            from = location;
            from[1] += eyeHeight;
            direction.HPR(orbit[0], -orbitPitch, 0.0f);
            to = location;
            to[1] += eyeHeight;
            to.AddScaled(direction, distance);
            from[1] += lift;
            to[1] += lift;
            if (sphere.Init(from, to, cameraRadius) < 0)
                return -1;
            filter.Init(sceneMask);
            if (!scene.Collide(sphere, filter)) {
                if (orbit[1] != orbitPitch) {
                    newPitch = orbitPitch;
                    cameraState |= 8;
                }
            } else if (distance > nearest) {
                cameraState |= 4;
            } else {
                from = location;
                from[1] += eyeHeight;
                direction.HPR(orbit[0], -highPitch, 0.0f);
                to = location;
                to[1] += eyeHeight;
                to.AddScaled(direction, distance);
                from[1] += lift;
                to[1] += lift;
                if (sphere.Init(from, to, cameraRadius) < 0)
                    return -1;
                if (!scene.Collide(sphere, filter) && floorSlope < 0.9f) {
                    if (orbit[1] != highPitch) {
                        newPitch = highPitch;
                        cameraState |= 8;
                    }
                } else if (!FindOrbitAngle(orbit[0], scene, newAngle)) {
                    cameraState |= 2;
                } else if (orbit[0] != newAngle) {
                    cameraState |= 1;
                    state |= 0x200;
                }
            }
        }
        direction.HPR(orbit[0], -orbit[1], 0.0f);
        cameraPosition = location;
        cameraPosition[1] += eyeHeight;
        cameraPosition.AddScaled(direction, distance);
        cameraPosition[1] += lift;
    } else {
        if (mode == VIWALKCAMERA_2) {
            from = location;
            from[1] += eyeHeight;
            direction.HPR(angles[0], angles[1], 0.0f);
            to = location;
            to[1] += eyeHeight;
            SubtractScaled(to, direction, distance);
        } else {
            from = location;
            from[1] += eyeHeight;
            direction.HPR(orbit[0], -orbit[1], 0.0f);
            to = location;
            to[1] += eyeHeight;
            to.AddScaled(direction, distance);
        }
        from[1] += lift;
        to[1] += lift;
        if (collides) {
            if (sphere.Init(from, to, cameraRadius) < 0)
                return -1;
            filter.Init(sceneMask);
            scene.Collide(sphere, filter);
            cameraPosition = sphere.GetHitPoint();
        } else {
            cameraPosition = to;
        }
    }
    return 0;
}
