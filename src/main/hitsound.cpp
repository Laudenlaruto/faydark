// playHitSound (main/drawCharacterCallBack), on its own with the few declarations it needs: its code (the data the build
// emits before atanhi) changed with a new declaration in creature.h (the CloudGiant constructor).
struct AnimationHeader;
class GameObject {
public:
    char pad00[0x10];
};

class Creature : public GameObject {
public:
    char pad10[0xA0 - 0x10];
    long long flags64;          // 0xA0
    char padA8[0x234 - 0xA8];
    float maxHitPoints;         // 0x234
};

struct ItemDescription {        // as far as the worn armor is read
    char pad00[8];
    long long flags;            // 0x08
};

struct PlayerSlot {             // one entry of player[] (0x5DB0 bytes)
    char pad0000[0xB0];
    float maxHp;                // 0xB0
    char pad00B4[0x5570 - 0xB4];
    Creature *creature;         // 0x5570
    char pad5574[0x5588 - 0x5574];
    ItemDescription *equipped[16];  // 0x5588
    char pad55C8[0x5DB0 - 0x55C8];
};
extern PlayerSlot player[];

extern "C" int sprintf(char *dst, const char *fmt, ...);
extern "C" char *strcat(char *dst, const char *src);
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void *lumpFindResource(char *lump, char *name);

// Plays the sound of a hit: "hit_<material>" by what was hit (a creature's flags64 bits, or the armor the player wears in
// slot 4), then "_slsh" / "_slash" / "_pierce" / "_bludg" by the damage kind, and "_miss", "_lt", "_med" or "_hvy" by the
// damage against the hit points. `type` 0: `c` was hit; else the player `p`. Nothing for the damage kinds 0xC000.
void playHitSound(int type, Creature *c, int p, int kinds, float damage, int hit)
{
    char buf[0x40];
    char suffix[0x40];
    int material = 0;
    if (kinds & 0xC000)
        return;
    sprintf(buf, "hit_flesh");
    if (type == 0) {
        long long f = c->flags64;
        if (f & 0x800000000LL) {
            sprintf(buf, "hit_lthr");
            material = 2;
        } else if (f & 0x1000000000LL) {
            sprintf(buf, "hit_chnmail");
            material = 3;
        } else if (f & 0x2000000000LL) {
            sprintf(buf, "hit_mtlplate");
            material = 4;
        } else if (f & 0x10000000000LL) {
            sprintf(buf, "hit_bone");
            material = 5;
        } else if (f & 0x8000000000LL) {
            sprintf(buf, "hit_exo");
            material = 6;
        } else if (f & 0x4000000000LL) {
            sprintf(buf, "hit_stone");
            material = 7;
        } else if (f & 0x400000000LL) {
            sprintf(buf, "hit_cloth");
            material = 1;
        }
    } else {
        ItemDescription *armor = player[p].equipped[4];
        if (armor) {
            long long f = armor->flags;
            if (f & 0x80000) {
                sprintf(buf, "hit_cloth");
                material = 1;
            } else if (f & 0x100000) {
                sprintf(buf, "hit_lthr");
                material = 2;
            } else if (f & 0x200000) {
                sprintf(buf, "hit_chnmail");
                material = 3;
            } else if (f & 0x400000) {
                sprintf(buf, "hit_mtlplate");
                material = 4;
            }
        }
    }
    if (kinds & 8) {
        if ((unsigned)(material - 6) < 2)
            sprintf(suffix, "_slsh");
        else
            sprintf(suffix, "_slash");
    } else if (kinds & 4)
        sprintf(suffix, "_pierce");
    else if (material == 5)
        sprintf(suffix, "_bludg");
    else
        sprintf(suffix, "_bludg");
    if (!hit)
        strcat(suffix, "_miss.anm");
    else {
        float ratio = damage / (type == 0 ? c->maxHitPoints : player[p].maxHp);
        if (ratio < 0.25f)
            strcat(suffix, "_lt.anm");
        else if (ratio < 0.6f)
            strcat(suffix, "_med.anm");
        else
            strcat(suffix, "_hvy.anm");
    }
    strcat(buf, suffix);
    if (type == 0)
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", buf), c, 1.0f);
    else
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", buf), player[p].creature, 1.0f);
}
