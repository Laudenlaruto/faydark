// srs/vlist: vlist_lookup.

struct vlink_t {
    vlink_t *next;              // 0x00
    vlink_t *previous;          // 0x04
};

struct vlist_t {
    vlink_t *head;              // 0x00
    vlink_t *tail;              // 0x04
    int size;                   // 0x08
    int link;                   // 0x0C
    int (*compare)(const void *, const void *); // 0x10
    int key;                    // 0x14: from the node
};

// The lists are sorted.
void *vlist_lookup(const vlist_t *list, void *key)
{
    vlink_t *node = list->head;
    while (node) {
        int order = list->compare(key, (char *)node + list->key);
        if (order < 0) {
            node = 0;
            break;
        }
        if (order == 0)
            break;
        node = node->next;
    }
    return node ? (char *)node - list->link : 0;
}
