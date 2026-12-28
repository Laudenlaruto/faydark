// RealmService::UserStats, the numbers of a player on the server; the names are not known.
#pragma once

#include "bytestream.h"

namespace RealmService {

class UserStats {
public:
    short level;                // 0x00
    int f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
};

}

namespace Base {
void put(ByteStream& stream, const RealmService::UserStats& value);
void get(ByteStream::ReadIterator& it, RealmService::UserStats& value);
}
