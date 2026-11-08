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

extern ParticleDef emitterDefs[] asm("D_006E9428");     // retail data without a name yet; one per emitter type
bool drawParticleEmitter(Point3 at, ParticleDef *def, ParticleEmitterData *data, int frame, short zero, bool flipX,
                         bool flipY, bool flipZ);

#endif
