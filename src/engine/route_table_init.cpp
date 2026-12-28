// srs/route_table: which leader is responsible for which range of endpoints.

struct uns64_range_t {
    unsigned long first;        // 0x00
    unsigned long last;         // 0x08
};

struct vtree_t { char pad[36]; };

struct route_entry_t {
    char node[16];              // 0x00
    uns64_range_t range;        // 0x10
    unsigned long leader;       // 0x20
};

struct route_table_t {
    uns64_range_t range;        // 0x00
    vtree_t entries;            // 0x10
};

extern "C" void *malloc(unsigned int size);
int uns64_range_t_cmp(const uns64_range_t *a, const uns64_range_t *b);
void vtree_init(vtree_t *tree, int link, int (*compare)(const void *, const void *), int key);
void vtree_insert(vtree_t *tree, void *item);
void *vtree_lookup(const vtree_t *tree, const void *key);

// One range over everything, which nobody has yet.
void route_table_init(route_table_t *table, unsigned long first, unsigned long last)
{
    vtree_init(&table->entries, 0, (int (*)(const void *, const void *))uns64_range_t_cmp, 16);
    table->range.first = first;
    table->range.last = last;
    route_entry_t *entry = (route_entry_t *)malloc(sizeof(route_entry_t));
    entry->range = table->range;
    entry->leader = 0;
    vtree_insert(&table->entries, entry);
}

#ifdef NONMATCHING
// 25/33 aligned: retail stores the leader only when there is none.
int route_table_find(route_table_t *table, unsigned long id, unsigned long *leader)
{
    uns64_range_t range;
    range.first = id;
    range.last = id;
    if (id < table->range.first || id > table->range.last)
        return -1;
    route_entry_t *entry = (route_entry_t *)vtree_lookup(&table->entries, &range);
    if (!entry) {
        *leader = -1;
        return 0;
    }
    if (!entry->leader) {
        *leader = entry->leader;
        return -1;
    }
    return 0;
}
#endif
