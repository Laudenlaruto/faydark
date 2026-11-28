// Unit main/Critter.
#include "monsters.h"

__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);
void modelSetFade(char fade);
void modelResetOptionalParams(void);

// Draws the critter lifted by `lift`; while it dies (states 14 and 16) it is faded out by half of that lift and not drawn at all
// once the fade is 0x62 or more.
void Critter::msg_draw()
{
    Point3 saved = pos;
    pos.z += lift;
    if (state == 14 || state == 16) {
        int fade = (int)(lift * 0.5f);
        modelSetFade(fade);
        if (fade < 0x62)
            draw(model, texture, 0);
        modelResetOptionalParams();
    } else
        draw(model, texture, 0);
    pos = saved;
}

// Touching a critter: one that is dying (state 12) ignores it, one that is frightened (13) calms down into state 14, and an idle
// one (state 0 or 1) with f3CC (at 0x428) set remembers what touched it as an enemy and goes to state 7.
void Critter::msg_collision(GameObject *other)
{
    if (state == 12)
        return;
    if (state == 13) {
        setState(14);
        return;
    }
    if ((unsigned short)state < 2) {
        if (!f3CC)
            return;
        if (other)
            listOnewayLink(&enemies, (ListHead *)other, other);
        setState(7);
    }
}

void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
extern const char D_00485190[];  // "path"

// The critter's states: 0 and 1 idle / wander (both pick when to move next), 7 flee, 12 idle animation, 13 and 15 the
// attack animation (15 also resets the lift), 14 and 16 the dying ones. A critter with a "path" tag always goes to 12 first;
// states 13-16 can only move among themselves (13 -> 14, 15 -> 16). Any other state keeps the current one.
void Critter::setState(int newState)
{
    if (newState != 12 && findTagString((char *)D_00485190, 0))
        newState = 12;
    if (state == 13 && (unsigned)(newState - 13) >= 2)
        newState = 13;
    else if (state == 14)
        newState = 14;
    if (state == 15 && (unsigned)(newState - 15) >= 2)
        newState = 15;
    else if (state == 16 && (unsigned)(newState - 15) >= 2)
        newState = 16;
    switch (newState) {
    case 12:
        animAddTransitionTo(&animation, anim420, 0.01f, 0x803);
        break;
    case 0:
        f100 = (GameObject *)(stunStart + f400 + eRand() % 0x78);
        f408 = stunStart + f404 + eRand() % 0x3C;
        animAddTransitionTo(&animation, anim414, 0.3f, 3);
        break;
    case 1:
        f100 = (GameObject *)(stunStart + f3FC + eRand() % 0x78);
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        if ((flags64 & 0xC00000) && anim424)
            animAddTransitionTo(&animation, anim424, 0.1f, 0x803);
        else
            animAddTransitionTo(&animation, anim420, 0.1f, 0x803);
        break;
    case 7:
        if (!f3CC)
            newState = state;
        else {
            f100 = (GameObject *)(stunStart + eRand() % 0x78 + 0x3C);
            resetRouting();
            animAddTransitionTo(&animation, (AnimationHeader *)f3CC, 0.01f, 0x803);
        }
        break;
    case 15:
        if (f434 & 1)
            lift = 0.0f;
    case 13:
        f100 = (GameObject *)(stunStart + 0x12C);
        f408 = stunStart + f404 + eRand() % 0x3C;
        animAddTransitionTo(&animation, anim42C, 0.3f, 3);
        break;
    case 14:
    case 16:
        f100 = (GameObject *)stunStart;
        flags |= 1;
        animAddTransitionTo(&animation, anim430, 0.01f, 0x803);
        break;
    default:
        newState = state;
        break;
    }
    state = newState;
}

