// The start-up code of the unit that begins with lavaMonsterResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap lavaMonsterResourceMap[] = {
    {(int)"lavabst.lmp", 0},
    {(int)"lavabeast.vif", 0},
    {(int)"lavabeast.tex", 0},
    {(int)"lb_block.vif", 0},
    {(int)"lb_block.tex", 0},
    {(int)"death2.anm", 0},
    {(int)"death1.anm", 0},
    {(int)"hit1.anm", 0},
    {(int)"hit2.anm", 0},
    {(int)"hit3.anm", 0},
    {(int)"idle1.anm", 0},
    {(int)"lava_launch.anm", 0},
    {(int)"pivot.anm", 0},
    {(int)"rise.anm", 0},
    {(int)"roar.anm", 0},
    {(int)"run.anm", 0},
    {(int)"slam.anm", 0},
    {(int)"slap_left.anm", 0},
    {(int)"slap_right.anm", 0},
    {(int)"swipe_combo.anm", 0},
    {(int)"swipe_left.anm", 0},
    {(int)"swipe_right.anm", 0},
    {(int)"taunt.anm", 0},
    {(int)"throw.anm", 0},
    {(int)"throw2.anm", 0},
    {(int)"underground.anm", 0},
    {(int)"walk.anm", 0},
    {(int)"block.anm", 0},
    {(int)"lavarock.vif", 0},
    {(int)"lavarock.tex", 0},
    {(int)"spel_lavabst_throw.anm", 0},
    {(int)"spel_lavabst_throw_hit.anm", 0},
    {0, 0},
};

ParticleDef lavamonsterParticle1(295, 195, 111, 413, 226, 11, 14, -11, 4.0f, 6.0f, -6.0f, 3, 1, 0, 0);
ParticleDef lavamonsterParticle2(255, 0, 0, 255, 255, 0, 0, 255, 80.0f, 80.0f, 0.0f, 1, 3, 6, 0);
ParticleDef lavaSparkParticle(302, 195, 291, 385, 206, 58, 27, 0, 2.4f, 28.15f, -14.5f, 1, 2, 0, 0);
