// The RealmGatewayAPI methods that send a request.
// Not matching yet (absent from config/decompiled.txt): login, changePassword,
// changeEmail, consumeKey and createAccount differ in a few instructions; logout,
// touchSession, createAvatar, destroyAvatar, getPublicRooms and cancelGame leave
// one delay slot filled where retail has a nop.

// The new expressions here test the result for null before constructing, so the
// engine declares operator new as not throwing.
void* operator new(__SIZE_TYPE__) throw();

#include "realmgatewayapi.h"
#include "realmservice.h"

namespace RealmService {

int RealmGatewayAPI::consumeKey(const char* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    String s1(a1);
    WString s2(a2);
    WString s3(a3);
    core->encryptString(s1);
    core->encryptString(s2);
    core->encryptString(s3);
    ReqConsumeKey* req = new ReqConsumeKey(f4, s1, s2, s3);
    ResConsumeKey* res = new ResConsumeKey(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqGetRoom* req = new ReqGetRoom(f4, s1, a2);
    ResGetRoom* res = new ResGetRoom(a3);
    return core->submitRequest(req, res);
}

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
    ReqCreateAccount* req = new ReqCreateAccount(f4, s1, s2, s3, s4);
    ResCreateAccount* res = new ResCreateAccount(a5);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::login(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    WString s2(a2);
    core->encryptString(s1);
    core->encryptString(s2);
    ReqLogin* req = new ReqLogin(f4, s1, s2);
    ResLogin* res = new ResLogin(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::logout(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqLogout* req = new ReqLogout(f4, s1);
    ResLogout* res = new ResLogout(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::touchSession(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqTouchSession* req = new ReqTouchSession(f4, s1);
    ResTouchSession* res = new ResTouchSession(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::createAvatar(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreateAvatar* req = new ReqCreateAvatar(f4, s1);
    ResCreateAvatar* res = new ResCreateAvatar(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::destroyAvatar(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqDestroyAvatar* req = new ReqDestroyAvatar(f4, s1);
    ResDestroyAvatar* res = new ResDestroyAvatar(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getPublicRooms(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqGetPublicRooms* req = new ReqGetPublicRooms(f4, s1);
    ResGetPublicRooms* res = new ResGetPublicRooms(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::createPrivateRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreatePrivateRoom* req = new ReqCreatePrivateRoom(f4, s1, a2);
    ResCreatePrivateRoom* res = new ResCreatePrivateRoom(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::enterRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqEnterRoom* req = new ReqEnterRoom(f4, s1, a2);
    ResEnterRoom* res = new ResEnterRoom(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::leaveRoom(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqLeaveRoom* req = new ReqLeaveRoom(f4, s1, a2);
    ResLeaveRoom* res = new ResLeaveRoom(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::sendRoomMessage(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqSendRoomMessage* req = new ReqSendRoomMessage(f4, s1, a2, a3);
    ResSendRoomMessage* res = new ResSendRoomMessage(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::sendInstantMessage(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqSendInstantMessage* req = new ReqSendInstantMessage(f4, s1, a2, a3);
    ResSendInstantMessage* res = new ResSendInstantMessage(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addFriend(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddFriend* req = new ReqAddFriend(f4, s1, a2);
    ResAddFriend* res = new ResAddFriend(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeFriend(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveFriend* req = new ReqRemoveFriend(f4, s1, a2);
    ResRemoveFriend* res = new ResRemoveFriend(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addIgnore(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddIgnore* req = new ReqAddIgnore(f4, s1, a2);
    ResAddIgnore* res = new ResAddIgnore(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeIgnore(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveIgnore* req = new ReqRemoveIgnore(f4, s1, a2);
    ResRemoveIgnore* res = new ResRemoveIgnore(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addRoomModerator(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddRoomModerator* req = new ReqAddRoomModerator(f4, s1, a2, a3);
    ResAddRoomModerator* res = new ResAddRoomModerator(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeRoomModerator(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveRoomModerator* req = new ReqRemoveRoomModerator(f4, s1, a2, a3);
    ResRemoveRoomModerator* res = new ResRemoveRoomModerator(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addBan(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddBan* req = new ReqAddBan(f4, s1, a2, a3);
    ResAddBan* res = new ResAddBan(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeBan(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveBan* req = new ReqRemoveBan(f4, s1, a2, a3);
    ResRemoveBan* res = new ResRemoveBan(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addInvite(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddInvite* req = new ReqAddInvite(f4, s1, a2, a3);
    ResAddInvite* res = new ResAddInvite(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeInvite(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveInvite* req = new ReqRemoveInvite(f4, s1, a2, a3);
    ResRemoveInvite* res = new ResRemoveInvite(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::kickAvatar(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqKickAvatar* req = new ReqKickAvatar(f4, s1, a2, a3);
    ResKickAvatar* res = new ResKickAvatar(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::modifyRoomBanner(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqModifyRoomBanner* req = new ReqModifyRoomBanner(f4, s1, a2, a3);
    ResModifyRoomBanner* res = new ResModifyRoomBanner(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::createPrivateGame(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreatePrivateGame* req = new ReqCreatePrivateGame(f4, s1, a2, a3);
    ResCreatePrivateGame* res = new ResCreatePrivateGame(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::createPublicGame(const unsigned short* a1, short a2, unsigned int a3, unsigned int a4, unsigned int a5, const unsigned short* a6, const MatchGameAttrs& a7, const unsigned short* a8, void* a9)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreatePublicGame* req = new ReqCreatePublicGame(f4, s1, a2, a3, a4, a5, a6, a7, a8);
    ResCreatePublicGame* res = new ResCreatePublicGame(a9);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::matchGame(const unsigned short* a1, short a2, unsigned int a3, unsigned int a4, int a5, const MatchGameAttrs& a6, bool a7, unsigned int a8, unsigned int a9, void* a10)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqMatchGame* req = new ReqMatchGame(f4, s1, a2, a3, a4, a5, a6, a7, a8, a9);
    ResMatchGame* res = new ResMatchGame(a10);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::cancelGame(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCancelGame* req = new ReqCancelGame(f4, s1);
    ResCancelGame* res = new ResCancelGame(a2);
    return core->submitRequest(req, res);
}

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

int RealmGatewayAPI::changePassword(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    WString s2(a2);
    WString s3(a3);
    core->encryptString(s1);
    core->encryptString(s2);
    core->encryptString(s3);
    ReqChangePassword* req = new ReqChangePassword(f4, s1, s2, s3);
    ResChangePassword* res = new ResChangePassword(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::changeEmail(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    WString s2(a2);
    WString s3(a3);
    core->encryptString(s1);
    core->encryptString(s2);
    core->encryptString(s3);
    ReqChangeEmail* req = new ReqChangeEmail(f4, s1, s2, s3);
    ResChangeEmail* res = new ResChangeEmail(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::updateGameData(const unsigned short* a1, const unsigned char* a2, unsigned int a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqUpdateGameData* req = new ReqUpdateGameData(f4, s1, a2, a3);
    ResUpdateGameData* res = new ResUpdateGameData(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getUserInfo(const unsigned short* a1, void* a2)
{
    ReqGetUserInfo* req = new ReqGetUserInfo(f4, a1);
    ResGetUserInfo* res = new ResGetUserInfo(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getUserStats(const unsigned short* a1, void* a2)
{
    ReqGetUserStats* req = new ReqGetUserStats(f4, a1);
    ResGetUserStats* res = new ResGetUserStats(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRealmTime(void* a1)
{
    ResGetRealmTime* res = new ResGetRealmTime(a1);
    ReqGetRealmTime* req = new ReqGetRealmTime(f4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRealmStats(void* a1)
{
    ReqGetRealmStats* req = new ReqGetRealmStats(f4);
    ResGetRealmStats* res = new ResGetRealmStats(a1);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::roundTrip(void* a1)
{
    ResRoundTrip* res = new ResRoundTrip(a1);
    ReqRoundTrip* req = new ReqRoundTrip(f4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRules(const char* a1, const char* a2, void* a3)
{
    ReqGetRules* req = new ReqGetRules(f4, a1, a2);
    ResGetRules* res = new ResGetRules(a3);
    return core->submitRequest(req, res);
}

}
