// convertPointersToIndicies (unit main/convertPointersToIndicies): copies the player into the temporary save structure, turns
// the equipped item pointers into inventory indices (page * 1000 + slot) and packs the items.
#include "net.h"

void playerPrintPaperDoll(int p);
extern PlayerGold tempPlayerStruct[];

// The index of the item a pointer stands for (-1 = none).
static inline int indexOfItem(PlayerGold *pl, item::description *it)
{
    if (it == 0)
        return -1;
    for (int page = 0; page < 3; page++) {
        PlayerGold::InventoryPage *pg = &pl->pages[page];
        for (int k = 0; k < pg->used; k++) {
            if ((item::description *)&pl->pages[page].slots[k] == it)
                return k + page * 1000;
        }
    }
    return -1;
}

#ifdef NONMATCHING
// NONMATCHING: 145 of 202 rows equal, four instructions long: retail reaches the slots of both structures by one offset that
// runs from 0x5580, and the page's items by page * 0x1208 in one register (ours splits it in two).
void convertPointersToIndicies(int p)
{
    playerPrintPaperDoll(p);
    tempPlayerStruct[p] = player[p];
    PlayerGold *tmp = &tempPlayerStruct[p];
    PlayerGold *pl = &player[p];
    for (int i = 0; i < 16; i++)
        *(int *)&tmp->equipped[i] = indexOfItem(pl, pl->equipped[i]);
    for (int i = 0; i < 2; i++)
        *(int *)&tmp->weaponSets[i] = indexOfItem(pl, pl->weaponSets[i]);
    *(int *)&tmp->weaponSets[2] = indexOfItem(pl, pl->weaponSets[2]);
    for (int i = 0; i < 3; i++) {
        for (int k = 0; k < tmp->pages[i].used; k++)
            item::pack((item::description *)&tmp->pages[i].slots[k]);
    }
}
#endif
