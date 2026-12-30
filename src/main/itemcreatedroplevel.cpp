// item::createRandomByDropLevel (main/item), on its own.
#include "gameobject.h"
#include "creature.h"

#ifdef NONMATCHING
// FAKEMATCH: `usePrefix`, a flag that is never cleared, around the two parts for the prefix. With it all 377 instructions match (USA and Europe).
// What retail shows: prefix * 4 is worked out again behind create() (0x105968). The compiler does that when the two parts stand in separate conditions
// (gcse then sees nothing to share) which it drops later as always true. createRandom has both parts in such conditions (`if (t)`). Return to Arms,
// a second version compiled with -Os, has the same code with the flag and not without it; there the first of the two conditions is enough.
// That the condition was a flag of this name is a guess. Other forms score the same in all three builds: the flag tested as `> 0`, the flag as the first part
// of each `if`, the suffix parts inside the same two conditions, just as in createRandom, and the flag set to 1 in each arm for `kind`.
// Tests of what is known there (pick, kind, prefixes, name) do not fit.
// Makes what can drop at `level`: a base item, a prefix and, for some, a suffix by chance, out of those the level allows.
int item::createRandomByDropLevel(description *out, short level, int unused)
{
    int usePrefix = 1;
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
        if (usePrefix) {
            if ((itemTable[i].flags2 & prefixTable[prefix].itemMask) || !prefixTable[prefix].itemMask) {
                if (prefixTable[prefix].fileSuffix[itemTable[i].category])
                    strcat(name, prefixTable[prefix].fileSuffix[itemTable[i].category]);
            }
        }
        if (useSuffix > 0) {
            if (suffixTable[suffix].fileSuffix[itemTable[i].category])
                strcat(name, suffixTable[suffix].fileSuffix[itemTable[i].category]);
        }
        create(name, &d, -1, 0);
        if (usePrefix) {
            if ((itemTable[i].flags2 & prefixTable[prefix].itemMask) || !prefixTable[prefix].itemMask) {
                if (prefixTable[prefix].fileSuffix[itemTable[i].category])
                    d.prefix = prefix;
            }
            if (prefixTable[prefix].flagMask) {
                if (itemTable[i].flags & prefixTable[prefix].flagMask)
                    d.prefix = prefix;
                else
                    d.prefix = -1;
            }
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
