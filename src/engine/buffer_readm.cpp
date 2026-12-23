// Small accessors of srs/buffer_readm. The classes are partial: only the members these functions touch.

class buffer_t {
public:

    char pad0[0x8 - 0x0];
    int f8;
};

int buffer_get_position(buffer_t * a0)
{
    return a0->f8;
}
