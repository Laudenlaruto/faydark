// convertPointersToIndicies (unit main/convertPointersToIndicies): copies the player into the temporary save structure, turns
// the equipped item pointers into inventory indices (page * 1000 + slot) and packs the items.
#include "net.h"

void playerPrintPaperDoll(int p);
extern PlayerGold tempPlayerStruct[];

// The index of the item a pointer stands for (-1 = none).
static inline int indexOfItem(PlayerGold *pl, item::description *it)
{
    int page, k;
    if (it == 0)
        return -1;
    for (page = 0; page < 3; page++) {
        for (k = 0; k < pl->pages[page].used; k++) {
            if ((item::description *)&pl->pages[page].slots[k] == it)
                return k + page * 1000;
        }
    }
    return -1;
}

#ifdef NONMATCHING
// NONMATCHING draft, 63/191 aligned (0x328 vs 0x318): retail multiplies p once, keeps player+8 / temp+8 in s1/s0 and walks the
// equipped slots by offset (t3 from 0x5580) with the search inlined per slot; ours rebuilds the bases. Retail pads the inner search loop's bnez with three nops (the known short-loop blocker),
// does the three searches (equipped x16, weaponSets x2, weaponSets[2]) as separate inlined copies and packs the temp copy.
void convertPointersToIndicies(int p)
{
    playerPrintPaperDoll(p);
    PlayerGold *pl = &player[p];
    PlayerGold *tmp = &tempPlayerStruct[p];
    int i, k;

    *tmp = *pl;
    item::description **q = tmp->equipped;
    item::description **r = pl->equipped;
    for (i = 15; i >= 0; i--, q++, r++)
        *(int *)q = indexOfItem(pl, *r);
    q = tmp->weaponSets;
    r = pl->weaponSets;
    for (i = 1; i >= 0; i--, q++, r++)
        *(int *)q = indexOfItem(pl, *r);
    *(int *)&tmp->weaponSets[2] = indexOfItem(pl, pl->weaponSets[2]);
    for (i = 0; i < 3; i++) {
        for (k = 0; k < tmp->pages[i].used; k++)
            item::pack((item::description *)&tmp->pages[i].slots[k]);
    }
}
#endif
