// The route table (srs/route_table_update_range): a tree of address ranges. The layout is partial.
class vtree_t;

extern "C" {
void _uassert(const char *expression, const char *filename, int lineno);
void *malloc(unsigned int size);
void free(void *p);
}
void vtree_free(vtree_t *tree);
void *vtree_lookup(const vtree_t *tree, const void *key);
void *vtree_get_prev(vtree_t *tree, void *item);
void *vtree_get_next(vtree_t *tree, void *item);
void vtree_insert(vtree_t *tree, void *item);
void *vtree_remove(vtree_t *tree, void *item);

struct uns64_range_t {
    unsigned long lo;
    unsigned long hi;
};

// Who is responsible for a range.
struct route_entry_t {
    char node[16];              // 0x00
    uns64_range_t range;        // 0x10
    unsigned long leader;       // 0x20
};

struct route_table_t {
    char pad0[0x10];
    char ranges[1]; // 0x10: the tree of ranges
};

// Gives the range to another leader; -1 takes it away from everybody. Neighbours with the same leader become one entry.
void route_table_update_range(route_table_t *table, uns64_range_t *range, unsigned long leader)
{
    vtree_t *entries = (vtree_t *)table->ranges;
    route_entry_t *rte = (route_entry_t *)vtree_lookup(entries, range);
    if (!(rte != 0))
        _uassert("rte != 0", "../drdp/route_table.cpp", 45);
    if (!(rte->range.lo <= range->lo && range->hi <= rte->range.hi))
        _uassert("rte->range.lo <= range->lo && range->hi <= rte->range.hi", "../drdp/route_table.cpp", 47);
    if (rte->leader == leader)
        return;
    if (rte->range.lo == range->lo && rte->range.hi == range->hi) {
        if (leader == (unsigned long)-1) {
            vtree_remove(entries, rte);
            free(rte);
        } else {
            route_entry_t *prev = (route_entry_t *)vtree_get_prev(entries, rte);
            route_entry_t *next = (route_entry_t *)vtree_get_next(entries, rte);
            rte->leader = leader;
            if (prev && prev->range.hi + 1 == range->lo && prev->leader == leader) {
                vtree_remove(entries, prev);
                rte->range.lo = prev->range.lo;
                free(prev);
            }
            if (next && range->hi + 1 == next->range.lo && leader == next->leader) {
                vtree_remove(entries, next);
                rte->range.hi = next->range.hi;
                free(next);
            }
        }
    } else if (range->lo == rte->range.lo) {
        rte->range.lo = range->hi + 1;
        if (leader != (unsigned long)-1) {
            route_entry_t *prev = (route_entry_t *)vtree_get_prev(entries, rte);
            if (prev && prev->range.hi + 1 == range->lo && prev->leader == leader)
                prev->range.hi = range->hi;
            else {
                rte = (route_entry_t *)malloc(sizeof(route_entry_t));
                rte->range.lo = range->lo;
                rte->range.hi = range->hi;
                rte->leader = leader;
                vtree_insert(entries, rte);
            }
        }
    } else if (range->hi == rte->range.hi) {
        rte->range.hi = range->lo - 1;
        if (leader != (unsigned long)-1) {
            route_entry_t *next = (route_entry_t *)vtree_get_next(entries, rte);
            if (next && range->hi == next->range.lo - 1 && leader == next->leader)
                next->range.lo = range->lo;
            else {
                rte = (route_entry_t *)malloc(sizeof(route_entry_t));
                rte->range.lo = range->lo;
                rte->range.hi = range->hi;
                rte->leader = leader;
                vtree_insert(entries, rte);
            }
        }
    } else {
        route_entry_t *entry = (route_entry_t *)malloc(sizeof(route_entry_t));
        entry->range.lo = range->hi + 1;
        entry->range.hi = rte->range.hi;
        entry->leader = rte->leader;
        rte->range.hi = range->lo - 1;
        vtree_insert(entries, entry);
        if (leader != (unsigned long)-1) {
            rte = (route_entry_t *)malloc(sizeof(route_entry_t));
            rte->range.lo = range->lo;
            rte->range.hi = range->hi;
            rte->leader = leader;
            vtree_insert(entries, rte);
        }
    }
}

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
    range.lo = key;
    range.hi = key;
    route_table_update_range(table, &range, value);
}

void route_table_update_block(route_table_t *table, unsigned long key, unsigned long value)
{
    uns64_range_t range;
    range.lo = key;
    range.hi = key + 0x7FF;
    route_table_update_range(table, &range, value);
}