extern "C" int strcasecmp(const char *a, const char *b);
int strticmp(const char *a, const char *b);
extern char levelName[];
extern const char D_00485198[];  // "oneshot"
extern const char D_004851A0[];  // "bat"
extern const char D_004851A8[];  // "kitten"
extern const char D_004851B0[];  // "name"
extern const char D_004851B8[];  // "pengo"
extern const char D_004851C0[];  // "shark"
extern const char D_004851C8[];  // "crab"
extern const char D_004851D0[];  // "raven"
extern const char D_004851D8[];  // "hop.anm"
extern const char D_004851E0[];  // "kelsel"
extern const char D_004851E8[];  // "intro"
extern const char D_004851F0[];  // "fish"
extern const char D_004851F8[];  // "seagull"
extern const char D_00485200[];  // "rat"
extern const char D_00485208[];  // "catfish"
extern const char D_00485210[];  // "drake"
extern const char D_00485218[];  // "bflya"
extern const char D_00485220[];  // "bflyb"
extern const char D_00485228[];  // "orca"
extern const char D_0046DE18[];  // "kitten%d"
extern const char D_0046DE28[];  // "jump_xy.anm"
extern const char D_0046DE38[];  // "pengo_cluck.anm"
extern const char D_0046DE48[];  // "pengo_flap.anm"
extern const char D_0046DE58[];  // "flutter.anm"
extern const char D_0046DE68[];  // "stretch.anm"
extern const char D_0046DE78[];  // "preen.anm"
extern const char D_0046DE88[];  // "bullfrog"
extern const char D_0046DE98[];  // "fishdead"
extern const char D_0046DEA8[];  // "idlea.anm"
extern const char D_0046DEB8[];  // "idleb.anm"

// What sets one kind of critter apart from the others, by the name of its model: how long it idles or wanders, which extra
// animations it has (looked up by name in the lump `lump`), its size, and for some how it sits above the ground or whether
// it starts in a dying (oneshot) state.
void Critter::specificInit(char *name, char *lump)
{
    if (!strcasecmp(name, D_004851A0)) {
        flags |= 1;
        flags64 |= 0x100000;
    } else if (!strticmp(name, D_004851A8)) {
        f3FC = 0xB4;
        f400 = 0xB4;
        f434 &= ~2;
        f404 = 0x78;
        char *tag = findTagString((char *)D_004851B0, 0);
        if (tag) {
            for (int i = 0; i < 4; i++) {
                char buf[16];
                sprintf(buf, D_0046DE18, i);
                if (!strticmp(tag, buf)) {
                    chunkSet |= 1 << i;
                    break;
                }
            }
        }
        anim418 = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DE28);
    } else if (!strcasecmp(name, D_004851B8)) {
        f3FC = 0x1E0;
        f400 = 0x168;
        f404 = 0x78;
        anim418 = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DE38);
        anim41C = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DE48);
    } else if (!strcasecmp(name, D_004851C0)) {
        c28 = 0x28;
    } else if (!strcasecmp(name, D_004851C8)) {
        f3FC = 0xB4;
        f400 = 0xB4;
        flags |= 1;
        speedScale = (int)eRand() * 0.0000152587890625f + 1.5f;
    } else if (!strcasecmp(name, D_004851D0)) {
        flags64 |= 0x100000;
        f434 |= 1;
        f43C = 0xC8;
        f404 = 0xF0;
        anim418 = (AnimationHeader *)lumpFindResource(lump, (char *)D_004851D8);
        anim41C = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DE58);
        if (!strticmp(levelName + 0x51, D_004851E0) || !strticmp(levelName + 0x51, D_004851E8))
            flags64 |= 0x2000000;
    } else if (!strticmp(name, D_004851F0)) {
        flags |= 1;
        lift += (int)eRand() * 0.0000152587890625f * 60.0f;
    } else if (!strcasecmp(name, D_004851F8)) {
        flags64 |= 0x100000;
        if (findTagInt((char *)D_00485198, 0))
            setState(14);
        else
            setState(15);
        flags |= 1;
        f43C = 0xC8;
        f434 |= 1;
        f404 = 0x168;
        anim418 = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DE68);
        anim41C = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DE78);
    } else if (!strcasecmp(name, D_00485200)) {
        speedScale = 1.2f;
        flags |= 1;
    } else if (!strcasecmp(name, D_0046DE88)) {
        f3FC = 0x168;
        f400 = 0x168;
        speedScale = 0.75f;
        flags |= 1;
    } else if (!strcasecmp(name, D_00485208)) {
        f434 |= 4;
        flags |= 1;
        turnSpeed = 0.2f;
    } else if (!strcasecmp(name, D_0046DE98)) {
        f434 |= 4;
        turnSpeed = 0.2f;
        lift = 8.0f;
    } else if (!strcasecmp(name, D_00485210)) {
        if (findTagString((char *)D_00485190, 0))
            return;
        flags64 |= 0x100000;
        setState(15);
        flags |= 1;
        f434 |= 1;
        f43C = 0xC8;
        f404 = 0x168;
        anim418 = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DEA8);
        anim41C = (AnimationHeader *)lumpFindResource(lump, (char *)D_0046DEB8);
    } else if (!strcasecmp(name, D_00485218) || !strcasecmp(name, D_00485220)) {
        flags |= 1;
    } else if (!strcasecmp(name, D_00485228)) {
        c28 = 0x78;
    }
}
