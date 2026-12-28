// TcpManager's list of connections. The classes are partial.

class VITCPSocket2 {
public:
    char pad0[0x4C];
    int fd;                         // 0x4C
};

class TcpConnection {
public:
    void AddRef();
    void Release();

    TcpConnection *next;            // 0x00
    TcpConnection *previous;        // 0x04
    VITCPSocket2 *socket;           // 0x08
    int fC;
    int state;                      // 0x10
    char pad14[0x2C - 0x14];
    int references;                 // 0x2C
    char pad30[0xC0 - 0x30];
    bool removed;                   // 0xC0
};

class TcpManager {
public:
    struct TcpParams {
        TcpParams();
        TcpParams(const TcpParams &other);

        unsigned short port;        // 0x00
        char pad2[0x44 - 2];
        int f44;
        int f48;
        int f4C;
        int f50;
        int f54;
        int f58;
    };

    int getMaxFD();
    TcpConnection *getConnection(int fd);
    void addNewConnection(TcpConnection *connection);
    void removeConnection(TcpConnection *connection);

    TcpParams params;               // 0x00
    char pad5C[0x6C - 0x5C];
    TcpConnection *connections;     // 0x6C
    int count;                      // 0x70
    int socket;                     // 0x74
    int open;                       // 0x78
};

void TcpConnection::AddRef()
{
    references++;
}

TcpManager::TcpParams::TcpParams()
{
    port = 0;
    f44 = 10;
    f4C = f48 = 0x10000;
    f50 = 8192;
    f54 = 16;
    f58 = 1024;
}

TcpManager::TcpParams::TcpParams(const TcpParams &other)
{
    port = other.port;
    f44 = other.f44;
    f48 = other.f48;
    f4C = other.f4C;
    f50 = other.f50;
    f54 = other.f54;
    f58 = other.f58;
}

// One more than the highest socket in use, for select().
int TcpManager::getMaxFD()
{
    int highest = 0;
    if (open)
        highest = socket + 1;
    TcpConnection *next;
    for (TcpConnection *connection = connections; connection; connection = next) {
        next = connection->next;
        if (connection->state != 2) {
            if (highest < connection->socket->fd)
                highest = connection->socket->fd + 1;
        }
    }
    return highest;
}

TcpConnection *TcpManager::getConnection(int fd)
{
    TcpConnection *next;
    for (TcpConnection *connection = connections; connection; connection = next) {
        next = connection->next;
        if (connection->socket->fd == fd)
            return connection;
    }
    return 0;
}

void TcpManager::addNewConnection(TcpConnection *connection)
{
    connection->AddRef();
    connection->next = connections;
    connection->previous = 0;
    if (connections)
        connections->previous = connection;
    connections = connection;
    count++;
}

void TcpManager::removeConnection(TcpConnection *connection)
{
    if (connection->removed)
        return;
    count--;
    connection->removed = true;
    if (connection->previous)
        connection->previous->next = connection->next;
    if (connection->next)
        connection->next->previous = connection->previous;
    if (connections == connection)
        connections = connection->next;
    connection->next = 0;
    connection->previous = 0;
    connection->Release();
}
