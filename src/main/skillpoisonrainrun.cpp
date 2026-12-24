// PoisonRain::msg_run (unit main/SkillPoisonRain), on its own.
#include "poisonrain.h"
#include "vec.h"

extern int frameNm;
extern ParticleDef poisonrainParticle1;
extern ParticleDef poisonrainParticle2;
void *blockAlloc(int size);
void soundStopSound(int id);
float worldFindPointHeight(_worldHeader *w, Point3 p);

#ifdef NONMATCHING
// NONMATCHING: first draft, 214/425 aligned, size 0x6b0 vs 0x6ac, frame 608 vs 736: the LightEffect argument list and the damage roll are guesses from the m2c output.
// While the cloud lives it rains particles over its radius and hurts enemies in range once a second; when it ends it flashes a light and deletes itself.
void PoisonRain::msg_run()
{
    if (start >= frameNm)
        return;
    if (frameNm < stop && f64.first) {
        Point3 here = pos;
        int i = 0;
        while ((float)i < radius * 4.000431538f * (radius * 3.14158988f) * 0.006944444031f) {
            i++;
            short a = eRand();
            float r = (int)eRand() * 0.0000152587890625f;
            Point3 p(icos(a) * (r * radius), isin(a) * (r * radius), 200.0f);
            Point3 vel;
            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = -80.0f;
            p.x += here.x;
            p.y += here.y;
            p.z = p.z + (float)(eRand() % 200) + -100.0f + here.z;
            P_AddParticle(&poisonrainParticle1, &p, &vel, 0.0f);
        }
        i = 0;
        while ((float)i < radius * 1.999661922f * (radius * 3.14158988f) * 0.006944444031f) {
            i++;
            short a = eRand();
            float r = (int)eRand() * 0.0000152587890625f;
            Point3 p(icos(a) * (r * radius), isin(a) * (r * radius), 0.0f);
            Point3 vel(0.0f, 0.0f, 0.0f);
            vel.x = (float)(eRand() & 1) + -1.0f;
            vel.y = (float)(eRand() & 1) + -1.0f;
            p += here;
            p.z = worldFindPointHeight(world, p) + 5.0f;
            P_AddParticle(&poisonrainParticle2, &p, &vel, 0.0f);
        }
        if (frameNm % 30 == 0) {
            float rr = (float)(int)radius;
            Point3 lo(pos.x - rr, pos.y - rr, pos.z - rr);
            Point3 hi(pos.x + rr, pos.y + rr, pos.z + rr);
            GameObject *list[64];
            objectFindInBox(lo, hi, list, 0x40);
            Creature *owner = (Creature *)f64.first->object;
            for (GameObject **t = list; *t; t++) {
                if (!owner->isEnemy(*t))
                    continue;
                short dmg = skill->getValue(0, rank, &f64);
                item::description d;
                short hi2 = dmg + (int)((float)(int)eRand() * 0.0000152587890625f);
                int k = 0;
                short *ty = &d.attributes[0].type;
                short *v2 = &d.attributes[0].v2;
                do {
                    short cur = *ty;
                    if (cur == -1 || cur == 0x17) {
                        *ty = 0x17;
                        *v2 = 0;
                        v2[-2] = dmg;
                        v2[-1] = hi2;
                        break;
                    }
                    k++;
                    v2 += 4;
                    ty += 4;
                } while (k < 4);
                gameAttackResolver(*t, owner, 0.0f, 0.0f, 0x186A0, 0, 0, 0x40, &d, false);
            }
        }
    } else {
        soundStopSound(sound);
        void *mem = blockAlloc(0xBC);
        if (mem) {
            Point3 p(pos.x + 0.0f, pos.y, pos.z + 12.0f);
            new (mem) LightEffect(p, 0.0f, 1.0f, 0.0f, 255.0f, 0.0f, 100.0f, 0.0f, 255.0f, 0.0f, 100.0f, radius * 2.0f, 0.0f);
        }
        delete this;
    }
}
#endif
