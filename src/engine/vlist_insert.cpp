// Small accessors of srs/vlist_insert. The classes are partial: only the members these functions touch.

class vlist_t {
public:

    char pad0[0x8 - 0x0];
    int f8;
};

int vlist_get_size(vlist_t * a0)
{
    return a0->f8;
}
