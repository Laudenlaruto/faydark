// Unit main/AutoProp.
#include "autoprop.h"
#include "objectlists.h"
#include "particle.h"

void objectAddToRunList(GameObject *o);
unsigned short *textGetString(char *key);
void ustrcpy(unsigned short *dst, unsigned short *src);

extern char D_004855D8[];  // AutoContainer poke name key

#ifdef NONMATCHING
extern "C" int sprintf(char *, const char *, ...);
void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
_drawRecord *modelDraw(_modelHeader *m, _texture *t, int a, Point3 at, Matrix34 *mat, AnimationState *st,
                       unsigned long flags, _drawRecord *rec, int b);
void modelResetOptionalParams();
void lightResetOptionalParams();
void lightSetAmbientColor(short *c);
void modelSetShadowScale(float f);
extern char modelClippingOn;
extern char D_004854B8[];  // "%s.vif"
extern char D_004854C0[];  // "%s.tex"
extern char D_00470D18[];  // "multiwak"

// Draws the model (and its shadow); a prop with "multiwak" tags also draws each extra model named by the tags.
// NONMATCHING 60/182 aligned, size 0x2c8 vs 0x2d8 (frame 0x1F0 vs 0x1E0): the calls, strings and branches line up,
// but the stack layout is the same and ours spills a pointer to 400(sp) where retail keeps &pos in s7, the shadow
// record in fp and the animation in s5; that costs 16 bytes of frame and shifts every register choice.
void AutoObject::msg_draw()
{
    Matrix34 mat;
    _drawRecord *rec = 0;
    AnimationState *st = 0;
#define fD0 (*(int *)((char *)this + 0xD0))
    matMakeTransYaw(&mat, pos, heading);
    if (*(char *)((char *)this + 0x9C))
        st = &anim;
    if (flags & 0x100) {
        static short flashColor[4] = {255, 255, 255, 0};      // flashColor.1053
        lightSetAmbientColor(flashColor);
    }
    modelSetShadowScale(2.0f);
    if (!(fD0 & 1))
        rec = modelDrawShadow(model, 1, &mat, st, 0);
    if (c29 == 0xFF || c28 == 0xFF)
        modelClippingOn = 1;
    if (fD0 & 2) {
        short amb[4] = {128, 128, 128, 0};
        lightSetAmbientColor(amb);
        lightSetAmbientOnly();
    }
    modelDraw(model, *(_texture **)((char *)this + 0x94), 1, pos, &mat, st, *(unsigned long *)((char *)this + 0xC8), rec, 0);
    if (*(char *)((char *)this + 0x6C)) {
        char vif[0x80];
        char tex[0x80];
        int i = 0;
        char *tag;
        do {
            tag = findTagString(D_00470D18, i);
            i++;
            if (tag) {
                sprintf(vif, D_004854B8, tag);
                sprintf(tex, D_004854C0, tag);
                _modelHeader *m = (_modelHeader *)lumpFindResource((char *)this + 0x6D, vif);
                _texture *t = (_texture *)lumpFindResource((char *)this + 0x6D, tex);
                if (!(fD0 & 1))
                    rec = modelDrawShadow(m, 1, &mat, st, 0);
                modelDraw(m, t, 1, pos, &mat, st, -1, rec, 0);
            }
        } while (tag);
    }
    modelResetOptionalParams();
    if ((flags & 0x100) || (fD0 & 2)) {
        lightResetOptionalParams();
        flags &= ~0x100;
    }
#undef fD0
}
#endif

void AutoObject::msg_run() {}
int AutoObject::msg_save(char *buf) { return 0; }
int AutoObject::msg_load(char *buf) { return 0; }
_modelHeader *AutoObject::getModel() { return model; }

extern "C" int strcasecmp(const char *a, const char *b);
extern char D_00470EC8[];  // "gothtrap"
extern char D_00470ED8[];  // "gothtrap.lmp"
extern char D_00470EE8[];  // "cs_wallcrumble.anm"
extern char D_00470F78[];  // "fayactuator"
extern char D_00470F88[];  // "fayswitc.lmp"
extern char D_00470F98[];  // "fayacthack.anm"
extern char D_00470D68[];  // "OpenChest"
extern char D_00470D78[];  // "PickUpGold"
extern char D_00485508[];  // "fx.lmp"
extern char D_00470F00[];  // "spel_he_repulse.anm"
extern char D_00470F18[];  // "hit_chnmail_bludg_hvy.anm"

void worldReleaseDoor(_worldHeader *w, int id);

// Inline here so the AutoPropLP destructor folds it in; the other units call the out-of-line copy.
inline AutoProp::~AutoProp()
{
    worldReleaseDoor(world, doorId);
}

int AutoProp::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = state;
    buf += 4;
    return buf - start;
}

// Reads the state and puts the prop in it.
int AutoProp::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    int v = *(int *)(buf - 4);
    state = v;
    setState(v);
    return buf - start;
}

#ifdef NONMATCHING
// Puts the prop in state s: the chunks of the model up to s are active, the state's animation plays to
// its end, and the passable state follows the state's flag 1.
// (Slots are 8 bytes from 0x128: the animation, then the flags; the 0x17C/0x180 fields are not in the header yet.)
// NONMATCHING 59/66 aligned, same size (animAdd mode is (flags&2) ? 3 : 6): retail keeps s+1 in a separate register for the loop guard and
// hoists this+0xC (s2) into the branch delay slot after the animation check; neither reshaped from source.
void AutoProp::setState(int s)
{
    if (s < f120) {
        char *p = (char *)this;
        state = s;
        *(int *)(p + 0x17C) = 0;
        *(long long *)(p + 0x180) = 0;
        if (s != 0) {
            long long mask = 0;
            int n = s + 1;
            for (int i = 0; i < n; i++)
                mask |= 1 << i;
            *(long long *)(p + 0x180) = mask;
        }
        *(long long *)(p + 0xC8) = modelGetActiveChunks(model, *(int *)(p + 0x180));
        p[0x9C] = 0;
        int off = state * 8 + 0x120;
        char *q = p + 0xC;
        if (*(int *)(p + off + 8)) {
            animAdd(&anim, *(AnimationHeader **)(p + off + 8), (*(int *)(q + off) & 2) ? 3 : 6);
            animSetToEnd(&anim);
        }
        setPassableState(*(int *)(q + state * 8 + 0x120) & 1);
    }
}
#endif

extern "C" int sprintf(char *, const char *, ...);
extern char D_00470FA8[];  // "hateicon"
extern char D_00470FB8[];  // "action%d"
extern char D_00470FC8[];  // "dt_brazier"
extern char D_00470FD8[];  // "spel_brazier_out.anm"

// Goes to the next state (or back to the first one when the prop loops): the model chunks that went away break off
// as props, the new animation plays, and the state's "action" scripts run.
#define fC8 (*(long long *)((char *)this + 0xC8))
#define f180 (*(long long *)((char *)this + 0x180))
void AutoProp::advanceState()
{
    char *p = (char *)this;
    int old = state;
    if (state == 0) {
        f180 |= 1;
        fC8 = modelGetActiveChunks(model, (int)f180);
    }
    long long gone = modelGetActiveChunks(model, (int)f180);
    if (state < f120 - 1) {
        state++;
        f17C = 0;
        f180 |= 1 << state;
    } else if (f11C & 0x80) {
        state = 0;
        f17C = 0;
    }
    char *q = p + 0xC;
    fC8 = modelGetActiveChunks(model, (int)f180);
    setPassableState(*(int *)(q + state * 8 + 0x120) & 1);
    gone &= ~fC8;
    if (gone != fC8) {
        int i = 0;
        bool hate = strcasecmp(modelName, D_00470FA8) == 0;
        gone &= 0x7FFFFFFFFFFFFFFFLL;
        if (gone) {
            do {
                if (!hate || i != 0x24) {
                    if (gone & 1) {
                        int fl = (f11C & 8) ? 0x1020E : 0x22E;
                        if (f11C & 0x100)
                            fl |= 0x100;
                        PhProp *prop = new (blockAlloc(sizeof(PhProp)))
                            PhProp(pos, p + 0x6D, p + 0xD8, p + 0xF8, 1LL << i, fl, 0, 1.0f);
                        if (prop && (f11C & 8))
                            addEffect(2, *(Point3 *)((char *)prop + 0x1A0));
                    }
                }
                gone >>= 1;
                i++;
            } while (gone);
        }
    }
    if (state != old) {
        char *r = p + 8;
        int off = state * 8 + 0x120;
        AnimationHeader **slot = (AnimationHeader **)(r + off);
        if (*slot) {
            int mode = (*(int *)(q + off) & 2) ? 3 : 6;
            p[0x9C] = 0;
            animAdd(&anim, *slot, mode);
        }
    }
    if (state != old) {
        char buf[0x10];
        sprintf(buf, D_00470FB8, state);
        if (findTagString(buf, 0)) {
            currentRunningObject = this;
            char *t;
            for (int i = 0; (t = findTagString(buf, i)) != 0; i++)
                scriptStart(t);
            currentRunningObject = 0;
        }
    }
    objectAddToRunList(this);
    if (strcasecmp(modelName, D_00470FC8) == 0)
        soundPlaySequence((AnimationHeader *)lumpFindResource(p + 0x6D, D_00470FD8), this, 1.0f);
}
#undef fC8
#undef f180

