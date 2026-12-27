// The base of AutoByteStream's registered message members.
#pragma once

#include "bytestream.h"

namespace Base {

class AutoVariableBase {
public:
    AutoVariableBase();
    virtual ~AutoVariableBase();
    virtual void pack(ByteStream& stream) const = 0;
    virtual void unpack(ByteStream::ReadIterator& it) = 0;
};

}
