// convertIndiciesToPointers (unit main/convertPointersToIndicies): turns the inventory indices a saved player holds back into
// pointers to the items (page * 1000 + slot), unpacking the items on the way.
#include "net.h"

void playerPrintPaperDoll(int p);

// The item an index stands for (-1 = none).
static inline item::description *itemOfIndex(PlayerGold *pl, int idx)
{
    if (idx == -1)
        return 0;
    for (int page = 0; page < 3; page++) {
        PlayerGold::InventoryPage *pg = &pl->pages[page];
        for (int k = 0; k < pg->used; k++) {
            if (k + page * 1000 == idx)
                return (item::description *)&pl->pages[page].slots[k];
        }
    }
    return 0;
}

#ifdef NONMATCHING
// NONMATCHING: 143 of 188 rows equal, one instruction long: retail takes `player + 8` only after the first loop (ours keeps
// it in an extra saved register from the start) and loads `used` into another register.
void convertIndiciesToPointers(int p)
{
    PlayerGold *pl = &player[p];
    int i;
    for (int i = 0; i < 3; i++) {
        for (int k = 0; k < pl->pages[i].used; k++)
            item::unpack((item::description *)&pl->pages[i].slots[k]);
    }
    item::description **q = pl->equipped;
    for (int i = 0; i < 16; i++, q++)
        *q = itemOfIndex(pl, (int)*q);
    for (int i = 0; i < 2; i++)
        pl->weaponSets[i] = itemOfIndex(pl, (int)pl->weaponSets[i]);
    pl->weaponSets[2] = itemOfIndex(pl, (int)pl->weaponSets[2]);
    playerPrintPaperDoll(p);
}
#endif
