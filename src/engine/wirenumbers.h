// Reading numbers from a message, for the files with the unpack functions of the server's replies.
//
// Numbers travel in the console's own byte order: nothing to convert. Retail's unpack functions store each number back right after reading it, which
// shows that something of the kind was here (a single byte is not stored back: see NotifyFriendStatus); its name is a guess. Accepted by the owner for
// 34 unpack functions, 2026-12-28 (docs/progress-log.md). Not part of bytestream.h: three functions of files that do not need it change with it there.
#pragma once

#include "bytestream.h"

namespace Base {

template <class T>
inline T fromWire(T v) { return v; }

inline void get(ByteStream::ReadIterator& it, short& v)
{
    it.stream->get(&v, it, sizeof(v));
    it.pos += sizeof(v);
    v = fromWire(v);
}

inline void get(ByteStream::ReadIterator& it, unsigned short& v)
{
    it.stream->get(&v, it, sizeof(v));
    it.pos += sizeof(v);
    v = fromWire(v);
}

inline void get(ByteStream::ReadIterator& it, int& v)
{
    it.stream->get(&v, it, sizeof(v));
    it.pos += sizeof(v);
    v = fromWire(v);
}

inline void get(ByteStream::ReadIterator& it, unsigned int& v)
{
    it.stream->get(&v, it, sizeof(v));
    it.pos += sizeof(v);
    v = fromWire(v);
}

}
