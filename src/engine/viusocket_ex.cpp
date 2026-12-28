// VIUSocketEx: the messages of a socket go through two lists, and a thread sends them. The structures are partial.

struct sceInetAddress {
    int reserved;
    unsigned char data[12];
};

struct lnode {
    lnode *next, *previous;
};

struct llist {
    int f0, f4, f8;
};

struct VIUSocketMessage : public lnode {
    char data[2048];            // 0x008
    int size;                   // 0x808
    sceInetAddress address;     // 0x80C
    int port;                   // 0x81C
    int flags;                  // 0x820
};

struct VIUSocketEx {
    char client[120];           // 0x00
    void *context;              // 0x78
    int f7C;
    llist outgoing;             // 0x80
    llist incoming;             // 0x8C
    int f98, f9C;
    int sendThread;             // 0xA0
    int receiveThread;          // 0xA4
    int sendError;              // 0xA8
    int receiveError;           // 0xAC
    int sendSemaphore;          // 0xB0
    int receiveSemaphore;       // 0xB4
    int stop;                   // 0xB8
};

struct usocket_t {
    char magic[4];              // 0x00
    int id;                     // 0x04
    int f8;
    VIUSocketEx ex;             // 0x0C
};

extern "C" {
void *memcpy(void *to, const void *from, unsigned int size);
int printf(const char *format, ...);
int WaitSema(int semaphore);
int SignalSema(int semaphore);
int SleepThread(void);
int WakeupThread(int thread);
int sceGsSyncV(int mode);
int sceInetSendTo(void *client, void *context, int id, const char *data, int size, int *flags, sceInetAddress *address, int port, int timeout);
}
lnode *ll_rem_head(llist *list);
void ll_add_tail(llist *list, lnode *node);

extern llist sFreeMessages;

void VIUSocketSendThread(void *argument)
{
    usocket_t *socket = (usocket_t *)argument;
    VIUSocketEx *ex = &socket->ex;
    while (!ex->stop) {
        SleepThread();
        for (;;) {
            int tries = 5;
            WaitSema(ex->sendSemaphore);
            VIUSocketMessage *message = (VIUSocketMessage *)ll_rem_head(&ex->outgoing);
            SignalSema(ex->sendSemaphore);
            if (!message)
                break;
            int result;
            while (tries) {
                result = sceInetSendTo(ex->client, ex->context, socket->id, message->data, message->size, &message->flags, &message->address, message->port, 100);
                if (result == message->size)
                    break;
                tries--;
            }
            WaitSema(ex->sendSemaphore);
            ll_add_tail(&sFreeMessages, message);
            SignalSema(ex->sendSemaphore);
            if (result < 0) {
                ex->sendError = result;
                break;
            }
        }
    }
}

#ifdef NONMATCHING
// 64/64: the result is in another saved register.
int VIUSocketRecv(usocket_t *socket, void *data, int size, int *flags, sceInetAddress *address, int *port)
{
    VIUSocketEx *ex = &socket->ex;
    if (ex->receiveError < 0) {
        printf("RECV ERROR\n");
        return ex->receiveError;
    }
    int result = -500;
    WaitSema(ex->receiveSemaphore);
    VIUSocketMessage *message = (VIUSocketMessage *)ll_rem_head(&ex->incoming);
    if (message) {
        memcpy(data, message->data, message->size);
        *flags = message->flags;
        *address = message->address;
        *port = message->port;
        ll_add_tail(&sFreeMessages, message);
        result = message->size;
    }
    SignalSema(ex->receiveSemaphore);
    return result;
}
#endif

int VIUSocketSend(usocket_t *socket, const void *data, int size, int flags, sceInetAddress *address, int port)
{
    VIUSocketEx *ex = &socket->ex;
    if (size > 1984) {
        printf("SEND DATA > 1984 (%d)!!!\n", size);
        sceGsSyncV(0);
        sceGsSyncV(0);
    }
    if (ex->sendError < 0) {
        printf("SEND ERROR\n");
        return ex->sendError;
    }
    WaitSema(ex->sendSemaphore);
    VIUSocketMessage *message = (VIUSocketMessage *)ll_rem_head(&sFreeMessages);
    if (message) {
        memcpy(message->data, data, size);
        message->size = size;
        message->address = *address;
        message->port = port;
        message->flags = flags;
        ll_add_tail(&ex->outgoing, message);
        WakeupThread(ex->sendThread);
    }
    SignalSema(ex->sendSemaphore);
    return size;
}
