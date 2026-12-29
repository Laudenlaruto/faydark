// AddParticle::draw (main/AutoProp), on its own.
#define IATAN2_SHORT            // iatan2 as iatan2.cpp defines it, in creature.h
#define AUTOPROP_RUN            // AutoContainer's fields and the props' states in autoprop.h
#include "autoprop.h"
#include "lightset.h"

#define FIELD(off) (*(int *)((char *)this + (off)))
#define SFIELD(off) (*(short *)((char *)this + (off)))
#define BFIELD(off) (*(signed char *)((char *)this + (off)))

// Lets out its particles, where the prop has it, and moves its light and its halo with it.
void AddParticle::draw(Point3 at, Point3 *offset, int flag)
{
    if (f50 && particle) {
        if (flag == 0) {
            FIELD(0x180) = frameNm;
        } else if (flag == 1 && BFIELD(0x75) < 0) {
            FIELD(0x180) = (int)eRand() % (BFIELD(0x75) < 0 ? -BFIELD(0x75) : BFIELD(0x75));
        } else {
            FIELD(0x180)++;
        }
        if (offset) {
            short saved = SFIELD(0x84);
            SFIELD(0x84) -= iatan2(offset->y, offset->z);
            drawParticleEmitter(at, &this->def, (ParticleEmitterData *)((char *)this + 0x64), FIELD(0x180), iatan2(offset->y, offset->x), 0, 0, 0);
            SFIELD(0x84) = saved;
        } else {
            drawParticleEmitter(at, &this->def, (ParticleEmitterData *)((char *)this + 0x64), FIELD(0x180), 0, 0, 0, 0);
        }
        if (flag == 0 || flag == 3) {
            if (f60 && !fA0) {
                particle = 0;
                f60 = 0;
            }
        }
    }
    if (hasLight && lit) {
        float r = light.radius;
        switch (FIELD(0x14C)) {
        case 0:
            r = (float)FIELD(0x144);
            break;
        case 1:
            if (frameNm > FIELD(0x13C)) {
                float lo = (float)FIELD(0x144);
                float span = (float)(FIELD(0x148) - FIELD(0x144));
                FIELD(0x13C) = frameNm + FIELD(0x150);
                r = lo + span * ((float)(int)eRand() * (1.0f / 65536.0f));
            }
            break;
        case 2:
            if (frameNm > FIELD(0x13C)) {
                FIELD(0x13C) = frameNm + FIELD(0x150);
                FIELD(0x140) = -FIELD(0x140);
                if (FIELD(0x140) == 1)
                    r = (float)FIELD(0x144);
                else
                    r = (float)FIELD(0x148);
            }
            if (FIELD(0x150))
                r += (float)FIELD(0x140) * (float)(FIELD(0x148) - FIELD(0x144)) / (float)FIELD(0x150);
            break;
        case 3:
            if (frameNm > FIELD(0x13C)) {
                FIELD(0x13C) = frameNm + FIELD(0x150);
                if (r == (float)FIELD(0x144))
                    r = (float)FIELD(0x148);
                else
                    r = (float)FIELD(0x144);
            }
            break;
        }
        if (r >= 300.0f)
            r = 299.0f;
        if (r < 0.0f)
            r = 0.0f;
        lightSetValues(&light, at, lightCol[0], lightCol[2], lightCol[4], lightCol[6], r, 0.0f);
    }
    if (f58 && lit) {
        float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
        int k = (int)(n * 22.0f);
        P_FaceSprite(at, (float)FIELD(0x17C), (float)(FIELD(0x174) + (k << FIELD(0x178))), FIELD(0x164), FIELD(0x168), FIELD(0x16C), FIELD(0x170), haloTexture2, 0, 2);
    }
}
