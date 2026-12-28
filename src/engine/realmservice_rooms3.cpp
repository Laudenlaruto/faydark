// The replies to ReqCreateAvatar and ReqGetRoom.
#include "realmservice_rooms.h"

namespace RealmService {

class ResCreateAvatar : public RealmResponse {
public:
    ResCreateAvatar(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    Names first;                // 0x20
    NamePointers firstPointers; // 0x2C
    Names second;               // 0x38
    NamePointers secondPointers;    // 0x44
};

class ResGetRoom : public RealmResponse {
public:
    ResGetRoom(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    WString str20;
    WString str24;
    Names first;
    NamePointers firstPointers;
    Names second;
    NamePointers secondPointers;
};

ResCreateAvatar::ResCreateAvatar(void* context) : RealmResponse(7, context) {}

void ResCreateAvatar::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    unsigned int count = 0;
    Base::get(it, count);
    for (unsigned int i = 0; i < count; i++) {
        WString name;
        Base::get(it, name);
        first.push_back(name);
    }
    Base::get(it, count);
    for (unsigned int i = 0; i < count; i++) {
        WString name;
        Base::get(it, name);
        second.push_back(name);
    }
    populatePtrVector(first, firstPointers);
    populatePtrVector(second, secondPointers);
}

ResGetRoom::ResGetRoom(void* context) : RealmResponse(17, context) {}

void ResGetRoom::unpack(Base::ByteStream::ReadIterator& it)
{
    unpackHeader(it);
    Base::get(it, fC);
    Base::get(it, str20);
    Base::get(it, str24);
    unsigned int count = 0;
    Base::get(it, count);
    for (unsigned int i = 0; i < count; i++) {
        WString name;
        Base::get(it, name);
        first.push_back(name);
    }
    Base::get(it, count);
    for (unsigned int i = 0; i < count; i++) {
        WString name;
        Base::get(it, name);
        second.push_back(name);
    }
    populatePtrVector(first, firstPointers);
    populatePtrVector(second, secondPointers);
}

}
