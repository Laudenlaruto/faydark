// Small accessors of srs/connection_init. The classes are partial: only the members these functions touch.

class connection_t {
public:

    char pad0[0x34 - 0x0];
    int f34;
    int f38;
    int f3C;
    int f40;
    char pad44[0x48 - 0x44];
    long long f48;
    long long f50;
    char pad58[0x98 - 0x58];
    int f98;
    int f9C;
    char padA0[0xAC - 0xA0];
    int fAC;
    char padB0[0xB4 - 0xB0];
    int fB4;
    char padB8[0x117C - 0xB8];
    int f117C;
};

int connection_get_route(connection_t * a0)
{
    return a0->f38;
}

int connection_get_desired_flush_time(connection_t * a0)
{
    return a0->fB4;
}

long long connection_get_src(connection_t const * a0)
{
    return a0->f48;
}

long long connection_get_dst(connection_t const * a0)
{
    return a0->f50;
}

int connection_get_app_ptr(connection_t const * a0)
{
    return a0->f3C;
}

int connection_get_app_info(connection_t const * a0)
{
    return a0->f40;
}

int connection_get_instance_remote(connection_t * a0)
{
    return a0->f9C;
}

int connection_get_instance_local(connection_t * a0)
{
    return a0->f98;
}

int connection_get_last_route_flush_number(connection_t * a0)
{
    return a0->f117C;
}

int connection_get_endpoint(connection_t * a0)
{
    return a0->f34;
}

int connection_get_time_last_instance_arrival(connection_t const * a0)
{
    return a0->fAC;
}