void worldSetDoorCollision(_worldHeader *w, int door, int on);
void worldMoveDoor(_worldHeader *w, int door, Point3 pos, short heading);

// Passable: the door's collision goes off and it sinks 256 (for props that move their door); not
// passable: the collision comes back and the door returns.
void AutoProp::setPassableState(bool passable)
{
    if (passable) {
        if (f11C & 1) {
            worldSetDoorCollision(world, doorId, 0);
            worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, -256.0f), 0);
        }
        flags |= 1;
    } else {
        if (f11C & 1) {
            worldSetDoorCollision(world, doorId, 1);
            worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, 0.0f), 0);
        }
        flags &= ~1;
    }
}

void AutoProp::msg_poke(int who)
{
    if ((f11C & 0x10) && f120)
        advanceState();
}

void ustrcpy(unsigned short *dst, char *src);
extern char D_00485550[];  // "key"
extern char D_00470F38[];  // "lockMessage"
extern char D_00470F48[];  // "%s: Missing lock message."
extern char D_00470F68[];  // "message%d"
extern char D_00485558[];  // "message"

#ifdef NONMATCHING
// A prop that is poked shows its lock message when one of its "key" scripts is not satisfied (and cannot
// be poked), otherwise its "message" (or "message<state>"); true when there is something to show.
// NONMATCHING 77/98 aligned: retail is 10 instructions longer (0x188 vs 0x160: extra `b`/nop pairs around the
// returns); a `ret` variable puts the result in s4, which retail does not.
int AutoProp::msg_getPokeName(unsigned short *buf, int n)
{
    if (f11C & 0x10) {
        char *key;
        for (int i = 0; (key = findTagString(D_00485550, i)) != 0; i++) {
            if (!scriptStart(key)) {
                char *lock = findTagString(D_00470F38, 0);
                if (lock) {
                    ustrcpy(buf, textGetString(lock));
                } else {
                    char text[64];
                    sprintf(text, D_00470F48, modelName);
                    ustrcpy(buf, modelName);
                }
                return 0;
            }
        }
        char name[16];
        sprintf(name, D_00470F68, state);
        if (findTagString(D_00485558, 0)) {
            ustrcpy(buf, textGetString(findTagString(D_00485558, 0)));
            return 1;
        }
        if (findTagString(name, 0)) {
            ustrcpy(buf, textGetString(findTagString(name, 0)));
            return 1;
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING
#include "net.h"
int strticmp(const char *a, const char *b);
float gameDifficultyScale();
extern char D_00470EB8[];
extern float D_0048170C;
// Draft. Once awake, advances the animation and counts frames; the prop named D_00470EB8 hurts and shoves
// (sideways to its heading) any player standing in front of it while its animation flag is set.
// NONMATCHING 147/161 aligned, same size: only the end of the player loop differs (retail keeps nmPlayers in a1
// and computes h+0x4000 into a0 before h-0x4000; ours swaps the two registers).
void AutoProp::msg_run()
{
    f118 = objectActiveProcessing(this, f118, (unsigned char)c28 + 0x1E0) != 0;
    if (!f118)
        return;
    if (anim.count)
        fC0 = animAdvanceAnimation(&anim, &pos, 0, 0);
    else
        fC0 = 0;
    f17C++;
    if (strticmp(modelName, D_00470EB8) != 0)
        return;
    Point3 at = pos;
    Point3 off(icos(heading) * 48.0f, isin(heading) * 48.0f, 24.0f);
    Point3 *o = &off;
    at.x += o->x;
    at.y += o->y;
    at.z += o->z;
    if (fC0 & 1)
        f124 = 1;
    else if (fC0 & 2)
        f124 = 0;
    if (!f124)
        return;
    for (int i = 0; i < nmPlayers; i++) {
        char *base = (char *)player;
        GameObject **slot = (GameObject **)(base + (i * 0x5DB0 + 0x5570));
        if (*slot && !((*slot)->flags & 8)) {
            Point3 *pp = &(*slot)->pos;
            float px = at.x - pp->x;
            float py = at.y - pp->y;
            if (sqrtf(px * px + py * py) < 18.0f) {
                float damage = gameDifficultyScale() * D_0048170C;
                gameAttackResolver(*slot, this, damage, damage, 10000, 0, 0, 0x41, 0, false);
                *(float *)((char *)*slot + 0x2F4) = 100.0f;
                int a = iatan2((*slot)->pos.y - at.y, (*slot)->pos.x - at.x);
                int h = (unsigned short)heading;
                if ((short)(a - h) >= 0)
                    *(unsigned short *)((char *)*slot + 0x2EC) = h + 0x4000;
                else
                    *(unsigned short *)((char *)*slot + 0x2EC) = h - 0x4000;
            }
        }
    }
}
#endif

// Advances the state; the gothic trap crumbles its wall, the actuator plays its hack animation.
void AutoProp::msg_trigger(int id)
{
    if ((f11C & 0x40) && f120) {
        advanceState();
        if (state == 1 && strcasecmp(modelName, D_00470EC8) == 0) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00470ED8, D_00470EE8), this, 1.0f);
            return;
        }
        if (strcasecmp(modelName, D_00470F78) == 0)
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00470F88, D_00470F98), this, 1.0f);
    }
}

// Hit: advances the state; the gothic trap crumbles its wall, anything else plays the repulse and hit sounds.
void AutoProp::msg_hurt(float damage, GameObject *from, int kind)
{
    if (f120 && (f11C & 0xC)) {
        advanceState();
        if (strcasecmp(modelName, D_00470EC8) == 0) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00470ED8, D_00470EE8), this, 1.0f);
            return;
        }
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485508, D_00470F00), this, 1.0f);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485508, D_00470F18), this, 1.0f);
    }
}

// A hit starts an unopened (not opening, not open) container that can be hit, running again to open.
void AutoContainer::msg_hurt(float damage, GameObject *from, int kind)
{
    if (state != 1 && state != 4 && (contents & 1)) {
        objectAddToRunList(this);
        state = 1;
        f130 = 0;
    }
}

extern float D_00481710;  // how far a collision pushes the container along the pusher's movement
// A creature walking into a pushable container nudges it along its own movement (unless it already
// moves faster that way than 52) and the container runs again. Offsets 0x471/0x4AC/0x4B0 are the other
// creature's (a flag byte and its movement), not in the headers yet.
void AutoContainer::msg_collision(GameObject *other)
{
    if (netNetworkMode == 0 && other && (other->flags & 0x40) && !(contents & 8) && *((unsigned char *)other + 0x471) == 0) {
        float mx = *(float *)((char *)other + 0x4AC);
        float my = *(float *)((char *)other + 0x4B0);
        Point3 dir(mx, my, 0.0f);
        float inv = 1.0f / sqrtf(mx * mx + my * my);
        dir.x *= inv;
        dir.y *= inv;
        if (f128 * dir.x + f12C * dir.y < 52.0f) {
            f128 += mx * D_00481710;
            f12C += *(float *)((char *)other + 0x4B0) * D_00481710;
        }
        objectAddToRunList(this);
    }
}

