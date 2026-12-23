// Small accessors of srs/GenericAPI_GenericConnection_2. The classes are partial: only the members these functions touch.

class GenericAPI {
public:

    class GenericConnection {
    public:
        int isConnected();

        char pad0[0x4 - 0x0];
        int f4;
    };
};

int GenericAPI::GenericConnection::isConnected()
{
    return f4;
}
