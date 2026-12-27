// Base::AutoArray, a serialized list: the message member that carries a count followed by that many values.
// AutoArray needs the vector and the element serializers declared before it is instantiated.
#pragma once

#include "autovariablebase.h"

namespace Base {

template <class T>
class AutoArray : public AutoVariableBase {
public:
    virtual ~AutoArray() {}

    virtual void pack(ByteStream& stream) const
    {
        put(stream, (int)values.size());
        for (const T* p = values.begin(); p != values.end(); ++p) {
            T value = *p;
            put(stream, value);
        }
    }

    virtual void unpack(ByteStream::ReadIterator& it)
    {
        unsigned int n;
        get(it, n);
        T value;
        if (n > 1024)
            n = 0;
        for (unsigned int i = 0; i < n; i++) {
            get(it, value);
            values.push_back(value);
        }
    }

    vector<T, allocator<T> > values;    // 0x04
};

}