// A poked container starts opening if it was closed.
void AutoContainer::msg_poke(int who)
{
    if (contents & 4) {
        flags &= 0xFFEFFFFF;
        if (state == 0) {
            state = 3;
            objectAddToRunList(this);
            f130 = 0xB4;
        }
    }
}

extern char D_00470D88[];  // "door_wdchst_open.anm"
extern char D_00470DA0[];  // "door_mtlchst_open.anm"
extern char D_00470DB8[];  // "door_stnchst_open.anm"
extern char D_00470DD0[];  // "game_pu_coin.anm"
void hudGivePlayerGold(int player, Point3 at, int amount);

// A closed chest plays its opening sound and animation (by its kind: wood, metal, stone), is run again and
// stays shut for good when it holds no gold; an open one pays out its gold. Offsets 0xE0/0xE8/0xF0 are not
// in the header yet.
void AutoChest::msg_poke(int who)
{
    char *p = (char *)this;
    int now = frameNm;
    *(int *)(p + 0xE8) = now;
    if (openAnim)
        *(int *)(p + 0xE8) = now + openAnim->length / 3;
    if (fD8 == 0) {
        switch (*(signed char *)(p + 0xF0)) {
        case 0:
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485508, D_00470D88), this, 1.0f);
            break;
        case 1:
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485508, D_00470DA0), this, 1.0f);
            break;
        case 2:
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485508, D_00470DB8), this, 1.0f);
            break;
        }
        animAdd(&anim, openAnim, 0x204);
        fD8 = 1;
        objectAddToRunList(this);
        *(int *)(p + 0xE0) = *(int *)(p + 0xE8);
        if (fDC <= 0)
            flags &= 0xFFEFFFFF;
    } else {
        fC8 = 1;
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485508, D_00470DD0), this, 1.0f);
        hudGivePlayerGold(who, pos, fDC);
        fDC = 0;
    }
}

// "Open chest", or the amount of gold when it holds some.
int AutoChest::msg_getPokeName(unsigned short *buf, int n)
{
    if (fD8 == 0) {
        ustrcpy(buf, textGetString(D_00470D68));
        return 1;
    }
    if (fDC > 0) {
        unsigned short text[200];
        usprintf(text, textGetString(D_00470D78), fDC, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        ustrcpy(buf, text);
    }
    return 1;
}

int AutoChest::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = fC8;
    buf += 4;
    *(short *)buf = fDC;
    buf += 2;
    *buf = bE4;
    buf += 1;
    *buf = bE5;
    buf += 1;
    *(int *)buf = fD8;
    buf += 4;
    return buf - start;
}

// Reads the chest state; an opened chest is put at the end of its opening animation.
int AutoChest::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    fC8 = ((int *)buf)[-1];
    buf += 2;
    int amount = ((short *)buf)[-1];
    fDC = amount;
    buf += 1;
    int b4 = ((signed char *)buf)[-1];
    bE4 = b4;
    buf += 1;
    int b5 = ((signed char *)buf)[-1];
    bE5 = b5;
    buf += 4;
    fD8 = ((int *)buf)[-1];
    if (fD8) {
        animAdd(&anim, openAnim, 0x204);
        animSetToEnd(&anim);
        if (fDC <= 0)
            flags &= 0xFFEFFFFF;
    }
    return buf - start;
}

AutoContainer::~AutoContainer()
{
    if (!objectKillingEveryone) {
        delete f140;
        delete f144;
    }
}

int AutoContainer::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = state;
    buf += 4;
    return buf - start;
}

int AutoContainer::msg_getPokeName(unsigned short *buf, int n)
{
    if (contents & 4)
        ustrcpy(buf, textGetString(D_004855D8));
    return 1;
}

// Reads the state; a container saved as opened (2) is run again to finish opening.
int AutoContainer::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    state = *(int *)(buf - 4);
    if (state == 2) {
        f130 = 0xB4;
        flags &= 0xFFEFFFFF;
        objectAddToRunList(this);
    }
    return buf - start;
}

// Draw/run the attached effect at this object's position, then the plain behaviour.
extern char D_004854C8[];  // "Sound"
extern char D_004854D0[];  // "wood"
extern char D_004854D8[];  // "metal"
extern char D_004854E0[];  // "stone"
extern char D_004854E8[];  // "leanto"
extern char D_004854F0[];  // "bomb"
extern char D_004854F8[];  // "gold"
extern char D_00485500[];  // ".anm"
extern char D_00470D38[];  // "deathweb"
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
float gameTreasureRamp();

// The chest's material from its "Sound" tag, how much gold it holds ("gold" scales it, a bomb chest is armed),
// and the model chunks that show it closed.
AutoChest::AutoChest(char *name, Point3 pos, short heading, char **res) : AutoObject(name, pos, heading, res)
{
    flags |= 0x100018;
    fE8 = 0;
    bF0 = 0;
    if (findTagString(D_004854C8, 0)) {
        char *s = findTagString(D_004854C8, 0);
        if (!strcasecmp(s, D_004854D0))
            bF0 = 0;
        else if (!strcasecmp(s, D_004854D8))
            bF0 = 1;
        else if (!strcasecmp(s, D_004854E0))
            bF0 = 2;
    }
    fEC = 0;
    if (!strcasecmp(name, D_004854E8))
        fEC = 1;
    bE4 = eRand() < 2000;
    if (findTagInt(D_004854F0, 0))
        bE4 = 1;
    float scale = 1.0f;
    if (findTagString(D_004854F8, 0))
        scale = findTagFloat(D_004854F8, 0);
    if (levelFlags & 0x10000)
        scale += scale;
    if (levelFlags & 0x8000)
        scale *= 3.0f;
    unsigned r = eRand();
    fDC = (int)((int)(r % 12 + 12) * scale * gameTreasureRamp());
    if (eRand() < 10000)
        fDC = 0;
    int chunks = 0;
    if (fDC) {
        chunks = 1;
        if (fDC >= 40)
            chunks = fDC < 80 ? 2 : 4;
    }
    if (!strcasecmp(name, D_00470D38)) {
        bE4 = 0;
    } else if (*(char *)&bE4) {
        fDC = 0;
        chunks = 8;
    }
    char buf[0x20];
    strcpy(buf, modelName);
    strcat(buf, D_00485500);
    openAnim = (AnimationHeader *)lumpFindResource(modelName + 0x21, buf);
    fC8 = modelGetActiveChunks(model, chunks);
}

AutoChestLP::AutoChestLP(char *name, Point3 pos, short heading, char **res) : AutoChest(name, pos, heading, res)
{
    effect = new AddParticle(pos, res);
}

void AutoChestLP::msg_draw()
{
    if (effect)
        effect->draw(pos, 0, 0);
    AutoObject::msg_draw();
}

void AutoChestLP::msg_run()
{
    if (effect)
        effect->run(pos);
    AutoChest::msg_run();
}

void AutoChestLP::msg_poke(int who)
{
    if (fD8 == 0) {
        AddParticle *e = effect;
        if (e) {
            e->particle = 1;
            e->f60 = 1;
            e->fA0 = 1;
            e->f9C = frameNm + e->f90;
        }
    }
    AutoChest::msg_poke(who);
}

AutoContainerLP::AutoContainerLP(char *name, Point3 pos, short heading, char **res) : AutoContainer(name, pos, heading, res)
{
    effect = new AddParticle(pos, res);
}

void AutoContainerLP::msg_draw()
{
    if (effect)
        effect->draw(pos, 0, 0);
    AutoObject::msg_draw();
}

void AutoContainerLP::msg_run()
{
    if (effect)
        effect->run(pos);
    AutoContainer::msg_run();
}

#ifdef NONMATCHING
// NONMATCHING: 85/90 aligned, same size. The light's colour stores (0xA..0x10) are scheduled before the radius
// stores here, retail has them after (whatever the source order, the scheduler hoists the shorts).
void pdefInit(void *def) asm("__11ParticleDef");

