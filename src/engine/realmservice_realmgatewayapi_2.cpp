// Small accessors of srs/RealmService_RealmGatewayAPI_2. The classes are partial: only the members these functions touch.

class RealmService {
public:
    class UserStats;
    class Blob;

    class RealmGatewayAPI {
    public:
        int getGameCode() const;
        void onCreateAccount(unsigned int a0, int a1, unsigned short const * a2, void * a3);
        void onConsumeKey(unsigned int a0, int a1, unsigned short const * a2, void * a3);
        void onLogin(unsigned int a0, int a1, unsigned short const * a2, void * a3);
        void onLogout(unsigned int a0, int a1, void * a2);
        void onTouchSession(unsigned int a0, int a1, void * a2);
        void onCreateAvatar(unsigned int a0, int a1, unsigned short const * const * a2, unsigned int a3, unsigned short const * const * a4, unsigned int a5, void * a6);
        void onDestroyAvatar(unsigned int a0, int a1, void * a2);
        void onGetPublicRooms(unsigned int a0, int a1, unsigned short const * const * a2, unsigned short const * const * a3, unsigned int const * a4, unsigned int const * a5, unsigned int a6, void * a7);
        void onGetRoom(unsigned int a0, int a1, unsigned short const * a2, unsigned short const * a3, unsigned short const * const * a4, unsigned int a5, unsigned short const * const * a6, unsigned int a7, void * a8);
        void onCreatePrivateRoom(unsigned int a0, int a1, unsigned short const * a2, unsigned short const * a3, unsigned short const * const * a4, unsigned int a5, unsigned short const * const * a6, unsigned int a7, void * a8);
        void onEnterRoom(unsigned int a0, int a1, unsigned short const * a2, unsigned short const * a3, unsigned short const * const * a4, unsigned int a5, unsigned short const * const * a6, unsigned int a7, void * a8);
        void onLeaveRoom(unsigned int a0, int a1, void * a2);
        void onSendRoomMessage(unsigned int a0, int a1, void * a2);
        void onSendInstantMessage(unsigned int a0, int a1, void * a2);
        void onAddFriend(unsigned int a0, int a1, void * a2);
        void onRemoveFriend(unsigned int a0, int a1, void * a2);
        void onAddIgnore(unsigned int a0, int a1, void * a2);
        void onRemoveIgnore(unsigned int a0, int a1, void * a2);
        void onAddRoomModerator(unsigned int a0, int a1, void * a2);
        void onRemoveRoomModerator(unsigned int a0, int a1, void * a2);
        void onAddBan(unsigned int a0, int a1, void * a2);
        void onRemoveBan(unsigned int a0, int a1, void * a2);
        void onAddInvite(unsigned int a0, int a1, void * a2);
        void onRemoveInvite(unsigned int a0, int a1, void * a2);
        void onKickAvatar(unsigned int a0, int a1, void * a2);
        void onModifyRoomBanner(unsigned int a0, int a1, void * a2);
        void onGetUserInfo(unsigned int a0, int a1, bool a2, bool a3, unsigned short const * a4, void * a5);
        void onGetUserStats(unsigned int a0, int a1, RealmService::UserStats const & a2, RealmService::UserStats const * const * a3, unsigned int a4, void * a5);
        void onGetRealmTime(unsigned int a0, int a1, unsigned int a2, void * a3);
        void onGetRealmStats(unsigned int a0, int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7, unsigned int a8, unsigned int a9, void * a10);
        void onCreatePrivateGame(unsigned int a0, int a1, char const * a2, int a3, void * a4);
        void onCreatePublicGame(unsigned int a0, int a1, char const * a2, int a3, void * a4);
        void onMatchGame(int a0, int a1, unsigned int a2, unsigned short const * const * a3, unsigned short const * const * a4, unsigned short const * const * a5, int const * a6, RealmService::Blob const * a7, void * a8);
        void onCancelGame(unsigned int a0, int a1, void * a2);
        void onGetGame(int a0, int a1, unsigned short const * a2, unsigned short const * a3, int a4, void * a5);
        void onStartGame(unsigned int a0, int a1, unsigned int a2, void * a3);
        void onRecordGameOutcome(unsigned int a0, int a1, void * a2);
        void onDoClientDiscovery(unsigned int a0, int a1, char const * a2, int a3, void * a4);
        void onChangePassword(unsigned int a0, int a1, void * a2);
        void onChangeEmail(unsigned int a0, int a1, void * a2);
        void onGetRules(unsigned int a0, int a1, unsigned short const * a2, unsigned int a3, void * a4);
        void onRoundTrip(unsigned int a0, int a1, void * a2);
        void notifyInstantMessage(unsigned short const * a0, unsigned short const * a1);
        void notifyRoomMessage(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyFriendStatus(unsigned short const * a0, bool a1);
        void notifyEnterRoom(unsigned short const * a0, unsigned short const * a1);
        void notifyLeaveRoom(unsigned short const * a0, unsigned short const * a1);
        void notifyKickRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyKickAvatar(unsigned short const * a0, unsigned short const * a1);
        void notifyModeratorAddedRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyModeratorAddedAvatar(unsigned short const * a0, unsigned short const * a1);
        void notifyModeratorRemovedRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyModeratorRemovedAvatar(unsigned short const * a0, unsigned short const * a1);
        void notifyAddBanRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyAddBanAvatar(unsigned short const * a0, unsigned short const * a1);
        void notifyRemoveBanRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyRemoveBanAvatar(unsigned short const * a0, unsigned short const * a1);
        void notifyAddInviteRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyAddInviteAvatar(unsigned short const * a0, unsigned short const * a1);
        void notifyRemoveInviteRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2);
        void notifyRemoveInviteAvatar(unsigned short const * a0, unsigned short const * a1);
        void notifyRoomBanner(unsigned short const * a0, unsigned short const * a1);
        void notifyGameDiscovered(char const * a0, int a1);
        void notifyClientRequestsConnect(char const * a0, int a1);
        void notifyClientDiscovered(char const * a0, int a1);
        void notifyForcedLogout(short a0);

