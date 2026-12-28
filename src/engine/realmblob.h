// RealmService::Blob, an owned byte buffer carried by messages.
#pragma once

#include "bytestream.h"

namespace RealmService {

class Blob {
public:
    Blob() : data(0), size(0) {}
    Blob(const unsigned char* source, unsigned int length);
    Blob(const Blob& other);
    ~Blob();
    Blob& operator=(const Blob& other);
    unsigned char* data;        // 0x00
    unsigned int size;          // 0x04
};

}
