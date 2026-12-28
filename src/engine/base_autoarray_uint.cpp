// Base::AutoArray<unsigned int>.
#include "sgivector_impl.h"
#include "bytestream.h"

namespace Base {

inline void put(ByteStream& stream, unsigned int v)
{
    stream.put(&v, sizeof(v));
}

}

#include "autoarray.h"

template void Base::AutoArray<unsigned int>::pack(Base::ByteStream&) const;
template Base::AutoArray<unsigned int>::~AutoArray();

#ifdef NONMATCHING
// unpack: retail stores the count back to its stack slot after reading
// it (see realmservice_messages.cpp).
template class Base::AutoArray<unsigned int>;
#endif
