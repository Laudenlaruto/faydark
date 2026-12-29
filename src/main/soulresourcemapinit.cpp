// The start-up code of the unit that begins with soulResourceMap: its particles.
#include "gameobject.h"
#include "particle.h"

// What it loads.
GameObject::resourceMap soulResourceMap[] = {
    {(int)"soul.lmp", 0},
    {(int)"soul1.vif", 0},
    {(int)"soul1.tex", 0},
    {(int)"soul2.vif", 0},
    {(int)"soul2.tex", 0},
    {(int)"hitreact.anm", 0},
    {(int)"idle1.anm", 0},
    {(int)"idle2.anm", 0},
    {(int)"idle3.anm", 0},
    {(int)"run.anm", 0},
    {(int)"catch_so.anm", 0},
    {(int)"club_so.anm", 0},
    {(int)"flight_so.anm", 0},
    {(int)"idle_so.anm", 0},
    {(int)"shoot_so.anm", 0},
    {(int)"walk_so.anm", 0},
    {(int)"pelys_so.anm", 0},
    {(int)"killed.anm", 0},
    {(int)"free.anm", 0},
    {0, 0},
};

ParticleDef soulParticle(25, 36, 87, 125, 22, 24, 143, 24, 34.17f, 0.714f, 5.0f, 3, 1, 8, 0);
