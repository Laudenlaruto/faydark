// BlindingLightEffect::msg_run (unit main/SkillBlindingLight), on its own: the object is declared only as far as it uses it.
#include "vec.h"

extern int frameNm;
struct ParticleDef;
extern ParticleDef blindinglightParticle1;
void P_AddParticle(ParticleDef *def, Point3 *at, Point3 *vel, float life);
float icos(int a);
float isin(int a);

class GameObject {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x2C];
    int eRand();
    virtual ~GameObject();
    virtual void msg_run();
};

class BlindingLightEffect : public GameObject {
public:
    int endFrame;               // 0x4C: the frame the light goes out
    int radius;                 // 0x50
    void msg_run();
};

// Sprays twelve sparks inside the light's radius each frame, then deletes itself once the light is out.
void BlindingLightEffect::msg_run()
{
    if (frameNm < endFrame) {
        for (int i = 0; i < 12; i++) {
            int a = eRand();
            Point3 *at = &pos;
            Point3 p;
            float c = icos(a);
            float rx = (float)eRand() * 0.0000152587890625f;
            rx *= (float)radius;
            p.x = c * rx;
            float s = isin(a);
            float ry = (float)eRand() * 0.0000152587890625f;
            ry *= (float)radius;
            p.y = s * ry;
            p.z = (float)eRand() * 0.0000152587890625f * 11.99984074f;
            p.x += at->x;
            p.y += at->y;
            p.z += at->z;
            Point3 vel;
            vel.x = 0;
            vel.y = 0;
            vel.z = 108.870644f;
            P_AddParticle(&blindinglightParticle1, &p, &vel, 0.0f);
        }
    } else {
        delete this;
    }
}
