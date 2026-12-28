// Small accessors of srs/connection_init. The classes are partial: only the members these functions touch.

class route_t;
class endpoint_t;
class drdp_t;
class buffer_t;
class connection_t;
void connection_destroy_buffer(connection_t *, buffer_t *);
void connection_terminate(connection_t *, int, void *, int);
void connection_close_internal(connection_t *, int);
void connection_send(connection_t *, const void *, int, int);
void route_set_simulated(route_t *, int, int, int);
void route_set_bps_limit(route_t *, int);
int route_get_bps_limit(route_t *);
int route_get_bps_sent(route_t *);
int route_get_bps_recv(route_t *);
drdp_t *endpoint_get_drdp(endpoint_t *);
int drdp_is_leader_endpoint(drdp_t *, unsigned long);
void drdp_format_endpoint(char *, unsigned long);
void *drdp_get_log(drdp_t *);

extern "C" void free(void *);
extern "C" char *__wrap_strdup(const char *);
int drdp_is_software_endpoint(unsigned long);

extern "C" int memcmp(const void *, const void *, unsigned int);
extern "C" void _uassert(const char *, const char *, int);
int endpoint_has_connection(const endpoint_t *, const connection_t *);

int drdp_is_local_hardware_endpoint(unsigned long);
int drdp_is_remote_hardware_endpoint(unsigned long);
void endpoint_connection_free_arrivals(connection_t *);
void _endpoint_connection_destroy(connection_t *, const char *, int);
int connection_is_in_sync(connection_t *);
void drdp_validate_send(int, int);
void connection_send_internal(connection_t *, const unsigned char *, int, int);

class connection_t {
public:

