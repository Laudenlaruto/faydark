// ColdArrowProjectile::msg_run (unit main/ColdArrowProjectile).
#include "gameobject.h"
#include "light.h"
#include "vec.h"

struct ParticleDef;
extern ParticleDef coldSmoke;
extern ParticleDef coldSpeck;
void P_AddParticle(ParticleDef *def, Point3 *at, Point3 *vel, float t);

class ColdArrowProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    float f5C;
    int done;                   // 0x60
    short heading;              // 0x64
    int level;                  // 0x68
    int age;                    // 0x6C: frames in flight
    Light light;                // 0x70
    void msg_run();
    void terminate(int hit);
    // A random point in the unit ball.
    Point3 inSphere()
    {
        Point3 v;
        do {
            v.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        return v;
    }
};

// Flies until it hits something or times out, trailing smoke and ice specks.
void ColdArrowProjectile::msg_run()
{
    if (!done) {
        age++;
        int hit = move(*(Point3 *)&vx) & 1;
        if (hit) {
            terminate(hit);
            return;
        }
        if (age >= 0x259) {
            terminate(0);
            return;
        }
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
        Point3 vel;
        Point3 at;
        for (int i = 0; i < 7; i++) {
            vel = inSphere() * 15.0f;
            at = pos + inSphere() * radius * 0.25f;
            P_AddParticle(&coldSmoke, &at, &vel, 0.0f);
        }
        for (int j = 0; j < 1; j++) {
            vel = inSphere() * 14.0f;
            at = pos + inSphere() * radius * 0.25f;
            P_AddParticle(&coldSpeck, &at, &vel, 0.0f);
        }
    }
}
