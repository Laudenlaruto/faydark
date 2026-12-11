// convertIndiciesToPointers (unit main/convertPointersToIndicies): turns the inventory indices a saved player holds back into
// pointers to the items (page * 1000 + slot), unpacking the items on the way.
#include "net.h"

void playerPrintPaperDoll(int p);

// The item an index stands for (-1 = none); retail inlines this once per equipped slot.
static inline item::description *itemOfIndex(PlayerGold *pl, int idx)
{
    int base, page, k;
    if (idx == -1)
        return 0;
    base = 0;
    for (page = 0; page < 3; page++, base += 1000) {
        for (k = 0; k < pl->pages[page].used; k++) {
            if (k + base == idx)
                return (item::description *)&pl->pages[page].slots[k];
        }
    }
    return 0;
}

#ifdef NONMATCHING
// NONMATCHING: 92/191 aligned (0x320 vs 0x2f0; ours takes an extra saved register s7 and re-derives the player base per
// search). Retail's search loop pads the inner bnez with three nops and keeps the page
// stride in a2 (0x1208) and the index base in t2 (+1000); the three searches (equipped x16, weaponSets x2, weaponSets[2]) are
// separate inlined copies.
void convertIndiciesToPointers(int p)
{
    PlayerGold *pl = &player[p];
    int i, k;

    for (i = 2; i >= 0; i--) {
        for (k = 0; k < pl->pages[i].used; k++)
            item::unpack((item::description *)&pl->pages[i].slots[k]);
    }
    item::description **q = pl->equipped;
    for (i = 15; i >= 0; i--, q++)
        *q = itemOfIndex(pl, (int)*q);
    q = pl->weaponSets;
    for (i = 1; i >= 0; i--, q++)
        *q = itemOfIndex(pl, (int)*q);
    pl->weaponSets[2] = itemOfIndex(pl, (int)pl->weaponSets[2]);
    playerPrintPaperDoll(p);
}
#endif
