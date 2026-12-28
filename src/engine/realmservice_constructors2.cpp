// RealmService: the response with a key; and the gateway itself. The classes are partial.
#include "vicontainers.h"
void *operator new(unsigned int size) throw();
#include "basicstring.h"

namespace GenericAPI {

class GenericMessage {
public:
    short type;                 // 0x00
    virtual ~GenericMessage();  // vtable at 0x04
};

class GenericResponse : public GenericMessage {
public:
    GenericResponse(short type, unsigned int version, void *context);
    virtual ~GenericResponse();

    int unknown8[6];
};

class GenericAPICore {
public:
    void process();

    char pad0[100];
    virtual ~GenericAPICore();  // vtable at 0x64
};

}

namespace RealmService {

class ResGetEncryptionKey : public GenericAPI::GenericResponse {
public:
    ResGetEncryptionKey(void *context);
    virtual ~ResGetEncryptionKey();

    String key;                 // 0x20
};

ResGetEncryptionKey::ResGetEncryptionKey(void *context) : GenericAPI::GenericResponse(39, 1, context)
{
}

class RealmGatewayAPI;

class RealmGatewayAPICore : public GenericAPI::GenericAPICore {
public:
    RealmGatewayAPICore(const char *host, short port, RealmGatewayAPI *owner);
    virtual ~RealmGatewayAPICore();

    int unknown[10];
};

class RealmGatewayAPI {
public:
    RealmGatewayAPI(unsigned int newGameCode, const char *host, short port);
    virtual ~RealmGatewayAPI();
    void process();

    RealmGatewayAPICore *core;  // 0x00
    unsigned int gameCode;      // 0x04
};

RealmGatewayAPI::RealmGatewayAPI(unsigned int newGameCode, const char *host, short port)
{
    gameCode = newGameCode;
    core = new RealmGatewayAPICore(host, port, this);
}

RealmGatewayAPI::~RealmGatewayAPI()
{
    if (core)
        delete core;
}

void RealmGatewayAPI::process()
{
    core->process();
}

}
