// Small accessors of srs/TcpManager. The classes are partial: only the members these functions touch.
class TcpManagerHandler;

class TcpManager {
public:
    int BindAsServer();
    int acceptClient();
    void AddRef();
    void SetHandler(TcpManagerHandler * a0);

    TcpManagerHandler *f0;
    char pad4[0x68 - 0x4];
    int refCount;               // 0x68
};

int TcpManager::BindAsServer()
{
    return 0;
}

int TcpManager::acceptClient()
{
    return 0;
}

void TcpManager::SetHandler(TcpManagerHandler * a0)
{
    f0 = a0;
}

void TcpManager::AddRef()
{
    refCount++;
}
