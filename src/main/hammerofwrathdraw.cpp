// HammerOfWrath::msg_draw (unit main/SkillHammerOfWrath), on its own: the HammerOfWrath object is declared only as far as
// its draw uses it (the frost hammer's item description at 0x58, how long it lasts at 0xA8, its three angles at 0xAC).
#include "creature.h"
#include "item.h"
#include "vec.h"
#include "math3d.h"

extern unsigned int asyncRandState;
extern ParticleDef hammerofwrathParticle1;
extern Matrix34 D_00479398;             // the hammer's pose before its angles are applied
extern HaloDef D_004793C8;
extern float D_00482DFC, D_00482E00, D_00482E04;

void matMakeYPRScale34_ReallySlow(Matrix34 *m, Point3 at, short yaw, short pitch, short roll, float scale);
void modelGetShadowPos(_modelHeader *m, Matrix34 *mat, int index, Point3 *out, float *outF);

static inline int asyncRand()
{
    asyncRandState = asyncRandState * 0x19660D + 0x3C6EF35F;
    return asyncRandState >> 16;
}

class HammerOfWrath {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x58 - 0x1C];
    item::description weapon;   // 0x58
    char pad_A4[0xA8 - 0x58 - sizeof(item::description)];
    int lifetime;               // 0xA8
    float angle0;               // 0xAC
    float angle1;               // 0xB0
    float angle2;               // 0xB4
    void msg_draw();
};

#ifdef NONMATCHING
// NONMATCHING: 240/309 aligned, size 0x4c8 vs 0x4d4. Retail builds the spark direction in a Point3 on the stack (0x100) and
// copies it (0xF0) before scaling into the velocity (0xE0); ours scales in place. The three angle conversions and the
// fade's float registers ($f0/$f2) are also scheduled differently.
// Draws the hammer (its weapon's proxy mesh, with a halo) and, as it runs out of time, throws sparks off the points of its
// shadow: more and faster the closer the end.
void HammerOfWrath::msg_draw()
{
    int count;
    _modelHeader *model = (_modelHeader *)item::globalItem[item::getProxyMeshId(&weapon)].resource0;
    count = 2;
    _texture *tex = (_texture *)item::globalItem[item::getProxyMeshId(&weapon)].resource1;
    Matrix34 mat = D_00479398;
    Matrix34 turn;
    matMakeYPRScale34_ReallySlow(&turn, pos, (int)angle0, (int)angle1, (int)angle2, 1.0f);
    float speed = 0.0f;
    matMul(&mat, &mat, &turn);
    HaloDef halo = D_004793C8;
    modelSetHalo(&halo, 2);
    modelDraw(model, tex, 3, pos, &mat, 0, 0, 0, 0);
    int points = modelGetNmShadowPoints(model);
    float t = lifetime * D_00482DFC;
    if (t > 1.0f)
        t = 1.0f;
    if (t < 1.0f) {
        float left = 1.0f - t;
        t = left * 100.0f;
        speed = left * 50.0f;
        count = (int)t + 2;
        if (lifetime == 1) {
            speed = 100.0f;
            count = 3000;
        }
    }
    for (int i = 0; i < count; i++) {
        Point3 at;
        float size;
        Point3 off;
        Point3 dir;
        Point3 vel;
        modelGetShadowPos(model, &mat, asyncRand() % points, &at, &size);
        float spread = size * D_00482E00 * D_00482E04;
        off.x = ((float)asyncRand() * 0.000015258789f - 0.5f) * spread;
        off.y = ((float)asyncRand() * 0.000015258789f - 0.5f) * spread;
        off.z = ((float)asyncRand() * 0.000015258789f - 0.5f) * spread;
        at += off;
        do {
            dir.x = (float)asyncRand() * 0.000015258789f * 2.0f - 1.0f;
            dir.y = (float)asyncRand() * 0.000015258789f * 2.0f - 1.0f;
            dir.z = (float)asyncRand() * 0.000015258789f * 2.0f - 1.0f;
        } while (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0f);
        vel = dir * speed;
        P_AddParticle(&hammerofwrathParticle1, &at, &vel, 0.0f);
    }
}
#endif
