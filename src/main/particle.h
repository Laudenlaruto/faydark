// Particle emitters placed in the world (units main/worldInitWorld, main/ParticleDef).
#ifndef PARTICLE_H
#define PARTICLE_H

#include "vec.h"

struct ParticleDef {
    char pad00[0x98];           // fields not decompiled yet
};

// The state of one particle emitter placed in the world (drawParticleEmitter).
struct ParticleEmitterData {
    char pad00[0x38];
    int f38;                    // 0x38
    signed char f3C;            // 0x3C: bit 31 of the polyset's emitter word, while it is drawn
};

// One of the 16 particle systems (0x138 bytes); `id` is the handle P_CreateParticleSystem gave out, 0 for a free slot.
struct ParticleSystem {
    char pad000[0x130];
    int id;                     // 0x130
    char pad134[4];
};

extern ParticleSystem PS[16];
extern ParticleSystem *currentPS;           // the system new particles go to
extern ParticleSystem globalSystem;         // the one used outside any opened system
extern int psSequenceNm;                    // the next handle to give out

struct Matrix34;
void P_DrawParticles(Matrix34 *camera);

extern ParticleDef emitterDefs[] asm("D_006E9428");     // retail data without a name yet; one per emitter type
bool drawParticleEmitter(Point3 at, ParticleDef *def, ParticleEmitterData *data, int frame, short zero, bool flipX,
                         bool flipY, bool flipZ);

#endif
