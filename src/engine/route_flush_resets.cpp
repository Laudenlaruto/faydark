// srs/route: when a route has something to send, and the resets that wait. The structures are partial.

struct connection_t;
struct message_t;
struct drdp_t;
struct bandwidth_t;
struct endpoint_t;

struct route_magic {
    char text[4];
};

struct vtree_t {
    int f0[9];
};

struct vlist_t {
    int f0[6];
};

struct vset_t {
    int f0[9];
};

struct route_t {
    route_magic magic;          // 0x00
    char pad4[36 - 4];
    drdp_t *drdp;               // 0x24
    unsigned int flush_time;    // 0x28
    unsigned long id;           // 0x30
    vlist_t messages;           // 0x38
    vtree_t connections;        // 0x50
    vset_t reset_connections;   // 0x74
    vset_t reset_endpoints;     // 0x98
    int f0BC;
    char bandwidth[48];         // 0xC0
    int terminated;             // 0xF0
};

struct buffer_t {
    char *data;                 // 0x00
    int size;                   // 0x04
    int pos;                    // 0x08
    int error;                  // 0x0C
    int readOnly;               // 0x10
    int swap;                   // 0x14
};

struct segment_header_t {
    unsigned int flags;         // 0x00
    int size;                   // 0x04
    unsigned int dst_instance;  // 0x08
    unsigned int src_instance;  // 0x0C
    unsigned long route;        // 0x10
    unsigned long src;          // 0x18
    unsigned long dst;          // 0x20
};

struct reset_connection_t {
    unsigned long src;          // 0x00
    unsigned long dst;          // 0x08
    int type;                   // 0x10: 1 and 2 for the instances that are there
    unsigned int dst_instance;  // 0x14
    unsigned int src_instance;  // 0x18
};

extern "C" {
void _uassert(const char *expression, const char *filename, int lineno);
void free(void *p);
int memcmp(const void *a, const void *b, unsigned int size);
void *memset(void *p, int c, unsigned int size);
}
void *vtree_peek_first(vtree_t *tree);
void *vtree_get_next(vtree_t *tree, void *item);
void *vlist_remove_head(vlist_t *list);
void vlist_add_tail(vlist_t *list, void *item);
int vset_get_size(vset_t *set);
void vset_add(vset_t *set, const void *item);
void vset_remove_all(vset_t *set);
int vset_remove_first(vset_t *set, void *item);
unsigned int drdp_get_time(const drdp_t *drdp);
int drdp_is_hardware_endpoint(unsigned long id);
char *drdp_format_endpoint1(unsigned long id);
char *drdp_format_endpoint2(unsigned long id);
char *drdp_format_endpoint3(unsigned long id);
void drdp_resort(route_t *route);
unsigned int bandwidth_get_flush_time(bandwidth_t *bandwidth, unsigned int now);
unsigned int connection_get_desired_flush_time(connection_t *connection);
unsigned long connection_get_src(const connection_t *connection);
unsigned long connection_get_dst(const connection_t *connection);
void connection_terminate_reason(connection_t *connection, int now, unsigned char reason);
int message_create(message_t **message, endpoint_t *endpoint, connection_t *connection, unsigned long src, unsigned long dst, const void *data, unsigned int size, unsigned char type, unsigned short seqnum, unsigned int time);
void message_destroy(message_t *message);
int buffer_bytes_remaining(buffer_t *buffer);
void buffer_copy(buffer_t *from, buffer_t *to, int size);
void buffer_append_segment_header(buffer_t *buffer, segment_header_t *header);

int route_is_valid(route_t *route)
{
    return memcmp(route, "ROUTE", 4) == 0;
}

void route_destroy(route_t *route)
{
    if (!(route_is_valid(route)))
        _uassert("route_is_valid( route )", "../drdp/route.cpp", 219);
    route->magic = *(const route_magic *)"NULL";
    message_t *message;
    while ((message = (message_t *)vlist_remove_head(&route->messages)) != 0)
        message_destroy(message);
    vset_remove_all(&route->reset_connections);
    vset_remove_all(&route->reset_endpoints);
    free(route);
}

