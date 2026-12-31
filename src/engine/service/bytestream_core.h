// Base::ByteStream: the bytes of messages. Streams share their data until one of them is written to; data that nobody uses waits in a list for the
// next stream. For files with the headers of the C++ library.
#pragma once
#include <map>
#include <string>
#include <vector>

namespace Base {

class ByteStream {
public:
    class ReadIterator {
    public:
        ReadIterator();
        ReadIterator(const ReadIterator &other);
        ReadIterator(const ByteStream &source);
        ~ReadIterator();

        ReadIterator &operator=(const ReadIterator &other)
        {
            if (&other != this) {
                stream = other.stream;
                position = other.position;
            }
            return *this;
        }
        const unsigned char *getBuffer() const { return stream ? stream->data->buffer + position : 0; }
        unsigned int getSize() const { return stream->size - position; }
        void advance(unsigned int size) { position += size; }
        void get(void *to, unsigned long size) { stream->get(to, *this, size); }

        unsigned int position;      // 0x00
        const ByteStream *stream;   // 0x04
    };

    ByteStream();
    ByteStream(const unsigned char *from, unsigned int newSize);
    ByteStream(const ByteStream &other);
    ByteStream(ReadIterator &from);
    virtual ~ByteStream();
    ByteStream &operator=(const ByteStream &other);
    void put(const void *from, unsigned int count);
    void get(void *to, ReadIterator &at, unsigned long count) const;
    const unsigned char *getBuffer() const;
    unsigned int getSize() const { return size; }

private:
    class Data {
    public:
        Data() : buffer(0), size(0), references(1) {}
        ~Data()
        {
            references = 0;
            if (buffer)
                delete[] buffer;
        }

        static Data *getNewData();
        static void releaseOldData(Data *old);
        void ref() { references++; }
        void deref()
        {
            references--;
            if (references < 1)
                releaseOldData(this);
        }

        unsigned char *buffer;      // 0x00
        unsigned long size;         // 0x08
        int references;             // 0x10
    };

    // The data that waits. It goes when the program ends.
    class FreeList {
    public:
        ~FreeList()
        {
            for (vector<Data *>::iterator i = list.begin(); i != list.end(); ++i)
                delete *i;
        }

        vector<Data *> list;
    };

    static vector<Data *> &getFreeList();
    void growToAtLeast(unsigned int target);
    void reAllocate(unsigned int newSize);

    unsigned int allocated;         // 0x00
    ReadIterator beginning;         // 0x04
    Data *data;                     // 0x0C
    unsigned int size;              // 0x10
    // The table is at 0x14.

    friend class ReadIterator;
};

}
