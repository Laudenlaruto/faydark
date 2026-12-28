// srs/usocket: the small functions of the engine's sockets. The structure is partial.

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
};

struct llist {
    int f0, f4, f8;
};
struct lnode {
    char pad[2084];
};

extern "C" {
void *malloc(unsigned int size);
void free(void *p);
int memcmp(const void *a, const void *b, unsigned int size);
int sceInetClose(void *net, void *buffer, int id, int flags);
}
void ll_init(llist *list);
void ll_add_tail(llist *list, lnode *node);
void ipaddress_read(ipaddress_t *address, const void *data);
void VIFreeUSocketEx(usocket_t *socket);
int usocket_sendto_addr(usocket_t *socket, const ipaddress_t *address, const void *data, int size, int a, int b, int c);

extern char cd_0118E740[];
extern void *net_buf;
extern lnode *sMessagePool;
extern llist sFreeMessages;
extern llist sUsedMessages;

int usocket_is_valid(usocket_t *socket)
{
    return memcmp(socket->magic.text, "SOCKET", 4) == 0;
}

void usocket_destroy(usocket_t *socket)
{
    socket->magic = *(const usocket_magic *)"NULL";
    VIFreeUSocketEx(socket);
    if (socket->id != -1) {
        sceInetClose(cd_0118E740, net_buf, socket->id, -1);
        socket->id = -1;
    }
    free(socket);
}

// The address stands in front of the data.
int usocket_sendto(usocket_t *socket, const void *data, int size, int a, int b, int c)
{
    ipaddress_t address;
    ipaddress_read(&address, data);
    return usocket_sendto_addr(socket, &address, (const char *)data + 6, size - 6, a, b, c);
}

void VIInitUSocketExApi()
{
    sMessagePool = (lnode *)malloc(16 * sizeof(lnode));
    ll_init(&sFreeMessages);
    ll_init(&sUsedMessages);
    for (int i = 0; i < 16; i++)
        ll_add_tail(&sFreeMessages, &sMessagePool[i]);
}
