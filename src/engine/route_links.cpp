// srs/route: the connections of a route. The structure is partial.

struct vtree_t;
struct vset_t;
struct vlist_t;
struct connection_t;
struct drdp_t;
struct bandwidth_t;

struct route_t {
    char pad0[36];
    const drdp_t *drdp;         // 0x24
    char pad28[56 - 40];
    char messages[24];          // 0x38
    char connections[36];       // 0x50
    char endpoints[36];         // 0x74
    char resets[40];            // 0x98
    char bandwidth[48];         // 0xC0
};

int vtree_get_size(vtree_t *tree);
void vtree_insert(vtree_t *tree, void *item);
void vtree_remove(vtree_t *tree, void *item);
void *vtree_peek_first(vtree_t *tree);
void *vtree_get_next(vtree_t *tree, void *item);
int vset_get_size(vset_t *set);
int vlist_get_size(vlist_t *list);
route_t *connection_get_route(connection_t *connection);
void connection_set_route(connection_t *connection, route_t *route);
int drdp_get_time(const drdp_t *drdp);
float drdp_get_flush_interval(drdp_t *drdp);
void bandwidth_set_bps_limit(bandwidth_t *bandwidth, unsigned int time, int limit);
void bandwidth_set_queue_size_max(bandwidth_t *bandwidth, int size);

// Whether nothing needs the route any more.
int route_destroy_check(route_t *route)
{
    int result = 0;
    if (vtree_get_size((vtree_t *)route->connections) == 0 && vset_get_size((vset_t *)route->endpoints) == 0 && vset_get_size((vset_t *)route->resets) == 0
        && vlist_get_size((vlist_t *)route->messages) == 0)
        result = 1;
    return result;
}

void route_link_connection(route_t *route, connection_t *connection)
{
    route_t *old = connection_get_route(connection);
    if (old) {
        vtree_remove((vtree_t *)old->connections, connection);
        connection_set_route(connection, 0);
    }
    vtree_insert((vtree_t *)route->connections, connection);
    connection_set_route(connection, route);
}

void route_set_bps_limit(route_t *route, int limit)
{
    bandwidth_t *bandwidth = (bandwidth_t *)route->bandwidth;
    bandwidth_set_bps_limit(bandwidth, drdp_get_time(route->drdp), limit);
    bandwidth_set_queue_size_max(bandwidth, (int)(limit * drdp_get_flush_interval((drdp_t *)route->drdp)));
}

connection_t *route_get_first_connection(route_t *route)
{
    void *item = vtree_peek_first((vtree_t *)route->connections);
    connection_t *connection = (connection_t *)item;
    return connection;
}

connection_t *route_get_next_connection(route_t *route, connection_t *connection)
{
    void *item = vtree_get_next((vtree_t *)route->connections, connection);
    connection_t *next = (connection_t *)item;
    return next;
}
