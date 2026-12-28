// Two more RealmGatewayAPI methods that send a request: they come out as retail's in a file of their own.

// As in realmservice_requests.cpp.
void* operator new(__SIZE_TYPE__) throw();

#include "realmgatewayapi.h"
#include "realmservice.h"

namespace RealmService {

int RealmGatewayAPI::getGame(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqGetGame* req = new ReqGetGame(f4, s1, a2);
    ResGetGame* res = new ResGetGame(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::doClientDiscovery(const unsigned short* a1, int a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqDoClientDiscovery* req = new ReqDoClientDiscovery(f4, s1, a2, a3);
    ResDoClientDiscovery* res = new ResDoClientDiscovery(a4);
    return core->submitRequest(req, res);
}

}
