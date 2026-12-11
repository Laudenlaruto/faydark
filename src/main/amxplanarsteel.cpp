// amxPlanarSteel (main/amxGivePlayerItem), apart from the headers.
struct __amx;
struct Skill;
struct Spell;
struct Creature {
    void addSpell(Spell *spell);
};
class SpellPlanarSteelEffect {
public:
    SpellPlanarSteelEffect(int power, Creature *target, Skill *skill);
};

void *blockAlloc(int size);
inline void *operator new(unsigned, void *p) { return p; }

struct PlayerSlot {
    char pad0000[0xAC];
    float cooldown;             // 0xAC
    float cooldownMax;          // 0xB0
    char pad00B4[0x5570 - 0xB4];
    Creature *hero;             // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];
extern int nmPlayers;
extern Skill *skills[];

// Gives every player's hero the Planar Steel effect, and refills a cooldown that is running.
// Matched by the permuter farm (10 changed lines from the draft).
int amxPlanarSteel(__amx * amx, int * params) {
    int i;
    for (i = 0; i < nmPlayers; i++) {
        Creature * * h = (Creature * *) (((char *) (& player[i])) - - 0x5570);
        float * cd = (float *) (((char *) h) - 0x54C4);
        if ((* cd) > 0.0f) {
            * cd = cd[1];
        }
        if ((* h) != 0) {
            SpellPlanarSteelEffect * s = (SpellPlanarSteelEffect *) blockAlloc(0x6C);
            if (s != 0) new(s) SpellPlanarSteelEffect(1, * h, skills[0x74 / 4]);
            (* h)->addSpell((Spell *) s);
        }
    }
    return 0;
}
