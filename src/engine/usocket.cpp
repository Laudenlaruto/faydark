// Small members of srs/usocket_t. The classes are partial: only the members these functions touch.

class usocket_t {
public:
    char pad0[0x4];
    int fd;                     // 0x04
    char pad8[0x1];
    unsigned char mode;         // 0x09
    unsigned char flags;        // 0x0A
};

int usocket_read_ready(usocket_t *a0)
{
    return a0->flags & 1;
}

int usocket_mode_listen(usocket_t *a0)
{
    return a0->mode == 1;
}

int usocket_get_fd(usocket_t *a0)
{
    return a0->fd;
}
