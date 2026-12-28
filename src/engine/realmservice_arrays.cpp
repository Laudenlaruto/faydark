// The serialized lists of the RealmService messages.
#include "sgivector_impl.h"
#include "wirenumbers.h"        // first: unpackHeader() reads numbers too
#include "realmattrs.h"
#include "autoarray.h"

namespace Base {
void get(ByteStream::ReadIterator& it, RealmService::GameAttrs& value);
void get(ByteStream::ReadIterator& it, RealmService::GameStats& value);
}

using namespace RealmService;

template void Base::AutoArray<Player>::pack(Base::ByteStream&) const;
template void Base::AutoArray<GameStats>::pack(Base::ByteStream&) const;
template void Base::AutoArray<GameAttrs>::pack(Base::ByteStream&) const;
template void Base::AutoArray<MatchGameNode>::pack(Base::ByteStream&) const;
template void Base::AutoArray<Player>::unpack(Base::ByteStream::ReadIterator&);
template void Base::AutoArray<GameStats>::unpack(Base::ByteStream::ReadIterator&);
template void Base::AutoArray<GameAttrs>::unpack(Base::ByteStream::ReadIterator&);
template Base::AutoArray<Player>::~AutoArray();
template Base::AutoArray<GameStats>::~AutoArray();
template Base::AutoArray<GameAttrs>::~AutoArray();
template Base::AutoArray<MatchGameNode>::~AutoArray();
template Base::AutoArray<GameAttrsNode>::~AutoArray();
template Base::AutoArray<GameStatsNode>::~AutoArray();
