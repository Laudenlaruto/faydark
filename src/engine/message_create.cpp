// srs/message: making and saving a message, and finding one in a list. The structure is partial.

struct message_list_t;
struct vlist_t;
struct endpoint_t;
struct connection_t;
struct buffer_t;

struct message_magic {
    char text[4];
};

struct message_t {
    message_magic magic;        // 0x00
    char pad4[20 - 4];
    endpoint_t *endpoint;       // 0x14
    connection_t *connection;   // 0x18
    unsigned long src;          // 0x20
    unsigned long dst;          // 0x28
    int size;                   // 0x30
    unsigned short seqnum;      // 0x34
    unsigned char type;         // 0x36
    unsigned char f37;
    unsigned short f38;
    unsigned int time;          // 0x3C
    unsigned int first_time;    // 0x40
    int f44;
};                              // the data follows

extern "C" {
void *malloc(unsigned int size);
void free(void *p);
void *memcpy(void *to, const void *from, unsigned int size);
}
void *vlist_peek_head(vlist_t *list);
void *vlist_get_next(vlist_t *list, void *item);
unsigned int endpoint_get_time(endpoint_t *endpoint);
int message_get_type(const message_t *message);
unsigned short message_get_seqnum(const message_t *message);
void *message_get_data(message_t *message);
void buffer_append_uns8(buffer_t *buffer, unsigned char value);
void buffer_append_uns16(buffer_t *buffer, unsigned short value);
void buffer_append_uns32(buffer_t *buffer, unsigned int value);
void buffer_append_offset_uns32(buffer_t *buffer, unsigned int value, unsigned int offset);
void buffer_append_packed_uns64(buffer_t *buffer, unsigned long value);
void buffer_appendm_uns8(buffer_t *buffer, const unsigned char *values, int count);
void buffer_read_uns8(buffer_t *buffer, unsigned char *value);
void buffer_read_uns16(buffer_t *buffer, unsigned short *value);
void buffer_read_uns32(buffer_t *buffer, unsigned int *value);
void buffer_read_offset_uns32(buffer_t *buffer, unsigned int *value, unsigned int offset);
void buffer_read_packed_uns64(buffer_t *buffer, unsigned long *value);
void buffer_readm_uns8(buffer_t *buffer, unsigned char *values, int count);

int message_list_contains_type_seqnum(message_list_t *messages, unsigned char type, unsigned short seqnum)
{
    message_t *message = (message_t *)vlist_peek_head((vlist_t *)messages);
    while (message) {
        if (message_get_type(message) == type && message_get_seqnum(message) == seqnum)
            return 1;
        message = (message_t *)vlist_get_next((vlist_t *)messages, message);
    }
    return 0;
}

// Into the buffer first, if there is one.
void message_destroy_buffer(message_t *message, buffer_t *buffer)
{
    if (buffer) {
        unsigned int now = endpoint_get_time(message->endpoint);
        buffer_appendm_uns8(buffer, (const unsigned char *)&message->magic, 4);
        buffer_append_packed_uns64(buffer, message->src);
        buffer_append_packed_uns64(buffer, message->dst);
        buffer_append_uns32(buffer, message->size);
        buffer_append_uns16(buffer, message->seqnum);
        buffer_append_uns8(buffer, message->type);
        buffer_append_uns8(buffer, message->f37);
        buffer_append_uns16(buffer, message->f38);
        buffer_append_offset_uns32(buffer, message->time, now);
        buffer_append_offset_uns32(buffer, message->first_time, now);
        buffer_appendm_uns8(buffer, (const unsigned char *)(message + 1), message->size);
    }
    message->magic = *(const message_magic *)"NULL";
    free(message);
}

// What message_destroy_buffer has written.
int message_create_buffer(message_t **message, endpoint_t *endpoint, connection_t *connection, buffer_t *buffer)
{
    message_t header;
    *message = 0;
    unsigned int now = endpoint_get_time(endpoint);
    buffer_readm_uns8(buffer, (unsigned char *)&header.magic, 4);
    buffer_read_packed_uns64(buffer, &header.src);
    buffer_read_packed_uns64(buffer, &header.dst);
    buffer_read_uns32(buffer, (unsigned int *)&header.size);
    buffer_read_uns16(buffer, &header.seqnum);
    buffer_read_uns8(buffer, &header.type);
    buffer_read_uns8(buffer, &header.f37);
    buffer_read_uns16(buffer, &header.f38);
    buffer_read_offset_uns32(buffer, &header.time, now);
    buffer_read_offset_uns32(buffer, &header.first_time, now);
    message_t *created = (message_t *)malloc(header.size + sizeof(message_t));
    if (!created)
        return -2;
    *created = header;
    created->endpoint = endpoint;
    created->connection = connection;
    buffer_readm_uns8(buffer, (unsigned char *)(created + 1), header.size);
    *message = created;
    return 0;
}

int message_create(message_t **message, endpoint_t *endpoint, connection_t *connection, unsigned long src, unsigned long dst, const void *data, unsigned int size,
                   unsigned char type, unsigned short seqnum, unsigned int time)
{
    *message = 0;
    message_t *created = (message_t *)malloc(size + sizeof(message_t));
    if (!created)
        return -2;
    created->magic = *(const message_magic *)"MESSAGE";
    created->endpoint = endpoint;
    created->connection = connection;
    created->src = src;
    created->dst = dst;
    created->type = type;
    created->seqnum = seqnum;
    created->size = size;
    created->time = time;
    created->first_time = time;
    if (data)
        memcpy(message_get_data(created), data, size);
    *message = created;
    return 0;
}
