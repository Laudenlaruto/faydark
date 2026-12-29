// srs/drdp: opening it on an address. The structures are partial.

struct connection_t;
struct endpoint_t;
struct usocket_t;
struct vlist_t { int unknown[6]; };
struct vtree_t { int unknown[9]; };
struct route_table_t { int unknown[14]; };
struct route_cache_t { int unknown[24]; };
struct bandwidth_t { int unknown[12]; };
struct drdp_t;

struct ipaddr4_t {
    unsigned char byte[4];
};

struct ipaddress_t {
    ipaddr4_t ip;
    unsigned short port;
};

struct drdp_addr_t {
    ipaddr4_t ip;
    unsigned short port;
};

typedef int (*compare_t)(const void *a, const void *b);
typedef void (*leader_callback_t)(drdp_t *drdp, connection_t *connection);
typedef void (*endpoint_callback_t)(drdp_t *drdp, unsigned long id);

struct drdp_magic { char text[4]; };

struct drdp_t {
    drdp_magic magic;           // 0x000: DRDP
    usocket_t *sockets[2];      // 0x004
    int socketCount;            // 0x00C
    int socket;                 // 0x010: the one to read next
    vtree_t endpoints;          // 0x014
    vtree_t routeTimes;         // 0x038
    vtree_t routes;             // 0x05C
    vlist_t arrivals;           // 0x080
    vtree_t leaders;            // 0x098
    vtree_t connections;        // 0x0BC
    route_table_t routeTable;   // 0x0E0
    route_cache_t routeCache;   // 0x118
    bandwidth_t bandwidth;      // 0x178
    unsigned int f1A8;          // 0x1A8
    int role;                   // 0x1AC
    int received;               // 0x1B0
    int f1B4;                   // 0x1B4
    int f1B8;                   // 0x1B8
    unsigned int f1BC;          // 0x1BC
    unsigned int f1C0;          // 0x1C0
    unsigned int f1C4;          // 0x1C4
    ipaddress_t address;        // 0x1C8
    unsigned short f1CE;        // 0x1CE
    struct {
        unsigned long next;
        unsigned long remaining;
    } endpoint_block[2];        // 0x1D0: the one in use, the next one
    endpoint_t *self;           // 0x1F0
    void *user;                 // 0x1F4
    leader_callback_t leaderAdded;      // 0x1F8
    leader_callback_t leaderRemoved;    // 0x1FC
    endpoint_callback_t endpointRemoved;    // 0x200
    connection_t *leader;       // 0x204
    int f208;
    int f20C;
    int f210;
    int simulated;              // 0x214
};

enum { DRDP_ROLE_MASTER, DRDP_ROLE_LEADER };

extern "C" {
void *__wrap_malloc(unsigned int size);
void *memset(void *to, int value, unsigned int size);
}
void bandwidth_init(bandwidth_t *bandwidth, int a, int b);
void route_table_init(route_table_t *table, unsigned long first, unsigned long last);
void route_cache_init(route_cache_t *cache);
void vtree_init(vtree_t *tree, int node, compare_t compare, int key);
void vtree_insert(vtree_t *tree, void *item);
void vlist_init(vlist_t *list, int link, compare_t compare, int key);
int endpoint_get_vnode_offset(int which);
int endpoint_get_key_offset(int which);
int route_get_vnode_offset(int which);
int route_get_key_offset(int which);
int leader_get_vnode_offset(int which);
int leader_get_key_offset(int which);
int connection_get_vnode_offset(int which);
int connection_get_key_offset(int which);
int message_get_vlink_offset(int which);
int uns64_cmp(const unsigned long *a, const unsigned long *b);
int uns32_cmp(const unsigned int *a, const unsigned int *b);
int usocket_create(usocket_t **socket, int type, ipaddress_t *local, const ipaddress_t *remote);
int endpoint_create(endpoint_t **endpoint, drdp_t *drdp, unsigned long id);
void default_callback_leader_add(drdp_t *drdp, connection_t *connection);
void default_callback_leader_remove(drdp_t *drdp, connection_t *connection);
void drdp_assign_endpoint_block_master(drdp_t *drdp);
void drdp_destroy(drdp_t *drdp);

inline void endpoints_init(vtree_t *endpoints)
{
    vtree_init(endpoints, endpoint_get_vnode_offset(0), (compare_t)uns64_cmp, endpoint_get_key_offset(0));
}

inline void routes_by_desired_flush_time_init(vtree_t *routes)
{
    vtree_init(routes, route_get_vnode_offset(0), (compare_t)uns32_cmp, route_get_key_offset(0));
}

