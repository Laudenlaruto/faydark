// The start-up code of the unit that begins with vampireResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap vampireResourceMap[] = {
    {(int)"vampire.lmp", 0},
    {(int)"nasvara.vif", 0},
    {(int)"nasvara.tex", 0},
    {(int)"attak1.anm", 0},
    {(int)"attak2.anm", 0},
    {(int)"attak3.anm", 0},
    {(int)"crawl.anm", 0},
    {(int)"death1.anm", 0},
    {(int)"death2.anm", 0},
    {(int)"death3.anm", 0},
    {(int)"evad3l.anm", 0},
    {(int)"evad3r.anm", 0},
    {(int)"evade.anm", 0},
    {(int)"hitreact.anm", 0},
    {(int)"hitreact2.anm", 0},
    {(int)"idle1.anm", 0},
    {(int)"idle2.anm", 0},
    {(int)"idle3.anm", 0},
    {(int)"idle4.anm", 0},
    {(int)"jump.anm", 0},
    {(int)"tocrawl.anm", 0},
    {0, 0},
};

extern ParticleDef smokeParticle asm("smokeParticle_007D7F20");
ParticleDef smokeParticle(1, 1, 1, 200, 1, 1, 1, 20, 15.5f, 100.2f, 5.65f, 2, 0, 6, 0);
