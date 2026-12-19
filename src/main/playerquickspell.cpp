// Player::playerNewQuickSpellToggle (main/Player), on its own with the few declarations it needs: in player.cpp its code
// changed with new names in creature.h, net.h and other shared headers, which kept members out of them.

struct pad {
    char pad00[8];
    int buttons;                // 0x08: digital button bits held
    int pressed;                // 0x0C: bits that went down this frame
};

class Creature {
public:
    char pad000[0x3C0];
};

class Player : public Creature {
public:
    int slot;                   // 0x3C0: which player (index into player[])
    char pad3C4[0x578 - 0x3C4];
    int f578;                   // 0x578: the player's state (5 = a special attack in progress)
    void playerNewQuickSpellToggle(pad *p);
};

struct PlayerGold {
    char pad0000[0x5570];
    Creature *creature;         // 0x5570
    char pad5574[0x5BFC - 0x5574];
    int quickSpellStep;         // 0x5BFC: -1 / 1 when a quick-spell button asked for the previous / next spell
    char pad5C00[0x5DB0 - 0x5C00];
};
extern PlayerGold player[];
extern int spellButton1[4];
extern int spellButtonUp[4];
extern int spellButtonDown[4];

// Quick spell selection: unless the spell button is held, the player is in state 5 or a step is already waiting, the up and
// down buttons ask for the previous or the next spell.
void Player::playerNewQuickSpellToggle(pad *p)
{
    PlayerGold *g = &player[slot];
    if (p->buttons & spellButton1[slot])
        return;
    if (((Player *)player[slot].creature)->f578 == 5)
        return;
    if (g->quickSpellStep)
        return;
    int pressed = p->pressed;
    if (pressed & spellButtonUp[slot])
        g->quickSpellStep = -1;
    else if (pressed & spellButtonDown[slot])
        g->quickSpellStep = 1;
}
