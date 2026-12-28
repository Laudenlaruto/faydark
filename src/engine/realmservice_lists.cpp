// The lists of nodes of RealmService's attributes and statistics, as they travel.
#define BASICSTRING_ASSIGN
#define SGIALLOC_INLINE
#include "sgivector_impl.h"
#include "sgialloc_impl.h"
#include "wirenumbers.h"
#include "realmattrs.h"
#include "autoarray.h"

namespace RealmService {

// Retail has these expanded here, but not the other members of the nodes.
inline GameStatsNode::GameStatsNode() {}

inline MatchGameNode::MatchGameNode() {}

inline GameAttrsNode::GameAttrsNode() {}

}

namespace Base {

void put(ByteStream& stream, const RealmService::GameAttrsNode& value)
{
    put(stream, value.flag);
    put(stream, value.name);
    put(stream, value.value);
}

void put(ByteStream& stream, const RealmService::GameStatsNode& value)
{
    put(stream, value.name);
    put(stream, value.value);
}

void get(ByteStream::ReadIterator& it, RealmService::GameAttrsNode& value)
{
    get(it, value.flag);
    get(it, value.name);
    get(it, value.value);
}

void get(ByteStream::ReadIterator& it, RealmService::GameStatsNode& value)
{
    get(it, value.name);
    get(it, value.value);
}

// A list travels as an AutoArray.
#define LIST_SERIALIZERS(LIST, NODE)                                        \
void put(ByteStream& stream, const RealmService::LIST& value)               \
{                                                                           \
    AutoArray<RealmService::NODE> list;                                     \
    list.values = value.nodes;                                              \
    list.pack(stream);                                                      \
}                                                                           \
                                                                            \
void get(ByteStream::ReadIterator& it, RealmService::LIST& value)           \
{                                                                           \
    AutoArray<RealmService::NODE> list;                                     \
    list.unpack(it);                                                        \
    value.nodes = list.values;                                              \
}

LIST_SERIALIZERS(MatchGameAttrsImp, MatchGameNode)
LIST_SERIALIZERS(GameAttrsImp, GameAttrsNode)
LIST_SERIALIZERS(GameStatsImp, GameStatsNode)

}
