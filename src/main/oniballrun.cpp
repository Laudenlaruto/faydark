// OniBall::msg_run (main/Container), on its own: how the compiler forms the addresses of pad and blockButton in it changed with what
// stood ahead of it in container.cpp.
#define PROPS_RUN               // the props' declarations in gameobject.h
#include "gameobject.h"
#include "light.h"

struct PlayerSlot {
    char pad0000[0xAC];
    float hp;                   // 0xAC
    char pad00B0[0x5570 - 0xB0];
    GameObject *creature;       // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];
extern int nmPlayersAlive;
extern int playersAlive[4];
extern int blockButton[];
struct PadState {
    int pad00[2];
    int buttons;                     // 0x08
    int pad0C[0x58 / 4 - 3];
};
extern PadState pad[];
extern ParticleDef oniRedParticle;
extern ParticleDef oniBlueParticle;
int playerGetSkillRank(int who, int skill);

// Homes on the nearest player with Life Tap (skill 0x3B) while that player blocks, faster from farther away; otherwise it wanders to
// a random point near itself.
void OniBall::msg_run()
{
    int best = -1;
    float bestDist = 100000000.0f;
    for (int i = 0; i < nmPlayersAlive; i++) {
        int s = playersAlive[i];
        if (playerGetSkillRank(s, 0x3B) > 0) {
            GameObject *c = player[s].creature;
            float d = sqrtf(distSq(&c->pos, &pos));
            if (d < bestDist) {
                best = s;
                bestDist = d;
            }
        }
    }
    int homing = 0;
    if ((int)eRand() % 0x10000 < 0x1428) {
        f68.x = pos.x - 500.0f + (float)(int)(eRand() % 1000);
        f68.y = pos.y - 500.0f + (float)(int)(eRand() % 1000);
        f68.z = pos.z - (float)(int)(eRand() % 500) + 500.0f;
    }
    if (best != -1) {
        if (player[best].hp > 0.0f && (pad[best].buttons & blockButton[best])) {
            GameObject *c = player[best].creature;
            homing = 1;
            f68.x = c->pos.x;
            f68.y = c->pos.y;
            f68.z = c->pos.z + 36.0f;
        }
    }
    int turn = 0x666;
    int speed = 200;
    if (homing) {
        float t = dist2D(&f68, &pos) * 0.0138888881f;
        if (t > 1.0f)
            t = 1.0f;
        else if (t < 0.6f)
            t = 0.6f;
        speed = (int)(t * (float)speed);
    }
    if (!homing)
        turn /= 5;
    short d = (short)(iatan2(f68.y - pos.y, f68.x - pos.x) - heading);
    if ((d < 0 ? -d : d) < turn)
        heading += d;
    else if (d > 0)
        heading += turn;
    else
        heading -= turn;
    f5C.x = icos(heading) * (float)speed;
    f5C.y = isin(heading) * (float)speed;
    d = (short)(f68.z - pos.z);
    if (d > -10 && d < 10)
        f5C.z = 0.0f;
    else
        f5C.z = d > 0 ? 200.0f : -200.0f;
    if (!homing)
        f5C = Point3(icos(heading) * 60.0f, isin(heading) * 60.0f, 50.0f);
    Point3 zero(0.0f, 0.0f, 0.0f);
    if ((signed char)f74 == 0)
        P_AddParticle(&oniRedParticle, &pos, &zero, 0.0f);
    else
        P_AddParticle(&oniBlueParticle, &pos, &zero, 0.0f);
    move(f5C);
    if (frameNm >= f54)
        delete this;
}
