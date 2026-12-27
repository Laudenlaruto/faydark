// Small accessors of srs/route_create. The classes are partial: only the members these functions touch.

class vset_t;
class route_t;
class bandwidth_t;
class vtree_t;
class connection_t;
class drdp_t;
int vset_add(vset_t *, const void *);
void drdp_resort(route_t *);
int drdp_get_time(const drdp_t *);
int bandwidth_get_bps_limit(bandwidth_t *);
int bandwidth_get_bps_recv(bandwidth_t *);
int bandwidth_get_bps_sent(bandwidth_t *);
void bandwidth_recv(bandwidth_t *, unsigned int, int);
void vtree_remove(vtree_t *, void *);
route_t *connection_get_route(connection_t *);
void connection_set_route(connection_t *, route_t *);
void vtree_insert(vtree_t *, void *);
void connection_recalc_desired_flush_time(connection_t *);
extern "C" int memcmp(const void *, const void *, unsigned int);
extern "C" void _uassert(const char *, const char *, int);

class route_t {
public:

    char pad0[0x24 - 0x0];
    int f24;
    int f28;
    char pad2C[0x50 - 0x2C];
    char f50[0x48];
    char f98[0xC0 - 0x98];
    char bandwidth[0xF0 - 0xC0];
    int fF0;
    int fF4;
    int fF8;
    int fFC;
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

void route_set_simulated(route_t *route, int a1, int a2, int a3)
{
    route->fF4 = a1;
    route->fF8 = a2;
    route->fFC = a3;
}

int route_get_vnode_offset(int index)
{
    if (!(0 <= index && index < 2))
        _uassert("0 <= index && index < ROUTE_NODE_MAX", "../drdp/route.cpp", 0x84);
    return index * 16 + 4;
}

int route_get_key_offset(int index)
{
    int offset = -1;
    if (!(0 <= index && index < 2))
        _uassert("0 <= index && index < ROUTE_KEY_MAX", "../drdp/route.cpp", 0x8F);
    switch (index) {
    case 0:
        offset = 0x28;
        break;
    case 1:
        offset = 0x30;
        break;
    }
    return offset;
}

int route_is_valid(route_t *route)
{
    return memcmp(route, "ROUTE", 4) == 0;
}

int route_get_bps_limit(route_t *route)
{
    return bandwidth_get_bps_limit((bandwidth_t *)route->bandwidth);
}

int route_get_bps_recv(route_t *route)
{
    return bandwidth_get_bps_recv((bandwidth_t *)route->bandwidth);
}

int route_get_bps_sent(route_t *route)
{
    return bandwidth_get_bps_sent((bandwidth_t *)route->bandwidth);
}

void route_record_arrival(route_t *route, int size)
{
    bandwidth_recv((bandwidth_t *)route->bandwidth, drdp_get_time((drdp_t *)route->f24), size + 0x1C);
}

void route_unlink_connection(connection_t *connection)
{
    route_t *route = connection_get_route(connection);
    if (route) {
        vtree_remove((vtree_t *)route->f50, connection);
        connection_set_route(connection, 0);
    }
}

void route_resort(connection_t *connection)
{
    route_t *route = connection_get_route(connection);
    vtree_t *connections = (vtree_t *)route->f50;
    vtree_remove(connections, connection);
    connection_recalc_desired_flush_time(connection);
    vtree_insert(connections, connection);
    drdp_resort(route);
}
