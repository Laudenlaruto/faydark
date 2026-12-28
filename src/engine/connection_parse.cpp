// srs/connection: reading what came in a packet. The structures are partial.
#include "../stdarg.h"

struct FILE;
struct message_t;
struct message_list_t;
struct route_t;
struct endpoint_t;
struct drdp_t;

struct vlist_t {
    int f0[6];
};

struct channel_t {
    message_t *last;                    // 0x00
    unsigned short sent;                // 0x04: the next one to send
    unsigned short acked;               // 0x06
    unsigned short received;            // 0x08
    unsigned char receive_state;        // 0x0A
    unsigned char send_state;           // 0x0B
    vlist_t waiting;                    // 0x0C
    vlist_t early;                      // 0x24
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
    int fA4;                            // 0x0A4
    char padA8[184 - 168];
    unsigned int ack_time;              // 0x0B8
    vlist_t unreliable_queue;           // 0x0BC
    vlist_t state_queue;                // 0x0D4
    vlist_t reliable_queue;             // 0x0EC
    vlist_t reliable_flight;            // 0x104
    int pad11C;
    unsigned int flush_times[1024];     // 0x120
    unsigned short flags;               // 0x1120
    unsigned char rtt_index;            // 0x1122
    unsigned char f1123;                // 0x1123
    unsigned short rtt_max;             // 0x1124
    unsigned short rtt_samples[16];     // 0x1126
    unsigned short next_flush;          // 0x1146
    unsigned short f1148;               // 0x1148
    unsigned short flush_time;          // 0x114A
    unsigned long f1150;                // 0x1150
    unsigned long f1158;                // 0x1158
    unsigned short f1160;               // 0x1160
    unsigned short reliable_acked;      // 0x1162
    unsigned short f1164;               // 0x1164
    unsigned long f1168;                // 0x1168
    char pad1170[4480 - 4464];
    channel_t *channels;                // 0x1180
};

struct state_ack_t {
    unsigned char type;                 // 0x00: 248 after the last
    unsigned short seqnum;              // 0x02
};

struct segment_body_t {
    unsigned char flags;                // 0x000
    unsigned short state;               // 0x002: 1 for messages that want an ack, 2 for reliable ones, 4 for states
    unsigned char types[248];           // 0x004
    int type_count;                     // 0x0FC
    unsigned int src_instance;          // 0x100
    int newest;                         // 0x104: no later packet has come before it
    int guaranteed;                     // 0x108
    int acks_us;                        // 0x10C: the acks are for this instance
    unsigned short flush_rx;            // 0x110
    unsigned short flush;               // 0x112
    unsigned long flush_mask;           // 0x118
    unsigned short reliable;            // 0x120
    unsigned long reliable_mask;        // 0x128
    state_ack_t acks[249];              // 0x130
    vlist_t messages;                   // 0x514
};

struct segment_header_t {
    unsigned int flags;                 // 0x00
    unsigned int unknown4;              // 0x04
    unsigned int dst_instance;          // 0x08
    unsigned int src_instance;          // 0x0C
    unsigned long f10;                  // 0x10
    unsigned long f18;                  // 0x18
    unsigned long f20;                  // 0x20
};

struct buffer_t;
struct message_seqnum_t;

