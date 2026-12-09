// Unit main/CloudGiant.
#include "creature.h"
#include "cloudgiant.h"
#include "net.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern char cutMode;extern "C" char *strcpy(char *dst, const char *src);
extern "C" int sprintf(char *dst, const char *fmt, ...);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

extern GameObject::resourceMap cloudgiantResourceMap[];
extern int strticmp(const char *a, const char *b);
extern char D_0046D300[];       // "cloudgiantking"
void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// 295/345 identical, same size: what is left is the register swap of the two inlined item::description constructors' first
// loops (as in SpellUndeadShield::handleShieldHit) and the boss branch's attribute loop, which retail walks with two
// pointers (&type and &v2, 8 bytes apart) and a counter where ours indexes from one base.
// The cloud giant; "cloudgiantking" is the boss version: stronger, with fire damage of 10 on its attacks and a far larger
// homeRadius. Otherwise it is built like the other giants, with a random set of chunks (one in ten gets the word at 0xD0 set, as the king always does).
CloudGiant::CloudGiant(Point3 pos, short h, char **tags, char *name) : Creature(pos, h, cloudgiantResourceMap, 10.0f, tags)
{
    c28 = 0x4B;
    c29 = 0x32;
    turnSpeed = 1.2f;
    radius = 35.0f;
    createdFrame = frameNm;
    sound = -1;
    flags64 |= 0x8001LL << 18;
    f58[4] = 0.3f;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    f100 = 0;
    showCloud = 1;
    fD0 = 0;
    f518 = 0;
    chunkSet = 0;
    if (!strticmp(name, D_0046D300)) {
        phase = 1;
        fD0 = (GameObject *)1;
        angry = 0;
        item::description *a = &attack;
        for (int i = 0; i < 4; i++) {
            if (a->attributes[i].type == -1 || a->attributes[i].type == 0x18) {
                a->attributes[i].type = 0x18;
                a->attributes[i].v2 = 0;
                a->attributes[i].value = 10;
                a->attributes[i].v1 = 10;
                break;
            }
        }
        flags64 |= 0x20000000;
        setParameters(60.0f, 2.0f, 4.0f, 4.2f, 10.5f, 1);
        homeRadius = 2000.0f;
    } else {
        chunkSet = 1 << (eRand() % 3);
        setParameters(6.0f, 2.0f, 5.2f, 1.0f, 1.0f, 1);
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    if ((int)eRand() * 0.0000152587890625f < 0.1f)
        fD0 = (GameObject *)1;
    speedScale = 2.0f;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[16].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(0x12, 0.35f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x13, 0.7f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 1.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x14, 1.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xC, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xD, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(7, 0.6f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 1.0f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xA, 2.0f, 1, 2.6f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xB, 2.0f, 1, 2.6f, 2, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

// Draws the giant, and its cloud as an attachment while showCloud is set (not in cut scenes).
void CloudGiant::msg_draw()
{
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (showCloud && !cutMode)
        modelDrawAttachment((_modelHeader *)resources[24].anim, (_texture *)resources[25].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
}

// Reads the saved state (the word at 0xD0); a giant that was in state 10 comes back without its cloud.
int CloudGiant::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    fD0 = *(GameObject **)(buf - 4);
    if (state == 10)
        showCloud = 0;
    return buf - start;
}

// Writes the word at 0xD0 after the creature's own state.
int CloudGiant::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = (int)fD0;
    buf += 4;
    return buf - start;
}

// While it fights (phase set) the boss meter shows it; the trigger starts the boss music, one of four tracks.
void CloudGiant::msg_trigger(int id)
{
    if (phase) {
        char name[32];
        strcpy(bossMeterName, "CloudGiantKing");
        bossMeterCurrent = (int)hitPoints;
        soundResetStream(0);
        sprintf(name, "mx_boss_generic%d_l.vag", (eRand() & 3) + 1);
        soundStartMusic(name, 0x103);
    } else
        Creature::msg_trigger(id);
}

// The meter follows its hit points while it fights.
void CloudGiant::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    if (phase)
        bossMeterCurrent = (int)hitPoints;
}

extern int bossMeterMax;
void soundStopSound(int id);
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos,
                               Point3 *dir, float scale);

// The giant's states: 0 idle, 1 and 3 walk about (3 shows the boss meter while it fights), 5 a transition, 6 and 8 and 14..18
// one-shots, 13 a transition and a one-shot with a new timer, 10 dying (drops treasure and loses its cloud, which falls as a prop).
void CloudGiant::setState(int newState)
{
    soundStopSound(sound);
    sound = -1;
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 120);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.3f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        f100 = (GameObject *)(stunStart + eRand() % 120 + 300);
        if (angry)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[9].anim, 0.3f, 0x803);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[21].anim, 0.3f, 0x803);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        if (state != 3 && state != 6 && state != 14 && state != 15) {
            if (angry)
                animAddTransitionTo(&animation, (AnimationHeader *)resources[9].anim, 0.1f, 0x803);
            else
                animAddTransitionTo(&animation, (AnimationHeader *)resources[21].anim, 0.1f, 0x803);
            animGlobalSync(&animation);
        }
        if (phase) {
            strcpy(bossMeterName, "CloudGiantKing");
            bossMeterMax = (int)maxHitPoints;
            bossMeterCurrent = (int)hitPoints;
        }
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, 0.1f, 3);
        break;
    case 6:
        animAddOneShot(&animation, (AnimationHeader *)resources[12 + (eRand() & 1)].anim, 0.1f, 0.1f, 0x808);
        break;
    case 17:
        animAddOneShot(&animation, (AnimationHeader *)resources[8].anim, 0.1f, 0.1f, 0x808);
        break;
    case 18:
        animAddOneShot(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 0.1f, 0x808);
        break;
    case 13:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[5].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[4].anim, 0.1f, 0.1f, 8);
        f100 = (GameObject *)(eRand() % 20);
        f3C4 = 0;
        f3C8 = stunStart + 240;
        break;
    case 14:
        animAddOneShot(&animation, (AnimationHeader *)resources[19].anim, 0.1f, 0.1f, 0x808);
        break;
    case 16:
        animAddOneShot(&animation, (AnimationHeader *)resources[18].anim, 0.1f, 0.1f, 0x808);
        break;
    case 15:
        if (angry)
            animAddOneShot(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 0.1f, 0x808);
        else
            animAddOneShot(&animation, (AnimationHeader *)resources[20].anim, 0.1f, 0.1f, 0x808);
        break;
    case 8:
        animAddOneShot(&animation, (AnimationHeader *)resources[14 + (eRand() & 1)].anim, 0.1f, 0.1f, 0x10);
        break;
    case 10:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[10 + (eRand() & 1)].anim, 0.3f, 6);
        dropTreasure(pos, heading, 36.0f, 2.0f, 2.4f, 0.6f, 4.0f, 0.75f, 0);
        angry = 0;
        f518 = 0;
        if (!(flags & 2)) {
            flags &= ~1;
            if (showCloud) {
                Point3 attach = pos;
                Point3 dir;
                modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading - 0x4000, &animation, 0, &attach, &dir,
                                          1.0f);
                new (blockAlloc(sizeof(PhProp))) PhProp(attach, (char *)resources[0].id, (char *)resources[24].id,
                                                        (char *)resources[25].id, 1, 0x4001, 0, speedScale);
                showCloud = 0;
            }
        }
        vfnC0();
        break;
    }
    state = newState;
}

