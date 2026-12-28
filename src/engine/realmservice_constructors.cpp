// The constructors of the RealmService requests, responses and notifications. They are apart from the destructors because
// GCC 2.96's output depends on the text before a function.
#include "wirenumbers.h"
#include "realmservice.h"

namespace Base {

void get(ByteStream::ReadIterator& it, String& s);

}

namespace RealmService {

NotifyAddBanAvatar::NotifyAddBanAvatar(Base::ByteStream::ReadIterator& it) : GenericMessage(0x2A)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyAddBanRoom::NotifyAddBanRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x2B)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyAddInviteAvatar::NotifyAddInviteAvatar(Base::ByteStream::ReadIterator& it) : GenericMessage(0x2C)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyAddInviteRoom::NotifyAddInviteRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x2D)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyEnterRoom::NotifyEnterRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x2E)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyInstantMessage::NotifyInstantMessage(Base::ByteStream::ReadIterator& it) : GenericMessage(0x30)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyKickAvatar::NotifyKickAvatar(Base::ByteStream::ReadIterator& it) : GenericMessage(0x31)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyKickRoom::NotifyKickRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x32)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyLeaveRoom::NotifyLeaveRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x33)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyModeratorAddedAvatar::NotifyModeratorAddedAvatar(Base::ByteStream::ReadIterator& it) : GenericMessage(0x34)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyModeratorAddedRoom::NotifyModeratorAddedRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x35)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyModeratorRemovedAvatar::NotifyModeratorRemovedAvatar(Base::ByteStream::ReadIterator& it) : GenericMessage(0x36)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyModeratorRemovedRoom::NotifyModeratorRemovedRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x37)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyRemoveBanAvatar::NotifyRemoveBanAvatar(Base::ByteStream::ReadIterator& it) : GenericMessage(0x38)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyRemoveBanRoom::NotifyRemoveBanRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x39)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyRemoveInviteAvatar::NotifyRemoveInviteAvatar(Base::ByteStream::ReadIterator& it) : GenericMessage(0x3A)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyRemoveInviteRoom::NotifyRemoveInviteRoom(Base::ByteStream::ReadIterator& it) : GenericMessage(0x3B)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyRoomBanner::NotifyRoomBanner(Base::ByteStream::ReadIterator& it) : GenericMessage(0x3C)
{
    Base::get(it, str8);
    Base::get(it, strC);
}

NotifyRoomMessage::NotifyRoomMessage(Base::ByteStream::ReadIterator& it) : GenericMessage(0x3D)
{
    Base::get(it, str8);
    Base::get(it, strC);
    Base::get(it, str10);
}

NotifyGameDiscovered::NotifyGameDiscovered(Base::ByteStream::ReadIterator& it) : GenericMessage(0x3E)
{
    Base::get(it, str8);
    Base::get(it, fC);
}

NotifyClientReqConnect::NotifyClientReqConnect(Base::ByteStream::ReadIterator& it) : GenericMessage(0x3F)
{
    Base::get(it, str8);
    Base::get(it, fC);
}

NotifyClientDiscovered::NotifyClientDiscovered(Base::ByteStream::ReadIterator& it) : GenericMessage(0x40)
{
    Base::get(it, str8);
    Base::get(it, fC);
}

NotifyFriendStatus::NotifyFriendStatus(Base::ByteStream::ReadIterator& it) : GenericMessage(0x2F)
{
    Base::get(it, str8);
    Base::get(it, fC);
}