AddParticle::AddParticle(Point3 at, char **res) : GameObject(at, 0, res), f4C(-1), f50(0), hasLight(0), f58(0), f60(0)
{
    Light *l = &light;
    pdefInit((char *)this + 0xAC);
    lit = 0;
    l->mode = 0;
    l->castsFloorLight = 0;
    f140 = 1;
    flags |= 0x400F;
    particleInit(res);
    lightInit(res);
    if (hasLight) {
        float r = (float)f144;
        Point3 p = at;
        short cr = lightCol[0];
        short cg = lightCol[2];
        short cb = lightCol[4];
        short ci = lightCol[6];
        *(Point3 *)&l->x = p;
        l->colR = cr;
        l->colG = cg;
        l->colB = cb;
        l->f10 = ci;
        l->worldCol[0] = cr;
        l->worldCol[1] = cg;
        l->worldCol[2] = cb;
        l->worldCol[3] = ci;
        l->radius = r;
        l->worldRadius = r;
        l->worldDirW = 0;
        float inv = 1.0f / (r * r);
        l->worldDirZ = inv;
        l->intensity = inv;
        l->mode = 0;
        lightAdd(l);
    }
}

// Same as above with the emitter number (the "<n>" suffix of the tags) given.
AddParticle::AddParticle(Point3 at, char **res, int n) : GameObject(at, 0, res), f4C(n), f50(0), hasLight(0), f58(0), f60(0)
{
    Light *l = &light;
    pdefInit((char *)this + 0xAC);
    lit = 0;
    l->mode = 0;
    l->castsFloorLight = 0;
    f140 = 1;
    flags |= 0x400F;
    particleInit(res);
    lightInit(res);
    if (hasLight) {
        float r = (float)f144;
        Point3 p = at;
        short cr = lightCol[0];
        short cg = lightCol[2];
        short cb = lightCol[4];
        short ci = lightCol[6];
        *(Point3 *)&l->x = p;
        l->colR = cr;
        l->colG = cg;
        l->colB = cb;
        l->f10 = ci;
        l->worldCol[0] = cr;
        l->worldCol[1] = cg;
        l->worldCol[2] = cb;
        l->worldCol[3] = ci;
        l->radius = r;
        l->worldRadius = r;
        l->worldDirW = 0;
        float inv = 1.0f / (r * r);
        l->worldDirZ = inv;
        l->intensity = inv;
        l->mode = 0;
        lightAdd(l);
    }
}
#endif

void AddParticle::particleOff() { particle = 0; }
void AddParticle::debugReport() {}
int AddParticle::bEdit() { return 0; }

void AddParticle::particleOn(bool on)
{
    f60 = on;
    particle = 1;
    if (on) {
        fA0 = 1;
        f9C = frameNm + f90;
    }
}

// Does nothing; the only code is the callee's copy of the by-value Point3.
void AddParticle::run(Point3 at)
{
}

// Switches the light on (and marks it lit) if there is one.
void AddParticle::lightOn()
{
    if (lit == 0)
        lit = 1;
    if (hasLight)
        lightActivate(&light);
}

// Switches the light off (and clears the mark) if there is one.
void AddParticle::lightOff()
{
    if (lit != 0)
        lit = 0;
    if (hasLight)
        lightDeactivate(&light);
}

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float f);

struct LPWindow {
    int lo;
    int hi;
};

struct AutoPropLP : public AutoProp {
    char pad190[0x198 - 0x190];
    AddParticle *made[4];       // 0x198: as built by the constructor
    AddParticle *parts[4];      // 0x1A8
    int tint[4];                // 0x1B8: bit 0 set = the part is run at the prop's position
    LPWindow particleWin[40];   // 0x1C8: frames (per part and state) in which the particle is on
    LPWindow lightWin[40];      // 0x308: frames in which the light is on
    AutoPropLP(char *name, Point3 pos, short heading, char **res);
    void msg_run();
    void msg_draw();
    ~AutoPropLP();
};

// Each of the (up to four) particle/light parts is switched by two tables of frame windows indexed by the
// prop's state; a part with a model attachment is run where the attachment sits.
void AutoPropLP::msg_run()
{
    Point3 at, dir;
    AutoProp::msg_run();
    if (f118) {
#define S parts[i]
#define LO(t) (t[i * 10 + st].lo)
#define HI(t) (t[i * 10 + st].hi)
        for (int i = 0; i < 4; i++) {
            if (!S)
                continue;
            if (!S->f50 && !S->hasLight && !S->f58)
                continue;
            int st = state;
            if (LO(particleWin) > HI(particleWin) || (LO(particleWin) < f17C && f17C < HI(particleWin))) {
                S->particle = 1;
                S->f60 = 0;
            } else {
                S->particle = 0;
            }
            if (LO(lightWin) > HI(lightWin) || (LO(lightWin) < f17C && f17C < HI(lightWin))) {
                if (S->lit == 0)
                    S->lit = 1;
                if (S->hasLight)
                    lightActivate(&S->light);
            } else {
                if (S->lit != 0)
                    S->lit = 0;
                if (S->hasLight)
                    lightDeactivate(&S->light);
            }
            if (tint[i] & 1) {
                S->run(pos);
            } else {
                modelGetCharAttachmentPos(model, pos, heading - 0x4001, &anim, i, &at, &dir, 1.0f);
                S->run(at);
            }
        }
    }
}
#undef S
#undef LO
#undef HI

AutoPropLP::~AutoPropLP()
{
}

int modelGetNmShadowPoints(_modelHeader *m);
void modelGetShadowPos(_modelHeader *m, AnimationState *a, Point3 at, short heading, int n, Point3 *pos, float *spin, Matrix33 *mat,
                       float f);

// Draws each light/particle part: at the model's shadow points when the part's tint bit 0 is set, else at its attachment.
void AutoPropLP::msg_draw()
{
    Point3 at, dir;
    float spin;
    Point3 sp;
    for (int i = 0; i < 4; i++) {
        AddParticle *p = parts[i];
        if (!p)
            continue;
        if (!p->f50 && !p->hasLight && !p->f58)
            continue;
        int st = state;
        if (particleWin[i * 10 + st].lo > particleWin[i * 10 + st].hi ||
            (particleWin[i * 10 + st].lo < f17C && f17C < particleWin[i * 10 + st].hi)) {
            parts[i]->particle = 1;
            parts[i]->f60 = 0;
        } else {
            parts[i]->particle = 0;
        }
        if (lightWin[i * 10 + st].lo > lightWin[i * 10 + st].hi ||
            (lightWin[i * 10 + st].lo < f17C && f17C < lightWin[i * 10 + st].hi)) {
            if (parts[i]->lit == 0)
                parts[i]->lit = 1;
            if (parts[i]->hasLight)
                lightActivate(&parts[i]->light);
        } else {
            if (parts[i]->lit != 0)
                parts[i]->lit = 0;
            if (parts[i]->hasLight)
                lightDeactivate(&parts[i]->light);
        }
        if (tint[i] & 1) {
            int n = modelGetNmShadowPoints(model);
            for (int j = 0; j < n; j++) {
                modelGetShadowPos(model, &anim, pos, heading - 0x4000, j, &sp, &spin, 0, 1.0f);
                if (j == 0)
                    parts[i]->draw(sp, 0, 1);
                else if (j == n - 1)
                    parts[i]->draw(sp, 0, 3);
                else
                    parts[i]->draw(sp, 0, 2);
            }
        } else {
            modelGetCharAttachmentPos(model, pos, heading - 0x4001, &anim, i, &at, &dir, 1.0f);
            if (tint[i] & 2)
                parts[i]->draw(at, &dir, 0);
            else
                parts[i]->draw(at, 0, 0);
        }
    }
    AutoObject::msg_draw();
}

// Draft: tag lookup inlined three times (key lowered in place, as objectFindTagInt does).
#ifdef NONMATCHING
extern "C" int strncmp(const char *, const char *, unsigned);
extern "C" int atoi(const char *);
extern const char _ctype_[];
#define isupper(c) ((_ctype_ + 1)[(unsigned)(c)] & 01)
int hasLightOrParticleNumber(char **tags, int n);

