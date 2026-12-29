// Small accessors of srs/endpoint_create. The classes are partial: only the members these functions touch.

class drdp_t;
class message_t;
class connection_t;
class buffer_t;
class endpoint_t;
struct vtree_t;
struct vlist_t;
int drdp_get_time(const drdp_t *);
void drdp_arrival_remove(drdp_t *, message_t *);
void vlist_remove(vlist_t *, void *);
void vtree_insert(vtree_t *, void *);
void *vtree_remove(vtree_t *, void *);
void drdp_connection_insert(drdp_t *, connection_t *);
void drdp_connection_remove(connection_t *);
endpoint_t *connection_get_endpoint(connection_t *);
void endpoint_destroy_buffer(endpoint_t *, buffer_t *);
int drdp_endpoint_create(drdp_t *, endpoint_t **);
int drdp_has_endpoint(const drdp_t *, const endpoint_t *);
int drdp_is_software_endpoint(unsigned long);
unsigned long connection_get_dst(const connection_t *);
void *vtree_lookup(const vtree_t *, const void *);
extern "C" int memcmp(const void *, const void *, unsigned int);

class endpoint_t {
public:

    char pad0[0x14 - 0x0];
    int f14;
    int f18;
    char pad1C[0x20 - 0x1C];
    long long f20;
    int f28;
    int f2C;
    char pad30[0x54 - 0x30]; // 0x30: the tree of connections
    char f54;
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

int endpoint_get_vnode_offset(int a0)
{
    return a0 == 0 ? 4 : -1;
}

int endpoint_get_key_offset(int a0)
{
    return a0 == 0 ? 0x20 : -1;
}

void endpoint_arrival_remove(endpoint_t *a0, message_t *a1)
{
    drdp_arrival_remove(((drdp_t *)a0->f14), a1);
    vlist_remove((vlist_t *)&a0->f54, a1);
}

void endpoint_connection_insert(endpoint_t *a0, connection_t *a1)
{
    vtree_insert((vtree_t *)&a0->pad30, a1);
    drdp_connection_insert(((drdp_t *)a0->f14), a1);
}

void endpoint_connection_remove(connection_t *a0)
{
    vtree_remove((vtree_t *)&connection_get_endpoint(a0)->pad30, a0);
    drdp_connection_remove(a0);
}

int endpoint_get_instance(endpoint_t *a0)
{
    return a0->f28++;
}

int endpoint_get_time(endpoint_t *a0)
{
    return drdp_get_time(((drdp_t *)a0->f14));
}

void endpoint_destroy(endpoint_t *a0)
{
    endpoint_destroy_buffer(a0, 0);
}

void endpoint_set_app_ptr(endpoint_t *a0, void *a1)
{
    a0->f18 = (int)a1;
}

int endpoint_open(endpoint_t **a0, drdp_t *a1)
{
    return drdp_endpoint_create(a1, a0);
}

static inline bool endpointCheck(const endpoint_t *endpoint)
{
    bool valid = memcmp(endpoint, "ENDPOINT", 4) == 0;
    if (valid)
        valid = drdp_has_endpoint((const drdp_t *)endpoint->f14, endpoint);
    return valid;
}

bool endpoint_is_valid(const endpoint_t *endpoint)
{
    return endpointCheck(endpoint);
}

bool endpoint_has_connection(const endpoint_t *endpoint, const connection_t *connection)
{
    unsigned long dst = connection_get_dst(connection);
    return endpointCheck(endpoint)
        && vtree_lookup((const vtree_t *)endpoint->pad30, &dst) == connection;
}

void *endpoint_find_connection(endpoint_t *endpoint, unsigned long id)
{
    void *connection = vtree_lookup((const vtree_t *)endpoint->pad30, &id);
    if (connection && drdp_is_software_endpoint(endpoint->f20) && drdp_is_software_endpoint(id))
        connection = 0;
    return connection;
}
