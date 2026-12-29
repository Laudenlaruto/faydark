// The start-up code of the unit that begins with innoruukResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap innoruukResourceMap[] = {
    {(int)"innoruuk.lmp", 0},
    {(int)"innoruuk.vif", 0},
    {(int)"innoruuk.tex", 0},
    {(int)"cast1.anm", 0},
    {(int)"death.anm", 0},
    {(int)"drophamr.anm", 0},
    {(int)"evileye1.anm", 0},
    {(int)"evileye2.anm", 0},
    {(int)"evileye3.anm", 0},
    {(int)"ham180.anm", 0},
    {(int)"hamtak1.anm", 0},
    {(int)"hamtak2.anm", 0},
    {(int)"hateaura.anm", 0},
    {(int)"hitreact1.anm", 0},
    {(int)"idle2.anm", 0},
    {(int)"idle1.anm", 0},
    {(int)"lightning.anm", 0},
    {(int)"stomp.anm", 0},
    {(int)"talk.anm", 0},
    {(int)"walk1.anm", 0},
    {(int)"walk2.anm", 0},
    {(int)"hammer.vif", 0},
    {(int)"hammer.tex", 0},
    {(int)"spel_innoruuk_lightning.anm", 0},
    {(int)"spel_innoruuk_shock.anm", 0},
    {(int)"spel_innoruuk_shock_hit.anm", 0},
    {(int)"spel_innoruuk_stomp.anm", 0},
    {(int)"spel_innoruuk_summon.anm", 0},
    {0, 0},
};

ParticleDef innoruukParticle1(0, 255, 0, 255, 0, 255, 0, 255, 80.0f, 30.0f, 0.0f, 2, 3, 0, 0);
ParticleDef innoruukParticle2(255, 0, 0, 255, 255, 0, 0, 255, 80.0f, 30.0f, 0.0f, 2, 3, 6, 0);
ParticleDef innoruukParticle3(255, 0, 0, 255, 255, 0, 0, 255, 80.0f, 30.0f, 0.0f, 1, 3, 6, 0);
ParticleDef summonhammerParticle(220, 15, 0, 90, 33, 30, 28, 0, 10.0f, 20.0f, 0.0f, 1, 1, 4, 0);
ParticleDef shockwaveInnoruukParticle(142, 108, 51, 110, 108, 5, 0, 0, 20.0f, 8.0f, 0.0f, 1, 1, 2, 0);
ParticleDef shockwaveInnoruukParticle2(255, 255, 255, 255, 255, 255, 255, 0, 5.0f, 5.0f, 0.0f, 1, 1, 2, 0);
ParticleDef hateballParticle(220, 15, 0, 90, 115, 10, 10, 0, 3.0f, 3.0f, 0.0f, 0, 1, 4, 0);
ParticleDef hateballSmokeParticle(0, 0, 0, 80, 33, 30, 28, 0, 8.0f, 75.0f, 0.0f, 2, 0, 6, 0);
ParticleDef disintoInnoruukParticle(261, 290, 64, 257, 267, 20, 25, 0, 9.6f, 8.6f, 0.0f, 3, 1, 8, 0);