// Draft (hasLightOrParticle 108/188 aligned, size 0x2d4 vs 0x2f0; ...Number 134/207, same size 0x33c): retail inlines the tag lookup (lower-casing the literal key in place, strncmp
// length folded to the constant) three times; a macro that takes the literal folds strlen like retail (an inline function
// does not). Retail zeroes the index before the tags test: declaring `idx_` before `result = 0` helps ...Number (77 identical vs 52)
// but costs hasLightOrParticle alignment (133 -> 108); retail also puts the atoi call ahead of the lookup loop.
#define TAG_INT(tags, KEY, index, result) \
    do { \
        int idx_ = (index); \
        result = 0; \
        if (tags) { \
            for (char *p_ = (KEY); *p_; p_++) { \
                int c_ = *p_; \
                int d_ = c_; \
                if (isupper(c_)) \
                    d_ = c_ + 32; \
                *p_ = d_; \
            } \
            int len_ = strlen(KEY); \
            for (int i_ = 0; (tags)[i_]; i_++) { \
                if (strncmp((tags)[i_], KEY, len_) == 0) { \
                    char *v_ = (tags)[i_] + len_; \
                    if (*v_ == 61 && idx_-- == 0) { \
                        result = atoi(v_ + 1); \
                        break; \
                    } \
                } \
            } \
        } \
    } while (0)

int hasLightOrParticle(char **tags)
{
    int r;
    TAG_INT(tags, "ParticleEmitter", 0, r);
    if (r)
        return 1;
    TAG_INT(tags, "DynamicLight", 0, r);
    if (r)
        return 1;
    TAG_INT(tags, "Halo", 0, r);
    if (r)
        return 1;
    for (int i = 0; i < 4; i++)
        if (hasLightOrParticleNumber(tags, i))
            return 1;
    return 0;
}

// Draft: the key is built with sprintf into a local buffer, so strlen is a real call here.
extern "C" int sprintf(char *, const char *, ...);
int hasLightOrParticleNumber(char **tags, int n)
{
    char buf[32];
    char *key = buf;
    int r;
    sprintf(buf, "ParticleEmitter%d", n);
    TAG_INT(tags, key, 0, r);
    if (r)
        return r;
    sprintf(buf, "DynamicLight%d", n);
    TAG_INT(tags, key, 0, r);
    if (r)
        return r;
    sprintf(buf, "Halo%d", n);
    TAG_INT(tags, key, 0, r);
    return r != 0;
}

#endif

// Reads the light ("DynamicLight") and halo ("Halo") tags of the object, each key suffixed with the object number when it has
// one: lsrad/lerad radii (clamped to 0..300), lrc/lrt, lsr/lsg/lsb/lsa colour and hlr..hlf halo parameters. The parameter
// block at 0x144..0x17C is plain ints here (lightCol in the header overlays 0x154..0x163 as shorts); strcpy of a literal
// is what gives retail's aligned word copies.
#define FIELD(off) (*(int *)((char *)this + (off)))
#define LIGHT_TAG(off, NAME) \
    { \
        strcpy(key, NAME); \
        strcat(key, suffix); \
        FIELD(off) = findTagInt(key, 0); \
    }
extern "C" char *strcat(char *, const char *);
extern "C" char *strcpy(char *, const char *);
void AddParticle::lightInit(char **res)
{
    char suffix[16];
    if (f4C >= 0)
        sprintf(suffix, "%d", f4C);
    else
        suffix[0] = 0;
    char key[32];
    {
        strcpy(key, "DynamicLight");
        strcat(key, suffix);
        if (findTagInt(key, 0)) {
            hasLight = 1;
            LIGHT_TAG(0x144, "lsrad")
            LIGHT_TAG(0x148, "lerad")
            LIGHT_TAG(0x14C, "lrc")
            LIGHT_TAG(0x150, "lrt")
            LIGHT_TAG(0x154, "lsr")
            LIGHT_TAG(0x158, "lsg")
            LIGHT_TAG(0x15C, "lsb")
            LIGHT_TAG(0x160, "lsa")
            if (FIELD(0x144) > 300)
                FIELD(0x144) = 300;
            if (FIELD(0x144) < 0)
                FIELD(0x144) = 0;
            if (FIELD(0x148) > 300)
                FIELD(0x148) = 300;
            if (FIELD(0x148) < 0)
                FIELD(0x148) = 0;
        }
    }
    {
        strcpy(key, "Halo");
        strcat(key, suffix);
        if (findTagInt(key, 0)) {
            f58 = 1;
            LIGHT_TAG(0x164, "hlr")
            LIGHT_TAG(0x168, "hlg")
            LIGHT_TAG(0x16C, "hlb")
            LIGHT_TAG(0x170, "hla")
            LIGHT_TAG(0x174, "hls")
            LIGHT_TAG(0x178, "hlf")
        }
    }
    FIELD(0x17C) = 100;
}

#ifdef NONMATCHING
#define SFIELD(off) (*(short *)((char *)this + (off)))
#define BFIELD(off) (*(signed char *)((char *)this + (off)))
// NONMATCHING: 207/280 aligned, size equal (0x470). Retail keeps a second Point3 copy at sp+16 (s6) for the by-value emitter
// call and a 112-byte frame; ours uses 96 and passes &pos directly.
void AddParticle::draw(Point3 at, Point3 *offset, int flag)
{
    Point3 pos = at;
    if (f50 && particle) {
        if (flag == 0) {
            FIELD(0x180) = frameNm;
        } else if (flag == 1 && BFIELD(0x75) < 0) {
            FIELD(0x180) = (int)eRand() % (BFIELD(0x75) < 0 ? -BFIELD(0x75) : BFIELD(0x75));
        } else {
            FIELD(0x180)++;
        }
        ParticleDef *def = (ParticleDef *)((char *)this + 0xAC);
        ParticleEmitterData *data = (ParticleEmitterData *)((char *)this + 0x64);
        if (offset) {
            short saved = SFIELD(0x84);
            SFIELD(0x84) -= iatan2(offset->y, offset->z);
            drawParticleEmitter(pos, def, data, FIELD(0x180), iatan2(offset->y, offset->x), 0, 0, 0);
            SFIELD(0x84) = saved;
        } else {
            drawParticleEmitter(pos, def, data, FIELD(0x180), 0, 0, 0, 0);
        }
        if (flag == 0 || flag == 3) {
            if (f60 && !fA0) {
                particle = 0;
                f60 = 0;
            }
        }
    }
    if (hasLight && lit) {
        float r = light.radius;
        int mode = FIELD(0x14C);
        if (mode == 0) {
            r = (float)FIELD(0x144);
        } else if (mode == 1) {
            if (FIELD(0x13C) < frameNm) {
                float lo = (float)FIELD(0x144);
                float span = (float)(FIELD(0x148) - FIELD(0x144));
                FIELD(0x13C) = frameNm + FIELD(0x150);
                r = lo + span * ((float)(int)eRand() * (1.0f / 65536.0f));
            }
        } else if (mode == 2) {
            if (FIELD(0x13C) < frameNm) {
                FIELD(0x13C) = frameNm + FIELD(0x150);
                FIELD(0x140) = -FIELD(0x140);
                if (FIELD(0x140) == 1)
                    r = (float)FIELD(0x144);
                else
                    r = (float)FIELD(0x148);
            }
            if (FIELD(0x150))
                r += (float)FIELD(0x140) * (float)(FIELD(0x148) - FIELD(0x144)) / (float)FIELD(0x150);
        } else if (mode == 3) {
            if (FIELD(0x13C) < frameNm) {
                float lo = (float)FIELD(0x144);
                FIELD(0x13C) = frameNm + FIELD(0x150);
                if (r == lo)
                    r = (float)FIELD(0x148);
                else
                    r = lo;
            }
        }
        if (r >= 300.0f)
            r = 299.0f;
        if (r < 0.0f)
            r = 0.0f;
        *(Point3 *)&light.x = pos;
        light.worldDirW = 0.0f;
        light.worldCol[0] = lightCol[0];
        light.worldCol[1] = lightCol[2];
        light.worldCol[2] = lightCol[4];
        light.worldCol[3] = lightCol[6];
        light.worldDirZ = 1.0f / (r * r);
        light.radius = r;
        light.worldRadius = r;
        light.intensity = 1.0f / (r * r);
        light.colR = lightCol[0];
        light.colG = lightCol[2];
        light.colB = lightCol[4];
        light.f10 = lightCol[6];
        light.mode = 0;
        lightAdd(&light);
    }
    if (f58 && lit) {
        float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
        int k = (int)(n * 22.0f);
        P_FaceSprite(pos, (float)FIELD(0x17C), (float)(FIELD(0x174) + (k << FIELD(0x178))), FIELD(0x164), FIELD(0x168), FIELD(0x16C), FIELD(0x170), haloTexture2, 0, 2);
    }
}
#endif