        char pad0[0x4 - 0x0];
        int f4;
    };
};

int RealmService::RealmGatewayAPI::getGameCode() const
{
    return f4;
}

void RealmService::RealmGatewayAPI::onCreateAccount(unsigned int a0, int a1, unsigned short const * a2, void * a3)
{
}

void RealmService::RealmGatewayAPI::onConsumeKey(unsigned int a0, int a1, unsigned short const * a2, void * a3)
{
}

void RealmService::RealmGatewayAPI::onLogin(unsigned int a0, int a1, unsigned short const * a2, void * a3)
{
}

void RealmService::RealmGatewayAPI::onLogout(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onTouchSession(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onCreateAvatar(unsigned int a0, int a1, unsigned short const * const * a2, unsigned int a3, unsigned short const * const * a4, unsigned int a5, void * a6)
{
}

void RealmService::RealmGatewayAPI::onDestroyAvatar(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onGetPublicRooms(unsigned int a0, int a1, unsigned short const * const * a2, unsigned short const * const * a3, unsigned int const * a4, unsigned int const * a5, unsigned int a6, void * a7)
{
}

void RealmService::RealmGatewayAPI::onGetRoom(unsigned int a0, int a1, unsigned short const * a2, unsigned short const * a3, unsigned short const * const * a4, unsigned int a5, unsigned short const * const * a6, unsigned int a7, void * a8)
{
}

void RealmService::RealmGatewayAPI::onCreatePrivateRoom(unsigned int a0, int a1, unsigned short const * a2, unsigned short const * a3, unsigned short const * const * a4, unsigned int a5, unsigned short const * const * a6, unsigned int a7, void * a8)
{
}

void RealmService::RealmGatewayAPI::onEnterRoom(unsigned int a0, int a1, unsigned short const * a2, unsigned short const * a3, unsigned short const * const * a4, unsigned int a5, unsigned short const * const * a6, unsigned int a7, void * a8)
{
}

void RealmService::RealmGatewayAPI::onLeaveRoom(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onSendRoomMessage(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onSendInstantMessage(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onAddFriend(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onRemoveFriend(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onAddIgnore(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onRemoveIgnore(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onAddRoomModerator(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onRemoveRoomModerator(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onAddBan(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onRemoveBan(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onAddInvite(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onRemoveInvite(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onKickAvatar(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onModifyRoomBanner(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onGetUserInfo(unsigned int a0, int a1, bool a2, bool a3, unsigned short const * a4, void * a5)
{
}

void RealmService::RealmGatewayAPI::onGetUserStats(unsigned int a0, int a1, RealmService::UserStats const & a2, RealmService::UserStats const * const * a3, unsigned int a4, void * a5)
{
}

void RealmService::RealmGatewayAPI::onGetRealmTime(unsigned int a0, int a1, unsigned int a2, void * a3)
{
}

void RealmService::RealmGatewayAPI::onGetRealmStats(unsigned int a0, int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7, unsigned int a8, unsigned int a9, void * a10)
{
}

void RealmService::RealmGatewayAPI::onCreatePrivateGame(unsigned int a0, int a1, char const * a2, int a3, void * a4)
{
}

void RealmService::RealmGatewayAPI::onCreatePublicGame(unsigned int a0, int a1, char const * a2, int a3, void * a4)
{
}

void RealmService::RealmGatewayAPI::onMatchGame(int a0, int a1, unsigned int a2, unsigned short const * const * a3, unsigned short const * const * a4, unsigned short const * const * a5, int const * a6, RealmService::Blob const * a7, void * a8)
{
}

void RealmService::RealmGatewayAPI::onCancelGame(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onGetGame(int a0, int a1, unsigned short const * a2, unsigned short const * a3, int a4, void * a5)
{
}

void RealmService::RealmGatewayAPI::onStartGame(unsigned int a0, int a1, unsigned int a2, void * a3)
{
}

void RealmService::RealmGatewayAPI::onRecordGameOutcome(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onDoClientDiscovery(unsigned int a0, int a1, char const * a2, int a3, void * a4)
{
}

void RealmService::RealmGatewayAPI::onChangePassword(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onChangeEmail(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::onGetRules(unsigned int a0, int a1, unsigned short const * a2, unsigned int a3, void * a4)
{
}

void RealmService::RealmGatewayAPI::onRoundTrip(unsigned int a0, int a1, void * a2)
{
}

void RealmService::RealmGatewayAPI::notifyInstantMessage(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyRoomMessage(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyFriendStatus(unsigned short const * a0, bool a1)
{
}

void RealmService::RealmGatewayAPI::notifyEnterRoom(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyLeaveRoom(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyKickRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyKickAvatar(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyModeratorAddedRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyModeratorAddedAvatar(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyModeratorRemovedRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyModeratorRemovedAvatar(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyAddBanRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyAddBanAvatar(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyRemoveBanRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyRemoveBanAvatar(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyAddInviteRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyAddInviteAvatar(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyRemoveInviteRoom(unsigned short const * a0, unsigned short const * a1, unsigned short const * a2)
{
}

void RealmService::RealmGatewayAPI::notifyRemoveInviteAvatar(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyRoomBanner(unsigned short const * a0, unsigned short const * a1)
{
}

void RealmService::RealmGatewayAPI::notifyGameDiscovered(char const * a0, int a1)
{
}

void RealmService::RealmGatewayAPI::notifyClientRequestsConnect(char const * a0, int a1)
{
}

void RealmService::RealmGatewayAPI::notifyClientDiscovered(char const * a0, int a1)
{
}

void RealmService::RealmGatewayAPI::notifyForcedLogout(short a0)
{
}

#include "vicontainers.h"

class VIZoneLeaf;
class VIZoneNode;

template VIArray<VIZoneNode>::VIArray();
template VIArray<VIZoneLeaf>::VIArray();
#include "vielements.h"


template VIArray<VIZoneNode>::~VIArray();
template VIArray<VIZoneLeaf>::~VIArray();
template int VIArray<VIZoneNode>::Init(int);
template int VIArray<VIZoneLeaf>::Init(int);


template int VIArray<VIZoneNode>::DestroyPool();
template int VIArray<VIZoneLeaf>::DestroyPool();
