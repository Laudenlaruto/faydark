// Unit main/ParticleDef: particle systems, particles, trails and lightning.
#include "world.h"
#include "particle.h"

// The task that draws all particles from the camera's point of view.
void drawParticlesTask(void)
{
    P_DrawParticles(&worldCameraMatrix);
}

// Frees every particle system slot; handles restart at 1.
void initParticleSystems(void)
{
    for (int i = 0; i < 16; i++)
        PS[i].id = 0;
    psSequenceNm = 1;
}

#ifdef NONMATCHING
// 11/18 aligned: retail stores the pointer under a branch-likely (`beql id; sw a2,currentPS`), ours reads currentPS and
// turns the if into a conditional move (movz) after computing the address late. Tried: && form, early return,
// recomputing &PS[...] in the assignment (worse).
// Makes the system with this handle the current one (if it still exists).
void P_OpenParticleSystem(int id)
{
    if (id == 0)
        return;
    ParticleSystem *ps = &PS[(unsigned char)id];
    if (ps->id == id)
        currentPS = ps;
}
#endif

// Goes back to the global system when the one being closed is the system with this handle.
void P_CloseParticleSystem(int id)
{
    if (id) {
        if (PS[(unsigned char)id].id == id)
            currentPS = &globalSystem;
    }
}
