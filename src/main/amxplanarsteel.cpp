// amxPlanarSteel (main/amxGivePlayerItem), apart from the headers.
struct __amx;
struct Skill;
struct Spell;
struct Creature {
    void addSpell(Spell *spell);
};
class SpellPlanarSteelEffect {
public:
    char pad[0x6C];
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
int amxPlanarSteel(__amx *amx, int *params)
{
    int i;

    for (i = 0; i < nmPlayers; i++) {
        if (player[i].cooldown > 0.0f)
            player[i].cooldown = player[i].cooldownMax;
        if (player[i].hero) {
            SpellPlanarSteelEffect *s = (SpellPlanarSteelEffect *)blockAlloc(0x6C);
            if (s)
                new (s) SpellPlanarSteelEffect(1, player[i].hero, skills[0x1D]);
            player[i].hero->addSpell((Spell *)s);
        }
    }
    return 0;
}
