// The RealmGatewayAPI methods that send a request, part 1 of 3, in the order of retail's addresses. In one file the compiler leaves a constant of the
// strings' destructor unfolded in a few of them, which ones changes with the text before.
// Retail tests what new returns before it constructs, as with the compiler's -fcheck-new. Without that flag the test comes from the placement form.
inline void* operator new(__SIZE_TYPE__, void* p) throw() { return p; }

#include "realmgatewayapi.h"
#include "realmservice.h"

namespace RealmService {

int RealmGatewayAPI::createAccount(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, const unsigned short* a4, void* a5)
{
    WString s1(a1);
    WString s2(a2);
    WString s3(a3);
    WString s4(a4);
    core->encryptString(s1);
    core->encryptString(s2);
    core->encryptString(s3);
    core->encryptString(s4);
    ReqCreateAccount* req = new (operator new(sizeof(ReqCreateAccount))) ReqCreateAccount(f4, s1, s2, s3, s4);
    ResCreateAccount* res = new (operator new(sizeof(ResCreateAccount))) ResCreateAccount(a5);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::consumeKey(const char* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    String s1(a1);
    WString s2(a2);
    WString s3(a3);
    core->encryptString(s1);
    core->encryptString(s2);
    core->encryptString(s3);
    ReqConsumeKey* req = new (operator new(sizeof(ReqConsumeKey))) ReqConsumeKey(f4, s1, s2, s3);
    ResConsumeKey* res = new (operator new(sizeof(ResConsumeKey))) ResConsumeKey(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::login(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    WString s2(a2);
    core->encryptString(s1);
    core->encryptString(s2);
    ReqLogin* req = new (operator new(sizeof(ReqLogin))) ReqLogin(f4, s1, s2);
    ResLogin* res = new (operator new(sizeof(ResLogin))) ResLogin(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::logout(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqLogout* req = new (operator new(sizeof(ReqLogout))) ReqLogout(f4, s1);
    ResLogout* res = new (operator new(sizeof(ResLogout))) ResLogout(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::touchSession(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqTouchSession* req = new (operator new(sizeof(ReqTouchSession))) ReqTouchSession(f4, s1);
    ResTouchSession* res = new (operator new(sizeof(ResTouchSession))) ResTouchSession(a2);
    return core->submitRequest(req, res);
}

}
