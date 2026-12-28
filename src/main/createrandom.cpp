// item::createRandom (main/item), on its own.
#include "gameobject.h"
#include "creature.h"
#include "net.h"
#include "attribute.h"

#ifdef NONMATCHING
// 1044 of 1046, same size. Left: what stands in the delay slot of two branches to the call of getValue: retail has the reload of a register there (0x00104E58 lw a0,0x29C(sp); 0x00105164 lw a0,0x2AC(sp)), ours the first of the instructions behind it that does not touch a0 or a1 (addu v0,s7,a1; lui a2).
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
extern "C" char *strstr(const char *, const char *);
extern "C" float powf(float, float);

// What a weapon is for the odds: 0 magic staff, 1 one handed bow, 2 the rest; -1 for what is no weapon.
inline int weaponClass(item::itemTableEntry *e)
{
    if (e->category != 0)
        return -1;
    if (e->weaponKind == 6)
        return 0;
    if (e->weaponKind == 3 && (e->flags & 8))
        return 1;
    return 2;
}

// Where a piece of armor is worn, for the odds; -1 for what is no armor.
inline int armorClass(item::itemTableEntry *e)
{
    if (e->category != 1)
        return -1;
    if (e->armorKind == 11)
        return 0;
    if (e->armorKind == 4)
        return 1;
    if (e->armorKind == 9)
        return 2;
    if (e->armorKind == 12)
        return 3;
    return e->armorKind == 3 ? 4 : 5;
}

// Gives an item that is worth more than 1200 a bonus on what is found (at most 50).
inline void addValueBonus(item::description *d, int value)
{
    int bonus = value - 1200;
    if (bonus < 0)
        bonus = 0;
    bonus /= 2000;
    bonus = (int)powf(bonus, 0.66f) * 2;
    bonus++;
    if (bonus > 50)
        bonus = 50;
    setAttribute(d, 14, bonus, 0, 0);
}

