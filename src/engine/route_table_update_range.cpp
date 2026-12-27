// The route table (srs/route_table_update_range): a tree of address ranges. The layout is partial.
class vtree_t;
void vtree_free(vtree_t *);

struct uns64_range_t {
    unsigned long first;
    unsigned long last;
};

struct route_table_t {
    char pad0[0x10];
    char ranges[1]; // 0x10: the tree of ranges
};

void route_table_update_range(route_table_t *table, uns64_range_t *range, unsigned long value);

int rte_get_vnode_offset(int which)
{
    return which == 0 ? 0 : -1;
}

void route_table_destroy(route_table_t *table)
{
    vtree_free((vtree_t *)table->ranges);
}

void route_table_update(route_table_t *table, unsigned long key, unsigned long value)
{
    uns64_range_t range;
    range.first = key;
    range.last = key;
    route_table_update_range(table, &range, value);
}

void route_table_update_block(route_table_t *table, unsigned long key, unsigned long value)
{
    uns64_range_t range;
    range.first = key;
    range.last = key + 0x7FF;
    route_table_update_range(table, &range, value);
}