extern int nmPlayersAlive;
extern int playersAlive[4];
int P_StartLightning(Point3 from, Point3 to, int width, int depth, float amp, float jitter, unsigned int color);
void objectAddToRunList(GameObject *o);

#ifdef NONMATCHING
// Draft, 13/145 identical, 0x234 vs 0x244 (the logic and the data are right; retail keeps &player in fp and the stride in s7,
// iterates `playersAlive`, `&pos` and `targets` through pointers, and has four more instructions around the copies of the two
// by-value Point3 arguments of P_StartLightning). Not tried yet: the permuter.
// The bolt starts 24 units above `at`, with the thunder (when there is one); for `delay` frames it calls a lightning bolt to every
// living player within 500 units.
BoltGoRound::BoltGoRound(Point3 at, short heading, int delay, AnimationHeader *thunder) : GameObject(at, 0, 0)
{
    endFrame = frameNm + delay;
    flags |= 0xB;
    pos.z += 24.0f;
    sound = -1;
    f54 = 0;
    if (thunder)
        sound = soundPlaySequence(thunder, this, 1.0f);
    objectAddToRunList(this);
    nmBolts = 0;
    for (int i = 0; i < nmPlayersAlive; i++) {
        Creature *c = player[playersAlive[i]].creature;
        float dx = c->pos.x - pos.x;
        float dy = c->pos.y - pos.y;
        float dz = c->pos.z - pos.z;
        if (dx * dx + dy * dy + dz * dz < 250000.0f) {
            targets[nmBolts] = c->pos;
            bolts[nmBolts] = P_StartLightning(pos, targets[i], 200, 10, 8.0f, 16.5f, 0x5E808080);
            nmBolts++;
        }
    }
}
#endif
