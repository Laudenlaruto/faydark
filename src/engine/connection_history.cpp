// srs/connection: saving and restoring when messages were sent, and the lists of messages.

struct buffer_t;
struct message_t;
struct message_seqnum_t;
struct message_list_t;
struct vlist_t;
class endpoint_t;
class connection_t;

void buffer_append_uns32(buffer_t *buffer, unsigned int value);
void buffer_append_packed_uns64(buffer_t *buffer, unsigned long value);
void buffer_read_uns32(buffer_t *buffer, unsigned int *value);
void buffer_read_packed_uns64(buffer_t *buffer, unsigned long *value);
int message_create_buffer(message_t **message, endpoint_t *endpoint, connection_t *connection, buffer_t *buffer);
void vlist_add_tail(vlist_t *list, void *item);

// Runs of zeros become their length.
void compress_flush_time_history(buffer_t *buffer, unsigned int *times)
{
    int i = 0;
    while (i < 1024) {
        unsigned long zeros = 0;
        while (*times == 0 && i < 1024) {
            times++;
            i++;
            zeros++;
        }
        buffer_append_packed_uns64(buffer, zeros);
        if (i == 1024)
            break;
        buffer_append_uns32(buffer, *times);
        times++;
        i++;
    }
    buffer_append_uns32(buffer, 0xBAADF00D);
}

#ifdef NONMATCHING
// 50/58: another order at the start and before the last call.
void decompress_flush_time_history(buffer_t *buffer, unsigned int *times)
{
    unsigned int end;
    unsigned int *to = times;
    int i = 0;
    while (i < 1024) {
        unsigned long zeros = 0;
        buffer_read_packed_uns64(buffer, &zeros);
        while (zeros--) {
            times[i] = 0;
            to++;
            i++;
        }
        if (i == 1024)
            break;
        buffer_read_uns32(buffer, to);
        to++;
        i++;
    }
    buffer_read_uns32(buffer, &end);
}
#endif

int message_seqnum_load(message_seqnum_t *messages, endpoint_t *endpoint, buffer_t *buffer)
{
    unsigned long count;
    buffer_read_packed_uns64(buffer, &count);
    for (int i = 0; i < count; i++) {
        message_t *message;
        int result = message_create_buffer(&message, endpoint, 0, buffer);
        if (result)
            return result;
        vlist_add_tail((vlist_t *)messages, message);
    }
    return 0;
}

int message_list_load(message_list_t *messages, endpoint_t *endpoint, buffer_t *buffer)
{
    unsigned long count;
    buffer_read_packed_uns64(buffer, &count);
    for (int i = 0; i < count; i++) {
        message_t *message;
        int result = message_create_buffer(&message, endpoint, 0, buffer);
        if (result)
            return result;
        vlist_add_tail((vlist_t *)messages, message);
    }
    return 0;
}
