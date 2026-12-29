// AutoContainer's constructor (main/AutoProp), on its own.
#define AUTOPROP_RUN            // AutoContainer's fields and the props' states in autoprop.h
#include "autoprop.h"
#include "objectlists.h"
#include "gameobject.h"
#include "vec.h"

extern "C" char *strcat(char *, const char *);
extern "C" int strcasecmp(const char *, const char *);
int strticmp(const char *a, const char *b);

#define CB(off, T) (*(T *)((char *)this + (off)))
#define KIND(NAME, V) \
    if (!strticmp(modelName, NAME)) \
        CB(0x120, char) = V;

// Finds the explode model/texture, the Breakable/Explodeable/Immovable bits, the container kind from the
// "Sound" tag or the model name, then the water check and the optional pair of blockers ("extraLength").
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
    f134 = -1;
    f130 = 0;
    inWater = worldCheckForWater(world, this->pos, 12.0f, 0);
    CB(0xC8, long long) = -1;
    if (findTagString("extraLength", 0) && findTagInt("extraLength", 0)) {
        Point3 dir(icos(heading + 0x4000), isin(heading + 0x4000), 0.0f);
        f140 = new (blockAlloc(sizeof(Blocker))) Blocker(this->pos + dir * 50.0f, this->heading, 0);
        if (f140) {
            f140->radius = 36.0f;
            f140->flags |= 0x4000;
        }
        f144 = new (blockAlloc(sizeof(Blocker))) Blocker(this->pos + dir * -40.0f, this->heading, 0);
        if (f144) {
            f144->radius = 36.0f;
            f144->flags |= 0x4000;
        }
    } else {
        f144 = 0;
        f140 = 0;
    }
}
