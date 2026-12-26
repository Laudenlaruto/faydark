extern "C" void* memcpy(void*, const void*, unsigned int);
#include "realmattrs.h"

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
