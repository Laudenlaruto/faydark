// Base::AutoArray<unsigned int>.
#include "sgivector_impl.h"
#include "bytestream.h"
#include "wirenumbers.h"

namespace Base {

inline void put(ByteStream& stream, unsigned int v)
{
    stream.put(&v, sizeof(v));
}

}

#include "autoarray.h"

template void Base::AutoArray<unsigned int>::pack(Base::ByteStream&) const;
template Base::AutoArray<unsigned int>::~AutoArray();
template void Base::AutoArray<unsigned int>::unpack(Base::ByteStream::ReadIterator&);
