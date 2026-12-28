// Innoruuk::msg_run (main/Innoruuk), on its own.
#define INNORUUK_RUN            // its declaration and fields in creature.h
#include "gameobject.h"
#include "creature.h"
#include "fx.h"
#include "innoruuk.h"
#include "insphere.h"
#include "light.h"
#include "list.h"
#include "net.h"
#include "vec.h"

void *blockAlloc(int size);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 pos, short heading, AnimationState *a, int which, Point3 *at, Point3 *dir, float speed);
void modelGetCharAttachmentMatrix(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Matrix34 *out, float scale);
void modelGetShadowPos(_modelHeader *m, Matrix34 *mat, int index, Point3 *out, float *outF);
void fxRunCreatureShock(_modelHeader *m, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float size, float scale, float c,
                        unsigned int color);
void engineSetScreenColor(int r, int g, int b, int a);
void gameSetCameraShake(float amount, bool quiet);
void soundStopSound(int id);
void soundFadeStream(int stream);
int P_StartTrail(int kind, int width, float seconds, int flags, int r, int g, int b, int a);
void P_RevolveTrail(int id, Point3 center, Point3 axis, Point3 a, Point3 b, int steps);
void P_DeleteTrail(int id);
void MC_SaveCheckPoint(int a, int b, int c);
void gameNetKick(int who);
void netDisconnect();
void scriptSetGameState(char *name, int value);
extern "C" char *strcpy(char *dst, const char *src);
extern Camera *gameCam;
extern char netNetworkMode;
extern char levelName[];
extern GameObject::resourceMap innoruukResourceMap[];
extern _texture *haloTexture1, *haloTexture2;
extern ParticleDef innoruukParticle2, innoruukParticle3, summonhammerParticle, shockwaveInnoruukParticle, shockwaveInnoruukParticle2;
extern float worldDifficulty;
extern Skill *skills[];
extern char D_00485278[];       // "fx.lmp"
extern char D_0046EBB0[];       // "innoruuk.lmp"
extern char D_0046EBE0[];       // "cast1.anm"
extern char D_0046EC00[];       // "drophamr.anm"
extern char D_0046EC70[];       // "hateaura.anm"
extern char D_0046ECB0[];       // "lightning.anm"
extern char D_0046ED00[];       // "hammer.vif"
extern char D_0046ED10[];       // "hammer.tex"
extern char D_0046EDC0[];       // "spel_ew_heatwpn_hit.anm"
extern char D_0046EDD8[];       // "spel_ew_lightwpn_hit.anm"
extern char D_0046EDF8[];       // "spel_he_dismiss_bnce.anm"
extern char D_0046EE18[];       // "spel_fire_hit.anm"

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

// An angle in the half circle.
inline unsigned short randomTilt(GameObject *o) { return o->eRand() >> 1; }

inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// The god of hate. With his hammer (f3C0) he strikes (6), stamps (17, 21), shocks (18) and throws balls of hate (16); without it he summons it (20) or
// sends his two beams (15). His death (10) takes 75 seconds: he shakes the world, throws lost souls, glows, bursts, and the game goes to the last film.
void Innoruuk::msg_run()
{
    fxRunWeapon(&attack, (_modelHeader *)resources[21].anim, &hammer, pos, heading, (_modelHeader *)resources[1].anim, &animation, 0.5f, state == 6, 0, speedScale, 0);
    Point3 head;
    float size;
    modelGetShadowPos((_modelHeader *)resources[21].anim, (Matrix34 *)&hammer, 40, &head, &size);
    *(Point3 *)&light.x = head;
    lightUpdatePosition(&light);
    f434 -= 1.8f;
    if (f434 < 0.0f)
        f434 = 0.0f;
    lightSetRadius(&light, f434);
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    objectActivationCheck(600);
    int adv = creatureAdvanceAnimation(1.0f);
    slideBack(0.2f);
    vfn19b();
    switch (state) {
    case 0:
        if (enemyInZone(600.0f, 0x7FFF))
            setState(3);
        else if (f100 < stunStart)
            setState(1);
        break;
    case 1:
        if (enemyInZone(600.0f, 0x7FFF))
            setState(3);
        if (f100 < stunStart)
            setState(0);
        else
            smartWander();
        break;
    case 3:
        if (f3C0) {
            if (!enemies.first) {
                setState(0);
            } else if (enemyInZone2(0.0f, radius + 75.0f, heading, 12000, 0.4f, 0)) {
                if ((int)(eRand() % 100) < 50)
                    setState(18);
                else
                    setState(6);
            } else if (enemyInZone2(75.0f, radius + 125.0f, heading, 2000, 0.4f, 0)) {
                if ((int)(eRand() % 100) < 70)
                    setState(21);
                else
                    setState(6);
            } else if (enemyInZone2(0.0f, radius + 100.0f, heading, 20000, 0.4f, 0)) {
                setState(6);
            } else if (enemyInZone2(0.0f, radius + 135.0f, heading, 7000, 0.4f, 0)) {
                if (stunStart > f3E0)
                    setState(16);
                else
                    steerAndRouteToEnemy();
            } else if (enemyInZone2(0.0f, radius + 100.0f, heading - 0x7FFF, 4000, 0.4f, 0)) {
                setState(17);
            } else if (alternateEnemyInZone(0.0f, radius + 75.0f, heading, 12000)) {
                if ((int)(eRand() % 100) < 50)
                    setState(18);
                else
                    setState(6);
            } else if (alternateEnemyInZone(75.0f, radius + 125.0f, heading, 2000)) {
                if ((int)(eRand() % 100) < 70)
                    setState(21);
                else
                    setState(6);
            } else if (alternateEnemyInZone(0.0f, radius + 100.0f, heading, 20000)) {
                setState(6);
            } else if (alternateEnemyInZone(0.0f, radius + 135.0f, heading, 7000)) {
                if (stunStart > f3E0)
                    setState(16);
                else
                    steerAndRouteToEnemy();
            } else if (alternateEnemyInZone(0.0f, radius + 100.0f, heading - 0x7FFF, 4000)) {
                setState(17);
            } else {
                steerAndRouteToEnemy();
            }
        } else {
            if (!enemies.first) {
                setState(20);
            } else if (f3E4 < stunStart) {
                setState(20);
            } else if (enemyInZone2(0.0f, radius + 100.0f, heading, 20000, 0.4f, 0)) {
                if ((int)(eRand() % 100) < 40)
                    setState(20);
                else
                    setState(15);
            } else if (alternateEnemyInZone(0.0f, radius + 100.0f, heading, 20000)) {
                if ((int)(eRand() % 100) < 40)
                    setState(20);
                else
                    setState(15);
            } else {
                steerAndRouteToEnemy();
            }
        }
        break;
    case 5:
        if (bExitStatePersueIdle())
            setState(3);
        break;
    case 6:
        move2(Point3(0.0f, 0.0f, 0.0f));
        if (enemies.first) {
            if (adv & 1) {
                attack.pad10[0] = 115;
                attack.pad10[1] = 40;
                attack.pad10[2] = 0;
                attack.pad10[3] = 100;
                attack.pad18[0] = 64;
                attack.pad18[1] = -64;
                attack.pad18[2] = -64;
                attack.pad18[3] = -64;
                f434 = 180.0f;
                if ((int)(eRand() % 100) < 70)
                    produceGeneralDamage(0.0f, ((GameObject *)enemies.first->object)->radius + radius + 100.0f, heading, 20000, statA, statB, statC, 1, 0);
                else
                    produceGeneralDamage(0.0f, ((GameObject *)enemies.first->object)->radius + radius + 100.0f, heading, 20000, statA, statB, statC, 0x40001, 0);
            }
            if (animation.status & 8)
                turnToFace(0, ((GameObject *)enemies.first->object)->pos);
        }
        if (!(animation.status & 8))
            setState(3);
        break;
    case 21:
        move2(Point3(0.0f, 0.0f, 0.0f));
        if (enemies.first) {
            if (adv & 1) {
                gameSetCameraShake(22.0f, false);
                Point3 at(icos(heading) * 100.0f, isin(heading) * 100.0f, 0.0f);
                at += pos;
                new (blockAlloc(sizeof(LightEffect))) LightEffect(at, 200.0f, 30.0f, 0.0f, -32.0f, 200.0f, 30.0f, 0.0f, -32.0f, 72.0f, 0.0f, 0.8f, 0.3f);
                short angle = 0;
                for (int i = 0; i < 60; i++) {
                    Point3 v(icos(angle) * 100.0f, isin(angle) * 100.0f, randf(this) * 20.0f);
                    P_AddParticle(&innoruukParticle2, &at, &v, 0.0f);
                    angle += 1092;
                }
                produceGeneralDamage(0.0f, ((GameObject *)enemies.first->object)->radius + radius + 125.0f, heading, 3000, statA, statB, statC, 0x80001, 0);
            }
            if (adv & 2)
                f3D0 = 1;
            if ((animation.status & 8) && !f3D0) {
                turnToFaceEnemy();
            } else {
                attack.pad10[0] = 115;
                attack.pad10[1] = 40;
                attack.pad10[2] = 0;
                attack.pad10[3] = 100;
                attack.pad18[0] = 64;
                attack.pad18[1] = -64;
                attack.pad18[2] = -64;
                attack.pad18[3] = -64;
                f434 = 180.0f;
            }
        }
        if (!(animation.status & 8)) {
            f3D0 = 0;
            setState(3);
        }
        break;
    case 17:
        move2(Point3(0.0f, 0.0f, 0.0f));
        if (adv & 1) {
            gameSetCameraShake(22.0f, false);
            Point3 at(icos(heading) * 100.0f, isin(heading) * 100.0f, 0.0f);
            at += pos;
            new (blockAlloc(sizeof(LightEffect))) LightEffect(at, 200.0f, 30.0f, 0.0f, -32.0f, 200.0f, 30.0f, 0.0f, -32.0f, 72.0f, 0.0f, 0.8f, 0.3f);
            short angle = 0;
            for (int i = 0; i < 60; i++) {
                Point3 v(icos(angle) * 100.0f, isin(angle) * 100.0f, randf(this) * 20.0f);
                P_AddParticle(&innoruukParticle2, &at, &v, 0.0f);
                angle += 1092;
            }
            if (enemies.first)
                produceGeneralDamage(0.0f, ((GameObject *)enemies.first->object)->radius + radius + 100.0f, heading, 5000, statA, statB, statC, 0x80001, 0);
        }
        if (adv & 2)
            f3D0 = 1;
        if (f3D0) {
            attack.pad10[0] = 115;
            attack.pad10[1] = 40;
            attack.pad10[2] = 0;
            attack.pad10[3] = 100;
            attack.pad18[0] = 64;
            attack.pad18[1] = -64;
            attack.pad18[2] = -64;
            attack.pad18[3] = -64;
            f434 = 180.0f;
        }
        if (!(animation.status & 8))
            setState(3);
        break;
    case 18:
        move2(Point3(0.0f, 0.0f, 0.0f));
        if (adv & 1) {
            soundPlaySequence((AnimationHeader *)resources[26].anim, this, 1.0f);
            f3C8 = 1;
            Point3 at(icos(heading - 5000) * 50.0f, isin(heading - 5000) * 50.0f, 0.0f);
            at += pos;
            new (blockAlloc(sizeof(LightEffect))) LightEffect(at, 200.0f, 30.0f, 0.0f, -32.0f, 200.0f, 30.0f, 0.0f, -32.0f, 72.0f, 0.0f, 0.8f, 0.3f);
            short angle = 0;
            for (int i = 0; i < 60; i++) {
                Point3 v(icos(angle) * 100.0f, isin(angle) * 100.0f, randf(this) * 20.0f);
                P_AddParticle(&innoruukParticle3, &at, &v, 0.0f);
                angle += 1092;
            }
            if ((int)(eRand() % 100) < 50) {
                gameSetCameraShake(14.0f, false);
                if (enemies.first)
                    produceGeneralDamage(0.0f, ((GameObject *)enemies.first->object)->radius + radius + 75.0f, heading, 12000, statA, statB, statC, 0x40001, 0);
            } else {
                gameSetCameraShake(22.0f, false);
                if (enemies.first)
                    produceGeneralDamage(0.0f, ((GameObject *)enemies.first->object)->radius + radius + 75.0f, heading, 12000, statA, statB, statC, 0x80001, 0);
            }
        }
        if (f3C8)
            fxRunCreatureShock(getModel(), &animation, pos, heading, &fx, 4.0f, speedScale, 0.0f, 0xFF000FDC);
        if (!(animation.status & 8)) {
            f3C8 = 0;
            if (enemies.first) {
                if (enemyInZone2(75.0f, ((GameObject *)enemies.first->object)->radius + radius + 125.0f, heading, 2000, 0.4f, 0)) {
                    if ((int)(eRand() % 100) < 80)
                        setState(21);
                    else
                        setState(3);
                } else if (alternateEnemyInZone(75.0f, radius + 125.0f, heading, 2000)) {
                    if ((int)(eRand() % 100) < 80)
                        setState(21);
                    else
                        setState(3);
                } else {
                    setState(3);
                }
            } else {
                setState(3);
            }
        }
        break;
    case 14:
        if (f100 < stunStart)
            setState(3);
        break;
    case 15:
        if (enemies.first) {
            Point3 left;
            modelGetCharAttachmentPos(getModel(), pos, heading, &animation, 0, &left, 0, speedScale);
            Point3 right;
            modelGetCharAttachmentPos(getModel(), pos, heading, &animation, 1, &right, 0, speedScale);
            P_FaceSprite(left, 0.0f, 11000.0f, 220, 45, 0, 150, haloTexture1, 0, 0);
            P_FaceSprite(right, 0.0f, 11000.0f, 220, 45, 0, 150, haloTexture1, 0, 0);
            if (adv & 1) {
                new (blockAlloc(sizeof(HateBeam))) HateBeam((int)worldDifficulty, left, right, this, skills[27]);
                f4C0 = soundPlaySequence((AnimationHeader *)resources[23].anim, this, 1.0f);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8)) {
            soundStopSound(f4C0);
            f4C0 = -1;
            setState(3);
        }
        break;
    case 16:
        if (enemies.first) {
            Point3 target = pos + Point3(icos(heading), isin(heading), 0.0f) * 300.0f;
            findEnemyLeadPosition(350.0f, &target);
            if (adv & 1) {
                Point3 hand;
                modelGetCharAttachmentPos(getModel(), pos, heading, &animation, 1, &hand, 0, speedScale);
                Point3 old = pos;
                pos = hand;
                short yaw = creatureFindLeadYaw(((GameObject *)enemies.first->object), 350.0f);
                pos = old;
                glow.r = 115;
                glow.g = 40;
                glow.b = 0;
                glow.a = 100;
                glow.r2 = 64;
                glow.g2 = -64;
                glow.b2 = -64;
                glow.pad = -64;
                f3E0 = stunStart + 120;
                soundPlaySequence((AnimationHeader *)resources[24].anim, this, 1.0f);
                for (int i = 0; i < 3; i++)
                    new (blockAlloc(sizeof(HateProjectile))) HateProjectile(hand, (int)(yaw - 5500.0f) + (int)(i * 0.5f * 11000.0f), this, skills[28],
                                                                            (int)worldDifficulty, (AnimationHeader *)resources[25].anim);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            setState(3);
        break;
    case 19:
        if (!(animation.status & 8))
            setState(3);
        break;
    case 20: {
        Point3 left;
        modelGetCharAttachmentPos(getModel(), pos, heading, &animation, 0, &left, 0, speedScale);
        Point3 right;
        modelGetCharAttachmentPos(getModel(), pos, heading, &animation, 1, &right, 0, speedScale);
        attack.pad10[0] = 115;
        attack.pad10[1] = 40;
        attack.pad10[2] = 0;
        attack.pad10[3] = 100;
        attack.pad18[0] = 64;
        attack.pad18[1] = -64;
        attack.pad18[2] = -64;
        attack.pad18[3] = -64;
        f434 = 180.0f;
        Point3 at, v;
        for (int i = 0; i < 40; i++) {
            at.x = icos(eRand()) * 36.0f * isin(randomTilt(this));
            at.y = isin(eRand()) * 36.0f * isin(randomTilt(this));
            at.z = icos(randomTilt(this)) * 36.0f;
            at += left;
            v = left - at;
            P_AddParticle(&summonhammerParticle, &at, &v, 0.0f);
        }
        for (int i = 0; i < 40; i++) {
            at.x = icos(eRand()) * 36.0f * isin(randomTilt(this));
            at.y = isin(eRand()) * 36.0f * isin(randomTilt(this));
            at.z = icos(randomTilt(this)) * 36.0f;
            at += right;
            v = right - at;
            P_AddParticle(&summonhammerParticle, &at, &v, 0.0f);
        }
        if (f3DC.first) {
            int points = modelGetNmShadowPoints(((Prop *)f3DC.first->object)->f4C);
            for (int i = 0; i < points; i++) {
                Point3 glowAt;
                float glowSize;
                modelGetShadowPos(((Prop *)f3DC.first->object)->f4C, &((Prop *)f3DC.first->object)->f110, i, &glowAt, &glowSize);
                P_FaceSprite(glowAt, -12.856f, isin(stunStart << 10) * 250.0f + 10000.0f - 2013.0f + 10000.0f, 115, 40, 0, 100, haloTexture2,
                             (short)(stunStart << 6), 3);
            }
        }
        if (adv & 1) {
            if (f3DC.first) {
                delete (GameObject *)f3DC.first->object;
                listDestroy(&f3DC);
            }
            f3C0 = 1;
        }
        if (!(animation.status & 8))
            setState(3);
        break;
    }
    case 8:
        if (f3C4 && (adv & 1)) {
            f3C4 = 0;
            f3C0 = 0;
            Matrix34 mat;
            modelGetCharAttachmentMatrix((_modelHeader *)innoruukResourceMap[1].anim, pos, heading, &animation, 0, &mat, speedScale);
            PhProp *p = new (blockAlloc(sizeof(PhProp))) PhProp(Point3(0.0f, 0.0f, 0.0f), &mat, D_0046EBB0, D_0046ED00, D_0046ED10, 1, 0xC001, 0, speedScale);
            if (p)
                listOnewayLink(&f3DC, (ListHead *)p, p);
        }
        if (!(animation.status & 0x10))
            setState(0);
        break;
    case 10:
        flags64 |= 0x10000000;
        if ((adv & 1) && f3C0) {
            f3C0 = 0;
            Matrix34 mat;
            modelGetCharAttachmentMatrix((_modelHeader *)innoruukResourceMap[1].anim, pos, heading, &animation, 0, &mat, speedScale);
            new (blockAlloc(sizeof(PhProp))) PhProp(Point3(0.0f, 0.0f, 0.0f), &mat, D_0046EBB0, D_0046ED00, D_0046ED10, 1, 0x4001, 0, speedScale);
        }
        if (f3C0) {
            attack.pad10[0] = 115;
            attack.pad10[1] = 40;
            attack.pad10[2] = 0;
            attack.pad10[3] = 100;
            attack.pad18[0] = 64;
            attack.pad18[1] = -64;
            attack.pad18[2] = -64;
            attack.pad18[3] = -64;
            f434 = 180.0f;
        }
        if (stunStart - f3E8 < 3060)
            gameSetCameraShake((stunStart - f3E8) * 0.00032679737f * 5.0f, stunStart - f3E8 < 2700);
        if (stunStart - f3E8 < 2880 && frameNm % 45 == 0) {
            if (eRand() % 6 == 0) {
                switch ((unsigned short)(eRand() % 3)) {
                case 0:
                    soundPlaySequence((AnimationHeader *)lumpFindResource(D_0046EBB0, D_0046EC00), this, 1.0f);
                    break;
                case 1:
                    soundPlaySequence((AnimationHeader *)lumpFindResource(D_0046EBB0, D_0046EBE0), this, 1.0f);
                    break;
                case 2:
                    soundPlaySequence((AnimationHeader *)lumpFindResource(D_0046EBB0, D_0046ECB0), this, 1.0f);
                    break;
                }
            } else {
                switch ((unsigned short)(eRand() & 1)) {
                case 0:
                    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EDC0), this, 1.0f);
                    break;
                case 1:
                    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EDD8), this, 1.0f);
                    break;
                }
            }
        }
        if (stunStart - f3E8 > 360 && stunStart - f3E8 < 2340)
            fxRunCreatureShock(getModel(), &animation, pos, heading, &fx, 8.0f, speedScale, 0.0f, 0xFF000FDC);
        if (stunStart - f3E8 > 900 && stunStart - f3E8 < 1440) {
            float part = (stunStart - f3E8 - 900) * 0.0018518519f;
            glow.r = (int)(part * 115.0f);
            glow.g = (int)(part * 40.0f);
            glow.b = 0;
            glow.a = (int)(part * 100.0f);
            glow.r2 = (int)(part * 64.0f);
            glow.g2 = (int)(part * -64.0f);
            glow.b2 = (int)(part * -64.0f);
            glow.pad = (int)(part * -64.0f);
        }
        if (stunStart - f3E8 > 1440 && stunStart - f3E8 < 2700) {
            glow.r = 115;
            glow.g = 40;
            glow.b = 0;
            glow.a = 100;
            glow.r2 = 64;
            glow.g2 = -64;
            glow.b2 = -64;
            glow.pad = -64;
            if (stunStart % 60 == 0 && stunStart - f3E8 < 1980)
                engineSetScreenColor(220, 15, 0, 255);
            if (stunStart % 77 == 0 && stunStart - f3E8 < 1980)
                engineSetScreenColor(220, 15, 0, 255);
        }
        if (stunStart - f3E8 > 1980 && stunStart - f3E8 < 2340) {
            Point3 at, way;
            if (stunStart % 47 == 0) {
                int angle = heading + (int)(eRand() % 600) - 300;
                way = Point3(icos(angle) * 540.0f, isin(angle) * 540.0f, 50.0f);
                at.x = 0.0f;
                at.y = 0.0f;
                at.z = 160.0f;
                at += pos;
                new (blockAlloc(sizeof(HateSoul))) HateSoul(at, way, angle, 0, 1);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EDF8), this, 1.0f);
            }
            if (stunStart % 37 == 0) {
                int angle = heading + (int)(eRand() % 600) - 300;
                way = Point3(icos(angle) * 540.0f, isin(angle) * 540.0f, 50.0f);
                at.x = 0.0f;
                at.y = 0.0f;
                at.z = 160.0f;
                at += pos;
                new (blockAlloc(sizeof(HateSoul))) HateSoul(at, way, angle, 0, 1);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EDF8), this, 1.0f);
            }
        }
        if (stunStart - f3E8 > 2340 && stunStart - f3E8 < 2700) {
            Point3 at, way;
            if (stunStart % 17 == 0) {
                int angle = heading + (int)(eRand() % 600) - 300;
                way = Point3(icos(angle) * 540.0f, isin(angle) * 540.0f, 50.0f);
                at.x = 0.0f;
                at.y = 0.0f;
                at.z = 160.0f;
                at += pos;
                new (blockAlloc(sizeof(HateSoul))) HateSoul(at, way, angle, 0, 1);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EDF8), this, 1.0f);
            }
            if (stunStart % 37 == 0) {
                int angle = heading + (int)(eRand() % 600) - 300;
                way = Point3(icos(angle) * 540.0f, isin(angle) * 540.0f, 50.0f);
                at.x = 0.0f;
                at.y = 0.0f;
                at.z = 160.0f;
                at += pos;
                new (blockAlloc(sizeof(HateSoul))) HateSoul(at, way, angle, 0, 1);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EDF8), this, 1.0f);
            }
        }
        if (stunStart - f3E8 > 2700 && stunStart - f3E8 < 2880) {
            if (stunStart % 47 == 0)
                engineSetScreenColor(220, 15, 0, 255);
            if (stunStart % 37 == 0)
                engineSetScreenColor(220, 15, 0, 255);
            float fade = stunStart - f3E8 - 2700;
            fade = 180.0f / fade;
            float part = stunStart - f3E8 - 2700;
            part *= 0.0055555553f;
            glow.r = (int)(fade * 115.0f);
            glow.g = (int)(fade * 40.0f);
            glow.b = 0;
            glow.a = (int)(fade * 100.0f);
            glow.r2 = (int)(part * 255.0f + 64.0f);
            glow.g2 = (int)(part * 255.0f + -64.0f);
            glow.b2 = (int)(part * 255.0f + -64.0f);
            glow.pad = (int)(part * 255.0f + -64.0f);
        }
        if (stunStart - f3E8 > 2880 && stunStart - f3E8 < 3060) {
            glow.r2 = 255;
            glow.g2 = 255;
            glow.b2 = 255;
            glow.pad = 255;
            for (int i = 0; i < 10; i++) {
                Point3 at, v;
                inSphere(this, &v);
                v *= 40.0f;
                at = pos;
                at.z += height * 0.5f;
                P_AddParticle(&shockwaveInnoruukParticle2, &at, &v, 0.0f);
            }
            if (stunStart % 17 == 0)
                engineSetScreenColor(220, 15, 0, 255);
            if (stunStart % 37 == 0)
                engineSetScreenColor(220, 15, 0, 255);
            if (frameNm % 120 == 0 && (unsigned short)(eRand() & 1))
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EDC0), this, 1.0f);
        }
        if (stunStart - f3E8 > 3060) {
            if (stunStart - f3E8 == 3061) {
                deathEffect(this, getModel(), &animation, pos, heading, speedScale, fE4);
                flags |= 3;
                flags64 |= 0x20000000000LL;
                engineSetScreenColor(220, 15, 0, 255);
                gameSetCameraShake(20.0f, false);
                trail = P_StartTrail(7, 300, 0.3f, 7, 225, 20, 0, 64);
            }
            if (stunStart - f3E8 == 3062) {
                engineSetScreenColor(220, 15, 0, 255);
                gameSetCameraShake(20.0f, false);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EE18), this, 1.0f);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_0046EBB0, D_0046EC70), this, 1.0f);
                gameCam->Pop();
            }
            if (stunStart - f3E8 > 3060 && stunStart - f3E8 < 3125) {
                f3EC += 5;
                P_RevolveTrail(trail, pos + Point3(0.0f, 0.0f, height * 0.5f), Point3(0.0f, 0.0f, 1.0f), Point3(f3EC, 0.0f, 0.0f),
                               Point3(f3EC + 48, 0.0f, 0.0f), 60);
                for (int i = 0; i < (f3EC + 48) * 6.28 * 0.100003f; i++) {
                    Point3 at, v;
                    inSphere(this, &v);
                    int angle = eRand();
                    at.x = icos(angle) * (f3EC + 48);
                    at.y = isin(angle) * (f3EC + 48);
                    at.z = height * 0.5f;
                    at += randomPoint(this) * 12.0f;
                    at += pos;
                    P_AddParticle(&shockwaveInnoruukParticle, &at, &v, 0.0f);
                }
            }
        }
        if (stunStart - f3E8 == 3125)
            P_DeleteTrail(trail);
        if (stunStart - f3E8 == 4500) {
            MC_SaveCheckPoint(0, 0, 1);
            if (netNetworkMode) {
                gameNetKick(0);
                netDisconnect();
            }
            objectRemoveFromRunList(this);
            scriptSetGameState("whichAct", -2);
            strcpy(levelName, "actintro");
            levelName[0x50] = -1;
            soundFadeStream(0);
        }
        break;
    }
}