extern "C" {
int fprintf(FILE *file, const char *format, ...);
int vfprintf(FILE *file, const char *format, va_list args);
int fflush(FILE *file);
void _uassert(const char *expression, const char *filename, int lineno);
void *malloc(unsigned int size);
void *memset(void *p, int c, unsigned int size);
int memcmp(const void *a, const void *b, unsigned int size);
}
int connection_is_terminated(connection_t *connection);
int connection_is_in_sync(connection_t *connection);
int connection_terminate(connection_t *connection, int now, void *reason, int size);
void connection_receive_list(connection_t *connection, message_list_t *messages);
int connection_parse_segment_body(connection_t *connection, const segment_header_t *header, segment_body_t *body, buffer_t *buffer);
void connection_record_segment(connection_t *connection, const segment_header_t *header, segment_body_t *body);
void connection_record_message(connection_t *connection, message_t *message, message_list_t *messages);
void connection_record_guaranteed_ack(connection_t *connection, unsigned short seqnum, unsigned long mask);
void connection_record_flush_ack(connection_t *connection, unsigned short flush);
void connection_record_state_acks(connection_t *connection, const state_ack_t *ack);
int connection_append_message(connection_t *connection, buffer_t *buffer, message_t *message, message_list_t *messages, unsigned short flush);
int connection_append_state(connection_t *connection, buffer_t *buffer, message_t *message, message_list_t *messages, unsigned short flush);
drdp_t *endpoint_get_drdp(endpoint_t *endpoint);
unsigned int endpoint_get_instance(endpoint_t *endpoint);
unsigned int endpoint_get_time(endpoint_t *endpoint);
int endpoint_has_connection(const endpoint_t *endpoint, const connection_t *connection);
void endpoint_connection_free_arrivals(connection_t *connection);
void _endpoint_connection_destroy(connection_t *connection, const char *filename, int lineno);
void endpoint_arrival_enqueue(endpoint_t *endpoint, message_t *message);
int drdp_is_client(drdp_t *drdp);
int drdp_is_software_endpoint(unsigned long id);
int drdp_is_local_hardware_endpoint(unsigned long id);
int drdp_is_remote_hardware_endpoint(unsigned long id);
void drdp_re_route_connections_to_endpoint(drdp_t *drdp, unsigned long from, unsigned long to);
char *drdp_format_endpoint1(unsigned long id);
char *drdp_format_endpoint2(unsigned long id);
int message_create(message_t **message, endpoint_t *endpoint, connection_t *connection, unsigned long src, unsigned long dst, const void *data, unsigned int size, unsigned char type, unsigned short flush, unsigned int time);
void message_destroy(message_t *message);
int message_get_type(const message_t *message);
int message_get_time(const message_t *message);
int message_get_flush(const message_t *message);
unsigned short message_get_seqnum(const message_t *message);
int message_get_refnum_offset(const message_t *message);
int message_get_vlink_offset(int index);
int message_get_key_offset(int index);
void message_seqnum_remove_thru(message_seqnum_t *messages, unsigned short seqnum);
int uns16_cmp(const unsigned short *a, const unsigned short *b);
void vlist_init(vlist_t *list, int link_offset, int (*compare)(const void *a, const void *b), int key_offset);
void *vlist_peek_head(vlist_t *list);
void *vlist_get_next(vlist_t *list, void *item);
void *vlist_remove_head(vlist_t *list);
void vlist_add_tail(vlist_t *list, void *item);
void vlist_remove(vlist_t *list, void *item);
void *vlist_lookup(const vlist_t *list, void *key);
void route_send_reset_connection(route_t *route, unsigned long src, unsigned long dst, int type, unsigned int src_instance, unsigned int dst_instance);

int vlist_get_size(vlist_t *list);
void buffer_read_uns8(buffer_t *buffer, unsigned char *value);
void buffer_read_uns16(buffer_t *buffer, unsigned short *value);
void buffer_read_uns32(buffer_t *buffer, unsigned int *value);
void buffer_read_packed_uns64(buffer_t *buffer, unsigned long *value);
void buffer_readm_uns8(buffer_t *buffer, unsigned char *data, int count);
void buffer_skip(buffer_t *buffer, int count);
int buffer_bytes_remaining(buffer_t *buffer);
void run_length_decode(buffer_t *buffer, unsigned char *data, unsigned int size);
int drdp_is_hardware_endpoint(unsigned long id);
int connection_get_leader(connection_t *connection);
int message_list_contains_type_seqnum(message_list_t *messages, unsigned char type, unsigned short seqnum);
unsigned char *message_get_data(message_t *message);
unsigned int message_get_size(const message_t *message);
void message_set_refnum_offset(message_t *message, unsigned char offset);
int message_duplicate(message_t **copy, message_t *message);
void usystem_get_time_string(char *text);
FILE *connection_get_log(connection_t *connection);
unsigned long connection_get_dst(const connection_t *connection);
const char *connection_get_app_info(const connection_t *connection);

extern const char *__log_parse_failure_file;
extern int __log_parse_failure_line;
extern connection_t *__log_parse_failure_connection;
extern unsigned int __log_parse_failure_flush_rx;

// (Listed from drdp_printf.cpp; the parser below knows it.)
void log_parse_failure(const char *format, ...)
{
    char time[32];
    va_list args;
    usystem_get_time_string(time);
    if (connection_get_log(__log_parse_failure_connection)) {
        fprintf(connection_get_log(__log_parse_failure_connection), "%s %s flush: %u info: %s source: %s:%u ", time,
                drdp_format_endpoint1(connection_get_dst(__log_parse_failure_connection)),
                __log_parse_failure_flush_rx, connection_get_app_info(__log_parse_failure_connection),
                __log_parse_failure_file, __log_parse_failure_line);
        va_start(args, format);
        vfprintf(connection_get_log(__log_parse_failure_connection), format, args);
        va_end(args);
        fflush(connection_get_log(__log_parse_failure_connection));
    }
}

