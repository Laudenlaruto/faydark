// The RealmGatewayAPI methods that send a request, part 2 of 3, in the order of retail's addresses. In one file the compiler leaves a constant of the
// strings' destructor unfolded in a few of them, which ones changes with the text before.
// Retail tests what new returns before it constructs, as with the compiler's -fcheck-new. Without that flag the test comes from the placement form.
inline void* operator new(__SIZE_TYPE__, void* p) throw() { return p; }

#include "realmgatewayapi.h"
#include "realmservice.h"

namespace RealmService {

int RealmGatewayAPI::createAvatar(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreateAvatar* req = new (operator new(sizeof(ReqCreateAvatar))) ReqCreateAvatar(f4, s1);
    ResCreateAvatar* res = new (operator new(sizeof(ResCreateAvatar))) ResCreateAvatar(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::destroyAvatar(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqDestroyAvatar* req = new (operator new(sizeof(ReqDestroyAvatar))) ReqDestroyAvatar(f4, s1);
    ResDestroyAvatar* res = new (operator new(sizeof(ResDestroyAvatar))) ResDestroyAvatar(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getPublicRooms(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqGetPublicRooms* req = new (operator new(sizeof(ReqGetPublicRooms))) ReqGetPublicRooms(f4, s1);
    ResGetPublicRooms* res = new (operator new(sizeof(ResGetPublicRooms))) ResGetPublicRooms(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqGetRoom* req = new (operator new(sizeof(ReqGetRoom))) ReqGetRoom(f4, s1, a2);
    ResGetRoom* res = new (operator new(sizeof(ResGetRoom))) ResGetRoom(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::createPrivateRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreatePrivateRoom* req = new (operator new(sizeof(ReqCreatePrivateRoom))) ReqCreatePrivateRoom(f4, s1, a2);
    ResCreatePrivateRoom* res = new (operator new(sizeof(ResCreatePrivateRoom))) ResCreatePrivateRoom(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::enterRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqEnterRoom* req = new (operator new(sizeof(ReqEnterRoom))) ReqEnterRoom(f4, s1, a2);
    ResEnterRoom* res = new (operator new(sizeof(ResEnterRoom))) ResEnterRoom(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::leaveRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqLeaveRoom* req = new (operator new(sizeof(ReqLeaveRoom))) ReqLeaveRoom(f4, s1, a2);
    ResLeaveRoom* res = new (operator new(sizeof(ResLeaveRoom))) ResLeaveRoom(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::sendRoomMessage(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqSendRoomMessage* req = new (operator new(sizeof(ReqSendRoomMessage))) ReqSendRoomMessage(f4, s1, a2, a3);
    ResSendRoomMessage* res = new (operator new(sizeof(ResSendRoomMessage))) ResSendRoomMessage(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::sendInstantMessage(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqSendInstantMessage* req = new (operator new(sizeof(ReqSendInstantMessage))) ReqSendInstantMessage(f4, s1, a2, a3);
    ResSendInstantMessage* res = new (operator new(sizeof(ResSendInstantMessage))) ResSendInstantMessage(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addFriend(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddFriend* req = new (operator new(sizeof(ReqAddFriend))) ReqAddFriend(f4, s1, a2);
    ResAddFriend* res = new (operator new(sizeof(ResAddFriend))) ResAddFriend(a3);
    return core->submitRequest(req, res);
}

}
