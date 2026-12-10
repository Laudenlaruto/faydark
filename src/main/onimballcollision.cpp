// OniBall::msg_collision (unit main/Chest), on its own: the shared OniBall declaration has no msg_collision.
struct PlayerSlot {
    char pad000[0xAC];
    float hp, hpMax, hpBonus;       // 0xAC
    char pad0B8[0xC4 - 0xB8];
    float mp, mpMax, mpBonus;       // 0xC4
    char pad0D0[0x5DB0 - 0xD0];
};

struct PadState {
    int pad00[2];
    int buttons;                    // 0x08
    int pad0C[0x58 / 4 - 3];
};

class SkillLifeTap {
public:
    int getAmount(int level);
};

struct SkillTable {
    char pad000[0xEC];
    SkillLifeTap *lifeTap;          // 0xEC
};

struct GameObject {
    char pad000[0xC];
    int flags;                      // 0x0C
    char pad010[0xFC - 0x10];
    int fFC;
};

struct Creature : public GameObject {
    char pad100[0x3A0 - 0x100];
    int f3A0;
    int pad3A4;
    int f3A8;
    char pad3AC[0x3C0 - 0x3AC];
    int slot;                       // 0x3C0
};

class OniBall {
public:
    char pad000[0x54];
    int f54;
    char pad058[0x74 - 0x58];
    signed char f74;
    void msg_collision(GameObject *o);
};

extern int frameNm;
extern PlayerSlot player[];
extern PadState pad[];
extern int blockButton[];
extern SkillTable skills;
int playerGetSkillRank(int who, int skill);

// Collided with a blocking player who has Life Tap: absorbs the ball and heals.
void OniBall::msg_collision(GameObject *o)
{
    Creature *c = (Creature *)o;
    if (!(c->flags & 0x20000)) {
      if (c->flags & 0x40) {
        if (playerGetSkillRank(c->slot, 0x3B) > 0) {
            if (pad[c->slot].buttons & blockButton[c->slot]) {
                c->fFC = frameNm;
                PlayerSlot *p = &player[c->slot];
                int amt = skills.lifeTap->getAmount(playerGetSkillRank(c->slot, 0x3B));
                if (f74 == 0) {
                    p->hpBonus += amt;
                    if (p->hpMax < p->hp + p->hpBonus)
                        p->hpBonus = p->hpMax - p->hp;
                    c->f3A0 = 0x1E;
                } else if (f74 == 1) {
                    p->mpBonus += amt;
                    if (p->mpMax < p->mp + p->mpBonus)
                        p->mpBonus = p->mpMax - p->mp;
                    c->f3A8 = 0x1E;
                }
                f54 = frameNm;
            }
            }
        }
    }
}
