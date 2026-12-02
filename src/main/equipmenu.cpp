// main/inventoryLoad: equipMenu. Layout dependent: declaring Camera::GetSaveFootPrint in net.h changed its code when it lived
// in inventoryload.cpp, so it has a file of its own with minimal declarations.
extern "C" int sprintf(char *, const char *, ...);

struct EquipEntry {
    char pad00[0x1C];
    char armorKind;             // 0x1C
};
struct EquipItem {              // item::description
    EquipEntry *entry;          // 0x00
    short quantity;             // 0x04
    short pad06;
    long long flags;            // 0x08: bit 8 cannot be equipped, only dropped
};
struct EquipPlayer {            // PlayerGold: 0x5DB0 bytes
    char pad00[0x5588];
    EquipItem *equipped[16];    // 0x5588
    EquipItem *weaponSets[2];   // 0x55C8
    char pad55D0[0x5DB0 - 0x55D0];
};
struct EquipInventory {         // InventoryState: 0x74 bytes
    char pad00[0x60];
    EquipItem *f60;             // 0x60: the item the screen holds
    char pad64[0x74 - 0x64];
};
extern EquipPlayer player[];
extern EquipInventory inventory[];
void menuSwitch(char **labels, int *actions, int p, int arg);

// The loops compare against `s->f60` (re-read in the loop, which GCC hoists into copies of the first load).
// Opens the pop-up menu of the item the screen holds: a stack can be dropped (its label shows the amount), a worn item can be
// unequipped, anything else equipped or dropped.
void equipMenu(int p, int arg)
{
    EquipPlayer *g = &player[p];
    EquipInventory *s = &inventory[p];
    EquipItem *d = s->f60;
    int worn = 0;
    for (int i = 0; i < 16; i++) {
        if (g->equipped[i] == s->f60)
            worn = 1;
    }
    for (int i = 0; i < 2; i++) {
        if (g->weaponSets[i] == s->f60)
            worn = 1;
    }
    if (d->flags & 0x100) {
        int actions[] = {4};
        if (d->entry->armorKind == 8) {
            char *labels[] = {"Drop x 20", 0};
            if (d->quantity < 20)
                sprintf(labels[0], "Drop x %d", d->quantity);
            menuSwitch(labels, actions, p, arg);
        } else {
            char *labels[] = {"Drop", 0};
            menuSwitch(labels, actions, p, arg);
        }
        return;
    }
    if (worn) {
        char *labels[] = {"Unequip", "Drop", 0};
        int actions[] = {6, 4};
        menuSwitch(labels, actions, p, arg);
    } else {
        char *labels[] = {"Equip", "Drop", 0};
        int actions[] = {5, 4};
        menuSwitch(labels, actions, p, arg);
    }
}
