// Unit main/AutoProp.
#include "autoprop.h"
#include "objectlists.h"
#include "particle.h"

extern "C" int sprintf(char *, const char *, ...);

// objectFindTagInt (main/GameObject_2), expanded where it is used.
static inline int findTagIntIn(char **tags, char *key, int index)
{
    if (!tags)
        return 0;
    for (char *p = key; *p; p++) {
        int c = *p;
        int d = c;
        if (isupper(c))
            d = c + 32;
        *p = d;
    }
    int len = strlen(key);
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0) {
            char *v = tags[i] + len;
            if (*v == '=' && index-- == 0)
                return atoi(v + 1);
        }
    }
    return 0;
}

// Whether the tags have an emitter, a light or a halo with the number `n`.
int hasLightOrParticleNumber(char **tags, int n)
{
    char key[32];
    sprintf(key, "ParticleEmitter%d", n);
    if (findTagIntIn(tags, key, 0))
        return 1;
    sprintf(key, "DynamicLight%d", n);
    if (findTagIntIn(tags, key, 0))
        return 1;
    sprintf(key, "Halo%d", n);
    return findTagIntIn(tags, key, 0) != 0;
}

// The same for a key written out in the code, whose length is known.
static inline int findTagIntNamed(char **tags, char *const key, int len, int index)
{
    if (!tags)
        return 0;
    for (char *p = key; *p; p++) {
        int c = *p;
        int d = c;
        if (isupper(c))
            d = c + 32;
        *p = d;
    }
    for (int i = 0; tags[i]; i++) {
        if (strncmp(tags[i], key, len) == 0) {
            char *v = tags[i] + len;
            if (*v == '=' && index-- == 0)
                return atoi(v + 1);
        }
    }
    return 0;
}
#define findTagIntOf(tags, name, index) findTagIntNamed(tags, name, sizeof(name) - 1, index)

// Whether the tags have an emitter, a light or a halo, without a number or with one of 0 to 3.
int hasLightOrParticle(char **tags)
{
    if (findTagIntOf(tags, "ParticleEmitter", 0))
        return 1;
    if (findTagIntOf(tags, "DynamicLight", 0))
        return 1;
    if (findTagIntOf(tags, "Halo", 0))
        return 1;
    for (int i = 0; i < 4; i++)
        if (hasLightOrParticleNumber(tags, i))
            return 1;
    return 0;
}

void objectAddToRunList(GameObject *o);
unsigned short *textGetString(char *key);
void ustrcpy(unsigned short *dst, unsigned short *src);

extern char D_004855D8[];  // AutoContainer poke name key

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
// NONMATCHING 94/98, same size: only in the two inner findTagString calls the zero (a2) and `this` (a0) are set in the other order.
// That the second answer is the pointer itself, read as a number, is what retail's code shows (0x220B78: beqz v0 leaves with it in v0).
int AutoProp::msg_getPokeName(unsigned short *buf, int n)
{
    if (!(f11C & 0x10))
        return 0;
        char *key;
        for (int i = 0; (key = findTagString("key", i)) != 0; i++) {
            if (!scriptStart(key)) {
                char *lock = findTagString("lockMessage", 0);
                if (lock) {
                    ustrcpy(buf, textGetString(lock));
                } else {
                    char text[64];
                    sprintf(text, "%s: Missing lock message.", modelName);
                    ustrcpy(buf, modelName);
                }
                return 0;
            }
        }
        char name[16];
        sprintf(name, "message%d", state);
        if (findTagString("message", 0)) {
            ustrcpy(buf, textGetString(findTagString("message", 0)));
            return 1;
        }
        int r = (int)findTagString(name, 0);
        if (r) {
            ustrcpy(buf, textGetString(findTagString(name, 0)));
            r = 1;
        }
        return r;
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
            f128 += mx * 0.52f;
            f12C += *(float *)((char *)other + 0x4B0) * 0.52f;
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

#include "lightset.h"

// Builds the emitter from its level tags; the light, when the tags give one, is set up here.
AddParticle::AddParticle(Point3 at, char **res) : GameObject(at, 0, res), f4C(-1), f50(0), hasLight(0), f58(0), f60(0), lit(0)
{
    Light *l = &light;
    f140 = 1;
    flags |= 0x400F;
    particleInit(res);
    lightInit(res);
    if (hasLight) {
        lightSetValues(l, at, lightCol[0], lightCol[2], lightCol[4], lightCol[6], f144, 0.0f);
    }
}

// Same as above with the emitter number (the "<n>" suffix of the tags) given.
AddParticle::AddParticle(Point3 at, char **res, int n) : GameObject(at, 0, res), f4C(n), f50(0), hasLight(0), f58(0), f60(0), lit(0)
{
    Light *l = &light;
    f140 = 1;
    flags |= 0x400F;
    particleInit(res);
    lightInit(res);
    if (hasLight) {
        lightSetValues(l, at, lightCol[0], lightCol[2], lightCol[4], lightCol[6], f144, 0.0f);
    }
}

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

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir, float scale);
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage, int ignoreFlags);
void makeExplosion(Point3 at, float size);
void floorAdd(Point3 pos, short heading, float size, int a, int b);
void objectDoMyActions(GameObject *o, int on);
extern ParticleDef chestFuse asm("fuseParticle_007D7950");
extern ParticleDef chestSmoke asm("smokeParticle_007D79A0");

