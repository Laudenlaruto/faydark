// Base::ByteStream: small members.
#define BYTESTREAM_GETTERS
#include "service/genericapi_core.h"

namespace Base {

const ByteStream::ReadIterator& ByteStream::begin() const
{
    return first;
}

void ByteStream::clear()
{
    size = 0;
}

int ByteStream::getSize() const
{
    return size;
}

}
