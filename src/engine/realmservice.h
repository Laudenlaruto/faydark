// The RealmService messages (the online lobby protocol) built on GenericAPI's bases. Members are named by
// offset: their meaning is not known. Messages with lists or nested records are not declared yet.
#pragma once
#include "genericapi.h"

namespace RealmService {

class RealmResponse : public GenericAPI::GenericResponse {
public:
    RealmResponse(short type, void* context) : GenericAPI::GenericResponse(type, 1, context) {}

    int fC;                     // 0x0C
    long f10;                   // 0x10
    long f18;                   // 0x18
};
class ReqAddBan : public GenericAPI::GenericRequest {
public:
    ~ReqAddBan();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqAddBan(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqAddFriend : public GenericAPI::GenericRequest {
public:
    ~ReqAddFriend();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqAddFriend(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqAddIgnore : public GenericAPI::GenericRequest {
public:
    ~ReqAddIgnore();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqAddIgnore(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqAddInvite : public GenericAPI::GenericRequest {
public:
    ~ReqAddInvite();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqAddInvite(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqAddRoomModerator : public GenericAPI::GenericRequest {
public:
    ~ReqAddRoomModerator();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqAddRoomModerator(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqCancelGame : public GenericAPI::GenericRequest {
public:
    ~ReqCancelGame();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqCancelGame(unsigned int a18, const WString& a1C);
};

class ReqChangeEmail : public GenericAPI::GenericRequest {
public:
    ~ReqChangeEmail();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqChangeEmail(unsigned int a18, const WString& a1C, const WString& a20, const WString& a24);
};

class ReqChangePassword : public GenericAPI::GenericRequest {
public:
    ~ReqChangePassword();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqChangePassword(unsigned int a18, const WString& a1C, const WString& a20, const WString& a24);
};

class ReqConsumeKey : public GenericAPI::GenericRequest {
public:
    ~ReqConsumeKey();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    String str1C;               // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqConsumeKey(unsigned int a18, const String& a1C, const WString& a20, const WString& a24);
};

class ReqCreateAccount : public GenericAPI::GenericRequest {
public:
    ~ReqCreateAccount();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    WString str28;              // 0x28
    ReqCreateAccount(unsigned int a18, const WString& a1C, const WString& a20, const WString& a24, const WString& a28);
};

class ReqCreateAvatar : public GenericAPI::GenericRequest {
public:
    ~ReqCreateAvatar();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqCreateAvatar(unsigned int a18, const WString& a1C);
};

class ReqCreatePrivateGame : public GenericAPI::GenericRequest {
public:
    ~ReqCreatePrivateGame();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqCreatePrivateGame(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqCreatePrivateRoom : public GenericAPI::GenericRequest {
public:
    ~ReqCreatePrivateRoom();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqCreatePrivateRoom(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqDestroyAvatar : public GenericAPI::GenericRequest {
public:
    ~ReqDestroyAvatar();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqDestroyAvatar(unsigned int a18, const WString& a1C);
};

class ReqDoClientDiscovery : public GenericAPI::GenericRequest {
public:
    ~ReqDoClientDiscovery();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    int f20;                    // 0x20
    WString str24;              // 0x24
    ReqDoClientDiscovery(unsigned int a18, const WString& a1C, int a20, const unsigned short* a24);
};

class ReqEnterRoom : public GenericAPI::GenericRequest {
public:
    ~ReqEnterRoom();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqEnterRoom(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqGetEncryptionKey : public GenericAPI::GenericRequest {
public:
    ~ReqGetEncryptionKey();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    String str1C;               // 0x1C
    ReqGetEncryptionKey(unsigned int a18, const String& a1C);
};

class ReqGetGame : public GenericAPI::GenericRequest {
public:
    ~ReqGetGame();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqGetGame(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqGetPublicRooms : public GenericAPI::GenericRequest {
public:
    ~ReqGetPublicRooms();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqGetPublicRooms(unsigned int a18, const WString& a1C);
};

class ReqGetRealmStats : public GenericAPI::GenericRequest {
public:
    ~ReqGetRealmStats();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    ReqGetRealmStats(unsigned int a18);
};

class ReqGetRealmTime : public GenericAPI::GenericRequest {
public:
    ~ReqGetRealmTime();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    ReqGetRealmTime(unsigned int a18);
};

class ReqGetRoom : public GenericAPI::GenericRequest {
public:
    ~ReqGetRoom();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqGetRoom(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqGetRules : public GenericAPI::GenericRequest {
public:
    ~ReqGetRules();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    String str1C;               // 0x1C
    String str20;               // 0x20
    ReqGetRules(unsigned int a18, const char* a1C, const char* a20);
};

class ReqGetServerAddress : public GenericAPI::GenericRequest {
public:
    ~ReqGetServerAddress();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    ReqGetServerAddress(unsigned int a18);
};

class ReqGetUserInfo : public GenericAPI::GenericRequest {
public:
    ~ReqGetUserInfo();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqGetUserInfo(unsigned int a18, const unsigned short* a1C);
};

class ReqGetUserStats : public GenericAPI::GenericRequest {
public:
    ~ReqGetUserStats();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqGetUserStats(unsigned int a18, const unsigned short* a1C);
};

class ReqKickAvatar : public GenericAPI::GenericRequest {
public:
    ~ReqKickAvatar();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqKickAvatar(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqLeaveRoom : public GenericAPI::GenericRequest {
public:
    ~ReqLeaveRoom();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqLeaveRoom(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqLogin : public GenericAPI::GenericRequest {
public:
    ~ReqLogin();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqLogin(unsigned int a18, const WString& a1C, const WString& a20);
};

class ReqLogout : public GenericAPI::GenericRequest {
public:
    ~ReqLogout();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqLogout(unsigned int a18, const WString& a1C);
};

class ReqModifyRoomBanner : public GenericAPI::GenericRequest {
public:
    ~ReqModifyRoomBanner();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqModifyRoomBanner(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqRemoveBan : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveBan();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqRemoveBan(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqRemoveFriend : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveFriend();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqRemoveFriend(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqRemoveIgnore : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveIgnore();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    ReqRemoveIgnore(unsigned int a18, const WString& a1C, const unsigned short* a20);
};

class ReqRemoveInvite : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveInvite();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqRemoveInvite(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqRemoveRoomModerator : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveRoomModerator();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqRemoveRoomModerator(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqRoundTrip : public GenericAPI::GenericRequest {
public:
    ~ReqRoundTrip();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    ReqRoundTrip(unsigned int a18);
};

class ReqSendInstantMessage : public GenericAPI::GenericRequest {
public:
    ~ReqSendInstantMessage();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqSendInstantMessage(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqSendRoomMessage : public GenericAPI::GenericRequest {
public:
    ~ReqSendRoomMessage();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    ReqSendRoomMessage(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24);
};

class ReqTouchSession : public GenericAPI::GenericRequest {
public:
    ~ReqTouchSession();
    void pack(Base::ByteStream& stream);
    int f18;                    // 0x18
    WString str1C;              // 0x1C
    ReqTouchSession(unsigned int a18, const WString& a1C);
};

class ResAddBan : public RealmResponse {
public:
    ~ResAddBan();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResAddBan(void* context);
};

class ResAddFriend : public RealmResponse {
public:
    ~ResAddFriend();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResAddFriend(void* context);
};

class ResAddIgnore : public RealmResponse {
public:
    ~ResAddIgnore();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResAddIgnore(void* context);
};

class ResAddInvite : public RealmResponse {
public:
    ~ResAddInvite();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResAddInvite(void* context);
};

class ResAddRoomModerator : public RealmResponse {
public:
    ~ResAddRoomModerator();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResAddRoomModerator(void* context);
};

class ResCancelGame : public RealmResponse {
public:
    ~ResCancelGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResCancelGame(void* context);
};

class ResChangeEmail : public RealmResponse {
public:
    ~ResChangeEmail();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResChangeEmail(void* context);
};

class ResChangePassword : public RealmResponse {
public:
    ~ResChangePassword();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResChangePassword(void* context);
};

class ResConsumeKey : public RealmResponse {
public:
    ~ResConsumeKey();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
    ResConsumeKey(void* context);
};

class ResCreateAccount : public RealmResponse {
public:
    ~ResCreateAccount();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
    ResCreateAccount(void* context);
};

class ResCreatePrivateGame : public RealmResponse {
public:
    ~ResCreatePrivateGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
    ResCreatePrivateGame(void* context);
};

class ResCreatePublicGame : public RealmResponse {
public:
    ~ResCreatePublicGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
    ResCreatePublicGame(void* context);
};

class ResDestroyAvatar : public RealmResponse {
public:
    ~ResDestroyAvatar();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResDestroyAvatar(void* context);
};

class ResDoClientDiscovery : public RealmResponse {
public:
    ~ResDoClientDiscovery();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
    ResDoClientDiscovery(void* context);
};

class ResGetGame : public RealmResponse {
public:
    ~ResGetGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
    WString str24;              // 0x24
    int f28;                    // 0x28
    ResGetGame(void* context);
};

class ResGetRealmStats : public RealmResponse {
public:
    ~ResGetRealmStats();
    void unpack(Base::ByteStream::ReadIterator& it);
    int f20;                    // 0x20
    int f24;                    // 0x24
    int f28;                    // 0x28
    int f2C;                    // 0x2C
    int f30;                    // 0x30
    int f34;                    // 0x34
    int f38;                    // 0x38
    int f3C;                    // 0x3C
    ResGetRealmStats(void* context);
};

class ResGetRealmTime : public RealmResponse {
public:
    ~ResGetRealmTime();
    void unpack(Base::ByteStream::ReadIterator& it);
    int f20;                    // 0x20
    ResGetRealmTime(void* context);
};

class ResGetRules : public RealmResponse {
public:
    ~ResGetRules();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
    ResGetRules(void* context);
};

class ResGetServerAddress : public RealmResponse {
public:
    ~ResGetServerAddress();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
    ResGetServerAddress(void* context);
};

class ResGetUserInfo : public RealmResponse {
public:
    ~ResGetUserInfo();
    void unpack(Base::ByteStream::ReadIterator& it);
    int f20;                    // 0x20
    int f24;                    // 0x24
    bool f28;                   // 0x28
    bool f2C;                   // 0x2C
    WString str30;              // 0x30
    ResGetUserInfo(void* context);
};

class ResKickAvatar : public RealmResponse {
public:
    ~ResKickAvatar();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResKickAvatar(void* context);
};

class ResLeaveRoom : public RealmResponse {
public:
    ~ResLeaveRoom();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResLeaveRoom(void* context);
};

class ResLogin : public RealmResponse {
public:
    ~ResLogin();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
    ResLogin(void* context);
};

class ResLogout : public RealmResponse {
public:
    ~ResLogout();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResLogout(void* context);
};

class ResModifyRoomBanner : public RealmResponse {
public:
    ~ResModifyRoomBanner();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResModifyRoomBanner(void* context);
};

class ResRecordGameOutcome : public RealmResponse {
public:
    ~ResRecordGameOutcome();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResRecordGameOutcome(void* context);
};

class ResRemoveBan : public RealmResponse {
public:
    ~ResRemoveBan();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResRemoveBan(void* context);
};

class ResRemoveFriend : public RealmResponse {
public:
    ~ResRemoveFriend();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResRemoveFriend(void* context);
};

class ResRemoveIgnore : public RealmResponse {
public:
    ~ResRemoveIgnore();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResRemoveIgnore(void* context);
};

class ResRemoveInvite : public RealmResponse {
public:
    ~ResRemoveInvite();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResRemoveInvite(void* context);
};

class ResRemoveRoomModerator : public RealmResponse {
public:
    ~ResRemoveRoomModerator();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResRemoveRoomModerator(void* context);
};

class ResRoundTrip : public RealmResponse {
public:
    ~ResRoundTrip();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResRoundTrip(void* context);
};

class ResSendInstantMessage : public RealmResponse {
public:
    ~ResSendInstantMessage();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResSendInstantMessage(void* context);
};

class ResSendRoomMessage : public RealmResponse {
public:
    ~ResSendRoomMessage();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResSendRoomMessage(void* context);
};

class ResStartGame : public RealmResponse {
public:
    ~ResStartGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    int f20;                    // 0x20
    ResStartGame(void* context);
};

class ResTouchSession : public RealmResponse {
public:
    ~ResTouchSession();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResTouchSession(void* context);
};

class ResUpdateGameData : public RealmResponse {
public:
    ~ResUpdateGameData();
    void unpack(Base::ByteStream::ReadIterator& it);
    ResUpdateGameData(void* context);
};

class NotifyForcedLogout : public GenericAPI::GenericMessage {
public:
    ~NotifyForcedLogout();
};

class NotifyAddBanAvatar : public GenericAPI::GenericMessage {
public:
    NotifyAddBanAvatar(Base::ByteStream::ReadIterator& it);
    ~NotifyAddBanAvatar();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyAddInviteAvatar : public GenericAPI::GenericMessage {
public:
    NotifyAddInviteAvatar(Base::ByteStream::ReadIterator& it);
    ~NotifyAddInviteAvatar();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyEnterRoom : public GenericAPI::GenericMessage {
public:
    NotifyEnterRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyEnterRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyInstantMessage : public GenericAPI::GenericMessage {
public:
    NotifyInstantMessage(Base::ByteStream::ReadIterator& it);
    ~NotifyInstantMessage();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyKickAvatar : public GenericAPI::GenericMessage {
public:
    NotifyKickAvatar(Base::ByteStream::ReadIterator& it);
    ~NotifyKickAvatar();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyLeaveRoom : public GenericAPI::GenericMessage {
public:
    NotifyLeaveRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyLeaveRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyModeratorAddedAvatar : public GenericAPI::GenericMessage {
public:
    NotifyModeratorAddedAvatar(Base::ByteStream::ReadIterator& it);
    ~NotifyModeratorAddedAvatar();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyModeratorRemovedAvatar : public GenericAPI::GenericMessage {
public:
    NotifyModeratorRemovedAvatar(Base::ByteStream::ReadIterator& it);
    ~NotifyModeratorRemovedAvatar();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyRemoveBanAvatar : public GenericAPI::GenericMessage {
public:
    NotifyRemoveBanAvatar(Base::ByteStream::ReadIterator& it);
    ~NotifyRemoveBanAvatar();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyRemoveInviteAvatar : public GenericAPI::GenericMessage {
public:
    NotifyRemoveInviteAvatar(Base::ByteStream::ReadIterator& it);
    ~NotifyRemoveInviteAvatar();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyRoomBanner : public GenericAPI::GenericMessage {
public:
    NotifyRoomBanner(Base::ByteStream::ReadIterator& it);
    ~NotifyRoomBanner();
    WString str8;               // 0x08
    WString strC;               // 0x0C
};

class NotifyAddBanRoom : public GenericAPI::GenericMessage {
public:
    NotifyAddBanRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyAddBanRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyAddInviteRoom : public GenericAPI::GenericMessage {
public:
    NotifyAddInviteRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyAddInviteRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyKickRoom : public GenericAPI::GenericMessage {
public:
    NotifyKickRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyKickRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyModeratorAddedRoom : public GenericAPI::GenericMessage {
public:
    NotifyModeratorAddedRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyModeratorAddedRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyModeratorRemovedRoom : public GenericAPI::GenericMessage {
public:
    NotifyModeratorRemovedRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyModeratorRemovedRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyRemoveBanRoom : public GenericAPI::GenericMessage {
public:
    NotifyRemoveBanRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyRemoveBanRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyRemoveInviteRoom : public GenericAPI::GenericMessage {
public:
    NotifyRemoveInviteRoom(Base::ByteStream::ReadIterator& it);
    ~NotifyRemoveInviteRoom();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyRoomMessage : public GenericAPI::GenericMessage {
public:
    NotifyRoomMessage(Base::ByteStream::ReadIterator& it);
    ~NotifyRoomMessage();
    WString str8;               // 0x08
    WString strC;               // 0x0C
    WString str10;              // 0x10
};

class NotifyGameDiscovered : public GenericAPI::GenericMessage {
public:
    NotifyGameDiscovered(Base::ByteStream::ReadIterator& it);
    ~NotifyGameDiscovered();
    String str8;                // 0x08
    int fC;                     // 0x0C
};

class NotifyClientReqConnect : public GenericAPI::GenericMessage {
public:
    NotifyClientReqConnect(Base::ByteStream::ReadIterator& it);
    ~NotifyClientReqConnect();
    String str8;                // 0x08
    int fC;                     // 0x0C
};

class NotifyClientDiscovered : public GenericAPI::GenericMessage {
public:
    NotifyClientDiscovered(Base::ByteStream::ReadIterator& it);
    ~NotifyClientDiscovered();
    String str8;                // 0x08
    int fC;                     // 0x0C
};

class NotifyFriendStatus : public GenericAPI::GenericMessage {
public:
    NotifyFriendStatus(Base::ByteStream::ReadIterator& it);
    ~NotifyFriendStatus();
    WString str8;               // 0x08
    char fC;                    // 0x0C
};

// The layout of this response is not known.
class ResCreateAvatar : public RealmResponse {
public:
    ResCreateAvatar(void* context);
    ~ResCreateAvatar();
    void unpack(Base::ByteStream::ReadIterator& it);
    char pad20[0x50 - 0x20];         // 0x20
};

// The layout of this response is not known.
class ResGetPublicRooms : public RealmResponse {
public:
    ResGetPublicRooms(void* context);
    ~ResGetPublicRooms();
    void unpack(Base::ByteStream::ReadIterator& it);
    char pad20[0x70 - 0x20];         // 0x20
};

// The layout of this response is not known.
class ResGetRoom : public RealmResponse {
public:
    ResGetRoom(void* context);
    ~ResGetRoom();
    void unpack(Base::ByteStream::ReadIterator& it);
    char pad20[0x58 - 0x20];         // 0x20
};

// The layout of this response is not known.
class ResCreatePrivateRoom : public RealmResponse {
public:
    ResCreatePrivateRoom(void* context);
    ~ResCreatePrivateRoom();
    void unpack(Base::ByteStream::ReadIterator& it);
    char pad20[0x58 - 0x20];         // 0x20
};

// The layout of this response is not known.
class ResEnterRoom : public RealmResponse {
public:
    ResEnterRoom(void* context);
    ~ResEnterRoom();
    void unpack(Base::ByteStream::ReadIterator& it);
    char pad20[0x58 - 0x20];         // 0x20
};

// The layout of this response is not known.
class ResMatchGame : public RealmResponse {
public:
    ResMatchGame(void* context);
    ~ResMatchGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    char pad20[0x80 - 0x20];         // 0x20
};

// The layout of this response is not known.
class ResGetUserStats : public RealmResponse {
public:
    ResGetUserStats(void* context);
    ~ResGetUserStats();
    void unpack(Base::ByteStream::ReadIterator& it);
    char pad20[0x68 - 0x20];         // 0x20
};

class MatchGameAttrs;

// The layout of this request is not known.
class ReqCreatePublicGame : public GenericAPI::GenericRequest {
public:
    ReqCreatePublicGame(unsigned int session, const WString& a1, short a2, unsigned int a3, unsigned int a4, unsigned int a5, const unsigned short* a6, const MatchGameAttrs& a7, const unsigned short* a8);
    ~ReqCreatePublicGame();
    void pack(Base::ByteStream& stream);
    char pad18[0x40 - 0x18];         // 0x18
};

// The layout of this request is not known.
class ReqMatchGame : public GenericAPI::GenericRequest {
public:
    ReqMatchGame(unsigned int session, const WString& a1, short a2, unsigned int a3, unsigned int a4, unsigned int a9, const MatchGameAttrs& a5, bool a6, unsigned int a7, unsigned int a8);
    ~ReqMatchGame();
    void pack(Base::ByteStream& stream);
    char pad18[0x48 - 0x18];         // 0x18
};

// The layout of this request is not known.
class ReqUpdateGameData : public GenericAPI::GenericRequest {
public:
    ReqUpdateGameData(unsigned int session, const WString& a1, const unsigned char* a2, unsigned int a3);
    ~ReqUpdateGameData();
    void pack(Base::ByteStream& stream);
    char pad18[0x28 - 0x18];         // 0x18
};

}
