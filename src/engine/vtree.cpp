// srs/vtree: red-black trees whose nodes lie inside the items, `link` bytes from their start.

struct vnode_t {
    int color;                  // 0x00
    vnode_t *parent;            // 0x04
    vnode_t *child[2];          // 0x08: left, right
};

typedef int (*vcompare_t)(const void *, const void *);

struct vtree_t {
    vnode_t *root;              // 0x00
    int size;                   // 0x04
    int link;                   // 0x08
    vcompare_t compare;         // 0x0C
    int key;                    // 0x10: from the node
    vnode_t nil;                // 0x14
};

struct vset_t {
    vtree_t tree;
};

extern "C" {
void _uassert(const char *expression, const char *filename, int lineno);
void free(void *p);
}
void *vtree_lookup(const vtree_t *tree, const void *key);
void *vtree_iterate_in_range(vtree_t *tree, void *from, void *to, void *item, int side);
void vtree_remove(vtree_t *tree, void *item);

void vtree_init(vtree_t *tree, int link, vcompare_t compare, int key)
{
    tree->size = 0;
    tree->link = link;
    tree->key = key - link;
    tree->compare = compare;
    tree->root = &tree->nil;
    tree->nil.color = 0;
    tree->nil.parent = &tree->nil;
    tree->nil.child[0] = &tree->nil;
    tree->nil.child[1] = &tree->nil;
}

int vtree_get_bh(vtree_t *tree, vnode_t *node);

// Whether both children name the node as their parent, all the way down.
int vtree_validate_node(vtree_t *tree, vnode_t *node)
{
    if (node->child[0] != &tree->nil) {
        if (node->child[0]->parent != node)
            return 0;
        if (!vtree_validate_node(tree, node->child[0]))
            return 0;
    }
    if (node->child[1] != &tree->nil) {
        if (node->child[1]->parent != node)
            return 0;
        if (!vtree_validate_node(tree, node->child[1]))
            return 0;
    }
    return 1;
}

#ifdef NONMATCHING
// 38/39: retail has a sltu that is not needed.
int vtree_validate(vtree_t *tree)
{
    vnode_t *root = tree->root;
    if (root->parent != &tree->nil)
        return 0;
    return vtree_validate_node(tree, root) ? 1 : 0;
}
#endif

#ifdef NONMATCHING
// Not retail's code yet.
int vtree_validate_bh(vtree_t *tree)
{
    int heights[2];
    if (!vtree_validate(tree))
        return 0;
    vnode_t *root = tree->root;
    if (root != &tree->nil) {
        heights[0] = vtree_get_bh(tree, root->child[0]);
        heights[1] = vtree_get_bh(tree, root->child[1]);
    }
    return 1;
}
#endif

// The number of black nodes down to the leaves (both sides are counted, for the check of the tree).
int vtree_get_bh(vtree_t *tree, vnode_t *node)
{
    int heights[2];
    int result = 0;
    if (node != &tree->nil) {
        heights[0] = vtree_get_bh(tree, node->child[0]);
        heights[1] = vtree_get_bh(tree, node->child[1]);
        result = heights[0] + (node->child[0]->color == 0);
    }
    return result;
}

void vtree_replace_x_with_y(vtree_t *tree, vnode_t *x, vnode_t *y)
{
    y->parent = x->parent;
    if (x->parent == &tree->nil)
        tree->root = y;
    else if (x == x->parent->child[0])
        x->parent->child[0] = y;
    else
        x->parent->child[1] = y;
}

int vtree_contains(vtree_t *tree, void *element)
{
    vnode_t *node;
    if (element == 0)
        node = &tree->nil;
    else
        node = (vnode_t *)((char *)element + tree->link);
    if (!element)
        _uassert("element != 0", "../drdp/vtree.cpp", 283);
    return vtree_lookup(tree, (char *)node + tree->key) != 0;
}

void *vtree_remove_by_key(vtree_t *tree, void *key)
{
    void *item = vtree_lookup(tree, key);
    if (item)
        vtree_remove(tree, item);
    return item;
}

void vtree_vnode_free(vtree_t *tree, vnode_t *node)
{
    if (node != &tree->nil) {
        vtree_vnode_free(tree, node->child[0]);
        vtree_vnode_free(tree, node->child[1]);
        free((char *)node - tree->link);
    }
}

