// main/Prop (props: physical objects in the world, gold, cosmetic props...)
#define PROP_UNIT   // gameobject.h: the Prop unit's method declarations
#include "net.h"
#include "gameobject.h"
#include "animationstate.h"
#include "resource.h"
#include "objectlists.h"
#include "trigger.h"
#include "script.h"      // tolower

extern char *neverSave[];

extern char D_00483B70[];       // "fx.lmp"
extern char D_00462388[];       // "inv_drop_coin.anm"
extern char D_00462370[];       // "inv_equip_coin.anm"
void hudGivePlayerGold(int player, Point3 at, int amount);
void objectAddToRunList(GameObject *o);     // not in gameobject.h: new names there shift other files' CSE hashing

extern ResourceMap goldAnm;     // "fx.lmp", "inv_drop_coin.anm"

// A coin pile of `amt` gold, dropped at pos; it plays its drop animation and stays in the run list until it lands
// (f4C = landed, f50 = the frame it was created on).
Gold::Gold(Point3 pos, int amt) : GameObject(pos, 0, 0)
{
    amount = amt;
    f4C = 0;
    flags |= 0x220C;
    animInitState(&anim);
    f50 = frameNm;
    animAdd(&anim, (AnimationHeader *)goldAnm.get(), 0x204);
    objectAddToRunList(this);
}

#ifdef NONMATCHING
// 35/38: retail loads the animation status into v1 (ours v0), so `f4C = 1` must get v0 before the load.
// Plays the drop sound on the frame the coin hits the floor, advances its animation and takes it off the run list
// when the animation has finished.
void Gold::msg_run()
{
    if (f4C)
        return;
    if (f50 == frameNm - 0x12)
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462388), this, 1.0f);
    animAdvanceAnimation(&anim, &pos, 0, 0);
    if (anim.status & 0x80) {
        f4C = 1;
        objectRemoveFromRunList(this);
    }
}
#endif

// Case-insensitive match of `b` against the start of `a` (stops at the end of b): 0 when equal so far, 1 otherwise.
int strticmp(const char *a, const char *b)
{
    while (*b) {
        int c = *a++;
        int d = *b++;
        if (tolower(c) != tolower(d))
            return 1;
    }
    return 0;
}

// Scene lumps that are never saved (always reloaded from the lump): matched case-insensitively against this list.
int neverSaveAlwaysLoadFromLump(char *name)
{
    if (name) {
        for (int i = 0; neverSave[i]; i++) {
            if (strcasecmp(name, neverSave[i]) == 0)
                return 1;
        }
    }
    return 0;
}

void UserParamProp::msg_run()
{
    animAdvanceAnimation(&anim, &pos, 0, 0);
    f15C = objectActiveProcessing(this, f15C, 0x1E0);
}

void UserParamProp::msg_poke(int who)
{
    objectDoMyActions(this, 1);
    delete this;
}

void CosmeticPropAnim::msg_run()
{
    f8C = objectActiveProcessing(this, f8C, 0x1E0);
    animAdvanceAnimation(&anim, &pos, 0, 0);
}

// A player touching a landed coin pile picks it up.
void Gold::msg_collision(GameObject *other)
{
    if (other->flags & 0x20000)
        return;
    if (!f4C)
        return;
    if (!(other->flags & 0x40))
        return;
    if (!amount)
        return;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462370), this, 1.0f);
    hudGivePlayerGold(((PlayerCreature *)other)->playerIndex, pos, amount);
    amount = 0;
    objectAddToDeleteList(this);
}
