// srs/usocket: making a socket and receiving. The structures are partial.

struct ipaddress_t {
    unsigned char ip[4];
    unsigned short port;
};

struct usocket_magic {
    char text[4];
};

struct usocket_t {
    usocket_magic magic;        // 0x00
    int id;                     // 0x04
    unsigned char type;         // 0x08
    unsigned char f9;
    unsigned char flags;        // 0x0A
    char padB[200 - 11];
};

enum { USOCKET_TYPE_ICMP, USOCKET_TYPE_UDP, USOCKET_TYPE_TCP_CONNECT, USOCKET_TYPE_TCP_LISTEN };

extern "C" {
void *malloc(unsigned int size);
int memcmp(const void *a, const void *b, unsigned int size);
void *memcpy(void *to, const void *from, unsigned int size);
int sceLibnetHtons(int port);
int sceInetRecv(void *net, void *buffer, int id, void *data, int size, int *flags, int timeout);
void _uassert(const char *expression, const char *file, int line);
}
void usocket_destroy(usocket_t *socket);
int VIInitUSocketEx(usocket_t *socket);
int uerror_remap_os_error_code(int error);
void ipaddress_write(const ipaddress_t *address, void *data);
int usocket_recvfrom_addr_internal(usocket_t *socket, ipaddress_t *address, void *data, int size, int *received);

extern char cd_0118E740[];
extern void *net_buf;
extern ipaddress_t forward;

#ifdef NONMATCHING
// 48/49: retail does not lead the jump after malloc past the last test.
int usocket_create_internal(usocket_t **out, int type, int id)
{
    int result = -1;
    usocket_t *socket = 0;
    if ((unsigned int)type < 4) {
        result = -2;
        socket = (usocket_t *)malloc(sizeof(usocket_t));
        if (socket) {
            socket->magic = *(const usocket_magic *)"SOCKET";
            socket->type = type;
            socket->id = id;
            socket->f9 = 0;
            socket->flags = 0;
            result = VIInitUSocketEx(socket);
            if (result == 0) {
                *out = socket;
                socket = 0;
            }
        }
    }
    if (socket)
        usocket_destroy(socket);
    return result;
}
#endif

// What comes from the forwarder has the real sender behind the data.
int usocket_recvfrom_addr(usocket_t *socket, ipaddress_t *address, void *data, int size, int *received)
{
    int result = usocket_recvfrom_addr_internal(socket, address, data, size, received);
    if (result == 0 && *received >= 8 && memcmp(address->ip, forward.ip, 4) == 0 && address->port == forward.port) {
        unsigned short port;
        *received -= 4;
        memcpy(&port, (char *)data + *received, 2);
        address->port = sceLibnetHtons(port);
        *received -= 4;
        memcpy(address->ip, (char *)data + *received, 4);
    }
    return result;
}

// The address stands in front of the data.
int usocket_recvfrom(usocket_t *socket, void *data, int size, int *received)
{
    ipaddress_t address;
    if (!(socket->type == USOCKET_TYPE_ICMP || socket->type == USOCKET_TYPE_UDP))
        _uassert("usocket->type == USOCKET_TYPE_ICMP || usocket->type == USOCKET_TYPE_UDP", "../drdp/usocket.cpp", 945);
    int result = usocket_recvfrom_addr(socket, &address, (char *)data + 6, size - 6, received);
    if (result == 0) {
        *received += 6;
        ipaddress_write(&address, data);
    }
    return result;
}

int usocket_recv(usocket_t *socket, void *data, int size, int *received)
{
    int flags;
    if (!(socket->type == USOCKET_TYPE_TCP_CONNECT || socket->type == USOCKET_TYPE_TCP_LISTEN))
        _uassert("usocket->type == USOCKET_TYPE_TCP_CONNECT || usocket->type == USOCKET_TYPE_TCP_LISTEN", "../drdp/usocket.cpp", 1208);
    flags = 0;
    int result = sceInetRecv(cd_0118E740, net_buf, socket->id, data, size < 1985 ? size : 1984, &flags, 0);
    if (result < 0) {
        result = uerror_remap_os_error_code(result);
    } else {
        *received = result;
        result = 0;
    }
    if (result != 0)
        socket->flags &= ~1;
    return result;
}
