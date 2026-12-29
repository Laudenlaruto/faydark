// The start-up code of the unit that begins with spiderResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap spiderResourceMap[] = {
    {(int)"spider.lmp", 0},
    {(int)"spider.vif", 0},
    {(int)"spider.tex", 0},
    {(int)"icespider.vif", 0},
    {(int)"icespider.tex", 0},
    {(int)"onyxspider.vif", 0},
    {(int)"onyxspider.tex", 0},
    {(int)"idle_1.anm", 0},
    {(int)"walk.anm", 0},
    {(int)"attack1.anm", 0},
    {(int)"hit.anm", 0},
    {(int)"death.anm", 0},
    {(int)"run.anm", 0},
    {(int)"idle_2.anm", 0},
    {(int)"grun1.vag", 0},
    {(int)"sattack1.vag", 0},
    {(int)"sattack2.vag", 0},
    {(int)"sdeath1.vag", 0},
    {(int)"sdeath2.vag", 0},
    {(int)"shit1.vag", 0},
    {(int)"shit2.vag", 0},
    {(int)"shit3.vag", 0},
    {0, 0},
};

extern ParticleDef ectopileParticle1 asm("ectopileParticle1_007D7210");
ParticleDef ectopileParticle1(50, 50, 20, 150, 40, 40, 10, 0, 32.928444f, 46.332661f, -1.20938f, 2, 0, 4, 0);
ParticleDef particlePoisonDrop(10, 65, 10, 53, 10, 65, 10, 0, 20.5f, 1.0f, -8.65f, 0, 0, 6, 0);
