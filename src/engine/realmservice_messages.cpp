// The RealmService requests and responses: destructors and serializers.
#include "realmservice.h"

namespace RealmService {
void ReqGetEncryptionKey::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, 9);
}

void ReqGetServerAddress::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, 9);
}

void ReqAddBan::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqAddInvite::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqAddRoomModerator::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str24);
    Base::put(stream, str20);
}

void ReqConsumeKey::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqCreateAccount::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
    Base::put(stream, str28);
}

void ReqCreatePrivateGame::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqDoClientDiscovery::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, f20);
    Base::put(stream, str24);
}

void ReqKickAvatar::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqModifyRoomBanner::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqRemoveBan::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqRemoveInvite::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqRemoveRoomModerator::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqSendInstantMessage::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqSendRoomMessage::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqChangePassword::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqChangeEmail::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
    Base::put(stream, str24);
}

void ReqAddFriend::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqAddIgnore::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqCancelGame::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

void ReqCreateAvatar::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

void ReqCreatePrivateRoom::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqDestroyAvatar::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

void ReqEnterRoom::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqGetGame::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqGetPublicRooms::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

void ReqGetRealmStats::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
}

void ReqGetRealmTime::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
}

void ReqGetRoom::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqGetUserInfo::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

void ReqGetUserStats::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

void ReqLeaveRoom::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqLogin::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqLogout::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

void ReqRemoveFriend::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqRemoveIgnore::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}

void ReqRoundTrip::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
}

void ReqTouchSession::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
}

#ifdef NONMATCHING
// Retail calls Base::put for these strings out of line; the other serializers inline the same helper.
void ReqGetRules::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, str20);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResGetServerAddress::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
    Base::get(it, f24);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResTouchSession::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResAddBan::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResAddFriend::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResAddIgnore::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResAddInvite::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResAddRoomModerator::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResCancelGame::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResConsumeKey::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResCreateAccount::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResCreatePrivateGame::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
    Base::get(it, f24);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResCreatePublicGame::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
    Base::get(it, f24);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResDestroyAvatar::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResDoClientDiscovery::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
    Base::get(it, f24);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResGetGame::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
    Base::get(it, str24);
    Base::get(it, f28);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResGetRealmStats::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, f20);
    Base::get(it, f24);
    Base::get(it, f28);
    Base::get(it, f2C);
    Base::get(it, f30);
    Base::get(it, f34);
    Base::get(it, f38);
    Base::get(it, f3C);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResGetRealmTime::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, f20);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResGetUserInfo::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, f20);
    Base::get(it, f24);
    Base::get(it, f28);
    Base::get(it, f2C);
    Base::get(it, str30);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResKickAvatar::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResLeaveRoom::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResLogin::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResLogout::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResModifyRoomBanner::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResRecordGameOutcome::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResRemoveBan::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResRemoveFriend::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResRemoveIgnore::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResRemoveInvite::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResRemoveRoomModerator::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResRoundTrip::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResSendInstantMessage::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResSendRoomMessage::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResStartGame::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, f20);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResChangePassword::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResChangeEmail::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResGetRules::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches only if get() ends with `v = fromWire(v)`, an identity inline for the type read (see
// docs/progress-log.md). Plain get() leaves the store-back out.
void ResUpdateGameData::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
}
#endif

NotifyForcedLogout::~NotifyForcedLogout() {}

ReqGetEncryptionKey::~ReqGetEncryptionKey() {}

ReqGetServerAddress::~ReqGetServerAddress() {}

ReqCreateAvatar::~ReqCreateAvatar() {}

ResCreatePrivateGame::~ResCreatePrivateGame() {}

ResGetRules::~ResGetRules() {}

ReqAddBan::~ReqAddBan() {}

ReqAddFriend::~ReqAddFriend() {}

ReqAddIgnore::~ReqAddIgnore() {}

ReqAddInvite::~ReqAddInvite() {}

ReqAddRoomModerator::~ReqAddRoomModerator() {}

