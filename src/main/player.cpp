// Unit main/Player: the player character and the per-player data (skills, feats, ammunition, armor caches).
#include "net.h"
#include "item.h"
#include "player.h"

extern const float D_00480548;

extern float lightIntensity[];          // per player: the glow of the spell effect and how fast it changes
extern float lightInc[];
extern float spellAlpha[];              // the effect's opacity
extern float spellAlphaInc[];

#ifdef NONMATCHING
// 25/26 aligned, same size: retail stores intensity, alpha, inc, alphaInc but hoists the array addresses in the order
// intensity, inc, alpha, alphaInc; in either source order of the four stores one pair of stores (or addresses) swaps.
// Stops every player's spell glow.
void playerClearSpellEffect(void)
{
    for (int i = 0; i < nmPlayers; i++) {
        lightIntensity[i] = 0;
        lightInc[i] = 0;
        spellAlpha[i] = 0;
        spellAlphaInc[i] = 0;
    }
}
#endif

void playerPlaySound(int slot, int sound);
void gameBuildCollisionPlanes(Point3 *p);
float distanceToPlane(Point3 *a, Point3 *b, Point3 *c);
extern Point3 gameFlatCollidePoints[];      // the four planes of the view frustum, as points and normals
extern Point3 gameFlatCollideNormals[];

// Spends `cost` of the player's energy; when there is not enough, the special attack in progress is cancelled and the
// "not enough" sound plays. Returns whether it was paid.
int Player::consumeEnergy(float cost)
{
    PlayerGold::Energy *e = &player[slot].energy;
    if (cost <= e->current) {
        e->current -= cost;
        return 1;
    }
    f470 = 0;
    if (f578 == 5)
        f578 = 2;
    playerPlaySound(slot, 4);
    return 0;
}

// Whether `p` is outside the view frustum (behind one of its four planes).
int Player::outsideFrustum(Point3 *p)
{
    gameBuildCollisionPlanes(p);
    for (int i = 0; i < 4; i++) {
        if (distanceToPlane(&gameFlatCollidePoints[i], &gameFlatCollideNormals[i], p) < 0.0f)
            return 1;
    }
    return 0;
}

// Whether the player may attack `other`: a creature that is not charmed, not an ally or a player-side object and not
// invulnerable (flags 8, 0x40, 0x1000000, flags64 0x4000000), unless the creature is marked friendly (flags64 0x800).
int Player::isEnemy(GameObject *other)
{
    int f = other->flags;
    Creature *c = (Creature *)other;
    if (!(f & 0x20))
        return 0;
    if (f & 8)
        return 0;
    if (f & 0x40)
        return 0;
    if (f & 0x1000000)
        return 0;
    if (c->charmTimer)
        return 0;
    long long state = c->flags64;
    if (state & 0x4000000)
        return 0;
    if (state & 0x800)
        return 0;
    return 1;
}

// Gets the player off a mount: the last animation slot is reset and the state returns to 2.
void Player::dismount()
{
    animation.slots[animation.count - 1].f10 = 1.0f;
    f578 = 2;
    f440 = frameNm;
    animation.slots[animation.count - 1].f14 = D_00480548;
}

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
// `used` at offset 0; ours starts at 0x148 and reads it at +0x1200). Same question as playerAmmoRemaining: the constant part
// of the address is folded into the base differently (tried {used, pad, slots[64]} x 4 from 0x140: it cannot hold, the
// slots of a page and its count are 0x1200 apart in the {slots, used, pad} layout the other code relies on).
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
// quantity at +0xC (our pages[0].slots start at 0x148 with them at +0 and +4): the same addresses, folded into the base
// register differently (a different type for the slot array in retail; not found).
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
