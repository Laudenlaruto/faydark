// GenericAPI: the engine's request/response messages, which the RealmService messages are built on.
// Members are named by offset: their meaning is not known.
#pragma once

#pragma interface
#include "bytestream.h"

namespace GenericAPI {

class GenericMessage {
public:
    short type;                 // 0x00
    virtual ~GenericMessage() {}
};

class GenericRequest : public GenericMessage {
public:
    virtual ~GenericRequest() {}
    virtual void pack(Base::ByteStream& stream) = 0;

    void packHeader(Base::ByteStream& stream)
    {
        Base::put(stream, type);
        Base::put(stream, f8);
        Base::put(stream, f18);
    }

    int f8;                     // 0x08
    char padC[0x18 - 0xC];      // 0x0C
    int f18;                    // 0x18
};

class GenericResponse : public GenericMessage {
public:
    virtual ~GenericResponse() {}
    virtual void unpack(Base::ByteStream::ReadIterator& it) = 0;

    void unpackHeader(Base::ByteStream::ReadIterator& it)
    {
        Base::get(it, type);
        Base::get(it, f8);
    }

    int f8;                     // 0x08
};

}
