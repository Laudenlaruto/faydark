// Small accessors of srs/route_create. The classes are partial: only the members these functions touch.

class vset_t;
class route_t;
int vset_add(vset_t *, const void *);
void drdp_resort(route_t *);

class route_t {
public:

    char pad0[0x24 - 0x0];
    int f24;
    int f28;
    char pad2C[0x50 - 0x2C];
    char f50[0x48];
    char f98[0xF0 - 0x98];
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

void route_send_reset_endpoint(route_t *a0, unsigned long a1)
{
    vset_add((vset_t *)a0->f98, &a1);
    drdp_resort(a0);
}
