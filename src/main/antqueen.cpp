// Unit main/AntQueen.
#include "monsters.h"

// Draws the ant with its second texture when its variant is set.
void Ant::msg_draw()
{
    if (variant == 0)
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    else
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[3].anim, 0);
}

// Reads the creature's state and the kind word; kinds 1 and 2 light it up (glow 2 and 4).
int Ant::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int v = *(int *)(buf - 4);
    glowType = 0;
    *(int *)&fD0 = v;
    switch (v) {
    case 1:
        glowType = 2;
        break;
    case 2:
        glowType = 4;
        break;
    }
    return buf - start;
}

// Leans into the turn: f3D8 chases the turn velocity as a damped spring, and the blend weights of the
// turn animations follow it (right ones when leaning one way, left ones the other).
void AntQueen::addTurnAnimation()
{
    float x = turnVel * (1.0f / 512.0f);
    if (x > 1.0f)
        x = 1.0f;
    if (x < -1.0f)
        x = -1.0f;
    float v = f3D4 + (x - f3D8) * 0.09f;
    f3D8 += v;
    x = f3D8 + f3D8;
    f3D4 = v - v * 0.96f;
    f3DC = (short)(x * 2177.0f);
    if (x > 0.0f) {
        for (int i = 0; i < animation.count; i++) {
            resourceMap *r = resources;
            AnimData *a = animation.slots[i].anim;
            if (a == r[22].anim || a == r[8].anim)
                animation.slots[i].f08 = x;
            else if (a == r[23].anim || a == r[9].anim)
                animation.slots[i].f08 = 0.0f;
        }
    } else {
        for (int i = 0; i < animation.count; i++) {
            resourceMap *r = resources;
            AnimData *a = animation.slots[i].anim;
            if (a == r[22].anim || a == r[8].anim)
                animation.slots[i].f08 = 0.0f;
            else if (a == r[23].anim || a == r[9].anim)
                animation.slots[i].f08 = -x;
        }
    }
}

// Takes the lean out of the turn animations' weights.
void AntQueen::subTurnAnimation()
{
    for (int i = 0; i < animation.count; i++) {
        resourceMap *r = resources;
        AnimData *a = animation.slots[i].anim;
        if (a == r[22].anim || a == r[8].anim || a == r[23].anim || a == r[9].anim)
            animation.slots[i].f0C = -0.033333333f;
    }
}

extern ParticleDef AntWaveParticle1;

// Every third frame a particle drifts off from a random point within 10 units of the wave.
void AntWave::msg_draw()
{
    if (stunStart % 3 == 0) {
        Point3 at;
        Point3 dir;
        Point3 vel;
        do {
            dir.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            dir.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            dir.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0f);
        at = dir;
        Point3 *p = &pos;
        Point3 *pv = &vel;
        at.x = at.x * 10.0f + p->x;
        at.y = at.y * 10.0f + p->y;
        at.z = at.z * 10.0f + p->z;
        float z;
        pv->x = (z = 0.0f);
        pv->y = z;
        pv->z = z;
        P_AddParticle(&AntWaveParticle1, &at, pv, z);
    }
}

// Drawn turned back by f3DC, with a big shadow.
void AntQueen::msg_draw()
{
    modelSetShadowScale(2.0f);
    heading -= f3DC;
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    heading += f3DC;
    modelResetOptionalParams();
}
