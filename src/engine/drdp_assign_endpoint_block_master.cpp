// Small accessors of srs/drdp_assign_endpoint_block_master. The classes are partial: only the members these functions touch.
#include "drdp.h"

class route_t;
class endpoint_t;
class message_t;
struct vtree_t;
struct route_table_t;
struct route_cache_t;
struct bandwidth_t;

struct buffer_t {
    char *data;                 // 0x00
    int size;                   // 0x04
    int pos;                    // 0x08
    int error;                  // 0x0C
    int readOnly;               // 0x10
    int swap;                   // 0x14
};

struct leader_t {
    char pad0[0x10];
    unsigned long id;         // 0x10
    connection_t *connection; // 0x18
};

extern "C" {
void _uassert(const char *, const char *, int);
int memcmp(const void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
void free(void *);
char *strcpy(char *, const char *);
}

char *drdp_format_endpoint(char *, unsigned long);
int drdp_create_addr(drdp_t **, const drdp_addr_t *, int, unsigned int, bool, void *,
                     void (*)(drdp_t *, connection_t *), void (*)(drdp_t *, connection_t *),
                     void (*)(drdp_t *, unsigned long), int, int);
int unet_namelookup(const char *, ipaddress_t *);
drdp_t *route_get_drdp(route_t *);
void route_recalc_desired_flush_time(route_t *);
void vtree_remove(vtree_t *, void *);
void vtree_insert(vtree_t *, void *);
void *vtree_remove_by_key(vtree_t *, void *);
void *vtree_lookup(const vtree_t *, const void *);
unsigned long endpoint_get_id(const endpoint_t *);

void *vtree_peek_first(vtree_t *);
void *vtree_get_next(vtree_t *, void *);
void route_table_update_block(route_table_t *, unsigned long, unsigned long);
void drdp_invalidate_all_endpoints_owned_by_leader(drdp_t *, unsigned long);
void connection_send_uns8_uns64(connection_t *, unsigned char, unsigned long);
void usocket_destroy(usocket_t *);
unsigned int route_get_desired_flush_time(route_t *);
void route_flush(route_t *);
int route_destroy_check(route_t *);
void route_destroy(route_t *);
connection_t *route_get_first_connection(route_t *);
void route_cache_release_expired(route_cache_t *, unsigned int);
unsigned int bandwidth_get_flush_time(bandwidth_t *, unsigned int);
void drdp_leader_remove_internal(drdp_t *drdp, unsigned long id);
void drdp_resort(route_t *route);
void drdp_leader_remove(drdp_t *drdp, unsigned long id);
int drdp_is_hardware_endpoint(unsigned long id);
int drdp_is_local_hardware_endpoint(unsigned long id);
int drdp_process_icmp(drdp_t *, const void *, int);
int drdp_process_udp(drdp_t *, const void *, int);
int connection_send(connection_t *, const void *, int, int);
void route_cache_touch(route_cache_t *, const drdp_addr_t *, const drdp_addr_t *, unsigned int);
void buffer_init(buffer_t *, void *, int, int);
void buffer_init_read(buffer_t *, const void *, int, int);
void buffer_skip(buffer_t *, int);
void buffer_append_uns8(buffer_t *, unsigned char);
void buffer_append_uns64(buffer_t *, unsigned long);
void buffer_appendm_uns8(buffer_t *, const unsigned char *, int);
void buffer_read_uns16(buffer_t *, unsigned short *);

void default_callback_leader_add(drdp_t * a0, connection_t * a1)
{
}

void default_callback_leader_remove(drdp_t * a0, connection_t * a1)
{
}

int leader_get_vnode_offset(int which)
{
    return which ? -1 : 0;
}

int leader_get_key_offset(int which)
{
    return which == 0 ? 0x10 : -1;
}

char *drdp_format_endpoint1(unsigned long id)
{
    static char text[32];
    return drdp_format_endpoint(text, id);
}

char *drdp_format_endpoint2(unsigned long id)
{
    static char text[32];
    return drdp_format_endpoint(text, id);
}

char *drdp_format_endpoint3(unsigned long id)
{
    static char text[32];
    return drdp_format_endpoint(text, id);
}

char *drdp_format_endpoint4(unsigned long id)
{
    static char text[32];
    return drdp_format_endpoint(text, id);
}

int drdp_is_software_endpoint(unsigned long id)
{
    return id >= 0x800 && id <= 0xffffffff;
}

// The next block of endpoint numbers comes into use; its leaders are told about it.
void drdp_assign_endpoint_block_master(drdp_t *drdp)
{
    if (!(drdp->endpoint_block[1].remaining >= 2048))
        _uassert("drdp->endpoint_block[1].remaining >= ENDPOINT_BLOCK_SIZE", "../drdp/drdp.cpp", 174);
    drdp->endpoint_block[0].next = drdp->endpoint_block[1].next;
    drdp->endpoint_block[0].remaining = 2048;
    route_table_update_block((route_table_t *)drdp->routes, drdp->endpoint_block[1].next, endpoint_get_id(drdp->f1F0));
    vtree_t *leaders = (vtree_t *)drdp->leaders;
    for (leader_t *leader = (leader_t *)vtree_peek_first(leaders); leader; leader = (leader_t *)vtree_get_next(leaders, leader))
        connection_send_uns8_uns64(leader->connection, 36, drdp->endpoint_block[1].next);
    drdp->endpoint_block[1].next += 2048;
    drdp->endpoint_block[1].remaining -= 2048;
}

void drdp_address_to_endpoint(const unsigned char *ip, unsigned short a, unsigned short b, unsigned long *id)
{
    int i;
    unsigned long value = 0;

    for (i = 0; i < (int)sizeof(ipaddr4_t); i++) {
        value <<= 8;
        value |= ip[i];
    }
    value <<= 16;
    value |= a;
    value <<= 16;
    value |= b;
    *id = value;
}

void drdp_endpoint_to_address(unsigned long id, unsigned char *ip, unsigned short *a, unsigned short *b)
{
    unsigned char *p;
    int i;

    *b = id;
    id >>= 16;
    *a = id;
    id >>= 16;
    p = ip + 3;
    for (i = 3; i >= 0; i--) {
        *p-- = id;
        id >>= 8;
    }
}

int drdp_create_client(drdp_t **drdp, const drdp_addr_t *addr, unsigned int a, bool b)
{
    return drdp_create_addr(drdp, addr, 2, a, b, 0, 0, 0, 0, 3000, 300);
}

char *drdp_format_addr(char *text, const drdp_addr_t *addr)
{
    sprintf(text, "%u.%u.%u.%u:%u", addr->ip[0], addr->ip[1], addr->ip[2], addr->ip[3], addr->port);
    return text;
}

int drdp_namelookup(const char *name, drdp_addr_t *addr)
{
    ipaddress_t ip;
    int result = unet_namelookup(name, &ip);
    if (result == 0) {
        *(ipaddr4_t *)addr->ip = *(ipaddr4_t *)ip.ip;
        addr->port = ip.port;
    }
    return result;
}

char *drdp_format_addr1(const drdp_addr_t *addr)
{
    static char text[32];
    sprintf(text, "%u.%u.%u.%u:%u", addr->ip[0], addr->ip[1], addr->ip[2], addr->ip[3], addr->port);
    return text;
}

char *drdp_format_addr2(const drdp_addr_t *addr)
{
    static char text[32];
    sprintf(text, "%u.%u.%u.%u:%u", addr->ip[0], addr->ip[1], addr->ip[2], addr->ip[3], addr->port);
    return text;
}

char *drdp_format_addr3(const drdp_addr_t *addr)
{
    static char text[32];
    sprintf(text, "%u.%u.%u.%u:%u", addr->ip[0], addr->ip[1], addr->ip[2], addr->ip[3], addr->port);
    return text;
}

int drdp_is_valid(const drdp_t *drdp)
{
    return memcmp(drdp, "DRDP", 4) == 0;
}

void drdp_resort(route_t *route)
{
    drdp_t *drdp = route_get_drdp(route);
    vtree_t *tree = (vtree_t *)drdp->routeTimes;

    vtree_remove(tree, route);
    route_recalc_desired_flush_time(route);
    vtree_insert(tree, route);
}

void drdp_leader_remove_internal(drdp_t *drdp, unsigned long id)
{
    leader_t *leader = (leader_t *)vtree_remove_by_key((vtree_t *)drdp->leaders, &id);

    if (leader->connection)
        drdp->leaderRemoveCallback(drdp, leader->connection);
    free(leader);
}

static inline int drdp_is_address_endpoint(unsigned long id)
{
    return id != (unsigned long)-1 && (id >> 56) != 0 && (id & 0xffff0000) != 0;
}

int drdp_is_endpoint(unsigned long id)
{
    return drdp_is_address_endpoint(id) || drdp_is_software_endpoint(id);
}

void drdp_leader_set_connection(drdp_t *drdp, unsigned long id, connection_t *connection)
{
    leader_t *leader = (leader_t *)vtree_lookup((const vtree_t *)drdp->leaders, &id);
    if (leader) {
        if (!connection)
            drdp->leaderRemoveCallback(drdp, leader->connection);
        else
            drdp->leaderSetCallback(drdp, connection);
        leader->connection = connection;
    }
}

void drdp_destroy(drdp_t *drdp)
{
    if (!(drdp_is_valid(drdp)))
        _uassert("drdp_is_valid( drdp )", "../drdp/drdp.cpp", 709);
    *(ipaddr4_t *)drdp->magic = *(const ipaddr4_t *)"NULL";
    for (int i = 0; i < 2; i++) {
        if (drdp->sockets[i]) {
            usocket_destroy(drdp->sockets[i]);
            drdp->sockets[i] = 0;
        }
    }
    if (drdp->f208)
        free(drdp->f208);
    free(drdp);
}

#ifdef NONMATCHING
// 69/71: the two lui of the assertion are the other way round.
// A leader is gone. A leader tells the master, the master removes it.
void drdp_connection_terminate(drdp_t *drdp, unsigned long id, const void *reason, int size)
{
    if (!vtree_lookup((vtree_t *)drdp->leaders, &id))
        return;
    drdp_leader_set_connection(drdp, id, 0);
    if (drdp->f1AC == 1) {
        buffer_t buffer;
        char data[64];
        buffer_init(&buffer, data, sizeof(data), 1);
        buffer_append_uns8(&buffer, 6);
        buffer_append_uns64(&buffer, id);
        buffer_appendm_uns8(&buffer, (const unsigned char *)reason, size);
        connection_send(drdp->f204, buffer.data, buffer.pos, 249);
    } else {
        if (!(drdp->f1AC == 0))
            _uassert("drdp->role == DRDP_ROLE_MASTER", "../drdp/drdp.cpp", 2286);
        drdp_leader_remove(drdp, id);
    }
}
#endif

void drdp_leader_remove(drdp_t *drdp, unsigned long id)
{
    vtree_t *leaders = (vtree_t *)drdp->leaders;
    if (vtree_lookup(leaders, &id)) {
        for (leader_t *leader = (leader_t *)vtree_peek_first(leaders); leader; leader = (leader_t *)vtree_get_next(leaders, leader)) {
            if (leader->id != id && leader->connection)
                connection_send_uns8_uns64(leader->connection, 3, id);
        }
        drdp_leader_remove_internal(drdp, id);
        drdp_invalidate_all_endpoints_owned_by_leader(drdp, id);
    }
}

// Sends what is due, as long as the bandwidth allows.
void drdp_flush(drdp_t *drdp)
{
    route_cache_release_expired((route_cache_t *)drdp->routeCache, drdp->f1A8);
    route_t *route;
    while ((int)(bandwidth_get_flush_time((bandwidth_t *)drdp->bandwidth, drdp->f1A8) - drdp->f1A8) <= 0) {
        route = (route_t *)vtree_peek_first((vtree_t *)drdp->routeTimes);
        if (!route)
            return;
        if (drdp->f1A8 < route_get_desired_flush_time(route))
            goto done;
        route_flush(route);
        if (route_destroy_check(route)) {
            drdp_t *owner = route_get_drdp(route);
            vtree_remove((vtree_t *)owner->routeList, route);
            vtree_remove((vtree_t *)owner->routeTimes, route);
            route_destroy(route);
        } else {
            vtree_remove((vtree_t *)drdp->routeTimes, route);
            route_recalc_desired_flush_time(route);
            vtree_insert((vtree_t *)drdp->routeTimes, route);
        }
    }
    route = (route_t *)vtree_peek_first((vtree_t *)drdp->routeTimes);
    if (route)
        route_get_first_connection(route);
done:
    drdp->f1C4 = drdp->f1A8;
}

char *drdp_format_endpoint(char *text, unsigned long id)
{
    unsigned char ip[4];
    unsigned short port, drdp_port;
    if (id == (unsigned long)-1) {
        strcpy(text, "(invalid)");
    } else if (drdp_is_hardware_endpoint(id)) {
        drdp_endpoint_to_address(id, ip, &port, &drdp_port);
        if (drdp_is_local_hardware_endpoint(id))
            sprintf(text, "local:%u", drdp_port);
        else
            sprintf(text, "%u.%u.%u.%u:%u:%u", ip[0], ip[1], ip[2], ip[3], port, drdp_port);
    } else {
        sprintf(text, "0x%x", (int)id);
    }
    return text;
}

#ifdef NONMATCHING
// 35/43: the second address is written with two registers swapped.
void drdp_route_override(drdp_t *drdp, unsigned long from, unsigned long to)
{
    drdp_addr_t source;
    drdp_addr_t target;
    unsigned short port;
    drdp_endpoint_to_address(from, source.ip, &source.port, &port);
    drdp_endpoint_to_address(to, target.ip, &target.port, &port);
    route_cache_touch((route_cache_t *)drdp->routeCache, &source, &target, drdp->f1A8);
}
#endif

void drdp_process_packet(drdp_t *drdp, const void *data, int size)
{
    buffer_t buffer;
    unsigned short port;
    if (!(drdp_is_valid(drdp)))
        _uassert("drdp_is_valid( drdp )", "../drdp/drdp.cpp", 1497);
    buffer_init_read(&buffer, data, size, 1);
    buffer_skip(&buffer, 4);
    buffer_read_uns16(&buffer, &port);
    if (port == 0)
        drdp_process_icmp(drdp, data, size);
    else
        drdp_process_udp(drdp, data, size);
}

// A new block of endpoint numbers: for now if there is none, for later otherwise.
void drdp_handle_block_transfer(drdp_t *drdp, unsigned long first)
{
    if (!(drdp->endpoint_block[0].remaining == 0 || drdp->endpoint_block[1].remaining == 0))
        _uassert("drdp->endpoint_block[0].remaining == 0 || drdp->endpoint_block[1].remaining == 0", "../drdp/drdp.cpp", 2354);
    int block = drdp->endpoint_block[1].remaining < drdp->endpoint_block[0].remaining;
    drdp->endpoint_block[block].next = first;
    drdp->endpoint_block[block].remaining = 2048;
    route_table_update_block((route_table_t *)drdp->routes, first, endpoint_get_id(drdp->f1F0));
    connection_send_uns8_uns64(drdp->f204, 34, first);
}

unsigned long endpoint_get_id(const endpoint_t *endpoint);
void endpoint_transfer(endpoint_t *endpoint, unsigned long id, const void *data, int size);

void drdp_endpoint_transfer(drdp_t *drdp, endpoint_t *endpoint, unsigned long id, const void *data, int size)
{
    vtree_remove((vtree_t *)drdp->endpoints, endpoint);
    drdp_format_endpoint1(endpoint_get_id(endpoint));
    drdp_format_endpoint2(id);
    endpoint_transfer(endpoint, id, data, size);
}
