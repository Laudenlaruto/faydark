// The RealmGatewayAPI methods that send a request, part 3 of 3, in the order of retail's addresses. In one file the compiler leaves a constant of the
// strings' destructor unfolded in a few of them, which ones changes with the text before.
// Retail tests what new returns before it constructs, as with the compiler's -fcheck-new. Without that flag the test comes from the placement form.
inline void* operator new(__SIZE_TYPE__, void* p) throw() { return p; }

#include "realmgatewayapi.h"
#include "realmservice.h"

namespace RealmService {

int RealmGatewayAPI::removeFriend(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveFriend* req = new (operator new(sizeof(ReqRemoveFriend))) ReqRemoveFriend(f4, s1, a2);
    ResRemoveFriend* res = new (operator new(sizeof(ResRemoveFriend))) ResRemoveFriend(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addIgnore(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddIgnore* req = new (operator new(sizeof(ReqAddIgnore))) ReqAddIgnore(f4, s1, a2);
    ResAddIgnore* res = new (operator new(sizeof(ResAddIgnore))) ResAddIgnore(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeIgnore(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveIgnore* req = new (operator new(sizeof(ReqRemoveIgnore))) ReqRemoveIgnore(f4, s1, a2);
    ResRemoveIgnore* res = new (operator new(sizeof(ResRemoveIgnore))) ResRemoveIgnore(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addRoomModerator(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddRoomModerator* req = new (operator new(sizeof(ReqAddRoomModerator))) ReqAddRoomModerator(f4, s1, a2, a3);
    ResAddRoomModerator* res = new (operator new(sizeof(ResAddRoomModerator))) ResAddRoomModerator(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeRoomModerator(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveRoomModerator* req = new (operator new(sizeof(ReqRemoveRoomModerator))) ReqRemoveRoomModerator(f4, s1, a2, a3);
    ResRemoveRoomModerator* res = new (operator new(sizeof(ResRemoveRoomModerator))) ResRemoveRoomModerator(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addBan(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddBan* req = new (operator new(sizeof(ReqAddBan))) ReqAddBan(f4, s1, a2, a3);
    ResAddBan* res = new (operator new(sizeof(ResAddBan))) ResAddBan(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeBan(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveBan* req = new (operator new(sizeof(ReqRemoveBan))) ReqRemoveBan(f4, s1, a2, a3);
    ResRemoveBan* res = new (operator new(sizeof(ResRemoveBan))) ResRemoveBan(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::addInvite(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqAddInvite* req = new (operator new(sizeof(ReqAddInvite))) ReqAddInvite(f4, s1, a2, a3);
    ResAddInvite* res = new (operator new(sizeof(ResAddInvite))) ResAddInvite(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::removeInvite(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqRemoveInvite* req = new (operator new(sizeof(ReqRemoveInvite))) ReqRemoveInvite(f4, s1, a2, a3);
    ResRemoveInvite* res = new (operator new(sizeof(ResRemoveInvite))) ResRemoveInvite(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::kickAvatar(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqKickAvatar* req = new (operator new(sizeof(ReqKickAvatar))) ReqKickAvatar(f4, s1, a2, a3);
    ResKickAvatar* res = new (operator new(sizeof(ResKickAvatar))) ResKickAvatar(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::modifyRoomBanner(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqModifyRoomBanner* req = new (operator new(sizeof(ReqModifyRoomBanner))) ReqModifyRoomBanner(f4, s1, a2, a3);
    ResModifyRoomBanner* res = new (operator new(sizeof(ResModifyRoomBanner))) ResModifyRoomBanner(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::createPrivateGame(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreatePrivateGame* req = new (operator new(sizeof(ReqCreatePrivateGame))) ReqCreatePrivateGame(f4, s1, a2, a3);
    ResCreatePrivateGame* res = new (operator new(sizeof(ResCreatePrivateGame))) ResCreatePrivateGame(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::createPublicGame(const unsigned short* a1, short a2, unsigned int a3, unsigned int a4, unsigned int a5, const unsigned short* a6, const MatchGameAttrs& a7, const unsigned short* a8, void* a9)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCreatePublicGame* req = new (operator new(sizeof(ReqCreatePublicGame))) ReqCreatePublicGame(f4, s1, a2, a3, a4, a5, a6, a7, a8);
    ResCreatePublicGame* res = new (operator new(sizeof(ResCreatePublicGame))) ResCreatePublicGame(a9);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::matchGame(const unsigned short* a1, short a2, unsigned int a3, unsigned int a4, int a5, const MatchGameAttrs& a6, bool a7, unsigned int a8, unsigned int a9, void* a10)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqMatchGame* req = new (operator new(sizeof(ReqMatchGame))) ReqMatchGame(f4, s1, a2, a3, a4, a5, a6, a7, a8, a9);
    ResMatchGame* res = new (operator new(sizeof(ResMatchGame))) ResMatchGame(a10);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::cancelGame(const unsigned short* a1, void* a2)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqCancelGame* req = new (operator new(sizeof(ReqCancelGame))) ReqCancelGame(f4, s1);
    ResCancelGame* res = new (operator new(sizeof(ResCancelGame))) ResCancelGame(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getGame(const unsigned short* a1, const unsigned short* a2, void* a3)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqGetGame* req = new (operator new(sizeof(ReqGetGame))) ReqGetGame(f4, s1, a2);
    ResGetGame* res = new (operator new(sizeof(ResGetGame))) ResGetGame(a3);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::doClientDiscovery(const unsigned short* a1, int a2, const unsigned short* a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqDoClientDiscovery* req = new (operator new(sizeof(ReqDoClientDiscovery))) ReqDoClientDiscovery(f4, s1, a2, a3);
    ResDoClientDiscovery* res = new (operator new(sizeof(ResDoClientDiscovery))) ResDoClientDiscovery(a4);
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
    ReqChangePassword* req = new (operator new(sizeof(ReqChangePassword))) ReqChangePassword(f4, s1, s2, s3);
    ResChangePassword* res = new (operator new(sizeof(ResChangePassword))) ResChangePassword(a4);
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
    ReqChangeEmail* req = new (operator new(sizeof(ReqChangeEmail))) ReqChangeEmail(f4, s1, s2, s3);
    ResChangeEmail* res = new (operator new(sizeof(ResChangeEmail))) ResChangeEmail(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::updateGameData(const unsigned short* a1, const unsigned char* a2, unsigned int a3, void* a4)
{
    WString s1(a1);
    core->encryptString(s1);
    ReqUpdateGameData* req = new (operator new(sizeof(ReqUpdateGameData))) ReqUpdateGameData(f4, s1, a2, a3);
    ResUpdateGameData* res = new (operator new(sizeof(ResUpdateGameData))) ResUpdateGameData(a4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getUserInfo(const unsigned short* a1, void* a2)
{
    ReqGetUserInfo* req = new (operator new(sizeof(ReqGetUserInfo))) ReqGetUserInfo(f4, a1);
    ResGetUserInfo* res = new (operator new(sizeof(ResGetUserInfo))) ResGetUserInfo(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getUserStats(const unsigned short* a1, void* a2)
{
    ReqGetUserStats* req = new (operator new(sizeof(ReqGetUserStats))) ReqGetUserStats(f4, a1);
    ResGetUserStats* res = new (operator new(sizeof(ResGetUserStats))) ResGetUserStats(a2);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRealmTime(void* a1)
{
    ResGetRealmTime* res = new (operator new(sizeof(ResGetRealmTime))) ResGetRealmTime(a1);
    ReqGetRealmTime* req = new (operator new(sizeof(ReqGetRealmTime))) ReqGetRealmTime(f4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRealmStats(void* a1)
{
    ReqGetRealmStats* req = new (operator new(sizeof(ReqGetRealmStats))) ReqGetRealmStats(f4);
    ResGetRealmStats* res = new (operator new(sizeof(ResGetRealmStats))) ResGetRealmStats(a1);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::roundTrip(void* a1)
{
    ResRoundTrip* res = new (operator new(sizeof(ResRoundTrip))) ResRoundTrip(a1);
    ReqRoundTrip* req = new (operator new(sizeof(ReqRoundTrip))) ReqRoundTrip(f4);
    return core->submitRequest(req, res);
}

int RealmGatewayAPI::getRules(const char* a1, const char* a2, void* a3)
{
    ReqGetRules* req = new (operator new(sizeof(ReqGetRules))) ReqGetRules(f4, a1, a2);
    ResGetRules* res = new (operator new(sizeof(ResGetRules))) ResGetRules(a3);
    return core->submitRequest(req, res);
}

}
