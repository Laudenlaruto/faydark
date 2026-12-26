// Small accessors of srs/vtree_validate_bh. The classes are partial: only the members these functions touch.

class vtree_t {
public:

    char pad0[0x4 - 0x0];
    int f4;
};

int vtree_get_size(vtree_t * a0)
{
    return a0->f4;
}

int vtree_peek_end_in_range(vtree_t *, void *, void *, int);
int vtree_iterate_in_range(vtree_t *, void *, void *, void *, int);

int vtree_peek_first_in_range(vtree_t *a0, void *a1, void *a2)
{
    return vtree_peek_end_in_range(a0, a1, a2, 0);
}

int vtree_peek_last_in_range(vtree_t *a0, void *a1, void *a2)
{
    return vtree_peek_end_in_range(a0, a1, a2, 1);
}

int vtree_get_prev_in_range(vtree_t *a0, void *a1, void *a2, void *a3)
{
    return vtree_iterate_in_range(a0, a1, a2, a3, 0);
}

int vtree_get_next_in_range(vtree_t *a0, void *a1, void *a2, void *a3)
{
    return vtree_iterate_in_range(a0, a1, a2, a3, 1);
}
