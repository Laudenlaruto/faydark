// 75/83 aligned, same size: retail loads entry, quantity, flags and stores flags, quantity, entry.
void item::createUniqueRandom(list *l, int level, int unused, int c)
{
    description d;
    int tries = 0;
    int unique, i, n;

again:
    tries++;
    unique = 1;
    if (tries < 3) {
        createRandom(&d, level, c, -1, 1);
        n = l->count;
        for (i = 0; i < n; i++) {
            if (l->items[i].entry && d.entry == l->items[i].entry && d.flags == l->items[i].flags)
                unique = 0;
        }
        if (!unique)
            goto again;
        l->count = n + 1;
        PERM_LINESWAP(
        l->items[n].flags = d.flags;
        l->items[n].entry = d.entry;
        l->items[n].quantity = d.quantity;
        )
    }
}
