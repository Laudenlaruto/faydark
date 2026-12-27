// Small accessors of srs/drdp_assign_endpoint_block_master. The classes are partial: only the members these functions touch.
#include "drdp.h"

class route_t;
class endpoint_t;
class message_t;
struct vtree_t;

struct leader_t {
    char pad0[0x18];
    connection_t *connection; // 0x18
};

extern "C" {
int memcmp(const void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
void __wrap_free(void *);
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

int drdp_is_valid(const drdp_t *drdp)
{
    return memcmp(drdp, "DRDP", 4) == 0;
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
    __wrap_free(leader);
}

int drdp_has_endpoint(const drdp_t *drdp, const endpoint_t *endpoint)
{
    unsigned long id = endpoint_get_id(endpoint);
    return drdp_is_valid(drdp) && vtree_lookup((const vtree_t *)drdp->endpoints, &id) == endpoint;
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
