// srs/connection: resets, instances, and what is in step. The structures are partial.

struct message_t;
struct message_list_t;
struct route_t;
struct endpoint_t;
struct drdp_t;
struct vlist_t;

struct state_channel_t {
    message_t *last;                    // 0x00
    unsigned short f4;                  // 0x04
    unsigned short f6;                  // 0x06
    unsigned short f8;                  // 0x08
    unsigned char f10;                  // 0x0A
    unsigned char f11;                  // 0x0B
    char waiting[24];                   // 0x0C
    char early[24];                     // 0x24
};

struct connection_t {
    char pad0[52];
    endpoint_t *endpoint;               // 0x034
    route_t *route;                     // 0x038
    char pad3C[72 - 60];
    unsigned long src;                  // 0x048
    unsigned long dst;                  // 0x050
    char pad58[152 - 88];
    unsigned int src_instance;          // 0x098
    unsigned int dst_instance;          // 0x09C
    unsigned int instance_time;         // 0x0A0
    char padA4[236 - 164];
    char reliable_queue[24];            // 0x0EC
    char reliable_flight[24];           // 0x104
    char pad11C[4384 - 284];
    unsigned short flags;               // 0x1120
    unsigned char rtt_index;            // 0x1122
    unsigned char f1123;                // 0x1123
    unsigned short rtt_max;             // 0x1124
    unsigned short rtt_samples[16];     // 0x1126
    char pad1146[2];
    unsigned short f1148;               // 0x1148
    unsigned short flush_time;          // 0x114A
    char pad114C[4450 - 4428];
    unsigned short reliable_acked;      // 0x1162
    char pad1164[4480 - 4452];
    state_channel_t *channels;          // 0x1180
};

struct buffer_t {
    char *data;                 // 0x00
    int size;                   // 0x04
    int pos;                    // 0x08
    int error;                  // 0x0C
    int readOnly;               // 0x10
    int swap;                   // 0x14
};

extern "C" void _uassert(const char *expression, const char *filename, int lineno);
void buffer_init(buffer_t *buffer, void *data, int size, int flags);
void buffer_append_uns8(buffer_t *buffer, unsigned char value);
void buffer_append_uns32(buffer_t *buffer, unsigned int value);
void buffer_append_string(buffer_t *buffer, const char *value);
int connection_terminate(connection_t *connection, int reason, void *data, int size);
drdp_t *endpoint_get_drdp(endpoint_t *endpoint);
unsigned int endpoint_get_instance(endpoint_t *endpoint);
unsigned int endpoint_get_time(endpoint_t *endpoint);
int endpoint_connection_create(endpoint_t *endpoint, connection_t **connection, unsigned long dst, unsigned long route, unsigned int instance, int open);
unsigned long drdp_get_route_endpoint(drdp_t *drdp, unsigned long id);
int drdp_is_endpoint(unsigned long id);
int drdp_is_software_endpoint(unsigned long id);
char *drdp_format_endpoint1(unsigned long id);
char *drdp_format_endpoint2(unsigned long id);
int message_get_type(const message_t *message);
int message_get_vlink_offset(int index);
int message_get_key_offset(int index);
void message_destroy(message_t *message);
int uns16_cmp(const unsigned short *a, const unsigned short *b);
void vlist_init(vlist_t *list, int link, int (*compare)(const void *, const void *), int key);
void *vlist_peek_head(vlist_t *list);
void *vlist_get_next(vlist_t *list, void *item);
void *vlist_remove_head(vlist_t *list);

void state_channel_init(state_channel_t *channel)
{
    vlist_t *waiting = (vlist_t *)channel->waiting;
    vlist_t *early = (vlist_t *)channel->early;
    channel->f4 = 1;
    channel->f8 = 0;
    channel->f6 = 0;
    channel->f10 = 0;
    channel->f11 = 0;
    channel->last = 0;
    vlist_init(waiting, message_get_vlink_offset(0), (int (*)(const void *, const void *))uns16_cmp, message_get_key_offset(0));
    vlist_init(early, message_get_vlink_offset(0), (int (*)(const void *, const void *))uns16_cmp, message_get_key_offset(0));
}

void connection_rx_reset(connection_t *connection)
{
    connection->dst_instance = 0;
    connection->flags &= ~0x20;
    connection->f1123 = 0;
    connection->f1148 = 0;
    connection->reliable_acked = 0;
    drdp_format_endpoint1(connection->src);
    drdp_format_endpoint2(connection->dst);
    if (connection->channels) {
        for (int i = 0; i < 248; i++) {
            state_channel_t *channel = &connection->channels[i];
            channel->f8 = 0;
            channel->f10 = 0;
            message_t *message;
            while ((message = (message_t *)vlist_remove_head((vlist_t *)channel->early)) != 0)
                message_destroy(message);
        }
    }
}

int connection_send_instance_local(connection_t *connection)
{
    int local = 0;
    int result = 0;
    unsigned int until = connection->instance_time + 120000;
    if (drdp_is_software_endpoint(connection->src))
        local = drdp_is_software_endpoint(connection->dst) != 0;
    if (local || !(connection->flags & 0x40) || (int)(until - endpoint_get_time(connection->endpoint)) > 0)
        result = 1;
    return result;
}

void connection_terminate_file_line(connection_t *connection, int reason, char *file, int line)
{
    if (~connection->flags & 0x100) {
        char data[256];
        buffer_t buffer;
        buffer_init(&buffer, data, sizeof(data), 1);
        buffer_append_uns8(&buffer, 16);
        buffer_append_string(&buffer, file);
        buffer_append_uns32(&buffer, line);
        connection_terminate(connection, reason, buffer.data, buffer.pos);
    }
}

int connection_open(connection_t **connection, endpoint_t *endpoint, unsigned long dst)
{
    if (!drdp_is_endpoint(dst))
        _uassert("drdp_is_endpoint( dst )", "../drdp/connection.cpp", 3865);
    unsigned long route = drdp_get_route_endpoint(endpoint_get_drdp(endpoint), dst);
    return endpoint_connection_create(endpoint, connection, dst, route, endpoint_get_instance(endpoint), 1);
}

int message_list_is_in_sync(message_list_t *messages)
{
    message_t *message = (message_t *)vlist_peek_head((vlist_t *)messages);
    while (message) {
        if (message_get_type(message) == 251 || message_get_type(message) == 250 || message_get_type(message) == 249)
            return 0;
        message = (message_t *)vlist_get_next((vlist_t *)messages, message);
    }
    return 1;
}
