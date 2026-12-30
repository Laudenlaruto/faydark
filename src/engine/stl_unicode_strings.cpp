// Plat_Unicode: strings: small and large letters, fields of a width, and what stands between separators. With the instances of the library that this
// unit uses first.
#include <algorithm>
#include <cctype>
#include <string>

typedef basic_string<unsigned short> ustring;

namespace Base {

class ByteStream {
public:
    class ReadIterator {
    public:
        const unsigned char *getBuffer() const { return stream ? stream->data->buffer + position : 0; }
        void advance(unsigned int size) { position += size; }
        void get(void *to, unsigned long size) { stream->get(to, *this, size); }

        unsigned int position;      // 0x00
        const ByteStream *stream;   // 0x04
    };
    struct Data {
        unsigned char *buffer;      // 0x00
    };

    void put(const void *from, unsigned int count);
    void get(void *to, ReadIterator &at, unsigned long count) const;

    unsigned int allocated;         // 0x00
    ReadIterator beginning;         // 0x04
    Data *data;                     // 0x0C
};

inline void put(ByteStream &to, unsigned int value)
{
    to.put(&value, sizeof(value));
}

// Numbers travel in the console's own order of the bytes, there is nothing to convert (wirenumbers.h, stl_base_bytestream.cpp).
template <class T>
inline T fromWire(T v) { return v; }

inline void get(ByteStream::ReadIterator &from, unsigned int &value)
{
    from.get(&value, sizeof(value));
    from.advance(sizeof(value));
    value = fromWire(value);
}

void get(ByteStream::ReadIterator &from, ustring &to)
{
    unsigned int length = 0;
    get(from, length);
    const unsigned short *text = (const unsigned short *)from.getBuffer();
    to.assign(text, text + length);
    from.advance(length * sizeof(unsigned short));
}

void put(ByteStream &to, const ustring &from)
{
    unsigned int length = from.length();
    put(to, length);
    to.put(from.data(), length * sizeof(unsigned short));
}

}

namespace Plat_Unicode {

enum FieldAlignment { ALIGN_LEFT, ALIGN_RIGHT, ALIGN_CENTER };

string toLower(const string &text)
{
    string result(text.c_str());
    transform(result.begin(), result.end(), result.begin(), tolower);
    return result;
}

string toUpper(const string &text)
{
    string result(text);
    transform(result.begin(), result.end(), result.begin(), toupper);
    return result;
}

ustring toLower(const ustring &text)
{
    ustring result(text);
    transform(result.begin(), result.end(), result.begin(), tolower);
    return result;
}

ustring toUpper(const ustring &text)
{
    ustring result(text);
    transform(result.begin(), result.end(), result.begin(), toupper);
    return result;
}

ustring &appendStringField(ustring &to, const ustring &field, unsigned int width, FieldAlignment alignment, unsigned short fill, bool cut)
{
    if (width < field.length() && cut)
        return to.append(field.substr(0, width));
    if (field.length() >= width)
        return to.append(field);
    unsigned int spare = width - field.length();
    if (alignment == ALIGN_RIGHT)
        to.append(spare, fill);
    else if (alignment == ALIGN_CENTER)
        to.append(spare / 2, fill);
    to.append(field);
    if (alignment == ALIGN_LEFT)
        to.append(spare, fill);
    else if (alignment == ALIGN_CENTER)
        to.append(spare - spare / 2, fill);
    return to;
}

bool getFirstToken(const ustring &text, unsigned int at, unsigned int &end, ustring &token, const unsigned short *separators)
{
    unsigned int first = text.find_first_not_of(separators, at);
    if (first != ustring::npos) {
        unsigned int behind = text.find_first_of(separators, first);
        if (behind != ustring::npos)
            token = text.substr(first, behind - first);
        else
            token = text.substr(first);
        end = behind;
        return true;
    }
    return false;
}

bool getFirstToken(const string &text, unsigned int at, unsigned int &end, string &token, const char *separators)
{
    unsigned int first = text.find_first_not_of(separators, at);
    if (first != string::npos) {
        unsigned int behind = text.find_first_of(separators, first);
        if (behind != string::npos)
            token = text.substr(first, behind - first);
        else
            token = text.substr(first);
        end = behind;
        return true;
    }
    return false;
}

// "at" goes to the start of the token.
bool getNthToken(const ustring &text, unsigned int n, unsigned int &at, unsigned int &start, ustring &token, const unsigned short *separators)
{
    unsigned int first = 0;
    if (n == 0) {
        first = at;
    } else {
        for (unsigned int i = 0; i < n; ++i) {
            unsigned int behind = text.find_first_of(separators, at);
            if (behind == ustring::npos)
                return false;
            first = text.find_first_not_of(separators, behind);
            if (first == ustring::npos)
                return false;
            at = first;
        }
    }
    unsigned int end = text.find_first_of(separators, first);
    if (end != ustring::npos)
        token = text.substr(first, end - first);
    else
        token = text.substr(first);
    start = first;
    return true;
}

// "at" goes to the start of the token.
bool getNthToken(const string &text, unsigned int n, unsigned int &at, unsigned int &start, string &token, const char *separators)
{
    unsigned int first = 0;
    if (n == 0) {
        first = at;
    } else {
        for (unsigned int i = 0; i < n; ++i) {
            unsigned int behind = text.find_first_of(separators, at);
            if (behind == string::npos)
                return false;
            first = text.find_first_not_of(separators, behind);
            if (first == string::npos)
                return false;
            at = first;
        }
    }
    unsigned int end = text.find_first_of(separators, first);
    if (end != string::npos)
        token = text.substr(first, end - first);
    else
        token = text.substr(first);
    start = first;
    return true;
}

}
