// Base::ByteStream: the bytes of messages. Streams share their data until one of them is written to; data that nobody uses waits in a list for the
// next stream. With the instances of the library that this unit uses first.
#include <map>
#include <string>
#include <vector>

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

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

// One of a message's values.
class AutoVariableBase {
public:
    AutoVariableBase();
    virtual ~AutoVariableBase();
    virtual void pack(ByteStream &to) const = 0;
    virtual void unpack(ByteStream::ReadIterator &from) = 0;
};

// The values of a message.
class AutoByteStream {
public:
    AutoByteStream();
    virtual ~AutoByteStream();
    void addVariable(AutoVariableBase &variable);
    int getItemCount() const;
    void pack(ByteStream &to) const;
    void unpack(ByteStream::ReadIterator &from);

private:
    vector<AutoVariableBase *> variables;   // 0x00
    // The table is at 0x0C.
};

inline void put(ByteStream &to, unsigned short value)
{
    to.put(&value, sizeof(value));
}

inline vector<ByteStream::Data *> &ByteStream::getFreeList()
{
    static FreeList freeList;
    return freeList.list;
}

inline ByteStream::Data *ByteStream::Data::getNewData()
{
    Data *result = 0;
    if (getFreeList().empty()) {
        result = new Data;
    } else {
        result = getFreeList().back();
        getFreeList().pop_back();
    }
    result->references = 1;
    return result;
}

inline void ByteStream::Data::releaseOldData(Data *old)
{
    getFreeList().push_back(old);
    old->references = 0;
}

inline const unsigned char *ByteStream::getBuffer() const
{
    return data->buffer;
}

inline void ByteStream::growToAtLeast(unsigned int target)
{
    if (allocated < target)
        reAllocate(allocated + allocated + target);
}

void put(ByteStream &to, const string &from)
{
    to.put(from.c_str(), from.size() + 1);
}

void get(ByteStream::ReadIterator &from, string &to)
{
    to = (const char *)from.getBuffer();
    from.advance(to.length() + 1);
}

ByteStream::ReadIterator::ReadIterator() : position(0), stream(0)
{
}

ByteStream::ReadIterator::ReadIterator(const ReadIterator &other) : position(other.position), stream(other.stream)
{
}

ByteStream::ReadIterator::ReadIterator(const ByteStream &source) : position(0), stream(&source)
{
}

ByteStream::ReadIterator::~ReadIterator()
{
    stream = 0;
}

ByteStream::ByteStream() : allocated(0), beginning(), data(0), size(0)
{
    data = Data::getNewData();
    beginning = ReadIterator(*this);
}

ByteStream::ByteStream(const unsigned char *from, unsigned int newSize) : allocated(newSize), beginning(), data(0), size(newSize)
{
    data = Data::getNewData();
    if (data->size < size) {
        if (data->buffer)
            delete[] data->buffer;
        data->buffer = new unsigned char[size];
        data->size = size;
    }
    memcpy(data->buffer, from, size);
    beginning = ReadIterator(*this);
}

ByteStream::ByteStream(const ByteStream &other) : allocated(other.getSize()), beginning(), data(other.data), size(other.getSize())
{
    other.data->ref();
    beginning = ReadIterator(*this);
}

ByteStream::ByteStream(ReadIterator &from) : allocated(0), beginning(), size(0)
{
    data = Data::getNewData();
    put(from.getBuffer(), from.getSize());
    from.advance(from.getSize());
    beginning = ReadIterator(*this);
}

ByteStream::~ByteStream()
{
    data->deref();
    allocated = 0;
    data = 0;
    size = 0;
}

ByteStream &ByteStream::operator=(const ByteStream &other)
{
    if (this != &other) {
        data->deref();
        data = other.data;
        data->ref();
        allocated = other.allocated;
        size = other.size;
    }
    return *this;
}

void ByteStream::put(const void *from, unsigned int count)
{
    if (data->references > 1) {
        const unsigned char *shared = data->buffer;
        data->deref();
        data = Data::getNewData();
        if (data->size < count) {
            if (data->buffer)
                delete[] data->buffer;
            data->buffer = new unsigned char[size];
            data->size = size;
        }
        memcpy(data->buffer, shared, size);
        allocated = size;
    }
    growToAtLeast(size + count);
    memcpy(data->buffer + size, from, count);
    size += count;
}

AutoByteStream::~AutoByteStream()
{
}

void ByteStream::get(void *to, ReadIterator &at, unsigned long count) const
{
    memcpy(to, data->buffer + at.position, count);
}

void ByteStream::reAllocate(unsigned int newSize)
{
    allocated = newSize;
    if (data->size < allocated) {
        unsigned char *larger = new unsigned char[newSize];
        if (data->buffer) {
            memcpy(larger, data->buffer, size);
            if (data->buffer)
                delete[] data->buffer;
        }
        data->buffer = larger;
        data->size = newSize;
    }
}

AutoByteStream::AutoByteStream()
{
}

void AutoByteStream::addVariable(AutoVariableBase &variable)
{
    variables.push_back(&variable);
}

int AutoByteStream::getItemCount() const
{
    return variables.size();
}

void AutoByteStream::pack(ByteStream &to) const
{
    put(to, (unsigned short)variables.size());
    for (vector<AutoVariableBase *>::const_iterator variable = variables.begin(); variable != variables.end(); ++variable)
        (*variable)->pack(to);
}

// As in wirenumbers.h: numbers travel in the console's own order of the bytes, there is nothing to convert. Retail stores the number back all the same
// (0x01001B88: lhu, sh of the same place).
template <class T>
inline T fromWire(T v) { return v; }

inline void get(ByteStream::ReadIterator &from, unsigned short &value)
{
    memcpy(&value, from.stream->getBuffer() + from.position, sizeof(value));
    from.advance(sizeof(value));
    value = fromWire(value);
}

void AutoByteStream::unpack(ByteStream::ReadIterator &from)
{
    unsigned short count;
    get(from, count);
    for (vector<AutoVariableBase *>::iterator variable = variables.begin(); variable != variables.end(); ++variable)
        (*variable)->unpack(from);
}

}
