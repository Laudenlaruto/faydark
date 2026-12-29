// item::create (main/item), on its own.
#include "gameobject.h"

extern "C" char *strchr(const char *, int);
extern "C" char *strcpy(char *, const char *);
extern "C" int strcmp(const char *, const char *);
extern "C" int sscanf(const char *, const char *, ...);
extern "C" void *memset(void *, int, unsigned int);

struct Attribute {              // item::attribute with its three numbers as an array
    short type;
    short data[3];
};
struct AttributeSet {           // item::description from 0x04 on: retail reads the attributes through this address
    char pad00[0x20];
    Attribute attributes[4];
    short type(int i) { return attributes[i].type; }
    short value(int i) { return attributes[i].data[0]; }
};
inline AttributeSet *attributesOf(item::description *d) { return (AttributeSet *)((char *)d + 4); }

// Stores the attribute in the slot that already holds `type`, else in the first free one. Returns whether there was one.
inline bool setAttribute(item::description *d, int type, int value, int v1, int v2)
{
    for (int i = 0; i < 4; i++) {
        if (attributesOf(d)->type(i) == -1 || attributesOf(d)->type(i) == type) {
            attributesOf(d)->attributes[i].type = type;
            attributesOf(d)->attributes[i].data[0] = value;
            attributesOf(d)->attributes[i].data[1] = v1;
            attributesOf(d)->attributes[i].data[2] = v2;
            return true;
        }
    }
    return false;
}