    char pad0[0x34 - 0x0];
    int f34;
    int f38;
    int f3C;
    int f40;
    char pad44[0x48 - 0x44];
    long long f48;
    unsigned long f50;
    char f58[0x98 - 0x58];
    int f98;
    int f9C;
    char padA0[0xA4 - 0xA0];
    int fA4;
    char padA8[0xAC - 0xA8];
    int fAC;
    char padB0[0xB4 - 0xB0];
    int fB4;
    char padB8[0x1120 - 0xB8];
    unsigned short f1120;
    unsigned char rttIndex; // 0x1122
    char pad1123;
    unsigned short rttMax;        // 0x1124
    unsigned short rttSamples[16]; // 0x1126
    char pad1146[0x1148 - 0x1146];
    unsigned short f1148;
    char pad114A[0x1158 - 0x114A];
    unsigned long f1158;
    char pad1160[0x1170 - 0x1160];
    int f1170;
    int f1174;
    int f1178;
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

int connection_get_vnode_offset(int a0)
{
    return a0 * 16 + 4;
}

void connection_destroy(connection_t *a0)
{
    connection_destroy_buffer(a0, 0);
}

int connection_is_closed(connection_t *a0)
{
    return (a0->f1120 >> 11) & 1;
}

void connection_set_route(connection_t *a0, route_t *a1)
{
    a0->f38 = (int)a1;
}

void connection_set_app_ptr(connection_t *a0, void *a1)
{
    a0->f3C = (int)a1;
}

int connection_has_instance_ack(connection_t *a0)
{
    return a0->f1120 & 0x40;
}

int connection_has_instance_remote(connection_t *a0)
{
    return a0->f1120 & 0x20;
}

void connection_terminate_reason(connection_t *a0, int a1, unsigned char a2)
{
    connection_terminate(a0, a1, &a2, 1);
}

int connection_is_terminated(connection_t *a0)
{
    return (a0->f1120 >> 8) & 1;
}

void connection_close(connection_t *a0)
{
    connection_close_internal(a0, 0);
}

void connection_close_now(connection_t *a0)
{
    connection_close_internal(a0, 1);
}

void connection_set_simulated(connection_t *a0, int a1, int a2, int a3)
{
    route_set_simulated(((route_t *)a0->f38), a1, a2, a3);
}

void connection_set_bps_limit(connection_t *a0, int a1)
{
    route_set_bps_limit(((route_t *)a0->f38), a1);
}

int connection_get_bps_limit(connection_t *a0)
{
    return route_get_bps_limit(((route_t *)a0->f38));
}

int connection_get_bps_sent(connection_t *a0)
{
    return route_get_bps_sent(((route_t *)a0->f38));
}

int connection_get_bps_recv(connection_t *a0)
{
    return route_get_bps_recv(((route_t *)a0->f38));
}

int connection_send_instance_push(const connection_t *a0)
{
    return a0->f1120 & 0x80;
}

void connection_get_arrival_history(connection_t *a0, unsigned long *a1)
{
    *a1 = a0->f1158;
}

void connection_get_arrival_number(connection_t *a0, unsigned short *a1)
{
    *a1 = a0->f1148;
}

void connection_get_timeout(connection_t *a0, int *a1)
{
    *a1 = a0->rttMax;
}

void connection_get_ping_time(connection_t *a0, int *a1)
{
    *a1 = a0->rttSamples[0];
    for (int i = 0; i < 15; i++) {
        int v = a0->rttSamples[1 + i];
        *a1 = *a1 < v ? *a1 : v;
    }
}

void connection_set_debug(connection_t *a0, int a1)
{
    if (a1) {
        a0->f1120 |= 0x400;
    } else {
        a0->f1120 &= ~0x400;
    }
}

int connection_get_debug(connection_t *a0)
{
    return (a0->f1120 >> 10) & 1;
}

int connection_get_leader(connection_t *a0)
{
    return drdp_is_leader_endpoint(endpoint_get_drdp(((endpoint_t *)a0->f34)), a0->f50);
}

void connection_set_failure(connection_t *a0, int a1, int a2, int a3)
{
    a0->f1170 = a1;
    a0->f1174 = a2;
    a0->f1178 = a3;
}

void connection_set_remote_id(connection_t *a0, unsigned long a1)
{
    a0->f50 = a1;
    drdp_format_endpoint(a0->f58, a1);
}

void *connection_get_log(connection_t *a0)
{
    return drdp_get_log(endpoint_get_drdp(((endpoint_t *)a0->f34)));
}

int connection_get_debug_time(connection_t *a0)
{
    return a0->fA4 - a0->fB4 > 0 ? a0->fA4 : a0->fB4;
}

void connection_send_uns8(connection_t *a0, unsigned char a1)
{
    connection_send(a0, &a1, 1, 0xF9);
}

void connection_set_app_info(connection_t *a0, char *a1)
{
    if (a0->f40) {
        free((void *)a0->f40);
        a0->f40 = 0;
    }
    if (a1)
        a0->f40 = (int)__wrap_strdup(a1);
}

int connection_is_sw_sw(connection_t *a0)
{
    return drdp_is_software_endpoint(a0->f48) && drdp_is_software_endpoint(a0->f50);
}

int connection_get_key_offset(int index)
{
    int offset = -1;
    if (!(0 <= index && index < 2))
        _uassert("0 <= index && index < CONNECTION_KEY_COUNT", "../drdp/connection.cpp", 0x14A);
    switch (index) {
    case 0:
        offset = 0x50;
        break;
    case 1:
        offset = 0xB4;
        break;
    }
    return offset;
}

bool connection_is_valid(const connection_t *connection)
{
    bool valid = memcmp(connection, "CONNECTION", 4) == 0;
    if (valid)
        valid = endpoint_has_connection((endpoint_t *)connection->f34, connection);
    return valid;
}

void connection_send(connection_t *connection, const void *data, int size, int flags)
{
    drdp_validate_send(size, flags);
    connection_send_internal(connection, (const unsigned char *)data, size, flags);
}

#ifdef NONMATCHING
// 72/75: with -fno-thread-jumps retail's code comes out (see the hand-over notes).
// Closed for good now, or as soon as everything is acknowledged.
void connection_close_internal(connection_t *connection, int now)
{
    if (!(connection_is_valid(connection)))
        _uassert("connection_is_valid( connection )", "../drdp/connection.cpp", 3818);
    if (!(drdp_is_local_hardware_endpoint(connection->f48) || drdp_is_remote_hardware_endpoint(connection->f50)))
        _uassert("drdp_is_local_hardware_endpoint( connection->local_id ) || drdp_is_remote_hardware_endpoint( connection->remote_id )", "../drdp/connection.cpp", 3822);
    if (connection_is_closed(connection))
        _uassert("!connection_is_closed( connection )", "../drdp/connection.cpp", 3823);
    endpoint_connection_free_arrivals(connection);
    connection->f1120 |= 0x800;
    if (now || connection_is_in_sync(connection)) {
        unsigned char reason = 10;
        connection_terminate(connection, 1, &reason, 1);
        _endpoint_connection_destroy(connection, "../drdp/connection.cpp", 3838);
    }
}
#endif
