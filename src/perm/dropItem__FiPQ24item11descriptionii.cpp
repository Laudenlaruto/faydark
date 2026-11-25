// 261/266: only the quantity update differs; retail loads `quantity` (lh) for the min, computes it with slti/movn and reloads
// it (lhu) after, ours hoists the lhu above the slti into the branch's delay slot.
void dropItem(int p, item::description *d, int index, int drop)
{
    char name[0x40];
    InventoryState *s = &inventory[p];
    PlayerGold *g = &player[p];
    long long flags = d->flags;
    if (flags & 0x800000) {
        if ((unsigned)((unsigned char)d->entry->weaponKind - 1) < 4)
            sprintf(name, D_00466440);
        else if (flags & 0x20000000)
            sprintf(name, D_00466458);
        else
            sprintf(name, D_00466470);
    } else if (flags & 0x200000) {
        sprintf(name, D_00466488);
    } else if (flags & 0x40000) {
        if ((unsigned)((unsigned char)d->entry->weaponKind - 1) < 3)
            sprintf(name, D_004664A0);
        else if (flags & 0x20000000)
            sprintf(name, D_004664B8);
        else
            sprintf(name, D_004664D0);
    } else if (flags & 0x100000) {
        sprintf(name, D_004664E8);
    } else if (flags & 0x80000) {
        sprintf(name, D_00466500);
    } else if (flags & 0x1000000) {
        sprintf(name, D_00466518);
    } else if (flags & 0x4000000) {
        sprintf(name, D_00466530);
    } else if (flags & 0x2000000) {
        sprintf(name, D_00466530);
    } else if (flags & 0x10000000) {
        sprintf(name, D_00466530);
    } else {
        sprintf(name, D_00466530);
    }
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484828, name), 0, 1.0f);
    Point3 spot;
    spot = objectFindEmptySpot(player[p].creature->pos, 0x30, 0xC, 0);
    if (g->animSet == 7)
        inventorySwitchDualWield(p, d);
    if (g->weaponSets[g->weaponSet] == d) {
        g->animSet = 5;
        resetPlayerAnimations(p);
    }
    item::description *cur = (item::description *)s->f60;
    PERM_RANDOMIZE(
    int n = 1;
    if (cur->entry->armorKind == 8)
        n = cur->quantity < 20 ? cur->quantity : 20;
    cur->quantity -= n;
    )
    ItemProp *prop = (ItemProp *)blockAlloc(0x190);
    if (prop) {
        new (prop) ItemProp(spot, d, 0);
    }
    if (prop)
        prop->contents.quantity = n;
    if (((item::description *)s->f60)->quantity <= 0) {
        removeItemFromInventory(p, index, d->entry->category, drop);
        inventorySetAnim(p, &animState_007CC5C8[p], 0);
        s->f60 = 0;
    } else {
        s->f18 = s->f70;
    }
    playerRecomputeWeight(p);
    playerRecomputeAbilityModifiers();
}
