extern "C" void* memcpy(void*, const void*, __SIZE_TYPE__);
#include "realmattrs.h"

namespace Base {
void put(ByteStream& stream, const RealmService::Blob& value);
void get(ByteStream::ReadIterator& it, RealmService::Blob& value);
}

namespace RealmService {

Blob::Blob(const unsigned char* source, unsigned int length) : data(0), size(length) {
    if (size) {
        data = new unsigned char[size];
        memcpy(data, source, size);
    }
}

Blob::Blob(const Blob& other) : data(0), size(other.size) {
    if (size) {
        data = new unsigned char[size];
        memcpy(data, other.data, size);
    }
}

Blob::~Blob() {
    if (data) {
        delete[] data;
    }
}

Blob& Blob::operator=(const Blob& other) {
    if (this != &other) {
        if (data) {
            delete[] data;
            data = 0;
        }
        size = other.size;
        if (size) {
            data = new unsigned char[size];
            memcpy(data, other.data, size);
        }
    }
    return *this;
}

}

namespace Base {

void put(ByteStream& stream, const RealmService::Blob& value)
{
    put(stream, (int)value.size);
    if (value.size) {
        stream.put(value.data, value.size);
    }
}

void get(ByteStream::ReadIterator& it, RealmService::Blob& value)
{
    if (value.data) {
        delete[] value.data;
        value.data = 0;
        value.size = 0;
    }
    get(it, value.size);
    if (value.size) {
        value.data = new unsigned char[value.size];
        unsigned long n = value.size;
        it.stream->get(value.data, it, n);
        it.pos += n;
    }
}

}