#ifdef NONMATCHING
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir, float scale);
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage, int ignoreFlags);
void makeExplosion(Point3 at, float size);
void floorAdd(Point3 pos, short heading, float size, int a, int b);
void objectDoMyActions(GameObject *o, int on);
extern ParticleDef chestFuse asm("fuseParticle_007D7950");
extern ParticleDef chestSmoke asm("smokeParticle_007D79A0");
#define UNIT_SPHERE(v) do { v.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f; v.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f; v.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f; } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f)

// NONMATCHING: 260/332 aligned, size equal (0x530). Retail's frame is 224 (ours 208): a further 16-byte Point3 slot sits
// between `at` (0x20) and the argument copy (0x40), so every later stack offset is 0x20 higher than ours. The random
// vector is read through a pointer for x and by name for y/z, as retail does.
// Running chest: while open (bE4) it sparks and smokes; after 90 frames it blows up (bomb chest), damaging around it,
// then deletes itself. Otherwise it spawns its items once the open animation is over and leaves the run list when done.
void AutoChest::msg_run()
{
    Point3 *pp = &pos;
    fC0 = animAdvanceAnimation(&anim, pp, 0, 0);
    if (*(signed char *)&bE4) {
        if (fE8 < frameNm) {
            Point3 at = *pp;
            Point3 v;
            if (model) {
                Point3 att = *pp;
                modelGetCharAttachmentPos(model, att, heading, 0, 0, &at, 0, 1.0f);
            }
            Point3 *vp = &v;
            UNIT_SPHERE((*vp));
            if (v.z < 0.0f)
                v.z = -v.z;
            vp->x *= 5.0f;
            v.y *= 5.0f;
            v.z = v.z * 5.0f * 5.0f;
            P_AddParticle(&chestFuse, &at, vp, 0.0f);
            UNIT_SPHERE((*vp));
            if (v.z < 0.0f)
                v.z = -v.z;
            vp->x *= 1.28f;
            v.y *= 1.28f;
            v.z = v.z * 1.28f * 24.72f;
            P_AddParticle(&chestSmoke, &at, vp, 0.0f);
            if ((float)(frameNm - *(int *)((char *)this + 0xE0)) > 90.0f) {
                Point3 e(pp->x, pp->y, pp->z + 14.7f);
                soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "spel_we_explarrow_hit.anm"), this, 1.0f);
                makeExplosion(e, 2.0f);
                int dmg = 15;
                if (levelFlags & 0x10000)
                    dmg = 60;
                if (levelFlags & 0x8000)
                    dmg = 220;
                if (gameDifficulty == 2)
                    dmg *= 3;
                else if (gameDifficulty == 3)
                    dmg *= 6;
                objectRadialDamage(this, *pp, dmg, 40.0f, 180.0f, 0x40800, 0, 0);
                Point3 f(pp->x, pp->y, pp->z + 1.0f);
                floorAdd(f, eRand(), 48.0f, 9, 0);
                void *mem = blockAlloc(0xBC);
                if (mem)
                    new (mem) LightEffect(*pp, 168.0f, 60.0f, 0.0f, 0.0f, 0.0f, 0.0f, 128.0f, 100.0f, 78.0f, -32.0f, 1.0f, 0.35f);
                objectAddToDeleteList(this);
            }
        }
    } else {
        if (fD8 != 2 && fE8 < frameNm) {
            fD8 = 2;
            objectDoMyActions(this, 1);
            spawnItems();
        }
        if (*(unsigned short *)((char *)this + 0x9E) & 0x80)
            objectRemoveFromRunList(this);
    }
}
#endif