// Makes what drops: the best of ten tries (fifteen for weapons) that is worth no more than `maxValue`. `kind` is the category (-1 any), `suffixMode` whether
// it gets a suffix (-1 by chance). All prefixes that the level allows are tried but on the first item.
int item::createRandom(description *out, int maxValue, int kind, int suffixMode, int level)
{
    int count = 0;
    int noHeavy = 0, onlyHeavy = 0;
    int weapon, armor;
    int prefixCount, suffixCount, tries, best;

    int n = 0;
    for (int i = 0; i < nmPlayers; i++) {
        if (player[i].charClass == 4)
            n++;
    }
    float share = (float)n / (float)nmPlayers;
    if (kind == 1) {
        if ((int)(share * 65536.0f) < (int)(syncRand() % 65535u))
            noHeavy = 1;
        else if (share > 0.0f)
            if (!(syncRand() % 65535u > 0xBFFF))
                onlyHeavy = 1;
    }
    weapon = -1;
    armor = -1;
    if (kind == 0) {
        float f = syncRand() * 0.0000152587890625f;
        if (f < 0.05f)
            weapon = 0;
        else if (f < 0.1f)
            weapon = 1;
        else
            weapon = 2;
    } else if (kind == 1) {
        float f = syncRand() * 0.0000152587890625f;
        if (f < 0.16f)
            armor = 0;
        else if (f < 0.32f)
            armor = 1;
        else if (f < 0.48f)
            armor = 2;
        else if (f < 0.64f)
            armor = 3;
        else if (f < 0.8f)
            armor = 4;
        else
            armor = 5;
    }
    for (int i = 0; itemTable[i].name; i++) {
        if (itemTable[i].flags2 & 0x10000)
            continue;
        if (kind != -1 && itemTable[i].category != kind)
            continue;
        if (itemTable[i].level > level)
            continue;
        if (itemTable[i].flags2 & 0x800000000LL)
            continue;
        if (onlyHeavy && itemTable[i].category == 1 && !(itemTable[i].flags2 & 0x80000) && !strstr(itemTable[i].name, "circlet"))
            continue;
        if (noHeavy && itemTable[i].category == 1 && (itemTable[i].flags2 & 0x80000))
            continue;
        if (itemTable[i].category == 0 && weaponClass(&itemTable[i]) != weapon)
            continue;
        if (itemTable[i].category == 1 && armorClass(&itemTable[i]) != armor)
            continue;
        count++;
    }
    if (count == 0)
        return 0;

    if (suffixMode == -1) {
        if (kind == 2)
            suffixMode = 1;
        else if (syncRand() % 65536 < 6500)
            suffixMode = 1;
    }
    prefixCount = 0;
    for (int i = 0; prefixTable[i].name; i++) {
        if (prefixTable[i].level <= level)
            prefixCount++;
    }
    suffixCount = 0;
    for (int i = 0; suffixTable[i].name; i++)
        suffixCount++;

    tries = 10;
    if (kind == 0)
        tries = 15;
    best = -1;
    for (int t = 0; t < tries; t++) {
        description d;
        int pick = syncRand() % count;
        for (int i = 0;; i++) {
            if (itemTable[i].flags2 & 0x10000)
                continue;
            if (kind != -1 && itemTable[i].category != kind)
                continue;
            if (itemTable[i].level > level)
                continue;
            if (itemTable[i].flags2 & 0x800000000LL)
                continue;
            if (onlyHeavy && itemTable[i].category == 1 && !(itemTable[i].flags2 & 0x80000) && !strstr(itemTable[i].name, "circlet"))
                continue;
            if (itemTable[i].category == 0 && weaponClass(&itemTable[i]) != weapon)
                continue;
            if (itemTable[i].category == 1 && armorClass(&itemTable[i]) != armor)
                continue;
            if (noHeavy && itemTable[i].category == 1 && (itemTable[i].flags2 & 0x80000))
                continue;
            pick--;
            if (pick >= 0)
                continue;

            int suffix = syncRand() % suffixCount;
            while (suffixTable[suffix].level > level)
                suffix = syncRand() % suffixCount;
            if (kind == 2) {
                char name[256];
                strcpy(name, itemTable[i].name);
                if (suffixMode > 0 && suffixTable[suffix].fileSuffix[itemTable[i].category] && !strstr(itemTable[i].name, "potion"))
                    strcat(name, suffixTable[suffix].fileSuffix[itemTable[i].category]);
                else
                    strcat(name, suffixTable[0].fileSuffix[itemTable[i].category]);
                create(name, &d, -1, 0);
                d.prefix = -1;
                if (suffixMode > 0 && suffixTable[suffix].fileSuffix[itemTable[i].category] && !strstr(itemTable[i].name, "potion"))
                    d.suffix = suffix;
                else
                    d.suffix = 0;
                int value = getValue(&d);
                if (!strstr(itemTable[i].name, "potion"))
                    addValueBonus(&d, value);
                if (value >= best && value <= maxValue) {
                    *out = d;
                    best = value;
                }
            } else {
                for (int p = 0; p < prefixCount; p++) {
                    if (prefixTable[p].level > level)
                        continue;
                    char name[256];
                    strcpy(name, itemTable[i].name);
                    if (t) {
                        if ((itemTable[i].flags2 & prefixTable[p].itemMask) || !prefixTable[p].itemMask) {
                            if (prefixTable[p].fileSuffix[itemTable[i].category])
                                strcat(name, prefixTable[p].fileSuffix[itemTable[i].category]);
                        }
                        if (suffixMode > 0 && suffixTable[suffix].fileSuffix[itemTable[i].category] && !strstr(itemTable[i].name, "potion"))
                            strcat(name, suffixTable[suffix].fileSuffix[itemTable[i].category]);
                    }
                    create(name, &d, -1, 0);
                    if (t) {
                        if ((itemTable[i].flags2 & prefixTable[p].itemMask) || !prefixTable[p].itemMask) {
                            if (prefixTable[p].fileSuffix[itemTable[i].category])
                                d.prefix = p;
                        }
                        if (prefixTable[p].flagMask) {
                            if (itemTable[i].flags & prefixTable[p].flagMask)
                                d.prefix = p;
                            else
                                d.prefix = -1;
                        }
                        if (suffixMode > 0 && suffixTable[suffix].fileSuffix[itemTable[i].category] && !strstr(itemTable[i].name, "potion"))
                            d.suffix = suffix;
                    }
                    int value = getValue(&d);
                    if (!strstr(itemTable[i].name, "potion"))
                        addValueBonus(&d, value);
                    if (value >= best && value <= maxValue) {
                        *out = d;
                        best = value;
                    }
                }
            }
            break;
        }
    }
    if (best < 0)
        return 0;
    int mesh = (out->entry->flags2 >> 11) & 0x1F;
    if (mesh > 0)
        mesh = syncRand() % mesh;
    out->flags = (out->flags & ~0xF800) | (mesh << 11);
    return 1;
}
#endif
