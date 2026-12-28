// GenericAPI::GenericAPICore and GenericConnection: which connection is next, and where it connects to.
#define BASICSTRING_C_STR
#include "basicstring.h"

class TcpConnection {
public:
    void Release();
    int unknown;
};

extern "C" int strcmp(const char *a, const char *b);

// The library's vector as far as it is used here.
template <class T> class vector {
public:
    unsigned int size() const { return finish - start; }
    T &operator[](unsigned int n) { return *(start + n); }

private:
    T *start, *finish, *end_of_storage;
};

namespace GenericAPI {

class GenericConnection;

class GenericAPICore {
public:
    GenericConnection *getNextActiveConnection();
    void changeHostPort(unsigned int index, const char *host, short port);

    vector<GenericConnection *> connections;        // 0x00
    char padC[0x60 - 0x0C];
    unsigned int current;                           // 0x60
    virtual void onConnect(const char *host, short port);
    virtual void onConnectFailed(const char *host, short port);
    virtual void onDisconnect(const char *host, short port);
    virtual void onTerminated(const char *host, short port);
};

class GenericConnection {
public:
    void OnTerminated(TcpConnection *connection);
    void changeHostPort(const char *host, short port);

    int f0;
    int connected;              // 0x04
    GenericAPICore *core;       // 0x08
    int fC;
    TcpConnection *connection;  // 0x10
    String host;                // 0x14
    String nextHost;            // 0x18
    short port;                 // 0x1C
    short nextPort;             // 0x1E
    int f20;
    int f24;                    // 0x24
};

// Around the list once, starting after the one that was last.
GenericConnection *GenericAPICore::getNextActiveConnection()
{
    GenericConnection *result = 0;
    unsigned int first = current;
    unsigned int last = connections.size() - 1;
    do {
        if (connections[current]->connected) {
            result = connections[current];
            if (current == last)
                current = 0;
            else
                current++;
        } else if (++current > last) {
            current = 0;
        }
    } while (!result && current != first);
    return result;
}

void GenericAPICore::changeHostPort(unsigned int index, const char *host, short port)
{
    if (index <= connections.size() - 1)
        connections[index]->changeHostPort(host, port);
}

void GenericConnection::OnTerminated(TcpConnection *)
{
    core->onTerminated(host.c_str(), port);
    if (connection) {
        connection->Release();
        connection = 0;
    }
    f24 = 0;
    connected = 0;
}

void GenericConnection::changeHostPort(const char *newHost, short newPort)
{
    if (newHost && strcmp(newHost, "")) {
        nextHost.assign(newHost);
        nextPort = newPort;
    }
}

}