#ifdef NONMATCHING
// 21/28 aligned: retail copies the address of the lower link before it reads it.
void vtree_rotate(vtree_t *tree, vnode_t *node, int side)
{
    vnode_t **from = &node->child[side ^ 1];
    vnode_t *child = *from;
    vnode_t **to = &child->child[side];
    *from = *to;
    if (*to != &tree->nil)
        (*to)->parent = node;
    child->parent = node->parent;
    if (node->parent == &tree->nil)
        tree->root = child;
    else if (node == node->parent->child[0])
        node->parent->child[0] = child;
    else
        node->parent->child[1] = child;
    *to = node;
    node->parent = child;
}
#endif

// 0 if the item is between the two keys.
int vtree_vnode_range_cmp(vtree_t *tree, void *from, void *to, vnode_t *node)
{
    int result = tree->compare(from, (char *)node + tree->key);
    if (result <= 0)
        result = tree->compare(to, (char *)node + tree->key) < 0 ? -1 : 0;
    return result;
}

static inline vnode_t *vtree_node(vtree_t *tree, void *item)
{
    vnode_t *node;
    if (item == 0)
        node = &tree->nil;
    else
        node = (vnode_t *)((char *)item + tree->link);
    return node;
}

static inline void *vtree_item(vtree_t *tree, vnode_t *node)
{
    if (node == &tree->nil)
        return 0;
    return (char *)node - tree->link;
}

#ifdef NONMATCHING
// Registers and the loop.
void vtree_insert_raw(vtree_t *tree, void *item)
{
    vnode_t *node = vtree_node(tree, item);
    node->parent = &tree->nil;
    node->child[0] = &tree->nil;
    node->child[1] = &tree->nil;
    node->color = 1;
    if (tree->root == &tree->nil) {
        tree->root = node;
    } else {
        vnode_t *parent = tree->root;
        vnode_t **place;
        for (;;) {
            place = &parent->child[tree->compare((char *)node + tree->key, (char *)parent + tree->key) >= 0];
            if (*place == &tree->nil)
                break;
            parent = *place;
        }
        *place = node;
        node->parent = parent;
    }
}
#endif

void *vtree_lookup(const vtree_t *tree, const void *key)
{
    vnode_t *node = tree->root;
    while (node != &tree->nil) {
        int result = tree->compare(key, (char *)node + tree->key);
        if (result < 0) {
            node = node->child[0];
            continue;
        }
        if (result > 0) {
            node = node->child[1];
            continue;
        }
        break;
    }
    return node != &tree->nil ? (char *)node - tree->link : 0;
}

// The first (0) or the last (1) item between the two keys.
void *vtree_peek_end_in_range(vtree_t *tree, void *from, void *to, int side)
{
    vnode_t *node = tree->root;
    while (node != &tree->nil) {
        int result = vtree_vnode_range_cmp(tree, from, to, node);
        if (result < 0) {
            node = node->child[0];
            continue;
        }
        if (result > 0) {
            node = node->child[1];
            continue;
        }
        void *item = node != &tree->nil ? (char *)node - tree->link : 0;
        while ((item = vtree_iterate_in_range(tree, from, to, item, side)) != 0)
            node = (vnode_t *)((char *)item + tree->link);
        break;
    }
    return node != &tree->nil ? (char *)node - tree->link : 0;
}

#ifdef NONMATCHING
// the walk down and up is compiled another way.
// The neighbour of an item: 1 for the next, 0 for the previous.
void *vtree_iterate(vtree_t *tree, void *element, int side)
{
    vnode_t *node = vtree_node(tree, element);
    if (!(element != 0))
        _uassert("element != 0", "../drdp/vtree.cpp", 331);
    if (node->child[side] != &tree->nil) {
        node = node->child[side];
        while (node->child[side ^ 1] != &tree->nil)
            node = node->child[side ^ 1];
    } else {
        while (node->parent != &tree->nil && node->parent->child[side] == node)
            node = node->parent;
        node = node->parent;
    }
    return vtree_item(tree, node);
}
#endif

#ifdef NONMATCHING
// vtree_iterate() expanded.
void *vtree_get_prev(vtree_t *tree, void *element)
{
    return vtree_iterate(tree, element, 0);
}
#endif

#ifdef NONMATCHING
// vtree_iterate() expanded.
void *vtree_get_next(vtree_t *tree, void *element)
{
    return vtree_iterate(tree, element, 1);
}
#endif
