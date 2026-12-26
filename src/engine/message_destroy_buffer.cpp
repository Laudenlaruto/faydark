// Small accessors of srs/message_destroy_buffer. The classes are partial: only the members these functions touch.

class buffer_t;
class connection_t;
class message_t;
void message_destroy_buffer(message_t *, buffer_t *);
int connection_get_endpoint(connection_t *);

class message_t {
public:

    char pad0[0x14 - 0x0];
    int f14;
    connection_t *f18;
    char pad1C[0x20 - 0x1C];
    long long f20;
    long long f28;
    int f30;
    unsigned short f34;
    unsigned char f36;
    unsigned char f37;
    unsigned short f38;
    char pad3A[0x3C - 0x3A];
    int f3C;
    int f40;
    char pad44[0x48 - 0x44];
    char f48;
};

unsigned char message_get_type(message_t const * a0)
{
    return a0->f36;
}

char *message_get_data(message_t * a0)
{
    return &a0->f48;
}

int message_get_size(message_t const * a0)
{
    return a0->f30;
}

unsigned short message_get_seqnum(message_t const * a0)
{
    return a0->f34;
}

void message_set_seqnum(message_t * a0, unsigned short a1)
{
    a0->f34 = a1;
}

int message_get_time(message_t const * a0)
{
    return a0->f40;
}

int message_get_created(message_t const * a0)
{
    return a0->f3C;
}

unsigned char message_get_refnum_offset(message_t const * a0)
{
    return a0->f37;
}

void message_set_refnum_offset(message_t * a0, unsigned char a1)
{
    a0->f37 = a1;
}

unsigned short message_get_flush(message_t const * a0)
{
    return a0->f38;
}

void message_set_flush(message_t * a0, unsigned short a1)
{
    a0->f38 = a1;
}

int message_get_endpoint(message_t * a0)
{
    return a0->f14;
}

connection_t *message_get_connection(message_t * a0)
{
    return a0->f18;
}

long long message_get_src(message_t const * a0)
{
    return a0->f20;
}

long long message_get_dst(message_t const * a0)
{
    return a0->f28;
}

void message_set_time(message_t *a0, unsigned int a1)
{
    a0->f40 = a1;
}

void message_destroy(message_t *a0)
{
    message_destroy_buffer(a0, 0);
}

void message_set_connection(message_t *a0, connection_t *a1)
{
    a0->f18 = a1;
    if (a1)
        a0->f14 = connection_get_endpoint(a1);
}

int message_get_vlink_offset(int a0)
{
    return a0 * 8 + 4;
}
