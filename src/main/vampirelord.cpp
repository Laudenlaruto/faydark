// Unit main/VampireLord.
#include "creature.h"
#include "animationstate.h"
#include "resource.h"

void makeExplosion(Point3 at, float size);

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

// The meter follows its hit points; below half of them it goes into state 0x15, once.
void VampireLord::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    strcpy(bossMeterName, "VampireLord");
    bossMeterCurrent = (int)hitPoints;
    if (hitPoints < maxHitPoints * 0.5f && enraged == 0) {
        setState(0x15);
        enraged = 1;
    }
}

// Turns back into a lord: an explosion with its sound, its own model is used again with the animation of resource 3, and the flags 0x1 and 0x100000 are
// cleared.
void VampireLord::convertToLord()
{
    makeExplosion(pos, 4.0f);
    soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "spel_we_explarrow_hit.anm"), this, 1.0f);
    hasCustomModel = 0;
    ((AnimationState *)&animation)->count = 0;
    animAdd((AnimationState *)&animation, (AnimationHeader *)resources[3].anim, 1);
    flags &= ~1;
    flags64 &= ~0x100000LL;
}

// Turns into a bat: its own model is no longer used, the bat's flying animation starts, and the flags 0x1 and 0x100000 are set.
void VampireLord::convertToBat()
{
    hasCustomModel = 1;
    ((AnimationState *)&animation)->count = 0;
    animAdd((AnimationState *)&animation, (AnimationHeader *)lumpFindResource("bat.lmp", "bat_move.anm"), 0x801);
    flags |= 1;
    flags64 |= 0x100000;
}

extern char D_004858C0[]; // "bat.lmp"
extern char D_004858D0[]; // "bat.vif"
extern char D_004858D8[]; // "bat.tex"
void modelSetShadowBrightness(float f);
void modelResetOptionalParams();
void modelSetRelightAttachment(Point3 at);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws the bat model while it is a bat; otherwise the lord, and the wings (resources 21 and 22) once flag 0x3C0 is set.
void VampireLord::msg_draw()
{
    if (hasCustomModel) {
        modelSetShadowBrightness(0.0f);
        _modelHeader *m = (_modelHeader *)lumpFindResource(D_004858C0, D_004858D0);
        _texture *t = (_texture *)lumpFindResource(D_004858C0, D_004858D8);
        draw(m, t, 0);
        modelResetOptionalParams();
    } else {
        modelSetShadowBrightness(0.0f);
        _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
        modelResetOptionalParams();
        if (*(int *)((char *)this + 0x3C0)) {
            modelSetRelightAttachment(pos);
            lightSetAmbientOffset((short *)((char *)this + 0x460));
            modelDrawAttachment((_modelHeader *)resources[21].anim, (_texture *)resources[22].anim, 0, (_modelHeader *)resources[1].anim,
                                rec, -1, -1, 0);
            lightResetOptionalParams();
            modelResetOptionalParams();
        }
    }
}

#ifdef NONMATCHING
#include "monsters.h"
#include "list.h"
extern int bossMeterMax;
extern char *batParams[];
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// Trigger 1 puts it on the boss meter and starts its music; trigger 0 either turns it into state 0x16 and throws six bats
// around it (when the processing flag 8 is set) or schedules the next two timers.
// NONMATCHING: 84/138 aligned, size 0x228 vs 0x224; ours keeps two more float constants (0.5, 0.1) in saved registers (frame
// 0x70 vs 0x60) and orders the two meter stores differently.
void VampireLord::msg_trigger(int id)
{
    if (id == 1) {
        strcpy(bossMeterName, "VampireLord");
        bossMeterMax = (int)maxHitPoints;
        bossMeterCurrent = (int)hitPoints;
        soundResetStream(0);
        soundStartMusic("mx_boss_act2_vamplord_l.vag", 0x103);
    } else if (id == 0) {
        if (processing & 8) {
            state = 0x16;
            *(int *)((char *)this + 0x400) = stunStart;
            *(int *)((char *)this + 0x3C8) = 0;
            int ang = 0;
            for (int i = 0; i < 6; i++) {
                unsigned short a = (unsigned short)(heading + ang - 0x3FFF + eRand() % 0x2EE0 - 0x1770);
                ang += 0x1555;
                Point3 at(icos(a) * 240.0f + pos.x, isin(a) * 240.0f + pos.y, height * 0.5f + pos.z);
                Critter *c = new (blockAlloc(sizeof(Critter))) Critter("bat", at, (short)(a + 0x801F), batParams);
                if (c)
                    listOnewayLink((ListHead *)((char *)this + 0x404), (ListHead *)c, c);
            }
            animAddTransitionTo(&animation, (AnimationHeader *)resources[18].anim, 0.1f, 3);
        } else {
            *(int *)((char *)this + 0x3FC) = 1;
            *(int *)((char *)this + 0x3F8) = stunStart + 0x78;
        }
    }
}
#endif
