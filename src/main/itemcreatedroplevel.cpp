// item::createRandomByDropLevel (main/item), on its own.
#include "gameobject.h"
#include "creature.h"

#ifdef NONMATCHING
// 350 of 379 aligned, size 0x5ec for retail's 0x5e4. Retail counts prefix * 4 anew after create() (0x105968), so the code behind the call reads the
// index through another variable. A short does that but costs its sign extension (sll, sra), two instructions; with an int, or in functions
// of its own, GCC sees through the copy and keeps prefix * 4 in a register over the call.
// Makes what can drop at `level`: a base item, a prefix and, for some, a suffix by chance, out of those the level allows.
int item::createRandomByDropLevel(description *out, short level, int unused)
{
    int useSuffix = 0;
    int n = 0;
    int kind = syncRand() % 65536;
    if (kind < 30000)
        kind = 0;
    else if (kind < 60000)
        kind = 1;
    else {
        kind = 2;
        useSuffix = 1;
    }
    if (syncRand() % 65536 < 3000)
        useSuffix = 1;
    for (int i = 0; itemTable[i].name; i++) {
        if (itemTable[i].flags2 & 0x10000)
            continue;
        if (itemTable[i].category == kind && itemTable[i].level <= level)
            n++;
    }
    if (!n)
        return 0;
    int prefixes = 0;
    for (int i = 0; prefixTable[i].name; i++) {
        if (prefixTable[i].level <= level)
            prefixes++;
    }
    int suffixes = 0;
    for (int i = 0; suffixTable[i].name; i++) {
        if (suffixTable[i].level <= level)
            suffixes++;
    }
    description d;
    int pick = syncRand() % n;
    int prefix = syncRand() % prefixes;
    for (int i = 0;; i++) {
        if (prefixTable[i].level > level)
            continue;
        prefix--;
        if (prefix < 0) {
            prefix = i;
            break;
        }
    }
    int suffix = syncRand() % suffixes;
    for (int i = 0;; i++) {
        if (suffixTable[i].level > level)
            continue;
        suffix--;
        if (suffix < 0) {
            suffix = i;
            break;
        }
    }
    for (int i = 0;; i++) {
        if (itemTable[i].flags2 & 0x10000)
            continue;
        if (itemTable[i].category != kind)
            continue;
        if (itemTable[i].level > level)
            continue;
        pick--;
        if (pick >= 0)
            continue;
        if (itemTable[i].category == 2 && itemTable[i].weaponKind == 6)
            useSuffix = 0;
        char name[256];
        strcpy(name, itemTable[i].name);
        if ((itemTable[i].flags2 & prefixTable[prefix].itemMask) || !prefixTable[prefix].itemMask) {
            if (prefixTable[prefix].fileSuffix[itemTable[i].category])
                strcat(name, prefixTable[prefix].fileSuffix[itemTable[i].category]);
        }
        if (useSuffix > 0) {
            if (suffixTable[suffix].fileSuffix[itemTable[i].category])
                strcat(name, suffixTable[suffix].fileSuffix[itemTable[i].category]);
        }
        create(name, &d, -1, 0);
        short p = prefix;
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
        if (useSuffix > 0) {
            if (suffixTable[suffix].fileSuffix[itemTable[i].category])
                d.suffix = suffix;
        }
        *out = d;
        break;
    }
    return 0;
}
#endif
