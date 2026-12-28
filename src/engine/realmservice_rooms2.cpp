// The replies to ReqCreatePrivateRoom and ReqMatchGame.
#include "realmservice_rooms.h"

namespace RealmService {

class ResCreatePrivateRoom : public RealmResponse {
public:
    ResCreatePrivateRoom(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    WString str20;              // 0x20
    WString str24;              // 0x24
    Names first;                // 0x28
    NamePointers firstPointers; // 0x34
    Names second;               // 0x40
    NamePointers secondPointers;    // 0x4C
};

class ResMatchGame : public RealmResponse {
public:
    ResMatchGame(void* context);
    void unpack(Base::ByteStream::ReadIterator& it);

    Names first;                // 0x20
    NamePointers firstPointers; // 0x2C
    Names second;               // 0x38
    NamePointers secondPointers;    // 0x44
    Names third;                // 0x50
    NamePointers thirdPointers; // 0x5C
    vector<int, allocator<int> > numbers;   // 0x68
    vector<Blob, allocator<Blob> > data;    // 0x74
};

ResCreatePrivateRoom::ResCreatePrivateRoom(void* context) : RealmResponse(9, context) {}

void ResCreatePrivateRoom::unpack(Base::ByteStream::ReadIterator& it)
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

ResMatchGame::ResMatchGame(void* context) : RealmResponse(24, context) {}

void ResMatchGame::unpack(Base::ByteStream::ReadIterator& it)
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
    Base::get(it, count);
    for (unsigned int i = 0; i < count; i++) {
        WString name;
        Base::get(it, name);
        third.push_back(name);
    }
    Base::get(it, count);
    for (unsigned int i = 0; i < count; i++) {
        int number = 0;
        Base::get(it, number);
        numbers.push_back(number);
    }
    Base::get(it, count);
    for (unsigned int i = 0; i < count; i++) {
        Blob blob;
        Base::get(it, blob);
        data.push_back(blob);
    }
    populatePtrVector(first, firstPointers);
    populatePtrVector(second, secondPointers);
    populatePtrVector(third, thirdPointers);
}

}