#ifdef NONMATCHING
extern char D_00470DF8[], D_00485530[], D_00470E08[], D_00470E18[], D_00470E28[], D_00470E38[], D_00470E48[], D_00485538[];
extern char D_00470E58[], D_00485540[], D_00470E68[], D_00470E78[], D_00470E88[], D_00470E98[], D_00470EA8[], D_00470EB8[], D_00485548[];
extern char D_00485480[], D_00485488[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcat(char *, const char *);
extern "C" int strcasecmp(const char *, const char *);
void animRandomizeTime(AnimationState *a);
int worldFindClosestDoor(_worldHeader *w, Point3 pos);
void worldSetDoorCollision(_worldHeader *w, int door, int on);
int worldGetDoorHeight(_worldHeader *w, int door);
void objectAddToSlowRunList(GameObject *o);

// Per-state animation table at 0x128: {animation, passable flag} pairs.
struct PropState {
    AnimationHeader *anim;
    int passable;
};
#define STATES ((PropState *)((char *)this + 0x128))

// NONMATCHING: 271/332 aligned, size 0x528 vs 0x530. Retail's frame is 176 (ours 160): the by-value Point3 for the door
// lookup sits at 0x60 with another 16-byte slot at 0x50 that we do not reproduce, and the "States" loop and the "Passable"
// loop schedule their pointer set-up differently.
// The tags choose behaviour flags (f11C), the animation per state ("States" count, or one "<model>.anm"), the "Passable"
// string of 0/1 flags, and whether it is a door (blocks a world door) or a switch.
AutoProp::AutoProp(char *name, Point3 pos, short heading, char **res) : AutoObject(name, pos, heading, res)
{
    doorId = -1;
    state = 0;
    *(long long *)((char *)this + 0x180) = 0;
    if (findTagInt(D_00470DF8, 0))
        f11C |= 4;
    if (findTagInt(D_00485530, 0))
        f11C |= 8;
    if (findTagInt(D_00470E08, 0)) {
        flags |= 0x100000;
        f11C |= 0x10;
    }
    if (findTagInt(D_00470E18, 0))
        f11C |= 0x20;
    if (findTagInt(D_00470E28, 0))
        f11C |= 0x40;
    if (findTagInt(D_00470E38, 0))
        f11C |= 0x80;
    if (findTagInt(D_00470E48, 0))
        f11C |= 0x100;
    char *mname = modelName;
    char buf[32];
    char buf2[32];
    int n = findTagInt(D_00485538, 0);
    if (n) {
        f120 = n;
        if (n >= 0) {
            int i = 0;
            do {
                sprintf(buf, D_00470E58, mname, i);
                STATES[i].anim = (AnimationHeader *)lumpFindResource(modelName + 0x21, buf);
                i++;
            } while (f120 >= i);
        }
    } else {
        sprintf(buf2, D_00485540, mname);
        f128 = (AnimationHeader *)lumpFindResource(modelName + 0x21, buf2);
    }
    char *p = findTagString(D_00470E68, 0);
    if (p) {
        for (int i = 0; *p && i < 10; i++, p++)
            STATES[i].passable |= (*p == '1');
    }
    if (findTagInt(D_00470E78, 0)) {
        f11C |= 1;
        findTagInt(D_00470E88, 0);
        Point3 at = this->pos;
        doorId = worldFindClosestDoor(world, at);
        worldSetDoorCollision(world, doorId, 1);
        *(float *)((char *)this + 0x190) = (float)worldGetDoorHeight(world, doorId);
        if (f120 == 0) {
            f120 = 2;
            STATES[1].anim = f128;
            STATES[1].passable = 1;
            f128 = 0;
        }
        goto settle;
    } else if (findTagInt(D_00470E98, 0)) {
        f11C |= 2;
        if (f120 == 0) {
            f120 = 2;
            STATES[1].anim = f128;
            f128 = 0;
        }
    settle:
        if (f128) {
            animAdd(&anim, f128, 6);
            animSetToEnd(&anim);
        }
    } else if (f128) {
        animAdd(&anim, f128, 1);
        animRandomizeTime(&anim);
    }
    strcpy((char *)this + 0xD8, mname);
    strcat((char *)this + 0xD8, D_00485480);
    strcpy((char *)this + 0xF8, mname);
    strcat((char *)this + 0xF8, D_00485488);
    *(long long *)((char *)this + 0xC8) = modelGetActiveChunks(model, *(int *)((char *)this + 0x180));
    setPassableState(STATES[0].passable & 1);
    if (findTagInt(D_00470EA8, 0))
        setState(findTagInt(D_00470EA8, 0));
    objectAddToSlowRunList(this);
    if (!strcasecmp(mname, D_00470EB8)) {
        if (f128) {
            char *h = (char *)f128;
            h[0x18] = 1;
            *(float *)(h + 0x14) = 0.25f;
            h = (char *)f128;
            h[0x20] = 2;
            *(float *)(h + 0x1C) = 1.0f;
            h = (char *)f128;
            h[0x28] = 1;
            *(float *)(h + 0x24) = 1.85f;
            h = (char *)f128;
            h[0x30] = 2;
            *(float *)(h + 0x2C) = 2.6f;
        }
    } else if (!strcasecmp(mname, D_00485548)) {
        *((signed char *)this + 0x28) = -0x58;
    }
    f124 = 0;
}
#endif

#ifdef NONMATCHING
extern char D_00470CD8[], D_00485478[], D_00485490[], D_00485498[], D_004854A0[], D_00470CE8[], D_00470CF8[], D_00470D08[], D_00470D28[];
extern "C" float sqrtf(float);

// NONMATCHING draft. Name copied lower-cased up to the first '-', ';' or ','; "LumpName" (or that name) + ".lmp" is the lump,
// "<name>.vif" / "<name>.tex" the model and texture in it; radius/radius2/height tags and the model's bounding box give the
// collision (0x1C, 0x20) and draw (0x28, 0x29) extents.
// 166/429 identical, 313/429 aligned, size 0x668 vs 0x6c4 (name loop allocation and bounding-box scheduling differ).
AutoObject::AutoObject(char *name, Point3 pos, short heading, char **res) : GameObject(pos, 0, res)
{
    char *dst = modelName;
    *(short *)((char *)this + 0x38) = heading;
    while (*name && *name != '-' && *name != ';' && *name != ',') {
        char c = *name++;
        *dst++ = isupper(c) ? c + 0x20 : c;
    }
    *dst = 0;
    char *lump = modelName + 0x21;
    if (findTagString(D_00470CD8, 0))
        strcpy(lump, findTagString(D_00470CD8, 0));
    else
        strcpy(lump, modelName);
    strcat(lump, D_00485478);
    char file[32];
    strcpy(file, modelName);
    strcat(file, D_00485480);
    model = (_modelHeader *)lumpFindResource(lump, file);
    strcpy(file, modelName);
    strcat(file, D_00485488);
    *(void **)((char *)this + 0x94) = lumpFindResource(lump, file);
#define radius ((float *)((char *)this + 0x1C))
#define height ((float *)((char *)this + 0x20))
    *radius = 12.0f;
    *height = 60.0f;
    if (findTagString(D_00485490, 0)) {
        *radius = (float)findTagInt(D_00485490, 0);
        if (*radius == 0.0f)
            flags |= 1;
    }
    if (findTagString(D_00485498, 0)) {
        *radius = (float)findTagInt(D_00485498, 0);
        if (*radius == 0.0f)
            flags |= 1;
    }
    if (findTagInt(D_004854A0, 0))
        *height = (float)findTagInt(D_004854A0, 0);
    *(unsigned char *)((char *)this + 0x28) = (unsigned char)*radius;
    *(unsigned char *)((char *)this + 0x29) = (unsigned char)*height;
    if (model) {
        int x0, y0, z0, x1, y1, z1;
        modelGetBoundingBox(model, -1, &x0, &y0, &z0, &x1, &y1, &z1);
        Point3 a((float)x0, (float)y0, (float)z0);
        Point3 b((float)x1, (float)y1, (float)z1);
        unsigned char r = (unsigned char)(sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)) * 0.5f);
        *(unsigned char *)((char *)this + 0x28) = r;
        if ((float)r < *radius)
            *(unsigned char *)((char *)this + 0x28) = (unsigned char)*radius;
        Point3 c((float)x0, (float)y0, (float)z0);
        Point3 d((float)x0, (float)y0, (float)z1);
        unsigned char h = (unsigned char)(sqrtf((c.x - d.x) * (c.x - d.x) + (c.y - d.y) * (c.y - d.y) + (c.z - d.z) * (c.z - d.z)) * 0.5f);
        *(unsigned char *)((char *)this + 0x29) = h;
        if ((float)h < *radius)
            *(unsigned char *)((char *)this + 0x29) = (unsigned char)*radius;
    }
    if (findTagString(D_00470CE8, 0)) {
        int v = findTagInt(D_00470CE8, 0);
        *(unsigned char *)((char *)this + 0x28) = v > 255 ? 255 : v;
    }
    if (findTagString(D_00470CF8, 0)) {
        int v = findTagInt(D_00470CF8, 0);
        *(unsigned char *)((char *)this + 0x29) = v > 255 ? 255 : v;
    }
    animInitState(&anim);
    if (!cutMode && findTagString(D_00470D08, 0))
        scriptStart(findTagString(D_00470D08, 0));
    *(unsigned char *)((char *)this + 0x6C) = findTagString(D_00470D18, 0) != 0;
    if (findTagInt(D_00470D28, 0))
        *(int *)((char *)this + 0xD0) |= 2;
}
#undef radius
#undef height
#endif

#define PB(off, NAME) \
    { \
        strcpy(key, NAME); \
        strcat(key, suffix); \
        *(unsigned char *)((char *)this + (off)) = findTagInt(key, 0); \
    }
#define PH(off, NAME) \
    { \
        strcpy(key, NAME); \
        strcat(key, suffix); \
        *(unsigned short *)((char *)this + (off)) = findTagInt(key, 0); \
    }
#define PU(off) (*(unsigned char *)((char *)this + (off)))
// Reads the "ParticleEmitter<n>" tag block (ps*/pe* colours, sizes, b* box/velocity tags) into 0x64..0x98
// and hands them to P_UpdateParticleType for the definition at 0xAC.
void AddParticle::particleInit(char **res)
{
    char suffix[16];
    if (f4C == -1)
        suffix[0] = 0;
    else
        sprintf(suffix, "%d", f4C);
    char key[32];
    strcpy(key, "ParticleEmitter");
    strcat(key, suffix);
    if (findTagInt(key, 0)) {
        f50 = 1;
        PB(0x64, "psr") PB(0x65, "psg") PB(0x66, "pse") PB(0x67, "psa")
        PB(0x68, "per") PB(0x69, "peg") PB(0x6A, "peb") PB(0x6B, "pea")
        PH(0x6C, "pss") PH(0x6E, "pes") PH(0x70, "pgr")
        PB(0x72, "plf") PB(0x73, "prm") PB(0x74, "ptx") PB(0x75, "bcn")
        PH(0x76, "bxo") PH(0x78, "byo") PH(0x7A, "bzo") PH(0x7C, "bvx") PH(0x7E, "bvy") PH(0x80, "bvz")
        PH(0x82, "byw") PH(0x84, "bpt") PH(0x86, "box") PH(0x88, "boy") PH(0x8A, "boz") PH(0x8C, "bvr")
        PH(0x8E, "bar")
        *(int *)((char *)this + 0x90) = (strcpy(key, "bot"), strcat(key, suffix), findTagInt(key, 0));
        *(int *)((char *)this + 0x94) = (strcpy(key, "bft"), strcat(key, suffix), findTagInt(key, 0));
        strcpy(key, "bwa");
        strcat(key, suffix);
        PU(0x98) |= findTagInt(key, 0) != 0;
        strcpy(key, "bfa");
        strcat(key, suffix);
        int fl = PU(0x98);
        if (findTagInt(key, 0))
            fl |= 2;
        PU(0x98) = fl;
        P_UpdateParticleType((ParticleDef *)((char *)this + 0xAC), PU(0x64), PU(0x65), PU(0x66), PU(0x67), PU(0x68), PU(0x69), PU(0x6A), PU(0x6B),
                             (float)*(unsigned short *)((char *)this + 0x6C), (float)*(unsigned short *)((char *)this + 0x6E),
                             (float)*(short *)((char *)this + 0x70), PU(0x72), PU(0x73), PU(0x74), 0);
    }
}
#undef PB
#undef PH
#undef PU

