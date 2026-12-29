// RealmService: requests to the online service, three of their constructors and the packing of one.
#include "realmgateway_core.h"

namespace Base {
void put(ByteStream& stream, const String& s);

template <class T>
inline void put(ByteStream& stream, T v)
{
    stream.put(&v, sizeof(v));
}
}

namespace RealmService {

ReqAddRoomModerator::ReqAddRoomModerator(unsigned int session, const WString& a1C, const unsigned short* a24, const unsigned short* a20)
    : GenericRequest(4), session(session), text1C(a1C), text20(a20), text24(a24)
{
}

ReqCreatePrivateGame::ReqCreatePrivateGame(unsigned int session, const WString& a1C, const unsigned short* a20, const unsigned short* a24)
    : GenericRequest(8), session(session), text1C(a1C), text20(a20)
{
    if (a24)
        text24 = a24;
}

ReqDoClientDiscovery::ReqDoClientDiscovery(unsigned int session, const WString& a1C, int a20, const unsigned short* a24)
    : GenericRequest(37), session(session), text1C(a1C), f20(a20)
{
    if (a24)
        text24 = a24;
}

void ReqGetRules::pack(Base::ByteStream& stream)
{
    Base::put(stream, type);
    Base::put(stream, track);
    Base::put(stream, session);
    Base::put(stream, text1C);
    Base::put(stream, text20);
}

}
