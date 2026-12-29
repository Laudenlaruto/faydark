// The start-up code of the unit that begins with goblinResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap goblinResourceMap[] = {
    {(int)"goblin.lmp", 0},
    {(int)"goblin.vif", 0},
    {(int)"goblin.tex", 0},
    {(int)"attack1.anm", 0},
    {(int)"attack2.anm", 0},
    {(int)"attack_xy.anm", 0},
    {(int)"bowattak.anm", 0},
    {(int)"bowidle.anm", 0},
    {(int)"death.anm", 0},
    {(int)"hit1.anm", 0},
    {(int)"hit2.anm", 0},
    {(int)"hit3.anm", 0},
    {(int)"idlea.anm", 0},
    {(int)"idleb.anm", 0},
    {(int)"run.anm", 0},
    {(int)"shmnidle.anm", 0},
    {(int)"shmnspell.anm", 0},
    {(int)"walk.anm", 0},
    {(int)"block.anm", 0},
    {(int)"blockhit.anm", 0},
    {(int)"knokdown.anm", 0},
    {(int)"knokinto.anm", 0},
    {(int)"knokdwn_l1.anm", 0},
    {(int)"knokdwn_l2.anm", 0},
    {(int)"knokdwn_r1.anm", 0},
    {(int)"knokdwn_r2.anm", 0},
    {0, 0},
};

ParticleDef iceballParticle1(100, 210, 238, 40, 4, 63, 105, 0, 50.0f, 100.0f, 0.0f, 1, 1, 4, 0);
