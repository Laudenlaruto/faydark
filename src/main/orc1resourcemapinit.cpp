// The start-up code of the unit that begins with orc1ResourceMap: the lists of the commanders of the orcs.
#include "monsters.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap orc1ResourceMap[] = {
    {(int)"orc.lmp", 0},
    {(int)"orc_low.vif", 0},
    {(int)"orc_low.tex", 0},
    {(int)"odeath1.anm", 0},
    {(int)"odeath2.anm", 0},
    {(int)"odeath3.anm", 0},
    {(int)"odeath4.anm", 0},
    {(int)"odeath5.anm", 0},
    {(int)"odeath6.anm", 0},
    {(int)"faceplant1.anm", 0},
    {(int)"faceplant2.anm", 0},
    {(int)"ohitreact1.anm", 0},
    {(int)"ohitreact2.anm", 0},
    {(int)"ohitreact3.anm", 0},
    {(int)"ohitreact4.anm", 0},
    {(int)"orun1.anm", 0},
    {(int)"orun2.anm", 0},
    {(int)"orun3.anm", 0},
    {(int)"orun4.anm", 0},
    {(int)"oattack1.anm", 0},
    {(int)"oattack2.anm", 0},
    {(int)"oattack3.anm", 0},
    {(int)"oattack4.anm", 0},
    {(int)"o6attack.anm", 0},
    {(int)"oattackseq1.anm", 0},
    {(int)"oattackseq2.anm", 0},
    {(int)"oattackseq3.anm", 0},
    {(int)"attack_xy.anm", 0},
    {(int)"oblock.anm", 0},
    {(int)"oroar.anm", 0},
    {(int)"o1idlea.anm", 0},
    {(int)"o1idleb.anm", 0},
    {(int)"o2idlea.anm", 0},
    {(int)"o2idleb.anm", 0},
    {(int)"o3idlea.anm", 0},
    {(int)"o3idleb.anm", 0},
    {(int)"o5idlea.anm", 0},
    {(int)"o5idleb.anm", 0},
    {(int)"o4idlea.anm", 0},
    {(int)"o4idleb.anm", 0},
    {(int)"o6idlea.anm", 0},
    {(int)"owalk1.anm", 0},
    {(int)"owalk2.anm", 0},
    {(int)"owalk3.anm", 0},
    {(int)"owalk4.anm", 0},
    {(int)"spel_poisonrain.anm", 0},
    {0, 0},
};

ListHead Orc::m_commanderList[20];
extern ParticleDef orcSlamParticle asm("slamParticle_007D7AF0");       // creature.h has the other slamParticle
ParticleDef orcSlamParticle(0, 15, 225, 255, 0, 5, 150, 0, -8.0f, 15.0f, -0.0f, 2, 2, 6, 0);
