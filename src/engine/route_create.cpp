// Small accessors of srs/route_create. The classes are partial: only the members these functions touch.

class route_t {
public:

    char pad0[0x24 - 0x0];
    int f24;
    int f28;
    char pad2C[0xF0 - 0x2C];
    int fF0;
};

int route_get_desired_flush_time(route_t * a0)
{
    return a0->f28;
}

int route_is_terminated(route_t * a0)
{
    return a0->fF0;
}

int route_get_drdp(route_t * a0)
{
    return a0->f24;
}