#include "insphere.h"
#include "vec.h"

// Running chest: while open (bE4) it sparks and smokes; after 90 frames it blows up (bomb chest), damaging around it,
// then deletes itself. Otherwise it spawns its items once the open animation is over and leaves the run list when done.
void AutoChest::msg_run()
{
    fC0 = animAdvanceAnimation(&anim, &pos, 0, 0);
    if (*(signed char *)&bE4) {
        if (fE8 < frameNm) {
            Point3 at = pos;
            if (model)
                modelGetCharAttachmentPos(model, pos, heading, 0, 0, &at, 0, 1.0f);
            Point3 v;
            inSphere(this, &v);
            if (v.z < 0.0f)
                v.z = -v.z;
            v *= 5.0f;
            v.z *= 5.0f;
            P_AddParticle(&chestFuse, &at, &v, 0.0f);
            inSphere(this, &v);
            if (v.z < 0.0f)
                v.z = -v.z;
            v *= 1.28f;
            v.z *= 24.72f;
            P_AddParticle(&chestSmoke, &at, &v, 0.0f);
            if ((float)(frameNm - *(int *)((char *)this + 0xE0)) > 90.0f) {
                Point3 e(pos.x, pos.y, pos.z + 14.7f);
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
                objectRadialDamage(this, pos, dmg, 40.0f, 180.0f, 0x40800, 0, 0);
                Point3 f(pos.x, pos.y, pos.z + 1.0f);
                floorAdd(f, eRand(), 48.0f, 9, 0);
                new (blockAlloc(0xBC)) LightEffect(pos, 128.0f, 100.0f, 78.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 168.0f, 60.0f, 1.0f, 0.35f);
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
        P_UpdateParticleType(&this->def, PU(0x64), PU(0x65), PU(0x66), PU(0x67), PU(0x68), PU(0x69), PU(0x6A), PU(0x6B),
                             (float)*(unsigned short *)((char *)this + 0x6C), (float)*(unsigned short *)((char *)this + 0x6E),
                             (float)*(short *)((char *)this + 0x70), PU(0x72), PU(0x73), PU(0x74), 0);
    }
}
#undef PB
#undef PH
#undef PU

// The particles of the unit.
extern ParticleDef fuseParticle asm("fuseParticle_007D7950");
ParticleDef fuseParticle(255, 255, 255, 255, 0, 0, 0, 0, 8.0f, 3.0f, -5.0f, 2, 1, 0, 0);
extern ParticleDef smokeParticle asm("smokeParticle_007D79A0");
ParticleDef smokeParticle(100, 44, 0, 23, -77, -54, 0, 0, 26.0f, 21.0f, -3.88f, 2, 0, 5, 0);
ParticleDef PETestParticle(130, 130, 130, 0, 100, 100, 100, 205, 5.0f, 5.0f, 1.0f, 3, 1, 4, 0);
