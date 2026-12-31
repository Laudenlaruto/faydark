// Base::ByteStream, the growable byte buffer messages are serialized into, and the value helpers the
// serializers inline.
#pragma once

#include "basicstring.h"

namespace Base {

class ByteStream {
public:
    class Data;

    class ReadIterator {
    public:
        int pos;                // 0x00
        ByteStream* stream;     // 0x04
    };

    void put(const void* src, unsigned int n);
    void get(void* dst, ReadIterator& it, unsigned long n) const;
};

// Wide strings are serialized out of line.
void put(ByteStream& stream, const WString& s);
void get(ByteStream::ReadIterator& it, WString& s);

inline void put(ByteStream& stream, short v)
{
    stream.put(&v, sizeof(v));
}

inline void put(ByteStream& stream, int v)
{
    stream.put(&v, sizeof(v));
}

inline void put(ByteStream& stream, const String& s)
{
    put(stream, (int)s.size());
    stream.put(s.data(), s.size());
}

template <class T>
inline void get(ByteStream::ReadIterator& it, T& v)
{
    it.stream->get(&v, it, sizeof(v));
    it.pos += sizeof(v);
}

}
