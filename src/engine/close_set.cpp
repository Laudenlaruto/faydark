// srs/close_set: the connections that were closed lately, by key and by age.

struct vtree_t { char pad[36]; };
struct vlist_t { char pad[24]; };

struct close_key_t {
    unsigned long id;           // 0x00
    unsigned int instance;      // 0x08
};

struct close_t {
    char pad0[24];
    close_key_t key;            // 0x18
    unsigned int time;          // 0x28
};

struct close_set_t {
    vtree_t tree;               // 0x00
    vlist_t list;               // 0x24
};

extern "C" void free(void *p);
void vtree_init(vtree_t *tree, int link, int (*compare)(const void *, const void *), int key);
void vlist_init(vlist_t *list, int link, int (*compare)(const void *, const void *), int key);
void *vtree_lookup(const vtree_t *tree, const void *key);
void vtree_remove(vtree_t *tree, void *item);
void *vlist_remove_head(vlist_t *list);
void *vlist_peek_head(vlist_t *list);
char *drdp_format_endpoint1(unsigned long id);
int close_get_vnode_offset(int index);
int close_get_vlink_offset(int index);
int close_get_key_offset(int index);
int uns32_cmp(const unsigned int *a, const unsigned int *b);

int close_key_t_cmp(const close_key_t *a, const close_key_t *b)
{
    int result;
    if (a->id > b->id)
        result = 1;
    else if (a->id < b->id)
        result = -1;
    else if (a->instance > b->instance)
        result = 1;
    else if (a->instance < b->instance)
        result = -1;
    else
        result = 0;
    return result;
}

int close_set_lookup(close_set_t *set, unsigned long id, unsigned int instance)
{
    close_key_t key;
    key.id = id;
    key.instance = instance;
    return vtree_lookup(&set->tree, &key) != 0;
}

// Forgets the ones whose time is up.
void close_set_release_expired(close_set_t *set, unsigned int now)
{
    close_t *item;
    while ((item = (close_t *)vlist_peek_head(&set->list)) && (int)(item->time - now) <= 0) {
        drdp_format_endpoint1(item->key.id);
        vtree_remove(&set->tree, item);
        vlist_remove_head(&set->list);
        free(item);
    }
}

int close_get_vlink_offset(int index)
{
    return index == 0 ? 16 : -1;
}

#ifdef NONMATCHING
// 10/12: retail has a second `jr ra` in front of the first case.
int close_get_key_offset(int index)
{
    int offset = -1;
    switch (index) {
    case 0:
        offset = 24;
        break;
    case 1:
        offset = 40;
        break;
    }
    return offset;
}
#endif
