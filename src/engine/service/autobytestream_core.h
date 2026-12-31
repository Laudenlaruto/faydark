// Base::AutoByteStream: the values of a message, written and read one after the other. For files with the headers of the C++ library.
#pragma once
#include "bytestream_core.h"

namespace Base {

// One of a message's values.
class AutoVariableBase {
public:
    AutoVariableBase();
    virtual ~AutoVariableBase();
    virtual void pack(ByteStream &to) const = 0;
    virtual void unpack(ByteStream::ReadIterator &from) = 0;
};

// The values of a message.
class AutoByteStream {
public:
    AutoByteStream();
    virtual ~AutoByteStream();
    void addVariable(AutoVariableBase &variable);
    int getItemCount() const;
    void pack(ByteStream &to) const;
    void unpack(ByteStream::ReadIterator &from);

private:
    vector<AutoVariableBase *> variables;   // 0x00
    // The table is at 0x0C.
};

}
