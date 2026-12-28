// srs/buffer: runs of zeros between the bytes, written.

struct buffer_t;

int buffer_get_position(buffer_t *buffer);
void buffer_append_uns8(buffer_t *buffer, unsigned char value);
void buffer_appendm_uns8(buffer_t *buffer, const unsigned char *data, int count);

#ifdef NONMATCHING
// 35/100. Retail drops the result of the first buffer_get_position() (0x1133f94), and tests the end of the data once more after the zeros (0x1134000).
// Four bits each for the bytes and the zeros before them, or seven and a byte of its own.
int run_length_encode(const unsigned char *in, unsigned int size, buffer_t *out)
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
        while (bytes + count < in + size && bytes[count] != 0 && count != 127)
            count++;
        if (count < 8 && zeros < 16) {
            unsigned char both = count << 4 | zeros;
            buffer_append_uns8(out, both);
            if (both == 0)
                break;
        } else {
            buffer_append_uns8(out, count | 0x80);
            buffer_append_uns8(out, zeros);
        }
        buffer_appendm_uns8(out, bytes, count);
        from = bytes + count;
    }
    return buffer_get_position(out);
}
#endif
