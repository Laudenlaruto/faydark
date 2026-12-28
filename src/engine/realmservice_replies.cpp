// Replies of RealmService that hold more than numbers and strings.
#define BASICSTRING_ASSIGN
#define SGIALLOC_INLINE
#include "sgivector_impl.h"
#include "sgialloc_impl.h"
#include "wirenumbers.h"        // first: unpackHeader() reads numbers too
#include "genericapi.h"
#include "autoarray.h"
#include "userstats.h"

namespace RealmService {

class RealmResponse : public GenericAPI::GenericResponse {
public:
    RealmResponse(short type, void* context) : GenericAPI::GenericResponse(type, 1, context) {}

    int fC;                     // 0x0C
    long f10;                   // 0x10
    long f18;                   // 0x18
};

class ResGetEncryptionKey : public RealmResponse {
public:
    ResGetEncryptionKey(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    String key;                 // 0x20
};

class ResGetUserStats : public RealmResponse {
public:
    ResGetUserStats(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    UserStats own;              // 0x20
    Base::AutoArray<UserStats> others;  // 0x54
};

void ResGetEncryptionKey::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    int size;
    Base::get(it, size);
    if (size > 0) {
        char* data = new char[size];
        if (data) {
            unsigned long length = (unsigned int)size;
            it.stream->get(data, it, length);
            it.pos += length;
            key.assign(data, size);
            delete data;
        }
    }
}

void ResGetUserStats::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, own);
    others.unpack(it);
}

}

template class Base::AutoArray<RealmService::UserStats>;
