// hudAssignSpellBookSpell (main/hudMsgCallback), on its own with the few declarations it needs: in hudmsgcallback.cpp its
// code changed with new names in creature.h, light.h and other shared headers, which kept members out of them.

struct AnimationHeader;
class GameObject;

struct PlayerGold {
    struct SkillSlot {          // 0x68 bytes each
        char name[0x20];        // 0x00: "newstyle"
        short skill;            // 0x20: index into skills[], -1 = free
        short f22;
        char active;            // 0x24
        unsigned char kind;     // 0x25
        char pad26[0x48 - 0x26];
        long long feat;         // 0x48
        char pad50[0x68 - 0x50];
    };
    struct Timer {              // 0x68 bytes each
        char pad00[8];
        short id;               // 0x08
        char pad0A[0x68 - 0x0A];
    };
    char pad0000[0x55D8];
    SkillSlot skillSlots[15];   // 0x55D8
    char pad5BF0[0x5DB0 - 0x5BF0];
    Timer *timers() { return (Timer *)((char *)this + 0x55F0); }
};
extern PlayerGold player[];

struct SkillHead {
    char pad00[8];
    int f08;                    // 0x08
};
extern SkillHead *skills[];

extern const char D_00484B38[];         // "fx.lmp"
extern const char D_0046A948[];         // "menu_spell_assign.anm"
extern "C" char *strstr(const char *, const char *);
extern "C" char *strcpy(char *, const char *);
void givePlayerFeat(long long feat, int p, int slot);
int playerGetSkillRank(int p, int skill);
int netPlayerIsLocal(int player);
void *lumpFindResource(char *lump, char *name);
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);

// Puts `spell` into slot `slot` of the spell book of player `p`: a skill (`kind` 1) or a feat. The spell already sitting in
// another slot of the first eight moves to the slot being left (given again as skill or feat). The slot's skill is read as
// `unsigned short` (retail's lhu + sll/sra test), and `old` is declared before `other`: that order gives retail's allocation
// (rasolve had said it was allocation only).
void hudAssignSpellBookSpell(int p, int slot, int kind, long spell)
{
    PlayerGold::SkillSlot *dst = &player[p].skillSlots[slot];
    int found = -1;
    for (int i = 0; i < 8; i++) {
        if (kind == 1) {
            if (player[p].skillSlots[i].skill == spell)
                found = i;
        } else {
            if (player[p].skillSlots[i].feat == spell)
                found = i;
        }
    }
    if (found != -1) {
        unsigned short old = dst->skill;
        PlayerGold::SkillSlot *other = &player[p].skillSlots[found];
        other->feat = -1;
        other->skill = old;
        if ((short)old != -1) {
            if (strstr(dst->name, "newstyle")) {
                strcpy(other->name, "newstyle");
                other->kind = skills[dst->skill]->f08;
                other->active = playerGetSkillRank(p, dst->skill);
            } else
                givePlayerFeat(0x20000, p, found);
        }
    }
    if (kind == 1) {
        strcpy(dst->name, "newstyle");
        for (int i = 0; i < 8; i++) {
            if (player[p].timers()[i].id == spell)
                player[p].timers()[i].id = 0;
        }
        dst->skill = spell;
        dst->kind = skills[(int)spell]->f08;
        dst->active = playerGetSkillRank(p, spell);
    } else
        givePlayerFeat(spell, p, slot);
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484B38, (char *)D_0046A948), 0, 1.0f);
}
