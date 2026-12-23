// Small accessors of srs/endpoint_create. The classes are partial: only the members these functions touch.

class endpoint_t {
public:

    char pad0[0x14 - 0x0];
    int f14;
    int f18;
    char pad1C[0x20 - 0x1C];
    long long f20;
    char pad28[0x2C - 0x28];
    int f2C;
};

long long endpoint_get_id(endpoint_t const * a0)
{
    return a0->f20;
}

int endpoint_get_drdp(endpoint_t * a0)
{
    return a0->f14;
}

int endpoint_get_app_ptr(endpoint_t const * a0)
{
    return a0->f18;
}

int endpoint_is_closed(endpoint_t * a0)
{
    return a0->f2C & 0x1;
}
