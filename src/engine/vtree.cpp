// srs/vtree: red-black trees whose nodes lie inside the items, `link` bytes from their start.

struct vnode_t {
    int color;                  // 0x00
    vnode_t *parent;            // 0x04
    vnode_t *left;              // 0x08
    vnode_t *right;             // 0x0C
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
    tree->nil.left = &tree->nil;
    tree->nil.right = &tree->nil;
}

// The number of black nodes down to the leaves (both sides are counted, for the check of the tree).
int vtree_get_bh(vtree_t *tree, vnode_t *node)
{
    int heights[2];
    int result = 0;
    if (node != &tree->nil) {
        heights[0] = vtree_get_bh(tree, node->left);
        heights[1] = vtree_get_bh(tree, node->right);
        result = heights[0] + (node->left->color == 0);
    }
    return result;
}

void vtree_replace_x_with_y(vtree_t *tree, vnode_t *x, vnode_t *y)
{
    y->parent = x->parent;
    if (x->parent == &tree->nil)
        tree->root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
}

#ifdef NONMATCHING
// 22/27 aligned.
int vtree_contains(vtree_t *tree, void *element)
{
    vnode_t *node = &tree->nil;
    if (element)
        node = (vnode_t *)((char *)element + tree->link);
    if (!element)
        _uassert("element != 0", "../drdp/vtree.cpp", 283);
    return vtree_lookup(tree, (char *)node + tree->key) != 0;
}
#endif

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
        vtree_vnode_free(tree, node->left);
        vtree_vnode_free(tree, node->right);
        free((char *)node - tree->link);
    }
}
