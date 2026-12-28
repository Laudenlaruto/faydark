// Extreme-element and teardown members of the engine's intrusive red-black tree. The sentinel
// node is embedded in the tree; `offset` is where the node sits inside its element.

extern "C" void free(void *);

struct vnode_t {
    int color;
    vnode_t *parent;
    vnode_t *child[2];
};

struct vtree_t {
    vnode_t *root;
    int size;
    int offset;
    int fC;
    int f10;
    vnode_t nil;
};

void vtree_vnode_free(vtree_t *, vnode_t *);
void vtree_remove(vtree_t *, void *);

void *vtree_peek_first(vtree_t *tree)
{
    vnode_t *node = tree->root;
    if (node != &tree->nil) {
        while (node->child[0] != &tree->nil)
            node = node->child[0];
        if (node != &tree->nil)
            return (char *)node - tree->offset;
    }
    return 0;
}

void *vtree_peek_last(vtree_t *tree)
{
    vnode_t *node = tree->root;
    if (node != &tree->nil) {
        while (node->child[1] != &tree->nil)
            node = node->child[1];
        if (node != &tree->nil)
            return (char *)node - tree->offset;
    }
    return 0;
}

void *vtree_peek_end(vtree_t *tree, int end)
{
    vnode_t *node = tree->root;
    if (node != &tree->nil) {
        while (node->child[end] != &tree->nil)
            node = node->child[end];
        if (node != &tree->nil)
            return (char *)node - tree->offset;
    }
    return 0;
}

void *vtree_remove_end(vtree_t *tree, int end)
{
    void *item = vtree_peek_end(tree, end);
    if (item)
        vtree_remove(tree, item);
    return item;
}

void *vtree_remove_first(vtree_t *tree)
{
    void *item = vtree_peek_first(tree);
    if (item)
        vtree_remove(tree, item);
    return item;
}

void *vtree_remove_last(vtree_t *tree)
{
    void *item = vtree_peek_last(tree);
    if (item)
        vtree_remove(tree, item);
    return item;
}

void vtree_free(vtree_t *tree)
{
    vnode_t *root = tree->root;
    if (root != &tree->nil) {
        vtree_vnode_free(tree, root->child[0]);
        vtree_vnode_free(tree, root->child[1]);
        free((char *)root - tree->offset);
    }
}
