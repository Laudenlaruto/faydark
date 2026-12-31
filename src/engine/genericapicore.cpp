// GenericAPI::GenericAPICore and GenericConnection: which connection is next, and where it connects to.
#include "service/genericapi_core.h"

extern "C" int strcmp(const char *a, const char *b);

namespace GenericAPI {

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
    core->OnDisconnect(host.c_str(), port);
    if (connection) {
        connection->Release();
        connection = 0;
    }
    state = Disconnected;
    connected = false;
}

void GenericConnection::changeHostPort(const char *newHost, short newPort)
{
    if (newHost && strcmp(newHost, "")) {
        nextHost.assign(newHost);
        nextPort = newPort;
    }
}

}
