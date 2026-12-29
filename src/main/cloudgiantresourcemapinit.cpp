// The start-up code of the unit that begins with cloudgiantResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap cloudgiantResourceMap[] = {
    {(int)"cloud_g.lmp", 0},
    {(int)"g1.vif", 0},
    {(int)"g1.tex", 0},
    {(int)"180atak.anm", 0},
    {(int)"atakwind1.anm", 0},
    {(int)"atakwind2.anm", 0},
    {(int)"boltconjure.anm", 0},
    {(int)"bolthrow.anm", 0},
    {(int)"boltsalm.anm", 0},
    {(int)"boltwalk.anm", 0},
    {(int)"death_a.anm", 0},
    {(int)"death_b.anm", 0},
    {(int)"hamtak1.anm", 0},
    {(int)"hamtak2.anm", 0},
    {(int)"hitleft.anm", 0},
    {(int)"hitright.anm", 0},
    {(int)"idle1.anm", 0},
    {(int)"idle2.anm", 0},
    {(int)"kick.anm", 0},
    {(int)"quake.anm", 0},
    {(int)"throw.anm", 0},
    {(int)"walk.anm", 0},
    {(int)"bolt.vif", 0},
    {(int)"bolt.tex", 0},
    {(int)"hammer.vif", 0},
    {(int)"hammer.tex", 0},
    {(int)"rock.vif", 0},
    {(int)"rock.tex", 0},
    {(int)"spel_cloudg_bolt_conjure.anm", 0},
    {(int)"spel_cloudg_bolt_hit.anm", 0},
    {(int)"spel_cloudg_bolt_slam.anm", 0},
    {(int)"spel_cloudg_throw.anm", 0},
    {(int)"spel_cloudg_wind.anm", 0},
    {0, 0},
};

ParticleDef breathParticle1(100, 210, 238, 90, 4, 63, 105, 0, 11.0f, 50.0f, 0.0f, 1, 1, 4, 0);
