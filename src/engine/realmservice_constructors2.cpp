// RealmService: the answer with the key; and the gateway itself.
#include "service/realmgateway_core.h"

namespace RealmService {

ResGetEncryptionKey::ResGetEncryptionKey(void* context) : GenericAPI::GenericResponse(39, 1, context)
{
}

RealmGatewayAPI::RealmGatewayAPI(unsigned int newSession, const char* host, short port)
{
    session = newSession;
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
