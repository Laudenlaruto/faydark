// The RealmService messages (the online lobby protocol) built on GenericAPI's bases. Members are named by
// offset: their meaning is not known. Messages with lists or nested records are not declared yet.
#pragma once
#include "genericapi.h"

namespace RealmService {

class RealmResponse : public GenericAPI::GenericResponse {
public:
    int fC;                     // 0x0C
    char pad10[0x10];           // 0x10
};
class ReqAddBan : public GenericAPI::GenericRequest {
public:
    ~ReqAddBan();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqAddFriend : public GenericAPI::GenericRequest {
public:
    ~ReqAddFriend();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqAddIgnore : public GenericAPI::GenericRequest {
public:
    ~ReqAddIgnore();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqAddInvite : public GenericAPI::GenericRequest {
public:
    ~ReqAddInvite();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqAddRoomModerator : public GenericAPI::GenericRequest {
public:
    ~ReqAddRoomModerator();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqCancelGame : public GenericAPI::GenericRequest {
public:
    ~ReqCancelGame();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ReqChangeEmail : public GenericAPI::GenericRequest {
public:
    ~ReqChangeEmail();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqChangePassword : public GenericAPI::GenericRequest {
public:
    ~ReqChangePassword();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqConsumeKey : public GenericAPI::GenericRequest {
public:
    ~ReqConsumeKey();
    void pack(Base::ByteStream& stream);
    String str1C;               // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqCreateAccount : public GenericAPI::GenericRequest {
public:
    ~ReqCreateAccount();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
    WString str28;              // 0x28
};

class ReqCreateAvatar : public GenericAPI::GenericRequest {
public:
    ~ReqCreateAvatar();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ReqCreatePrivateGame : public GenericAPI::GenericRequest {
public:
    ~ReqCreatePrivateGame();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqCreatePrivateRoom : public GenericAPI::GenericRequest {
public:
    ~ReqCreatePrivateRoom();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqDestroyAvatar : public GenericAPI::GenericRequest {
public:
    ~ReqDestroyAvatar();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ReqDoClientDiscovery : public GenericAPI::GenericRequest {
public:
    ~ReqDoClientDiscovery();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    int f20;                    // 0x20
    WString str24;              // 0x24
};

class ReqEnterRoom : public GenericAPI::GenericRequest {
public:
    ~ReqEnterRoom();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqGetEncryptionKey : public GenericAPI::GenericRequest {
public:
    ~ReqGetEncryptionKey();
    void pack(Base::ByteStream& stream);
    String str1C;               // 0x1C
};

class ReqGetGame : public GenericAPI::GenericRequest {
public:
    ~ReqGetGame();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqGetPublicRooms : public GenericAPI::GenericRequest {
public:
    ~ReqGetPublicRooms();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ReqGetRealmStats : public GenericAPI::GenericRequest {
public:
    ~ReqGetRealmStats();
    void pack(Base::ByteStream& stream);
};

class ReqGetRealmTime : public GenericAPI::GenericRequest {
public:
    ~ReqGetRealmTime();
    void pack(Base::ByteStream& stream);
};

class ReqGetRoom : public GenericAPI::GenericRequest {
public:
    ~ReqGetRoom();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqGetRules : public GenericAPI::GenericRequest {
public:
    ~ReqGetRules();
    void pack(Base::ByteStream& stream);
    String str1C;               // 0x1C
    String str20;               // 0x20
};

class ReqGetServerAddress : public GenericAPI::GenericRequest {
public:
    ~ReqGetServerAddress();
    void pack(Base::ByteStream& stream);
};

class ReqGetUserInfo : public GenericAPI::GenericRequest {
public:
    ~ReqGetUserInfo();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ReqGetUserStats : public GenericAPI::GenericRequest {
public:
    ~ReqGetUserStats();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ReqKickAvatar : public GenericAPI::GenericRequest {
public:
    ~ReqKickAvatar();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqLeaveRoom : public GenericAPI::GenericRequest {
public:
    ~ReqLeaveRoom();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqLogin : public GenericAPI::GenericRequest {
public:
    ~ReqLogin();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqLogout : public GenericAPI::GenericRequest {
public:
    ~ReqLogout();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ReqModifyRoomBanner : public GenericAPI::GenericRequest {
public:
    ~ReqModifyRoomBanner();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqRemoveBan : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveBan();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqRemoveFriend : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveFriend();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqRemoveIgnore : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveIgnore();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
};

class ReqRemoveInvite : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveInvite();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqRemoveRoomModerator : public GenericAPI::GenericRequest {
public:
    ~ReqRemoveRoomModerator();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqRoundTrip : public GenericAPI::GenericRequest {
public:
    ~ReqRoundTrip();
    void pack(Base::ByteStream& stream);
};

class ReqSendInstantMessage : public GenericAPI::GenericRequest {
public:
    ~ReqSendInstantMessage();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqSendRoomMessage : public GenericAPI::GenericRequest {
public:
    ~ReqSendRoomMessage();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
    WString str20;              // 0x20
    WString str24;              // 0x24
};

class ReqTouchSession : public GenericAPI::GenericRequest {
public:
    ~ReqTouchSession();
    void pack(Base::ByteStream& stream);
    WString str1C;              // 0x1C
};

class ResAddBan : public RealmResponse {
public:
    ~ResAddBan();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResAddFriend : public RealmResponse {
public:
    ~ResAddFriend();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResAddIgnore : public RealmResponse {
public:
    ~ResAddIgnore();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResAddInvite : public RealmResponse {
public:
    ~ResAddInvite();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResAddRoomModerator : public RealmResponse {
public:
    ~ResAddRoomModerator();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResCancelGame : public RealmResponse {
public:
    ~ResCancelGame();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResChangeEmail : public RealmResponse {
public:
    ~ResChangeEmail();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResChangePassword : public RealmResponse {
public:
    ~ResChangePassword();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResConsumeKey : public RealmResponse {
public:
    ~ResConsumeKey();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
};

class ResCreateAccount : public RealmResponse {
public:
    ~ResCreateAccount();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
};

class ResCreatePrivateGame : public RealmResponse {
public:
    ~ResCreatePrivateGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
};

class ResCreatePublicGame : public RealmResponse {
public:
    ~ResCreatePublicGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
};

class ResDestroyAvatar : public RealmResponse {
public:
    ~ResDestroyAvatar();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResDoClientDiscovery : public RealmResponse {
public:
    ~ResDoClientDiscovery();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
};

class ResGetGame : public RealmResponse {
public:
    ~ResGetGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
    WString str24;              // 0x24
    int f28;                    // 0x28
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
};

class ResGetRealmTime : public RealmResponse {
public:
    ~ResGetRealmTime();
    void unpack(Base::ByteStream::ReadIterator& it);
    int f20;                    // 0x20
};

class ResGetRules : public RealmResponse {
public:
    ~ResGetRules();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
};

class ResGetServerAddress : public RealmResponse {
public:
    ~ResGetServerAddress();
    void unpack(Base::ByteStream::ReadIterator& it);
    String str20;               // 0x20
    int f24;                    // 0x24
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
};

class ResKickAvatar : public RealmResponse {
public:
    ~ResKickAvatar();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResLeaveRoom : public RealmResponse {
public:
    ~ResLeaveRoom();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResLogin : public RealmResponse {
public:
    ~ResLogin();
    void unpack(Base::ByteStream::ReadIterator& it);
    WString str20;              // 0x20
};

class ResLogout : public RealmResponse {
public:
    ~ResLogout();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResModifyRoomBanner : public RealmResponse {
public:
    ~ResModifyRoomBanner();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResRecordGameOutcome : public RealmResponse {
public:
    ~ResRecordGameOutcome();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResRemoveBan : public RealmResponse {
public:
    ~ResRemoveBan();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResRemoveFriend : public RealmResponse {
public:
    ~ResRemoveFriend();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResRemoveIgnore : public RealmResponse {
public:
    ~ResRemoveIgnore();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResRemoveInvite : public RealmResponse {
public:
    ~ResRemoveInvite();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResRemoveRoomModerator : public RealmResponse {
public:
    ~ResRemoveRoomModerator();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResRoundTrip : public RealmResponse {
public:
    ~ResRoundTrip();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResSendInstantMessage : public RealmResponse {
public:
    ~ResSendInstantMessage();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResSendRoomMessage : public RealmResponse {
public:
    ~ResSendRoomMessage();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResStartGame : public RealmResponse {
public:
    ~ResStartGame();
    void unpack(Base::ByteStream::ReadIterator& it);
    int f20;                    // 0x20
};

class ResTouchSession : public RealmResponse {
public:
    ~ResTouchSession();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class ResUpdateGameData : public RealmResponse {
public:
    ~ResUpdateGameData();
    void unpack(Base::ByteStream::ReadIterator& it);
};

class NotifyForcedLogout : public GenericAPI::GenericMessage {
public:
    ~NotifyForcedLogout();
};

}
