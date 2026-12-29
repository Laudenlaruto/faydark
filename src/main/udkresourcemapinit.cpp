// The start-up code of the unit that begins with udkResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap udkResourceMap[] = {
    {(int)"udk.lmp", 0},
    {(int)"udk.vif", 0},
    {(int)"udk.tex", 0},
    {(int)"attak1.anm", 0},
    {(int)"attak2.anm", 0},
    {(int)"attak3.anm", 0},
    {(int)"attak4.anm", 0},
    {(int)"block.anm", 0},
    {(int)"conjure.anm", 0},
    {(int)"hitreaction.anm", 0},
    {(int)"idlea.anm", 0},
    {(int)"idleb.anm", 0},
    {(int)"taunt.anm", 0},
    {(int)"walk.anm", 0},
    {(int)"walkatak.anm", 0},
    {(int)"death.anm", 0},
    {(int)"hh_atak1.anm", 0},
    {(int)"hh_atak2.anm", 0},
    {(int)"hh_atak3.anm", 0},
    {(int)"hh_rearup.anm", 0},
    {(int)"hh_run.anm", 0},
    {(int)"hh_trot.anm", 0},
    {(int)"sword.vif", 0},
    {(int)"sword.tex", 0},
    {(int)"shield.vif", 0},
    {(int)"shield.tex", 0},
    {0, 0},
};

ParticleDef udkParticle2(51, 46, 25, 50, 99, 31, 16, 167, 5.0f, 5.0f, 0.0f, 2, 0, 9, 0);
ParticleDef udkParticle3(51, 46, 25, 50, 99, 31, 16, 167, 10.0f, 6.0f, 0.0f, 0, 1, 9, 0);
ParticleDef udkParticle4(51, 46, 25, 50, 99, 31, 16, 50, 5.0f, 5.0f, 0.0f, 3, 0, 9, 0);
