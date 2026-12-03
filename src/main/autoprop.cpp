// Unit main/AutoProp.
#include "autoprop.h"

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

void AutoProp::msg_poke(int who)
{
    if ((f11C & 0x10) && f120)
        advanceState();
}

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
