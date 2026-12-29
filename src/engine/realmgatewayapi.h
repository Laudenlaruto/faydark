// The client of the RealmService lobby protocol: requests, their callbacks and notifications.
#pragma once
#include "basicstring.h"

namespace GenericAPI {

class GenericRequest;
class GenericResponse;

class GenericAPICore {
public:
    int submitRequest(GenericRequest* request, GenericResponse* response);
};

}

namespace RealmService {

class UserStats;
class Blob;
class MatchGameAttrs;
#ifdef REALM_RECORD_OUTCOME
class Player;
class GameStats;
#endif

class RealmGatewayAPICore : public GenericAPI::GenericAPICore {
public:
    void encryptString(String& s);
    void encryptString(WString& s);
};

class RealmGatewayAPI {
public:
    int getGameCode() const;
#ifdef REALM_RECORD_OUTCOME        // only for the file that defines it
    int recordGameOutcome(const unsigned short* session, unsigned int game, const Player* players, const GameStats* stats, unsigned int count,
                          const GameStats* moreStats, unsigned int moreCount, void* context);
#endif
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

    int createAccount(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, const unsigned short* a4, void* a5);
    int consumeKey(const char* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int login(const unsigned short* a1, const unsigned short* a2, void* a3);
    int logout(const unsigned short* a1, void* a2);
    int touchSession(const unsigned short* a1, void* a2);
    int createAvatar(const unsigned short* a1, void* a2);
    int destroyAvatar(const unsigned short* a1, void* a2);
    int getPublicRooms(const unsigned short* a1, void* a2);
    int getRoom(const unsigned short* a1, const unsigned short* a2, void* a3);
    int createPrivateRoom(const unsigned short* a1, const unsigned short* a2, void* a3);
    int enterRoom(const unsigned short* a1, const unsigned short* a2, void* a3);
    int leaveRoom(const unsigned short* a1, const unsigned short* a2, void* a3);
    int sendRoomMessage(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int sendInstantMessage(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int addFriend(const unsigned short* a1, const unsigned short* a2, void* a3);
    int removeFriend(const unsigned short* a1, const unsigned short* a2, void* a3);
    int addIgnore(const unsigned short* a1, const unsigned short* a2, void* a3);
    int removeIgnore(const unsigned short* a1, const unsigned short* a2, void* a3);
    int addRoomModerator(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int removeRoomModerator(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int addBan(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int removeBan(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int addInvite(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int removeInvite(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int kickAvatar(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int modifyRoomBanner(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int createPrivateGame(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int createPublicGame(const unsigned short* a1, short a2, unsigned int a3, unsigned int a4, unsigned int a5, const unsigned short* a6, const MatchGameAttrs& a7, const unsigned short* a8, void* a9);
    int matchGame(const unsigned short* a1, short a2, unsigned int a3, unsigned int a4, int a5, const MatchGameAttrs& a6, bool a7, unsigned int a8, unsigned int a9, void* a10);
    int cancelGame(const unsigned short* a1, void* a2);
    int getGame(const unsigned short* a1, const unsigned short* a2, void* a3);
    int doClientDiscovery(const unsigned short* a1, int a2, const unsigned short* a3, void* a4);
    int changePassword(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int changeEmail(const unsigned short* a1, const unsigned short* a2, const unsigned short* a3, void* a4);
    int updateGameData(const unsigned short* a1, const unsigned char* a2, unsigned int a3, void* a4);
    int getUserInfo(const unsigned short* a1, void* a2);
    int getUserStats(const unsigned short* a1, void* a2);
    int getRealmTime(void* a1);
    int getRealmStats(void* a1);
    int roundTrip(void* a1);
    int getRules(const char* a1, const char* a2, void* a3);

    RealmGatewayAPICore* core;    // 0x00
    int f4;
};

}
