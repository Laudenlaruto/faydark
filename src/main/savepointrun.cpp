// Savepoint::msg_run (main/Container), on its own.
#define SAVEPOINT_RUN           // its fields in gameobject.h
#define CAMERA_RESET            // Camera::Reset in net.h
#include "gameobject.h"
#include "math3d.h"
#include "particle.h"
#include "light.h"
#include "net.h"
#include "vec.h"
#include "insphere.h"

extern int nmPlayersAlive;
extern char MC_LastModeSuccessful;
extern short gameDeathTimerSingle[4];
extern signed char netForceLocalUpdate;
extern ParticleDef saveParticle, saveParticle2;
int MC_GetAsyncMode();
int netGetLocalPlayerNm(int n);
void MC_SaveCheckPoint(int a, int b, int c);
void msgHudSavePoint(Savepoint *s);
int gameCheckNoSaveZone();
void playerRaisePlayer(int who, Point3 at);
void enumerateAlivePlayers();
void coreStartSwitchScene(int scene);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);
void matRot(Matrix33 *m, int axis, short ang);
int modelGetNmShadowPoints(_modelHeader *m);
void modelGetShadowPos(_modelHeader *m, AnimationState *a, Point3 at, short heading, int n, Point3 *pos, float *spin, Matrix33 *mat, float f);

// How far a light reaches.
static inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// A random number from 0 to 1.
static inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

#ifdef NONMATCHING
// NONMATCHING: 599 of 606, same size and frame: only at gameDeathTimerSingle[dead] (0x215410..0x21544C), where retail adds the index to the
// address in $a0 (addu a0,a0,v0), ours the address to the index in $a1. With `short *t = gameDeathTimerSingle; t += dead;` one word is left (the order
// of the two operands of that addu).
// The savepoint. While the game is saved at it (f84) the crystal rises and for four frames (fCC) a ring of sparks flies from it; lit
// (f80) it turns and its light breathes, or it throws up particles once it has saved by itself. Every eighth frame it looks who stands
// on it: a dead player is raised beside the others, and when all are there (and were away since the last time) the game is saved.
void Savepoint::msg_run()
{
    fC4 = objectActiveProcessing(this, fC4, 480);
    if (f84) {
        if (MC_LastModeSuccessful) {
            msgHudSavePoint(this);
            MC_LastModeSuccessful = 0;
        } else if (!MC_GetAsyncMode()) {
            f84 = 0;
        }
        if (fCC) {
            if (!f80) {
                animAdd(&anim, (AnimationHeader *)lumpFindResource("savepnt.lmp", "rise.anm"), 4);
                f78 = modelGetActiveChunks((_modelHeader *)resources[1].anim, 1);
                f80 = 1;
            }
            if (fCC == 1)
                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "game_lvl_save.anm"), this, 1.0f);
            if (fCC) {
                Matrix33 m;
                Point3 at;
                Point3 dir;
                Point3 vel = randomPoint(this) * 5.0f;
                Point3 axis(1.0f, 0.0f, 0.0f);
                Point3 centre;
                float spin;
                modelGetShadowPos((_modelHeader *)resources[1].anim, &anim, pos, heading, modelGetNmShadowPoints((_modelHeader *)resources[1].anim) - 1, &centre, &spin, 0, 1.0f);
                fCC++;
                matIdent(&m);
                matRot(&m, 2, fCC * 2000);
                for (int a = 0; a <= 0xFFFF; a += 1000) {
                    matRot(&m, 2, 1000);
                    matTransform(&dir, &m, &axis);
                    vel.x = (int)(eRand() & 7) - 3;
                    vel.y = (int)(eRand() & 7) - 3;
                    vel.z = (int)(eRand() & 7) - 3;
                    for (int i = 0; i < 80; i++) {
                        float r = randf(this) * (randf(this) * 650.0f + 50.0f) + 24.0f;
                        at = centre + dir * r;
                        P_AddParticle(&saveParticle, &at, &vel, randf(this));
                    }
                }
                if (fCC > 3) {
                    fCC = 0;
                    f84 = 0;
                }
            }
        }
    }
    if (f80) {
        if (++f80 == 0)
            f80 = 1;
        if (anim.status & 0x80) {
            anim.count = 0;
            animAdd(&anim, (AnimationHeader *)lumpFindResource("savepnt.lmp", "float.anm"), 3);
        }
        lightSetRadius(&light, isin(f80 << 9) * 4.0f + 120.0f);
        animAdvanceAnimation(&anim, &pos, 0, 0);
    } else if (fC5) {
        Point3 at = pos + randomPoint(this) * 10.0f + Point3(0.0f, 0.0f, 50.0f);
        Point3 vel = randomPoint(this) * 10.0f;
        P_AddParticle(&saveParticle2, &at, &vel, 0.0f);
    }
    if (!(frameNm & 7)) {
        updatePlayersReady();
        int dead = -1;
        if (fC8 && nmPlayersAlive != nmPlayers && nmPlayers > 1) {
            for (int i = 0; i < nmPlayers; i++)
                if (netPlayerIsConnected(i) && player[i].hp <= 0.0f)
                    dead = i;
            if (dead != -1 && !gameDeathTimerSingle[dead]) {
                gameDeathTimerSingle[dead] = 240;
                playerRaisePlayer(dead, pos);
                netForceLocalUpdate = 1;
                enumerateAlivePlayers();
                if (netPlayerIsLocal(dead))
                    gameCam->Reset(0, 0);
                gameCam->Update();
                if (netNetworkMode && netPlayerIsLocal(dead))
                    coreStartSwitchScene(4);
            }
        }
        if (!gameCheckNoSaveZone() && fC6) {
            if (fC7 > 0) {
                fC6 = 0;
                fC5 = 1;
                MC_SaveCheckPoint(0, 0, 0);
            } else if (fC7 == -1 && fC9) {
                unsigned short *text = textGetString("CheckPointNeedPlayers");
                hudSetInfoMessage(text, 120, netGetLocalPlayerNm(0), 0);
            }
        }
    }
}
#endif
