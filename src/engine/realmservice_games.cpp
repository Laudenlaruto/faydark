// Requests of RealmService about games: what a game or a search for one is made of.
#include "wirenumbers.h"
#include "genericapi.h"
#include "realmattrs.h"

namespace Base {

inline void put(ByteStream& stream, unsigned int v)
{
    stream.put(&v, sizeof(v));
}

void put(ByteStream& stream, const RealmService::Blob& value);

}

namespace RealmService {

class ReqCreatePublicGame : public GenericAPI::GenericRequest {
public:
    ReqCreatePublicGame(unsigned int session, const WString& a1C, short a20, unsigned int a24, unsigned int a28, unsigned int a2C, const unsigned short* a30, const MatchGameAttrs& a34, const unsigned short* a3C);
    ~ReqCreatePublicGame();
    void pack(Base::ByteStream& stream);

    unsigned int f18;           // 0x18
    WString str1C;              // 0x1C
    short f20;                  // 0x20
    unsigned int f24;           // 0x24
    unsigned int f28;           // 0x28
    unsigned int f2C;           // 0x2C
    WString str30;              // 0x30
    MatchGameAttrs attrs;       // 0x34
    WString str3C;              // 0x3C
};

class ReqMatchGame : public GenericAPI::GenericRequest {
public:
    ReqMatchGame(unsigned int session, const WString& a1C, short a20, unsigned int a24, unsigned int a28, unsigned int a2C, const MatchGameAttrs& a30, bool a38, unsigned int a3C, unsigned int a40);
    ~ReqMatchGame();
    void pack(Base::ByteStream& stream);

    unsigned int f18;           // 0x18
    WString str1C;              // 0x1C
    short f20;                  // 0x20
    unsigned int f24;           // 0x24
    unsigned int f28;           // 0x28
    unsigned int f2C;           // 0x2C
    MatchGameAttrs attrs;       // 0x30
    bool f38;                   // 0x38
    unsigned int f3C;           // 0x3C
    unsigned int f40;           // 0x40
};

class ReqUpdateGameData : public GenericAPI::GenericRequest {
public:
    ReqUpdateGameData(unsigned int session, const WString& a1C, const unsigned char* data, unsigned int size);
    ~ReqUpdateGameData();
    void pack(Base::ByteStream& stream);

    unsigned int f18;           // 0x18
    WString str1C;              // 0x1C
    Blob data;                  // 0x20
};

ReqCreatePublicGame::ReqCreatePublicGame(unsigned int session, const WString& a1C, short a20, unsigned int a24, unsigned int a28, unsigned int a2C, const unsigned short* a30, const MatchGameAttrs& a34, const unsigned short* a3C)
    : GenericRequest(10), f18(session), str1C(a1C), f20(a20), f24(a24), f28(a28), f2C(a2C), str30(a30), attrs(a34)
{
    if (a3C)
        str3C.assign(a3C);
}

void ReqCreatePublicGame::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, f20);
    Base::put(stream, f24);
    Base::put(stream, f28);
    Base::put(stream, f2C);
    Base::put(stream, str30);
    Base::put(stream, attrs);
    Base::put(stream, str3C);
}

ReqMatchGame::ReqMatchGame(unsigned int session, const WString& a1C, short a20, unsigned int a24, unsigned int a28, unsigned int a2C, const MatchGameAttrs& a30, bool a38, unsigned int a3C, unsigned int a40)
    : GenericRequest(24), f18(session), str1C(a1C), f20(a20), f24(a24), f28(a28), f2C(a2C), attrs(a30), f38(a38), f3C(a3C), f40(a40)
{
}

void ReqMatchGame::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, f20);
    Base::put(stream, f24);
    Base::put(stream, f28);
    Base::put(stream, f2C);
    Base::put(stream, attrs);
    Base::put(stream, f38);
    Base::put(stream, f3C);
    Base::put(stream, f40);
}

ReqUpdateGameData::ReqUpdateGameData(unsigned int session, const WString& a1C, const unsigned char* data, unsigned int size)
    : GenericRequest(68), f18(session), str1C(a1C), data(data, size)
{
}

void ReqUpdateGameData::pack(Base::ByteStream& stream)
{
    packHeader(stream);
    Base::put(stream, f18);
    Base::put(stream, str1C);
    Base::put(stream, data);
}

ReqCreatePublicGame::~ReqCreatePublicGame() {}

ReqMatchGame::~ReqMatchGame() {}

ReqUpdateGameData::~ReqUpdateGameData() {}

}