void route_recalc_desired_flush_time(route_t *route)
{
    connection_t *connection = (connection_t *)vtree_peek_first(&route->connections);
    if (route->terminated || !connection)
        route->flush_time = drdp_get_time(route->drdp) + 86400000;
    else
        route->flush_time = connection_get_desired_flush_time(connection);
    if (vset_get_size(&route->reset_connections) != 0 || vset_get_size(&route->reset_endpoints) != 0) {
        unsigned int desired = route->flush_time;
        if ((int)(desired - drdp_get_time(route->drdp)) >= 0)
            route->flush_time = drdp_get_time(route->drdp);
    }
    unsigned int time = bandwidth_get_flush_time((bandwidth_t *)route->bandwidth, drdp_get_time(route->drdp));
    if ((int)(time - route->flush_time) > 0)
        route->flush_time = time;
}

void route_terminate(route_t *route, unsigned char reason)
{
    vtree_t *connections = &route->connections;
    connection_t *connection = (connection_t *)vtree_peek_first(connections);
    while (connection) {
        if (drdp_is_hardware_endpoint(connection_get_src(connection)) || drdp_is_hardware_endpoint(connection_get_dst(connection)))
            connection_terminate_reason(connection, 0, reason);
        connection = (connection_t *)vtree_get_next(connections, connection);
    }
    route->terminated = 1;
}

void route_flush_reset_connection(route_t *route, buffer_t *buffer)
{
    reset_connection_t reset;
    segment_header_t header;
    while (buffer_bytes_remaining(buffer) >= 64 && vset_remove_first(&route->reset_connections, &reset) == 0) {
        memset(&header, 0, sizeof(header));
        header.flags = 0x10000;
        header.src = reset.src;
        header.dst = reset.dst;
        drdp_format_endpoint1(header.src);
        drdp_format_endpoint2(header.dst);
        if (reset.type & 1) {
            header.flags |= 0x2000;
            header.dst_instance = reset.dst_instance;
        }
        if (reset.type & 2) {
            header.flags |= 0x40000;
            header.src_instance = reset.src_instance;
        }
        buffer_append_segment_header(buffer, &header);
    }
}

void route_flush_reset_endpoint(route_t *route, buffer_t *buffer)
{
    unsigned long id;
    segment_header_t header;
    while (buffer_bytes_remaining(buffer) >= 64 && vset_remove_first(&route->reset_endpoints, &id) == 0) {
        memset(&header, 0, sizeof(header));
        header.src = id;
        header.flags = 0x20000;
        drdp_format_endpoint1(header.src);
        buffer_append_segment_header(buffer, &header);
    }
}

void route_forward_segment(route_t *route, segment_header_t *header, buffer_t *buffer)
{
    message_t *message;
    buffer_t copy;
    header->flags |= 0x8000;
    buffer_append_segment_header(&copy, header);
    buffer_copy(buffer, &copy, header->size);
    if (message_create(&message, 0, 0, 0, 0, copy.data, copy.pos, 0, 0, drdp_get_time(route->drdp)) == 0) {
        vlist_add_tail(&route->messages, message);
        drdp_get_time(route->drdp);
        drdp_format_endpoint3(route->id);
    }
}

int reset_connection_cmp(const reset_connection_t *a, const reset_connection_t *b)
{
    if (a->src > b->src)
        return 1;
    if (a->src < b->src)
        return -1;
    if (a->dst > b->dst)
        return 1;
    if (a->dst < b->dst)
        return -1;
    if (a->type > b->type)
        return 1;
    if (a->type < b->type)
        return -1;
    if (a->dst_instance > b->dst_instance)
        return 1;
    if (a->dst_instance < b->dst_instance)
        return -1;
    if (a->src_instance > b->src_instance)
        return 1;
    if (a->src_instance < b->src_instance)
        return -1;
    return 0;
}

void route_send_reset_connection(route_t *route, unsigned long src, unsigned long dst, int type, unsigned int dst_instance, unsigned int src_instance)
{
    reset_connection_t reset;
    memset(&reset, 0, sizeof(reset));
    reset.src = src;
    reset.dst = dst;
    reset.type = type;
    if (type & 1)
        reset.dst_instance = dst_instance;
    if (type & 2)
        reset.src_instance = src_instance;
    vset_add(&route->reset_connections, &reset);
    drdp_resort(route);
}
