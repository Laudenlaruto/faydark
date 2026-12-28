// The replies to ReqGetPublicRooms and ReqEnterRoom.
#include "realmservice_rooms.h"

namespace RealmService {

class ResGetPublicRooms : public RealmResponse {
public:
    ResGetPublicRooms(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    Names first;                // 0x20
    NamePointers firstPointers; // 0x2C
    Names second;               // 0x38
    NamePointers secondPointers;    // 0x44
    Base::AutoArray<unsigned int> f50;
    Base::AutoArray<unsigned int> f60;
};

class ResEnterRoom : public RealmResponse {
public:
    ResEnterRoom(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    WString str20;
    WString str24;
    Names first;
    NamePointers firstPointers;
    Names second;
    NamePointers secondPointers;
};

ResGetPublicRooms::ResGetPublicRooms(void* context) : RealmResponse(14, context) {}

void ResGetPublicRooms::unpack(Base::ByteStream::ReadIterator& it)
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
    f50.unpack(it);
    f60.unpack(it);
    populatePtrVector(first, firstPointers);
    populatePtrVector(second, secondPointers);
}

ResEnterRoom::ResEnterRoom(void* context) : RealmResponse(12, context) {}

void ResEnterRoom::unpack(Base::ByteStream::ReadIterator& it)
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
