// For the replies of RealmService that hold lists of names: each is kept twice, as strings and as pointers to their text.
#ifndef REALMSERVICE_ROOMS_H
#define REALMSERVICE_ROOMS_H

#define BASICSTRING_ASSIGN
#define BASICSTRING_C_STR
#include "sgivector_impl.h"
#include "wirenumbers.h"        // first: unpackHeader() reads numbers too
#include "genericapi.h"
#include "autoarray.h"
#include "realmblob.h"

namespace Base {
inline void put(ByteStream& stream, unsigned int v)
{
    stream.put(&v, sizeof(v));
}

void get(ByteStream::ReadIterator& it, RealmService::Blob& value);
}

namespace RealmService {

class RealmResponse : public GenericAPI::GenericResponse {
public:
    RealmResponse(short type, void* context) : GenericAPI::GenericResponse(type, 1, context) {}

    void populatePtrVector(vector<WString, allocator<WString> >& strings, vector<const unsigned short*, allocator<const unsigned short*> >& pointers);

    int fC;                     // 0x0C
    long f10;                   // 0x10
    long f18;                   // 0x18
};

typedef vector<WString, allocator<WString> > Names;
typedef vector<const unsigned short*, allocator<const unsigned short*> > NamePointers;

}

#endif
