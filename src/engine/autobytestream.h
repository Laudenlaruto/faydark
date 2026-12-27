// Base::AutoByteStream, the list of a message's serialized members.
#pragma once

#include "autovariablebase.h"

namespace Base {

class AutoByteStream {
public:
    AutoByteStream();
    virtual ~AutoByteStream() {}

    void addVariable(AutoVariableBase& variable);
    int getItemCount() const;
    void pack(ByteStream& stream) const;
    void unpack(ByteStream::ReadIterator& it);

    vector<AutoVariableBase*, allocator<AutoVariableBase*> > variables;  // 0x00, vtable at 0x0C
};

}
