// srs/TcpConnection: closing a connection and what the socket's errors mean. The classes are partial.

class TcpConnection;

class VITCPSocket2 {
public:
    ~VITCPSocket2();
    int Close();
    int CheckPendingConnection();

    char pad0[0x4C];
    int fd;                     // 0x4C
};

struct data_block {
    char pad0[0x10];
    data_block *next;           // 0x10
};

class BlockAllocator {
public:
    void returnBlock(data_block *block);
};

class Clock {
public:
    bool isDone(unsigned int time);

    int f0[4];
};

class TcpManagerHandler {
public:
    virtual void OnConnect(TcpConnection *connection);
};

class TcpConnectionHandler {
public:
    virtual void OnReceive(TcpConnection *connection, const char *data, int size);
    virtual void OnClose(TcpConnection *connection);
};

class TcpManager {
public:
    void removeConnection(TcpConnection *connection);

    TcpManagerHandler *handler; // 0x00
};

class TcpConnection {
public:
    ~TcpConnection();
    void AddRef();
    void Release();
    void Disconnect(bool tell);
    int finishConnect();
    int translateRecvSocketEror();

    TcpConnection *next;        // 0x00
    TcpConnection *previous;    // 0x04
    VITCPSocket2 *socket;       // 0x08
    TcpManager *manager;        // 0x0C
    int state;                  // 0x10: 0 connecting, 1 connected, 2 closed
    TcpConnectionHandler *handler;  // 0x14
    char pad18[0x2C - 0x18];
    int references;             // 0x2C
    BlockAllocator *allocator;  // 0x30
    data_block *block;          // 0x34
    char pad38[0xA8 - 0x38];
    char *buffer;               // 0xA8
    unsigned int connectTime;   // 0xAC: 0 for no limit
    Clock clock;                // 0xB0
    int removed;                // 0xC0
};

extern "C" int *__errno(void);

int TcpConnection::finishConnect()
{
    AddRef();
    int result = 0;
    switch (state) {
    case 2:
        Disconnect(false);
        result = -1;
        break;
    case 0: {
        int pending = socket->CheckPendingConnection();
        if (pending == 2) {
            Disconnect(false);
            result = -1;
        } else if (pending != 1) {
            state = 1;
            result = 1;
        }
        break;
    }
    case 1:
        Disconnect(true);
        result = -1;
        break;
    }
    if (result == 0 && connectTime && clock.isDone(connectTime)) {
        Disconnect(false);
        result = -1;
    } else if (result == 1 && manager->handler) {
        manager->handler->OnConnect(this);
    }
    Release();
    return result;
}

TcpConnection::~TcpConnection()
{
    if (buffer)
        delete[] buffer;
    if (socket) {
        socket->Close();
        delete socket;
    }
    while (block) {
        data_block *old = block;
        block = old->next;
        allocator->returnBlock(old);
    }
}

void TcpConnection::Disconnect(bool tell)
{
    AddRef();
    state = 2;
    if (!removed) {
        manager->removeConnection(this);
        removed = 1;
    }
    if (socket) {
        socket->Close();
        delete socket;
        socket = 0;
    }
    if (tell && handler)
        handler->OnClose(this);
    Release();
}

#ifdef NONMATCHING
// 36/65: retail has Disconnect expanded here together with its AddRef, which Disconnect itself calls.
// 1: the connection is closed; 0: only nothing to read.
int TcpConnection::translateRecvSocketEror()
{
    switch (*__errno()) {
    case 4:                     // interrupted
    case 11:                    // nothing there
    case 105:                   // no buffers
    case 116:                   // timed out
        return 0;
    case 104:                   // reset
    case 128:                   // not connected
    default:
        Disconnect(true);
        return 1;
    }
}
#endif

#ifdef NONMATCHING
// 56/72: as above.
void TcpConnection::Release()
{
    if (--references == 0) {
        if (state != 2)
            Disconnect(false);
        delete this;
    }
}
#endif

void TcpConnection::AddRef()
{
    references++;
}
