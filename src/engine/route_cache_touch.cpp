// srs/route_cache: which address really stands behind another one, and until when. The first functions of the unit: the rest is in route_cache.cpp.

struct drdp_addr_t {
    unsigned char ip[4];
    unsigned short port;
};

typedef int (*vcompare_t)(const void *, const void *);

struct vtree_t {
    int f0[9];
};

struct vlist_t {
    int f0[6];
};

struct rce_t {
    int nodes[2][4];            // 0x00
    int link[2];                // 0x20
    drdp_addr_t address;        // 0x28
    drdp_addr_t route;          // 0x2E
    unsigned int expires;       // 0x34
};

struct route_cache_t {
    vtree_t by_address;         // 0x00
    vtree_t by_route;           // 0x24
    vlist_t by_time;            // 0x48
};

extern "C" {
void *malloc(unsigned int size);
void free(void *p);
}
int rce_get_vlink_offset(int index);
int rce_get_key_offset(int index);
int drdp_addr_t_cmp(const drdp_addr_t *a, const drdp_addr_t *b);
int uns32_cmp(const unsigned int *a, const unsigned int *b);
char *drdp_format_addr1(const drdp_addr_t *address);
char *drdp_format_addr2(const drdp_addr_t *address);
void vtree_init(vtree_t *tree, int link, vcompare_t compare, int key);
void vtree_insert(vtree_t *tree, void *item);
void *vtree_remove(vtree_t *tree, void *item);
void *vtree_lookup(const vtree_t *tree, const void *key);
void vlist_init(vlist_t *list, int link, vcompare_t compare, int key);
void vlist_insert(vlist_t *list, void *item);
void vlist_remove(vlist_t *list, void *item);
void route_cache_release_expired(route_cache_t *cache, unsigned int now);
void *vlist_remove_head(vlist_t *list);
void *vlist_peek_head(vlist_t *list);

static void rce_destroy(route_cache_t *cache, rce_t *entry)
{
    vtree_remove(&cache->by_address, entry);
    vtree_remove(&cache->by_route, entry);
    vlist_remove(&cache->by_time, entry);
    drdp_format_addr1(&entry->address);
    drdp_format_addr2(&entry->route);
}

#ifdef NONMATCHING
// 163/164: retail's first jump (0x011379F4) goes to the test of the entry again, ours past it.
// Notes that the address is reached over the route. One entry for each address and each route.
void route_cache_touch(route_cache_t *cache, const drdp_addr_t *address, const drdp_addr_t *route, unsigned int now)
{
    route_cache_release_expired(cache, now);
    rce_t *entry = (rce_t *)vtree_lookup(&cache->by_address, address);
    rce_t *other = (rce_t *)vtree_lookup(&cache->by_route, route);
    if (!entry && !other) {
        entry = (rce_t *)malloc(sizeof(rce_t));
        if (!entry)
            return;
        entry->address = *address;
        entry->route = *route;
        entry->expires = now + 300000;
        vlist_insert(&cache->by_time, entry);
        vtree_insert(&cache->by_address, entry);
        vtree_insert(&cache->by_route, entry);
    } else {
        rce_t *rce = entry;
        if (rce && other && rce != other) {
            rce_destroy(cache, other);
            drdp_format_addr1(address);
            drdp_format_addr2(route);
            free(other);
            other = 0;
        }
        if (!entry)
            entry = other;
        if (drdp_addr_t_cmp(&entry->address, address) != 0) {
            vtree_remove(&cache->by_address, entry);
            entry->address = *address;
            vtree_insert(&cache->by_address, entry);
        } else if (drdp_addr_t_cmp(&entry->route, route) != 0) {
            vtree_remove(&cache->by_route, entry);
            entry->route = *route;
            vtree_insert(&cache->by_route, entry);
        }
        unsigned int expires = now + 300000;
        drdp_format_addr1(&entry->address);
        drdp_format_addr2(&entry->route);
        drdp_format_addr1(address);
        drdp_format_addr2(route);
        if (entry->expires != expires) {
            vlist_remove(&cache->by_time, entry);
            entry->expires = expires;
            vlist_insert(&cache->by_time, entry);
        }
    }
    drdp_format_addr1(&entry->address);
    drdp_format_addr2(&entry->route);
}
#endif

int rce_get_vnode_offset(int index)
{
    return index * 16;
}