inline void routes_init(vtree_t *routes)
{
    vtree_init(routes, route_get_vnode_offset(1), (compare_t)uns64_cmp, route_get_key_offset(1));
}

inline void leaders_init(vtree_t *leaders)
{
    vtree_init(leaders, leader_get_vnode_offset(0), (compare_t)uns64_cmp, leader_get_key_offset(0));
}

inline void arrivals_init(vlist_t *arrivals)
{
    vlist_init(arrivals, message_get_vlink_offset(1), 0, 0);
}

inline void connections_init(vtree_t *connections)
{
    vtree_init(connections, connection_get_vnode_offset(1), (compare_t)uns64_cmp, connection_get_key_offset(0));
}

// drdp_addr_to_ipaddress(), expanded.
inline void addr_to_ipaddress(const drdp_addr_t *address, ipaddress_t *ip)
{
    ip->ip = address->ip;
    ip->port = address->port;
}

// The endpoint of the program itself; three numbers have a meaning of their own.
inline unsigned long drdp_self_endpoint(unsigned int instance)
{
    unsigned long id = instance & 0xFFFF;
    if (id == 0xFFFF)
        id = 0;
    if (id == 0xFFFE)
        id = 1;
    unsigned long result = id != 0xFFFD ? id : 2;
    return result | 0xFFFFFFFFFFFF0000UL;
}

int drdp_create_addr(drdp_t **out, const drdp_addr_t *address, int role, unsigned int now, bool simulated, void *user, leader_callback_t added, leader_callback_t removed, endpoint_callback_t endpointRemoved, int a, int b)
{
    int result;
    drdp_t *drdp = (drdp_t *)__wrap_malloc(sizeof(drdp_t));
    if (!drdp) {
        result = -2;
    } else {
        memset(drdp, 0, sizeof(drdp_t));
        drdp->magic = *(const drdp_magic *)"DRDP";
        drdp->simulated = simulated;
        drdp->socketCount = 0;
        drdp->socket = 0;
        drdp->f1A8 = now;
        drdp->f1C0 = now;
        drdp->f1C4 = now;
        drdp->f1B4 = 0;
        drdp->received = 0;
        drdp->f1B8 = 0;
        drdp->f1BC = now;
        drdp->role = role;
        drdp->leader = 0;
        drdp->f208 = 0;
        drdp->f20C = 0;
        drdp->self = 0;
        drdp->f210 = 0;
        memset(drdp->endpoint_block, 0, sizeof(drdp->endpoint_block));
        bandwidth_init(&drdp->bandwidth, a, b);
        route_table_init(&drdp->routeTable, 2048, 0xFFFFFFFFUL);
        route_cache_init(&drdp->routeCache);
        drdp->user = user;
        if (!added)
            drdp->leaderAdded = default_callback_leader_add;
        else
            drdp->leaderAdded = added;
        if (!removed)
            drdp->leaderRemoved = default_callback_leader_remove;
        else
            drdp->leaderRemoved = removed;
        drdp->endpointRemoved = endpointRemoved;
        drdp->f1CE = 1;
        endpoints_init(&drdp->endpoints);
        routes_by_desired_flush_time_init(&drdp->routeTimes);
        routes_init(&drdp->routes);
        leaders_init(&drdp->leaders);
        arrivals_init(&drdp->arrivals);
        connections_init(&drdp->connections);
        drdp->sockets[1] = 0;
        drdp->sockets[0] = 0;
        addr_to_ipaddress(address, &drdp->address);
        result = usocket_create(&drdp->sockets[drdp->socketCount], 0, &drdp->address, 0);
        if (result == 0) {
            drdp->socketCount++;
            ipaddress_t local;
            local.ip = address->ip;
            local.port = 0;
            if (usocket_create(&drdp->sockets[drdp->socketCount], 1, &local, 0) == 0)
                drdp->socketCount++;
            result = endpoint_create(&drdp->self, drdp, drdp_self_endpoint(now));
            if (result == 0) {
                vtree_insert(&drdp->endpoints, drdp->self);
                if (role == DRDP_ROLE_MASTER) {
                    drdp->endpoint_block[0].next = 0;
                    drdp->endpoint_block[0].remaining = 0;
                    drdp->endpoint_block[1].next = 2048;
                    drdp->endpoint_block[1].remaining = 0xFFFFF800;
                    drdp_assign_endpoint_block_master(drdp);
                }
                *out = drdp;
                drdp = 0;
            }
        }
    }
    if (drdp)
        drdp_destroy(drdp);
    return result;
}