ReqCancelGame::~ReqCancelGame() {}

ResGetServerAddress::~ResGetServerAddress() {}

ReqConsumeKey::~ReqConsumeKey() {}

ReqCreateAccount::~ReqCreateAccount() {}

ReqCreatePrivateGame::~ReqCreatePrivateGame() {}

ReqCreatePrivateRoom::~ReqCreatePrivateRoom() {}

ReqDestroyAvatar::~ReqDestroyAvatar() {}

ReqDoClientDiscovery::~ReqDoClientDiscovery() {}

ReqEnterRoom::~ReqEnterRoom() {}

ReqGetGame::~ReqGetGame() {}

ReqGetPublicRooms::~ReqGetPublicRooms() {}

ReqGetRealmStats::~ReqGetRealmStats() {}

ReqGetRealmTime::~ReqGetRealmTime() {}

ReqGetRoom::~ReqGetRoom() {}

ReqGetUserInfo::~ReqGetUserInfo() {}

ReqGetUserStats::~ReqGetUserStats() {}

ReqKickAvatar::~ReqKickAvatar() {}

ReqLeaveRoom::~ReqLeaveRoom() {}

ReqLogin::~ReqLogin() {}

ReqLogout::~ReqLogout() {}

ReqModifyRoomBanner::~ReqModifyRoomBanner() {}

ReqRemoveBan::~ReqRemoveBan() {}

ReqRemoveFriend::~ReqRemoveFriend() {}

ReqRemoveIgnore::~ReqRemoveIgnore() {}

ReqRemoveInvite::~ReqRemoveInvite() {}

ReqRemoveRoomModerator::~ReqRemoveRoomModerator() {}

ReqRoundTrip::~ReqRoundTrip() {}

ReqSendInstantMessage::~ReqSendInstantMessage() {}

ReqSendRoomMessage::~ReqSendRoomMessage() {}

ReqTouchSession::~ReqTouchSession() {}

ReqChangePassword::~ReqChangePassword() {}

ReqChangeEmail::~ReqChangeEmail() {}

ReqGetRules::~ReqGetRules() {}

ResTouchSession::~ResTouchSession() {}

ResAddBan::~ResAddBan() {}

ResAddFriend::~ResAddFriend() {}

ResAddIgnore::~ResAddIgnore() {}

ResAddInvite::~ResAddInvite() {}

ResAddRoomModerator::~ResAddRoomModerator() {}

ResCancelGame::~ResCancelGame() {}

ResConsumeKey::~ResConsumeKey() {}

ResCreateAccount::~ResCreateAccount() {}

ResCreatePublicGame::~ResCreatePublicGame() {}

ResDestroyAvatar::~ResDestroyAvatar() {}

ResDoClientDiscovery::~ResDoClientDiscovery() {}

ResGetGame::~ResGetGame() {}

ResGetRealmStats::~ResGetRealmStats() {}

ResGetRealmTime::~ResGetRealmTime() {}

ResGetUserInfo::~ResGetUserInfo() {}

ResKickAvatar::~ResKickAvatar() {}

ResLeaveRoom::~ResLeaveRoom() {}

ResLogin::~ResLogin() {}

ResLogout::~ResLogout() {}

ResModifyRoomBanner::~ResModifyRoomBanner() {}

ResRecordGameOutcome::~ResRecordGameOutcome() {}

ResRemoveBan::~ResRemoveBan() {}

ResRemoveFriend::~ResRemoveFriend() {}

ResRemoveIgnore::~ResRemoveIgnore() {}

ResRemoveInvite::~ResRemoveInvite() {}

ResRemoveRoomModerator::~ResRemoveRoomModerator() {}

ResRoundTrip::~ResRoundTrip() {}

ResSendInstantMessage::~ResSendInstantMessage() {}

ResSendRoomMessage::~ResSendRoomMessage() {}

ResStartGame::~ResStartGame() {}

ResChangePassword::~ResChangePassword() {}

ResChangeEmail::~ResChangeEmail() {}

ResUpdateGameData::~ResUpdateGameData() {}

}
