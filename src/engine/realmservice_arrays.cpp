// The serialized lists of the RealmService messages.
#include "sgivector_impl.h"
#include "realmattrs.h"
#include "autoarray.h"

using namespace RealmService;

template void Base::AutoArray<Player>::pack(Base::ByteStream&) const;
template void Base::AutoArray<GameStats>::pack(Base::ByteStream&) const;
template void Base::AutoArray<GameAttrs>::pack(Base::ByteStream&) const;
template void Base::AutoArray<MatchGameNode>::pack(Base::ByteStream&) const;
template Base::AutoArray<Player>::~AutoArray();
template Base::AutoArray<GameStats>::~AutoArray();
template Base::AutoArray<GameAttrs>::~AutoArray();
template Base::AutoArray<MatchGameNode>::~AutoArray();
template Base::AutoArray<GameAttrsNode>::~AutoArray();
template Base::AutoArray<GameStatsNode>::~AutoArray();

#ifdef NONMATCHING
// unpack: retail stores the count back to its stack slot after
// reading it (and inlines the node constructors). pack of the two node lists: the node copy constructor
// is inlined in retail.
template class Base::AutoArray<Player>;
template class Base::AutoArray<GameStats>;
template class Base::AutoArray<GameAttrs>;
template class Base::AutoArray<MatchGameNode>;
template class Base::AutoArray<GameAttrsNode>;
template class Base::AutoArray<GameStatsNode>;
#endif
