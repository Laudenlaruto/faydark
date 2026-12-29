// VICameraEffect::Apply: where the camera is and looks while an effect has it. The class is partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

extern "C" {
float sinf(float angle);
float cosf(float angle);
}

#define PI 3.14159265f

class VICameraEffect {
public:
    void Apply(VIVect3 &at, VIVect3 &direction);

    int shake;                  // 0x00
    int step;                   // 0x04
    float strength;             // 0x08
    int unknownC[2];
    VIVect3 manualXyz;          // 0x14
    VIVect3 manualHpr;          // 0x20
    float progress;             // 0x2C
    float speed;                // 0x30
};

extern int sShakeOffsetCount[];
extern float sShakeOffset[][6];

void VICameraEffect::Apply(VIVect3 &at, VIVect3 &direction)
{
    if (progress > 0.0f) {
        VIVect3 xyz;
        VIVect3 hpr;
        if (progress < 1.0f) {
            float share = cosf(progress * PI * 0.5f + PI) + 1.0f;
            VIQuat from;
            VIQuat to;
            VIQuat now;
            VIVect3 x;
            VIVect3 y;
            VIVect3 z;
            VIMatrix44 axes;
            axes.Identity();
            z = direction;
            y.Set(0.0f, 1.0f, 0.0f);
            x = y ^ z;
            y = z ^ x;
            x.Normalize();
            y.Normalize();
            axes.row[0][0] = x.x;
            axes.row[0][1] = x.y;
            axes.row[0][2] = x.z;
            axes.row[1][0] = y.x;
            axes.row[1][1] = y.y;
            axes.row[1][2] = y.z;
            axes.row[2][0] = z.x;
            axes.row[2][1] = z.y;
            axes.row[2][2] = z.z;
            axes.ConvertToEulerZXY(hpr);
            from.ConvertFrom(hpr);
            to.ConvertFrom(manualHpr);
            now.Slerp(from, to, share);
            now.ConvertTo(hpr);
            VIVect3 way = manualXyz - at;
            way *= share;
            xyz = at + way;
        } else {
            xyz = manualXyz;
            hpr = manualHpr;
        }
        at = xyz;
        direction.x = sinf(hpr.x) * cosf(hpr.y);
        direction.y = -sinf(hpr.y);
        direction.z = cosf(hpr.x) * cosf(hpr.y);
    }
    if (shake) {
        direction.Normalize();
        int i = step % sShakeOffsetCount[shake];
        step = i + 1;
        at.y += strength * 0.025f * sShakeOffset[shake][i];
        direction.y += strength * 0.009f * sShakeOffset[shake][i];
    }
}
