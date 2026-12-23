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
