// Unit main/Player: the player character and the per-player data (skills, feats, ammunition, armor caches).
#include "net.h"
#include "item.h"

extern PlayerGold player[];

extern int nmPlayersAlive;
extern int playersAlive[];              // the numbers of the players that are alive

// Whether no local player is alive (the game is over for this machine).
int playerNetDead(void)
{
    for (int i = 0; i < nmPlayersAlive; i++) {
        if (netPlayerIsLocal(playersAlive[i]))
            return 0;
    }
    return 1;
}

#ifdef NONMATCHING
// Draft, 15/17 aligned, same size: only the base register differs (retail walks pointers that start at player + 0x1348 and read
// `used` at offset 0; ours starts at 0x148 and reads it at +0x1200). Same layout question as playerAmmoRemaining: retail's
// inventory page looks like {used, pad, slots[64]}, an array of four from 0x140 with the three pages at index 1..3 (net.h
// has {slots[64], used, pad} x 3 from 0x148; changing it touches prop.cpp and debugrecall.cpp).
// What retail's debug log left: a walk over the items of the three inventory pages that prints nothing.
void playerLogInventory(int p)
{
    PlayerGold::InventoryPage *page = player[p].pages;
    for (int n = 2; n >= 0; n--, page++) {
        for (int i = 0; i < page->used; i++) {
        }
    }
}

#endif

#ifdef NONMATCHING
// Draft, 13/21 aligned (0x4c vs 0x5c): our loop keeps the id in a register as lhu and sign-extends it again; retail loads it
// with lh at each test (the first test outside the loop, then the pointer walk).
// The rank of skill `id` of player `p`, 0 when it is not learned.
int playerGetSkillRank(int p, int id)
{
    for (PlayerGold::SkillRank *s = player[p].skills; s->id != -1; s++) {
        if (s->id == id)
            return s->rank;
    }
    return 0;
}

// Draft, 9/37 aligned (0x7c vs 0x94): retail keeps a byte offset (`i * 4 + 0x5CA0`) next to the pointer.
// Sets the rank of skill `id`, adding the skill at the end of the list when it is new.
void playerSetSkillRank(int p, int id, int rank)
{
    PlayerGold::SkillRank *s = player[p].skills;
    int i = 0;
    if (s[0].id != -1) {
        for (;;) {
            if (s[i].id == id) {
                s[i].rank = rank;
                return;
            }
            i++;
            if (s[i].id == -1)
                break;
        }
    }
    s[i].id = id;
    s[i].rank = rank;
}

// Draft, 18/21 aligned, same size: only the base differs. Retail walks the inventory from 0x140 with the entry at +8 and the
// quantity at +0xC (our pages[0].slots start at 0x148 with them at +0 and +4): the inventory page is {used, pad, slots[64]}
// in retail, not {slots[64], used, pad} as net.h has it (same addresses, other grouping).
// How many arrows or bolts player `p` carries in the first ammunition item of the first inventory page, 0 when there is none.
int playerAmmoRemaining(int p)
{
    for (int i = 0; i < 64; i++) {
        item::description *d = (item::description *)&player[p].pages[0].slots[i];
        if (d->entry && d->entry->armorKind == 8)
            return d->quantity;
    }
    return 0;
}
#endif
