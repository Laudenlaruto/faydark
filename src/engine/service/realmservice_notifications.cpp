// RealmService: what the server says by itself. The constructors read it from the message.
#include "realmgateway_core.h"

namespace Base {
void get(ByteStream::ReadIterator& it, WString& s);
void get(ByteStream::ReadIterator& it, String& s);

// A bool is one byte on the wire.
inline void get(ByteStream::ReadIterator& it, bool& v)
{
    it.stream->get(&v, it, sizeof(char));
    it.pos += sizeof(char);
}
}

namespace RealmService {

NotifyAddBanAvatar::NotifyAddBanAvatar(Base::ByteStream::ReadIterator& it)
    : GenericMessage(42)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyAddBanRoom::NotifyAddBanRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(43)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyAddInviteAvatar::NotifyAddInviteAvatar(Base::ByteStream::ReadIterator& it)
    : GenericMessage(44)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyAddInviteRoom::NotifyAddInviteRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(45)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyEnterRoom::NotifyEnterRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(46)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyInstantMessage::NotifyInstantMessage(Base::ByteStream::ReadIterator& it)
    : GenericMessage(48)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyKickAvatar::NotifyKickAvatar(Base::ByteStream::ReadIterator& it)
    : GenericMessage(49)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyKickRoom::NotifyKickRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(50)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyLeaveRoom::NotifyLeaveRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(51)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyModeratorAddedAvatar::NotifyModeratorAddedAvatar(Base::ByteStream::ReadIterator& it)
    : GenericMessage(52)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyModeratorAddedRoom::NotifyModeratorAddedRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(53)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyModeratorRemovedAvatar::NotifyModeratorRemovedAvatar(Base::ByteStream::ReadIterator& it)
    : GenericMessage(54)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyModeratorRemovedRoom::NotifyModeratorRemovedRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(55)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyRemoveBanAvatar::NotifyRemoveBanAvatar(Base::ByteStream::ReadIterator& it)
    : GenericMessage(56)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyRemoveBanRoom::NotifyRemoveBanRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(57)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyRemoveInviteAvatar::NotifyRemoveInviteAvatar(Base::ByteStream::ReadIterator& it)
    : GenericMessage(58)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyRemoveInviteRoom::NotifyRemoveInviteRoom(Base::ByteStream::ReadIterator& it)
    : GenericMessage(59)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyRoomBanner::NotifyRoomBanner(Base::ByteStream::ReadIterator& it)
    : GenericMessage(60)
{
    Base::get(it, text8);
    Base::get(it, textC);
}

NotifyRoomMessage::NotifyRoomMessage(Base::ByteStream::ReadIterator& it)
    : GenericMessage(61)
{
    Base::get(it, text8);
    Base::get(it, textC);
    Base::get(it, text10);
}

NotifyGameDiscovered::NotifyGameDiscovered(Base::ByteStream::ReadIterator& it)
    : GenericMessage(62)
{
    Base::get(it, host);
    Base::get(it, port);
}

NotifyClientReqConnect::NotifyClientReqConnect(Base::ByteStream::ReadIterator& it)
    : GenericMessage(63)
{
    Base::get(it, host);
    Base::get(it, port);
}

NotifyClientDiscovered::NotifyClientDiscovered(Base::ByteStream::ReadIterator& it)
    : GenericMessage(64)
{
    Base::get(it, host);
    Base::get(it, port);
}

NotifyFriendStatus::NotifyFriendStatus(Base::ByteStream::ReadIterator& it)
    : GenericMessage(47)
{
    Base::get(it, text8);
    Base::get(it, fC);
}

NotifyForcedLogout::NotifyForcedLogout(Base::ByteStream::ReadIterator& it)
    : GenericMessage(65)
{
    Base::get(it, reason);
}

}
