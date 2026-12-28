// GenericAPI::GenericConnection: closing, sending, and another connection's turn. The classes are partial.

class TcpConnection {
public:
    void Release();
    void Disconnect(bool now);
    void Send(const char *data, unsigned int size);

    char pad0[0x10];
    int state;                  // 0x10
};

namespace Base {
class ByteStream {
public:
    int f0, f4, f8;
    char **data;                // 0x0C
    unsigned int size;          // 0x10
};
}

namespace GenericAPI {

class GenericConnection {
public:
    void disconnect();
    void Send(Base::ByteStream &stream);

    int f0;
    int connected;              // 0x04
    char pad8[0x10 - 8];
    TcpConnection *connection;  // 0x10
    char pad14[0x24 - 0x14];
    int f24;
};

void GenericConnection::disconnect()
{
    if (connection) {
        connection->Disconnect(true);
        connection = 0;
    }
    f24 = 0;
    connected = 0;
}

void GenericConnection::Send(Base::ByteStream &stream)
{
    if (connection && connection->state == 1)
        connection->Send(*stream.data, stream.size);
}

}
