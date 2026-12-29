// The header of an IP packet out of a buffer.

struct buffer_t;

struct ip {
    unsigned char length;       // 0x00: of the header in words, and the version above it
    unsigned char service;      // 0x01
    unsigned short size;        // 0x02
    unsigned short id;          // 0x04
    unsigned short offset;      // 0x06
    unsigned char life;         // 0x08
    unsigned char protocol;     // 0x09
    unsigned short sum;         // 0x0A
    unsigned char source[4];    // 0x0C
    unsigned char destination[4];   // 0x10
};

int buffer_get_position(buffer_t *buffer);
void buffer_set_position(buffer_t *buffer, int position);
void buffer_read_uns8(buffer_t *buffer, unsigned char *value);
void buffer_read_uns16(buffer_t *buffer, unsigned short *value);
void buffer_readm_uns8(buffer_t *buffer, unsigned char *values, int count);

void buffer_read_ip_header(buffer_t *buffer, ip *header)
{
    int start = buffer_get_position(buffer);
    buffer_read_uns8(buffer, &header->length);
    buffer_read_uns8(buffer, &header->service);
    buffer_read_uns16(buffer, &header->size);
    buffer_read_uns16(buffer, &header->id);
    buffer_read_uns16(buffer, &header->offset);
    buffer_read_uns8(buffer, &header->life);
    buffer_read_uns8(buffer, &header->protocol);
    buffer_read_uns16(buffer, &header->sum);
    buffer_readm_uns8(buffer, header->source, 4);
    buffer_readm_uns8(buffer, header->destination, 4);
    buffer_set_position(buffer, start + (header->length & 0xF) * 4);
}
