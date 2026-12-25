// The network buffer (srs/buffer_readm): a byte stream with an optional byte swap. The layout is partial: only
// the members these functions touch.
extern "C" void *memcpy(void *, const void *, unsigned int);

struct buffer_t {
    char *data;    // 0x00
    int size;      // 0x04
    int pos;       // 0x08
    int error;     // 0x0C
    int readOnly;  // 0x10
    int swap;      // 0x14
};

void buffer_readm(buffer_t *b, void *out, int size, int n);
void buffer_appendm(buffer_t *b, const void *in, int size, int n);

int buffer_get_position(buffer_t *b)
{
    return b->pos;
}

template <class T> inline void bufferRead(buffer_t *b, T *out)
{
    if (b->pos + (int)sizeof(T) <= b->size && !b->error) {
        if (b->swap) {
            char *to = (char *)out + sizeof(T) - 1;
            for (int i = 0; i < (int)sizeof(T); i++)
                *to-- = b->data[b->pos + i];
        } else {
            memcpy(out, b->data + b->pos, sizeof(T));
        }
        b->pos += sizeof(T);
    } else {
        b->error = 1;
    }
}

template <class T> inline void bufferAppend(buffer_t *b, T value)
{
    if (b->readOnly)
        return;
    if (b->pos + (int)sizeof(T) <= b->size && !b->error) {
        if (b->swap) {
            const char *from = (const char *)&value + sizeof(T) - 1;
            for (int i = 0; i < (int)sizeof(T); i++)
                b->data[b->pos + i] = *from--;
        } else {
            memcpy(b->data + b->pos, &value, sizeof(T));
        }
        b->pos += sizeof(T);
    } else {
        b->error = 1;
    }
}

void buffer_read_int8(buffer_t *b, signed char *out)
{
    bufferRead(b, out);
}

void buffer_readm_int8(buffer_t *b, signed char *out, int n)
{
    buffer_readm(b, out, 1, n);
}

void buffer_append_int8(buffer_t *b, signed char value)
{
    bufferAppend(b, value);
}

void buffer_appendm_int8(buffer_t *b, const signed char *in, int n)
{
    buffer_appendm(b, in, 1, n);
}

void buffer_read_uns8(buffer_t *b, unsigned char *out)
{
    bufferRead(b, out);
}

void buffer_readm_uns8(buffer_t *b, unsigned char *out, int n)
{
    buffer_readm(b, out, 1, n);
}

void buffer_append_uns8(buffer_t *b, unsigned char value)
{
    bufferAppend(b, value);
}

void buffer_appendm_uns8(buffer_t *b, const unsigned char *in, int n)
{
    buffer_appendm(b, in, 1, n);
}

void buffer_read_int16(buffer_t *b, short *out)
{
    bufferRead(b, out);
}

void buffer_readm_int16(buffer_t *b, short *out, int n)
{
    buffer_readm(b, out, 2, n);
}

void buffer_append_int16(buffer_t *b, short value)
{
    bufferAppend(b, value);
}

void buffer_appendm_int16(buffer_t *b, const short *in, int n)
{
    buffer_appendm(b, in, 2, n);
}

void buffer_read_uns16(buffer_t *b, unsigned short *out)
{
    bufferRead(b, out);
}

void buffer_readm_uns16(buffer_t *b, unsigned short *out, int n)
{
    buffer_readm(b, out, 2, n);
}

void buffer_append_uns16(buffer_t *b, unsigned short value)
{
    bufferAppend(b, value);
}

void buffer_appendm_uns16(buffer_t *b, const unsigned short *in, int n)
{
    buffer_appendm(b, in, 2, n);
}

void buffer_read_int32(buffer_t *b, int *out)
{
    bufferRead(b, out);
}

void buffer_readm_int32(buffer_t *b, int *out, int n)
{
    buffer_readm(b, out, 4, n);
}

void buffer_append_int32(buffer_t *b, int value)
{
    bufferAppend(b, value);
}

void buffer_appendm_int32(buffer_t *b, const int *in, int n)
{
    buffer_appendm(b, in, 4, n);
}

void buffer_read_uns32(buffer_t *b, unsigned int *out)
{
    bufferRead(b, out);
}

void buffer_readm_uns32(buffer_t *b, unsigned int *out, int n)
{
    buffer_readm(b, out, 4, n);
}

void buffer_append_uns32(buffer_t *b, unsigned int value)
{
    bufferAppend(b, value);
}

void buffer_appendm_uns32(buffer_t *b, const unsigned int *in, int n)
{
    buffer_appendm(b, in, 4, n);
}

void buffer_read_int64(buffer_t *b, long *out)
{
    bufferRead(b, out);
}

void buffer_readm_int64(buffer_t *b, long *out, int n)
{
    buffer_readm(b, out, 8, n);
}

void buffer_append_int64(buffer_t *b, long value)
{
    bufferAppend(b, value);
}

void buffer_appendm_int64(buffer_t *b, const long *in, int n)
{
    buffer_appendm(b, in, 8, n);
}

void buffer_read_uns64(buffer_t *b, unsigned long *out)
{
    bufferRead(b, out);
}

void buffer_readm_uns64(buffer_t *b, unsigned long *out, int n)
{
    buffer_readm(b, out, 8, n);
}

void buffer_append_uns64(buffer_t *b, unsigned long value)
{
    bufferAppend(b, value);
}

void buffer_appendm_uns64(buffer_t *b, const unsigned long *in, int n)
{
    buffer_appendm(b, in, 8, n);
}

void buffer_read_float(buffer_t *b, float *out)
{
    bufferRead(b, out);
}

void buffer_readm_float(buffer_t *b, float *out, int n)
{
    buffer_readm(b, out, 4, n);
}

void buffer_append_float(buffer_t *b, float value)
{
    bufferAppend(b, value);
}

void buffer_appendm_float(buffer_t *b, const float *in, int n)
{
    buffer_appendm(b, in, 4, n);
}

void buffer_read_double(buffer_t *b, double *out)
{
    bufferRead(b, out);
}

void buffer_readm_double(buffer_t *b, double *out, int n)
{
    buffer_readm(b, out, 8, n);
}

void buffer_append_double(buffer_t *b, double value)
{
    bufferAppend(b, value);
}

void buffer_appendm_double(buffer_t *b, const double *in, int n)
{
    buffer_appendm(b, in, 8, n);
}