// Makes an item from its name with what makes it special behind it ("sword+firedamage3-9+mesh2"). `named` looks among the items with a name of their own.
// `mesh` is which of its looks it has, -1 for one by chance.
void item::create(char *name, description *d, int mesh, int named)
{
    char text[200];
    strcpy(text, name);
    description blank;
    *d = blank;
    int v[3];
    int i;
    itemTableEntry *entry;
    char *part = text;
    char *rest = strchr(part, '+');
    if (rest)
        *rest++ = 0;
    if (!named) {
        for (i = 0; itemTable[i].name && strcmp(itemTable[i].name, part); i++)
            ;
        if (!itemTable[i].name)
            i = 0;
        entry = &itemTable[i];
    } else {
        for (i = 0; namedItemTable[i].name && strcmp(namedItemTable[i].name, name); i++)
            ;
        if (!namedItemTable[i].name)
            i = 0;
        entry = &namedItemTable[i];
    }
    d->quantity = entry->quantity;
    d->flags = entry->flags2;
    d->entry = entry;
    while (rest) {
        part = rest;
        rest = strchr(part, '+');
        if (rest)
            *rest++ = 0;
        memset(v, 0, sizeof(v));
        if (sscanf(part, "damageincrease%d", &v[0]))
            setAttribute(d, 35, v[0], 0, 0);
        else if (sscanf(part, "stunresistance%d", &v[0]))
            setAttribute(d, 30, v[0], 0, 0);
        else if (sscanf(part, "critical%d", &v[0]))
            setAttribute(d, 29, v[0], 0, 0);
        else if (sscanf(part, "undeaddestroy%d", &v[0]))
            setAttribute(d, 28, v[0], 0, 0);
        else if (sscanf(part, "undeadbonus%d", &v[0]))
            setAttribute(d, 27, v[0], 0, 0);
        else if (sscanf(part, "bugexploder%d", &v[0]))
            setAttribute(d, 26, v[0], 0, 0);
        else if (sscanf(part, "bugzapper%d-%d", &v[0], &v[1]))
            setAttribute(d, 25, v[0], v[1], 0);
        else if (sscanf(part, "firedamage%d-%d", &v[0], &v[1]))
            setAttribute(d, 21, v[0], v[1], 0);
        else if (sscanf(part, "colddamage%d-%d", &v[0], &v[1]))
            setAttribute(d, 22, v[0], v[1], 0);
        else if (sscanf(part, "shockdamage%d-%d", &v[0], &v[1]))
            setAttribute(d, 24, v[0], v[1], 0);
        else if (sscanf(part, "poisondamage%d-%d", &v[0], &v[1]))
            setAttribute(d, 23, v[0], v[1], 0);
        else if (sscanf(part, "attackspeed%d", &v[0]))
            setAttribute(d, 20, v[0], 0, 0);
        else if (sscanf(part, "requiredlevel%d", &v[0]))
            setAttribute(d, 14, v[0], 0, 0);
        else if (sscanf(part, "requiredstrength%d", &v[0]))
            setAttribute(d, 15, v[0], 0, 0);
        else if (sscanf(part, "requiredintelligence%d", &v[0]))
            setAttribute(d, 16, v[0], 0, 0);
        else if (sscanf(part, "requireddexterity%d", &v[0]))
            setAttribute(d, 17, v[0], 0, 0);
        else if (sscanf(part, "requiredstamina%d", &v[0]))
            setAttribute(d, 18, v[0], 0, 0);
        else if (sscanf(part, "requiredclass%d", &v[0]))
            setAttribute(d, 19, v[0], 0, 0);
        else if (sscanf(part, "armorbonus%d", &v[0]))
            setAttribute(d, 13, v[0], 0, 0);
        else if (sscanf(part, "healthregeneration%d", &v[0]))
            setAttribute(d, 11, v[0], 0, 0);
        else if (sscanf(part, "manaregeneration%d", &v[0]))
            setAttribute(d, 12, v[0], 0, 0);
        else if (sscanf(part, "healthbonus%d", &v[0]))
            setAttribute(d, 5, v[0], 0, 0);
        else if (sscanf(part, "manabonus%d", &v[0]))
            setAttribute(d, 6, v[0], 0, 0);
        else if (sscanf(part, "strengthbonus%d", &v[0]))
            setAttribute(d, 7, v[0], 0, 0);
        else if (sscanf(part, "intelligencebonus%d", &v[0]))
            setAttribute(d, 8, v[0], 0, 0);
        else if (sscanf(part, "dexteritybonus%d", &v[0]))
            setAttribute(d, 9, v[0], 0, 0);
        else if (sscanf(part, "staminabonus%d", &v[0]))
            setAttribute(d, 10, v[0], 0, 0);
        else if (sscanf(part, "resistfire%d", &v[0]))
            setAttribute(d, 0, v[0], 0, 0);
        else if (sscanf(part, "resistcold%d", &v[0]))
            setAttribute(d, 1, v[0], 0, 0);
        else if (sscanf(part, "resistpoison%d", &v[0]))
            setAttribute(d, 2, v[0], 0, 0);
        else if (sscanf(part, "resistdisease%d", &v[0]))
            setAttribute(d, 3, v[0], 0, 0);
        else if (sscanf(part, "resistmagic%d", &v[0]))
            setAttribute(d, 4, v[0], 0, 0);
        else if (sscanf(part, "poisonburst%d,%d", &v[0], &v[1]))
            setAttribute(d, 33, v[0], v[1], 0);
        else if (sscanf(part, "fireburst%d,%d-%d", &v[0], &v[1], &v[2]))
            setAttribute(d, 31, v[0], v[1], v[2]);
        else if (sscanf(part, "frostburst%d,%d-%d", &v[0], &v[1], &v[2]))
            setAttribute(d, 32, v[0], v[1], v[2]);
        else if (sscanf(part, "lightningburst%d,%d-%d", &v[0], &v[1], &v[2]))
            setAttribute(d, 34, v[0], v[1], v[2]);
        else if (sscanf(part, "weightmodifier%d", &v[0]))
            setAttribute(d, 36, v[0], 0, 0);
        else if (sscanf(part, "costmodifier%d", &v[0]))
            setAttribute(d, 37, v[0], 0, 0);
        else if (sscanf(part, "requiredblunt%d", &v[0]))
            setAttribute(d, 39, v[0], 0, 0);
        else if (sscanf(part, "requiredslashing%d", &v[0]))
            setAttribute(d, 40, v[0], 0, 0);
        else if (sscanf(part, "mesh%d", &v[0]))
            mesh = v[0];
        else if (sscanf(part, "diseasedamage%d-%d", &v[0], &v[1]))
            setAttribute(d, 38, v[0], v[1], 0);
    }
    if (mesh != -1) {
        d->flags = (d->flags & ~0xF800) | (mesh << 11);
    } else {
        int n = (d->entry->flags2 >> 11) & 0x1F;
        if (n > 0)
            n = syncRand() % n;
        d->flags = (d->flags & ~0xF800) | (n << 11);
    }
}