#ifdef NONMATCHING
// One table of frame windows: "<Name><i>" is a string of 0/1 per state, "<Name><i>State<j>on/off" override single states.
#define LP_WINDOWS(WIN, NAME, FLAG, STR, ON, OFF) \
    for (int j = 9; j >= 0; j--) { \
        WIN[i * 10 + 9 - j].lo = -1; \
        WIN[i * 10 + 9 - j].hi = 0; \
    } \
    sprintf(buf, NAME "%d", i); \
    if ((s = findTagString(buf, 0))) { \
        FLAG = 1; \
        for (int j = 0; *s && j < 10; j++, s++) { \
            WIN[i * 10 + j].lo = *s == 0x31 ? 0 : -1; \
            WIN[i * 10 + j].hi = *s == 0x31 ? -1 : 0; \
        } \
    } \
    for (int j = 0; j < 10; j++) { \
        LPWindow *w = &WIN[i * 10 + j]; \
        sprintf(buf, STR ON, i, j); \
        if (findTagInt(buf, 0)) { \
            w->lo = findTagInt(buf, 0); \
            FLAG = 1; \
            if (w->hi == 0) \
                w->hi = -1; \
        } \
        sprintf(buf, STR OFF, i, j); \
        if (findTagInt(buf, 0)) { \
            FLAG = 1; \
            if (w->lo == -1) \
                w->lo = 0; \
            w->hi = findTagInt(buf, 0); \
        } \
    } \
    if (!FLAG) \
        for (int j = 9; j >= 0; j--) { \
            WIN[i * 10 + 9 - j].lo = 0; \
            WIN[i * 10 + 9 - j].hi = -1; \
        }

// NONMATCHING draft: builds up to four AddParticle parts from the tags, then the frame windows (particle and light) per part.
// 79/457 identical, 168/457 aligned, size 0x6f4 vs 0x724 (register allocation of the window loops; retail keeps more in s-regs).
AutoPropLP::AutoPropLP(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    char buf[32];
    char *s;
    made[0] = made[1] = made[2] = made[3] = 0;
#define MAKE(n) \
    if (hasLightOrParticleNumber(res, n)) \
        made[n] = new AddParticle(pos, tags, n);
    MAKE(0) MAKE(1) MAKE(2) MAKE(3)
#undef MAKE
    parts[0] = made[0];
    parts[1] = made[1];
    parts[2] = made[2];
    parts[3] = made[3];
    for (int i = 0; i < 4; i++) {
        int pFlag = 0, lFlag = 0;
        tint[i] = 0;
        sprintf(buf, "Shadowballemitter%d", i);
        if (findTagString(buf, 0)) {
            fD0 |= 1;
            tint[i] |= 1;
        }
        LP_WINDOWS(particleWin, "Particle", pFlag, "Particle%dState%d", "on", "off")
        LP_WINDOWS(lightWin, "Light", lFlag, "Light%dState%d", "on", "off")
    }
    if (!strticmp(name, "lamp") || !strticmp(name, "antlight")) {
        for (int i = 0; i < 4; i++)
            if (made[i])
                *(int *)((char *)made[i] + 0x17C) = 30;
    }
}
#undef LP_WINDOWS
#endif

#ifdef NONMATCHING
#define CB(off, T) (*(T *)((char *)this + (off)))
#define KIND(NAME, V) \
    if (!strticmp(modelName, NAME)) \
        CB(0x120, char) = V;
// NONMATCHING draft: the explode model/texture, the Breakable/Explodeable/Immovable bits, the container kind from the
// "Sound" tag or the model name, then the water check and the optional pair of blockers ("extraLength").
// 213/469 identical, size 0x6e4 vs 0x754; retail's frame is 0x100 (we get 0xa0): the Blocker positions go through more
// Point3 temporaries (0x40..0x5f unused here).
AutoContainer::AutoContainer(char *name, Point3 pos, short heading, char **res) : AutoObject(name, pos, heading, res)
{
    strcpy((char *)this + 0xE0, modelName);
    strcat((char *)this + 0xE0, "_explode.vif");
    CB(0xD8, void *) = lumpFindResource((char *)this + 0x6D, (char *)this + 0xE0);
    strcpy((char *)this + 0x100, modelName);
    strcat((char *)this + 0x100, "_explode.tex");
    CB(0xDC, void *) = lumpFindResource((char *)this + 0x6D, (char *)this + 0x100);
    if (findTagInt("Breakable", 0))
        contents |= 1;
    if (findTagInt("Explodeable", 0))
        contents |= 4;
    if (findTagInt("Immovable", 0))
        contents |= 8;
    CB(0x120, char) = 0;
    if (findTagString("Sound", 0)) {
        char *s = findTagString("Sound", 0);
        if (!strcasecmp(s, "barrel"))
            CB(0x120, char) = 0;
        else if (!strcasecmp(s, "crate"))
            CB(0x120, char) = 2;
        else if (!strcasecmp(s, "basket"))
            CB(0x120, char) = 2;
        else if (!strcasecmp(s, "pot"))
            CB(0x120, char) = 1;
    }
    KIND("weaprack", 0) KIND("vaseweb", 1) KIND("smalcrat", 0) KIND("hgurn", 1) KIND("goyle", 1)
    KIND("boxafay", 0) KIND("boxbfay", 0) KIND("boxcfay", 2) KIND("baskcold", 2) KIND("greenpot", 2)
    KIND("kelbask1", 2) KIND("kelbask2", 2) KIND("gothpic1", 2) KIND("gothpic2", 2) KIND("gothpic3", 2)
    KIND("gothpic4", 2) KIND("gothpic5", 2) KIND("gothpic6", 2) KIND("crispy01", 1) KIND("crispy02", 1)
    KIND("crispy03", 1) KIND("gothpot1", 1) KIND("gothpot2", 1) KIND("lavakeg", 0) KIND("hatebox", 0)
    KIND("uncrate", 0) KIND("ap_barrel", 1) KIND("dt_pota", 1) KIND("dt_potb", 1)
    if (contents & 4)
        flags |= 0x100000;
    flags |= 0x10;
    CB(0x134, int) = -1;
    CB(0x130, int) = 0;
    CB(0x138, char) = worldCheckForWater(world, pos, 12.0f, 0);
    CB(0xC8, long long) = -1;
    if (findTagString("extraLength", 0) && findTagInt("extraLength", 0)) {
        Point3 dir;
        dir.x = icos(heading + 0x4000);
        dir.y = isin(heading + 0x4000);
        dir.z = 0;
        Point3 off, at;
        off.x = dir.x * 50.0f; off.y = dir.y * 50.0f; off.z = dir.z * 50.0f;
        at.x = this->pos.x + off.x; at.y = this->pos.y + off.y; at.z = this->pos.z + off.z;
        f140 = new Blocker(at, this->heading, 0);
        if (f140) {
            f140->flags |= 0x4000;
            f140->radius = 36.0f;
        }
        Point3 off2, at2;
        off2.x = dir.x * -40.0f; off2.y = dir.y * -40.0f; off2.z = dir.z * -40.0f;
        at2.x = this->pos.x + off2.x; at2.y = this->pos.y + off2.y; at2.z = this->pos.z + off2.z;
        f144 = new Blocker(at2, this->heading, 0);
        if (f144) {
            f144->flags |= 0x4000;
            f144->radius = 36.0f;
        }
    } else {
        f140 = 0;
        f144 = 0;
    }
}
#undef KIND
#undef CB
#endif