ReqAddBan::ReqAddBan(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqAddFriend::ReqAddFriend(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0x1), f18(a18), str1C(a1C), str20(a20)
{
}

ReqAddIgnore::ReqAddIgnore(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0x2), f18(a18), str1C(a1C), str20(a20)
{
}

ReqAddInvite::ReqAddInvite(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x3), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqAddRoomModerator::ReqAddRoomModerator(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x4), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqConsumeKey::ReqConsumeKey(unsigned int a18, const String& a1C, const WString& a20, const WString& a24)
    : GenericRequest(0x26), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqCreateAccount::ReqCreateAccount(unsigned int a18, const WString& a1C, const WString& a20, const WString& a24, const WString& a28)
    : GenericRequest(0x6), f18(a18), str1C(a1C), str20(a20), str24(a24), str28(a28)
{
}

ReqCreatePrivateGame::ReqCreatePrivateGame(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x8), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqCreatePrivateRoom::ReqCreatePrivateRoom(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0x9), f18(a18), str1C(a1C), str20(a20)
{
}

ReqDoClientDiscovery::ReqDoClientDiscovery(unsigned int a18, const WString& a1C, int a20, const unsigned short* a24)
    : GenericRequest(0x25), f18(a18), str1C(a1C), f20(a20), str24(a24)
{
}

ReqEnterRoom::ReqEnterRoom(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0xC), f18(a18), str1C(a1C), str20(a20)
{
}

ReqGetGame::ReqGetGame(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0xD), f18(a18), str1C(a1C), str20(a20)
{
}

ReqGetRoom::ReqGetRoom(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0x11), f18(a18), str1C(a1C), str20(a20)
{
}

ReqGetUserInfo::ReqGetUserInfo(unsigned int a18, const unsigned short* a1C)
    : GenericRequest(0x12), f18(a18), str1C(a1C)
{
}

ReqGetUserStats::ReqGetUserStats(unsigned int a18, const unsigned short* a1C)
    : GenericRequest(0x13), f18(a18), str1C(a1C)
{
}

ReqKickAvatar::ReqKickAvatar(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x14), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqLeaveRoom::ReqLeaveRoom(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0x15), f18(a18), str1C(a1C), str20(a20)
{
}

ReqModifyRoomBanner::ReqModifyRoomBanner(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x19), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqRemoveBan::ReqRemoveBan(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x1B), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqRemoveFriend::ReqRemoveFriend(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0x1C), f18(a18), str1C(a1C), str20(a20)
{
}

ReqRemoveIgnore::ReqRemoveIgnore(unsigned int a18, const WString& a1C, const unsigned short* a20)
    : GenericRequest(0x1D), f18(a18), str1C(a1C), str20(a20)
{
}

ReqRemoveInvite::ReqRemoveInvite(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x1E), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqRemoveRoomModerator::ReqRemoveRoomModerator(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x1F), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqSendInstantMessage::ReqSendInstantMessage(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x21), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqSendRoomMessage::ReqSendRoomMessage(unsigned int a18, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(0x22), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqChangePassword::ReqChangePassword(unsigned int a18, const WString& a1C, const WString& a20, const WString& a24)
    : GenericRequest(0x28), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqChangeEmail::ReqChangeEmail(unsigned int a18, const WString& a1C, const WString& a20, const WString& a24)
    : GenericRequest(0x29), f18(a18), str1C(a1C), str20(a20), str24(a24)
{
}

ReqGetRules::ReqGetRules(unsigned int a18, const char* a1C, const char* a20)
    : GenericRequest(0x42), f18(a18), str1C(a1C), str20(a20)
{
}

ReqGetEncryptionKey::ReqGetEncryptionKey(unsigned int a18, const String& a1C)
    : GenericRequest(0x27), f18(a18), str1C(a1C)
{
}

ReqGetServerAddress::ReqGetServerAddress(unsigned int a18)
    : GenericRequest(0x43), f18(a18)
{
}

ReqCancelGame::ReqCancelGame(unsigned int a18, const WString& a1C)
    : GenericRequest(0x5), f18(a18), str1C(a1C)
{
}

ReqCreateAvatar::ReqCreateAvatar(unsigned int a18, const WString& a1C)
    : GenericRequest(0x7), f18(a18), str1C(a1C)
{
}

ReqDestroyAvatar::ReqDestroyAvatar(unsigned int a18, const WString& a1C)
    : GenericRequest(0xB), f18(a18), str1C(a1C)
{
}

ReqGetPublicRooms::ReqGetPublicRooms(unsigned int a18, const WString& a1C)
    : GenericRequest(0xE), f18(a18), str1C(a1C)
{
}

ReqGetRealmStats::ReqGetRealmStats(unsigned int a18)
    : GenericRequest(0xF), f18(a18)
{
}

ReqGetRealmTime::ReqGetRealmTime(unsigned int a18)
    : GenericRequest(0x10), f18(a18)
{
}

ReqLogin::ReqLogin(unsigned int a18, const WString& a1C, const WString& a20)
    : GenericRequest(0x16), f18(a18), str1C(a1C), str20(a20)
{
}

ReqLogout::ReqLogout(unsigned int a18, const WString& a1C)
    : GenericRequest(0x17), f18(a18), str1C(a1C)
{
}

ReqRoundTrip::ReqRoundTrip(unsigned int a18)
    : GenericRequest(0x20), f18(a18)
{
}

ReqTouchSession::ReqTouchSession(unsigned int a18, const WString& a1C)
    : GenericRequest(0x24), f18(a18), str1C(a1C)
{
}

ResGetGame::ResGetGame(void* context) : RealmResponse(0xD, context) {}

ResGetServerAddress::ResGetServerAddress(void* context) : RealmResponse(0x43, context) {}

ResTouchSession::ResTouchSession(void* context) : RealmResponse(0x24, context) {}

ResAddBan::ResAddBan(void* context) : RealmResponse(0, context) {}

ResAddFriend::ResAddFriend(void* context) : RealmResponse(0x1, context) {}

ResAddIgnore::ResAddIgnore(void* context) : RealmResponse(0x2, context) {}

ResAddInvite::ResAddInvite(void* context) : RealmResponse(0x3, context) {}

ResAddRoomModerator::ResAddRoomModerator(void* context) : RealmResponse(0x4, context) {}

ResCancelGame::ResCancelGame(void* context) : RealmResponse(0x5, context) {}

ResConsumeKey::ResConsumeKey(void* context) : RealmResponse(0x26, context) {}

ResCreateAccount::ResCreateAccount(void* context) : RealmResponse(0x6, context) {}

ResCreatePrivateGame::ResCreatePrivateGame(void* context) : RealmResponse(0x8, context) {}

ResCreatePublicGame::ResCreatePublicGame(void* context) : RealmResponse(0xA, context) {}

ResDestroyAvatar::ResDestroyAvatar(void* context) : RealmResponse(0xB, context) {}

ResDoClientDiscovery::ResDoClientDiscovery(void* context) : RealmResponse(0x25, context) {}

ResGetRealmStats::ResGetRealmStats(void* context) : RealmResponse(0xF, context) {}

ResGetRealmTime::ResGetRealmTime(void* context) : RealmResponse(0x10, context) {}

ResGetUserInfo::ResGetUserInfo(void* context) : RealmResponse(0x12, context) {}

ResKickAvatar::ResKickAvatar(void* context) : RealmResponse(0x14, context) {}

ResLeaveRoom::ResLeaveRoom(void* context) : RealmResponse(0x15, context) {}

ResLogin::ResLogin(void* context) : RealmResponse(0x16, context) {}

ResLogout::ResLogout(void* context) : RealmResponse(0x17, context) {}

ResModifyRoomBanner::ResModifyRoomBanner(void* context) : RealmResponse(0x19, context) {}

ResRecordGameOutcome::ResRecordGameOutcome(void* context) : RealmResponse(0x1A, context) {}

ResRemoveBan::ResRemoveBan(void* context) : RealmResponse(0x1B, context) {}

ResRemoveFriend::ResRemoveFriend(void* context) : RealmResponse(0x1C, context) {}

ResRemoveIgnore::ResRemoveIgnore(void* context) : RealmResponse(0x1D, context) {}

ResRemoveInvite::ResRemoveInvite(void* context) : RealmResponse(0x1E, context) {}

ResRemoveRoomModerator::ResRemoveRoomModerator(void* context) : RealmResponse(0x1F, context) {}

ResRoundTrip::ResRoundTrip(void* context) : RealmResponse(0x20, context) {}

ResSendInstantMessage::ResSendInstantMessage(void* context) : RealmResponse(0x21, context) {}

ResSendRoomMessage::ResSendRoomMessage(void* context) : RealmResponse(0x22, context) {}

ResStartGame::ResStartGame(void* context) : RealmResponse(0x23, context) {}

ResChangePassword::ResChangePassword(void* context) : RealmResponse(0x28, context) {}

ResChangeEmail::ResChangeEmail(void* context) : RealmResponse(0x29, context) {}

ResGetRules::ResGetRules(void* context) : RealmResponse(0x42, context) {}

ResUpdateGameData::ResUpdateGameData(void* context) : RealmResponse(0x44, context) {}

}
