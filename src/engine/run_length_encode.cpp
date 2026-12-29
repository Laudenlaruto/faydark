// srs/buffer: runs of zeros between the bytes, written.

struct buffer_t;

int buffer_get_position(buffer_t *buffer);
void buffer_append_uns8(buffer_t *buffer, unsigned char value);
void buffer_appendm_uns8(buffer_t *buffer, const unsigned char *data, int count);

#ifdef NONMATCHING
// 69/104. Retail keeps the end in a register of its own in each of the two inner loops (0x01133FBC, 0x01134020). What the two positions are for is gone: nothing uses them.
// Four bits each for the bytes and the zeros before them, or seven and a byte of its own.
void run_length_encode(const unsigned char *in, unsigned int size, buffer_t *out)
{
    buffer_get_position(out);
    const unsigned char *from = in;
    const unsigned char *end = in + size;
    for (;;) {
        unsigned int zeros = 0;
        unsigned int count = 0;
        const unsigned char *bytes = from;
        while (bytes < end && *bytes == 0 && zeros != 255) {
            zeros++;
            bytes = from + zeros;
        }
        const unsigned char *next = bytes;
        while (next < end && *next != 0 && count != 127) {
            count++;
            next = bytes + count;
        }
        if (count >= 8 || zeros >= 16) {
            buffer_append_uns8(out, count | 0x80);
            buffer_append_uns8(out, zeros);
        } else {
            unsigned char both = count << 4 | zeros;
            buffer_append_uns8(out, both);
            if (both == 0)
                break;
        }
        buffer_appendm_uns8(out, bytes, count);
        from = bytes + count;
    }
    buffer_get_position(out);
}
#endif