// What was wrong with a packet, and where that was found.
#define PARSE_FAILURE(line, args)                                   \
    {                                                               \
        __log_parse_failure_file = "../drdp/connection.cpp";        \
        __log_parse_failure_line = line;                            \
        __log_parse_failure_connection = connection;                \
        __log_parse_failure_flush_rx = body->flush_rx;              \
        log_parse_failure args;                                     \
        goto done;                                                  \
    }

// Numbers of 16 bits wrap around.
static inline int uns16_sub(unsigned short a, unsigned short b)
{
    return (short)(a - b);
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// (Listed from connection_state.cpp; the caller below knows it.)
int connection_allocate_state_channels(connection_t *connection)
{
    int result = 0;
    if (!connection->channels) {
        connection->channels = (channel_t *)malloc(248 * sizeof(channel_t));
        result = -2;
        if (connection->channels) {
            for (int i = 0; i < 248; i++) {
                channel_t *channel = &connection->channels[i];
                channel->last = 0;
                channel->sent = 1;
                channel->received = 0;
                channel->acked = 0;
                channel->receive_state = 0;
                channel->send_state = 0;
                vlist_t *early = &channel->early;
                vlist_t *waiting = &channel->waiting;
                vlist_init(waiting, message_get_vlink_offset(0), (int (*)(const void *, const void *))uns16_cmp, message_get_key_offset(0));
                vlist_init(early, message_get_vlink_offset(0), (int (*)(const void *, const void *))uns16_cmp, message_get_key_offset(0));
            }
            result = 0;
        }
    }
    return result;
}

// One byte for a size below 255.
static inline void buffer_read_size(buffer_t *buffer, unsigned short *size)
{
    unsigned char small;
    buffer_read_uns8(buffer, &small);
    if (small == 255)
        buffer_read_uns16(buffer, size);
    else
        *size = small;
}

static inline int connection_has_reliable(connection_t *connection, unsigned short seqnum)
{
    int result = 0;
    if (uns16_sub(seqnum, connection->reliable_acked) <= 0 || vlist_lookup(&connection->reliable_queue, &seqnum) || vlist_lookup(&connection->reliable_flight, &seqnum))
        result = 1;
    return result;
}

int connection_parse_segment_body(connection_t *connection, const segment_header_t *header, segment_body_t *body, buffer_t *buffer)
{
    message_t *hello;
    segment_body_t ignored;
    int result = 0x80000000;

    if (!body) {
        memset(&ignored, 0, sizeof(ignored));
        body = &ignored;
    }
    if ((header->flags & 0x2000) && connection) {
        if (connection->flags & 0x20) {
            if (connection->dst_instance != header->dst_instance) {
                result = -1;
                goto done;
            }
        } else if (~header->flags & 0x80000) {
            result = -1;
            PARSE_FAILURE(2965, ("connection has NOT received an instance the remote instance MUST be asking for an instance ack (routers w/o UDP state?)\n"))
        }
    }

    buffer_read_uns8(buffer, &body->flags);
    if (body->flags & 0x40)
        buffer_read_uns32(buffer, &body->src_instance);
    body->acks_us = 1;
    if (connection && (~connection->flags & 0x40)) {
        if (~body->flags & 0x40)
            body->acks_us = 0;
        else if (body->src_instance != connection->src_instance)
            body->acks_us = 0;
    }
    body->newest = 1;
    buffer_read_uns16(buffer, &body->flush_rx);
    if (connection) {
        int increment = uns16_sub(body->flush_rx, connection->f1148);
        if (increment <= 0) {
            int bit = ~increment;
            unsigned long mask = 1;
            mask <<= bit;
            if (increment == 0 || (mask & connection->f1158)) {
                result = -1;
                goto done;
            }
            if (bit >= 64) {
                result = -1;
                goto done;
            }
            body->newest = 0;
        } else {
            if (increment > 4096) {
                result = -1;
                PARSE_FAILURE(3035, ("increment (%u) > CONNECTION_FLUSH_INCREMENT_MAX\n", increment))
            }
            if (increment > 1) {
                if (connection_get_leader(connection)) {
                    drdp_format_endpoint1(connection->dst);
                    drdp_format_endpoint2(connection->src);
                }
            }
        }
    }

    if (body->flags & 1) {
        buffer_read_uns16(buffer, &body->flush);
        if (body->flags & 4)
            buffer_read_packed_uns64(buffer, &body->flush_mask);
        if (connection && body->acks_us) {
            if (uns16_sub(body->flush, connection->next_flush) >= 0) {
                result = -1;
                PARSE_FAILURE(3073, ("segment is acking a segment that hasn't been sent yet segment_body->flush_ack (%u) >= connection->flush_tx (%u)\n", body->flush, connection->next_flush))
            }
        }
    }

    body->guaranteed = 0;
    if (body->flags & 2) {
        body->guaranteed = body->acks_us;
        buffer_read_uns16(buffer, &body->reliable);
        if (body->flags & 8)
            buffer_read_packed_uns64(buffer, &body->reliable_mask);
        if (connection && body->acks_us) {
            if (uns16_sub(body->reliable, connection->f1160) >= 0) {
                result = -1;
                PARSE_FAILURE(3111, ("segment_body->guaranteed_ack (%u) >= connection->guaranteed_tx (%u)\n", body->reliable, connection->f1160))
            }
            if (uns16_sub(body->reliable, connection->f1164) < 0)
                body->guaranteed = 0;
            int acked = uns16_sub(body->reliable, connection->f1164);
            if (acked > 4096) {
                result = -1;
                PARSE_FAILURE(3127, ("messages_acked (%u - %u = %u) > CONNECTION_MAX_OUTSTANDING\n", body->reliable, connection->f1164, acked))
            }
            unsigned long mask;
            if (acked >= 64)
                mask = 0;
            else
                mask = connection->f1168 >> acked;
            if ((body->reliable_mask ^ mask) & mask)
                body->guaranteed = 0;
            if (body->newest && !body->guaranteed) {
                result = -1;
                PARSE_FAILURE(3152, ("segment_body->guaranteed_ack_mask: some of the previously acked packets have become \"un-acked\"\n"))
            }
        }
    }

    if (body->flags & 0x10) {
                int i;
        for (i = 0;; i++) {
            buffer_read_uns8(buffer, &body->acks[i].type);
            if (body->acks[i].type == 248)
                break;
            if (body->acks[i].type > 248) {
                result = -1;
                PARSE_FAILURE(3174, ("segment_body->state_ack[i].channel > STATE_CHANNEL_COUNT\n"))
            }
            if (i > 0 && body->acks[i - 1].type >= body->acks[i].type) {
                result = -1;
                PARSE_FAILURE(3184, ("state acks must come in increasing order\n"))
            }
            if (i == 248) {
                result = -1;
                PARSE_FAILURE(3192, ("this should've been the terminator\n"))
            }
            buffer_read_uns16(buffer, &body->acks[i].seqnum);
        }
        if (connection && body->acks_us) {
            if (!connection->channels) {
                result = -1;
                PARSE_FAILURE(3212, ("there are no state channels on this connection, how could we be getting state acks\n"))
            }
            i = 0;
            unsigned char type = body->acks[i].type;
            unsigned short seqnum = body->acks[i].seqnum;
            while (type != 248) {
                if (uns16_sub(seqnum, connection->channels[type].sent) >= 0) {
                    result = -1;
                    PARSE_FAILURE(3231, ("can't ack more than we've sent, yo: seqnum (%u) >= connection->state_channel[channel].tx (%u)\n", seqnum, connection->channels[type].sent))
                }
                if (body->newest && uns16_sub(seqnum, connection->channels[type].acked) < 0) {
                    result = -1;
                    PARSE_FAILURE(3242, ("can't ack less than we've already acked: seqnum (%u) < connection->state_channel[channel].ack (%u)\n", seqnum, connection->channels[type].acked))
                }
                i++;
                type = body->acks[i].type;
                seqnum = body->acks[i].seqnum;
            }
        }
    }

    if (connection && (drdp_is_hardware_endpoint(header->f18) || drdp_is_hardware_endpoint(header->f20)) && (~connection->flags & 0x20)) {
        result = message_create(&hello, connection->endpoint, connection, header->f18, header->f20, 0, 0, 255, 0xFFFF, endpoint_get_time(connection->endpoint));
        if (result) {
            result = -1;
            goto done;
        }
        vlist_add_tail(&body->messages, hello);
    }

    while (buffer_bytes_remaining(buffer)) {
        message_t *message;
        unsigned char type;
        unsigned short seqnum;
        unsigned short size;

        buffer_read_uns8(buffer, &type);
        buffer_read_size(buffer, &size);
        if (size >= 2047)
            PARSE_FAILURE(3296, ("size (%u) >= SEGMENT_HEADER_SEGMENT_BODY_SIZE (%u)\n", size, 2047))
        if (type == 249 || type == 250 || type == 251) {
            buffer_read_uns16(buffer, &seqnum);
            body->state |= 3;
            if (connection) {
                unsigned short limit = connection->reliable_acked + 4096;
                if (uns16_sub(seqnum, limit) > 0)
                    PARSE_FAILURE(3312, ("seqnum (%u) > (uns16)( connection->guaranteed_rx + CONNECTION_MAX_OUTSTANDING ) (%u)\n", seqnum, limit))
                if (connection_has_reliable(connection, seqnum)) {
                    buffer_skip(buffer, size);
                    continue;
                }
            }
            if (message_list_contains_type_seqnum((message_list_t *)&body->messages, type, seqnum))
                PARSE_FAILURE(3332, ("this message appears twice in the same segment (%u)\n", seqnum))
            if (message_create(&message, connection ? connection->endpoint : 0, connection, header->f18, header->f20, 0, size, type, seqnum, connection ? endpoint_get_time(connection->endpoint) : 0))
                PARSE_FAILURE(3356, ("message_create failed\n"))
            buffer_readm_uns8(buffer, message_get_data(message), size);
            vlist_add_tail(&body->messages, message);
        } else if (type == 252) {
            seqnum = 0;
            if (body->newest) {
                if (message_create(&message, connection ? connection->endpoint : 0, connection, header->f18, header->f20, 0, size, type, 0xFFFF, connection ? endpoint_get_time(connection->endpoint) : 0))
                    PARSE_FAILURE(3390, ("message_create failed\n"))
                buffer_readm_uns8(buffer, message_get_data(message), size);
                vlist_add_tail(&body->messages, message);
            } else {
                buffer_skip(buffer, size);
            }
        } else if (type < 248) {
            message_t *copy;
            unsigned char offset;
            channel_t *channel;
            body->state |= 5;
            if (connection) {
                if (connection_allocate_state_channels(connection))
                    PARSE_FAILURE(3430, ("connection_allocate_state_channels failed\n"))
                channel = &connection->channels[type];
            } else {
                channel = 0;
            }
            buffer_read_uns16(buffer, &seqnum);
            buffer_read_uns8(buffer, &offset);
            if (offset > 32)
                PARSE_FAILURE(3446, ("refnum_offset (%u) > REFNUM_OFFSET_MAX (%u)\n", offset, 32))
            if (!connection || uns16_sub(seqnum, channel->received) <= 0) {
                unsigned char skipped[1300];
                if (!(size <= 1300))
                    _uassert("size <= DRDP_SEND_SIZE_MAX_STATE", "../drdp/connection.cpp", 3462);
                run_length_decode(buffer, skipped, size);
                body->types[body->type_count++] = type;
            } else {
                if (uns16_sub(seqnum, channel->received) > 4096)
                    goto done;
                if (message_create(&message, connection->endpoint, connection, header->f18, header->f20, 0, size, type, seqnum, endpoint_get_time(connection->endpoint)))
                    PARSE_FAILURE(3491, ("message_create failed\n"))
                message_set_refnum_offset(message, offset);
                vlist_add_tail(&body->messages, message);
                run_length_decode(buffer, message_get_data(message), size);
                if (offset) {
                    unsigned short refnum = seqnum - offset;
                    message_t *reference = (message_t *)vlist_lookup(&channel->early, &refnum);
                    if (!reference)
                        PARSE_FAILURE(3511, ("refnum does not exist\n"))
                    unsigned char *to = message_get_data(message);
                    unsigned char *from = message_get_data(reference);
                    int count = MIN(message_get_size(message), message_get_size(reference));
                    for (int i = 0; i < count; i++)
                        to[i] ^= from[i];
                }
                if (message_duplicate(&copy, message))
                    PARSE_FAILURE(3529, ("message_duplicate failed\n"))
                vlist_add_tail(&body->messages, copy);
            }
        } else {
            PARSE_FAILURE(3540, ("invalid message type\n"))
        }
    }
    result = 0;
done:
    return result;
}
