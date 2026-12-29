// VIStringTable: reading a table of strings, in whatever letters it is written, and taking it apart. The class is partial.
#include "vicontainers.h"

extern "C" {
void *memcpy(void *to, const void *from, unsigned int size);
void *memset(void *to, int value, unsigned int size);
int memcmp(const void *a, const void *b, unsigned int size);
extern const char *__VIAssertf_file;
extern int __VIAssertf_line;
void _VIAssertf(int right, const char *format, ...);
void _VIAssert(const char *expression, const char *filename, int lineno);
}
int VIMemCardReadFile(const char *name, void *data, int size);
int UTF8_strlen(const char *text, int size);
int UTF8_convertToUTF16(const char *from, unsigned short *to, int count);

#define VIMAX(a, b) ((a) < (b) ? (b) : (a))

class VIString {
public:
    static int strlen16(const unsigned short *text);
    static unsigned short *str8to16(unsigned short *to, unsigned int size, const char *from);
};

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };

    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    int Seek(long at, SeekOrigin origin);
    long Tell();
    int Read(void *to, int size);

    long unknown[24];
};

class VIStringTable {
public:
    int LoadFromMemCard(const char *name);
    static int LoadRawFile(const char *name, VIArray<char> &raw);
    int ProcessRawFile(const VIArray<char> &raw);
    int FixupTextBuffer();
    void Unload()
    {
        if (text)
            delete[] text;
        if (index)
            delete[] index;
        rows = 0;
        columns = 0;
        text = 0;
        index = 0;
    }

    int rows;                   // 0x00
    int columns;                // 0x04
    unsigned short *text;       // 0x08
    unsigned short **index;     // 0x0C
};

int VIStringTable::LoadFromMemCard(const char *name)
{
    VIArray<char> card;
    int result = card.Init(0x20000);
    if (result != 0)
        return result;
    int size = VIMemCardReadFile(name, card.data, card.size);
    if (size < 0)
        return -1;
    VIArray<char> raw;
    if (size) {
        int made = raw.Init(size);
        if (made != 0)
            return made;
        memcpy(raw.data, card.data, size);
        card.Clear();
    }
    int processed = ProcessRawFile(raw);
    if (processed != 0)
        return processed;
    int fixed = FixupTextBuffer();
    if (fixed != 0)
        return fixed;
    return 0;
}

int VIStringTable::LoadRawFile(const char *name, VIArray<char> &raw)
{
    VIFile File;
    __VIAssertf_file = "../game/vistringtable.cpp";
    __VIAssertf_line = 245;
    _VIAssertf(File.Open(name, 33) == 0, "file open failed: %s", name);
    int result = File.Seek(0, VIFile::SEEK_END);
    if (result != 0)
        return result;
    if (File.Tell() > 0xFFFFFFFFL)
        _VIAssert("File.Tell() <= 0xFFFFFFFF", "../game/vistringtable.cpp", 253);
    int size = File.Tell();
    int made = raw.Init(size);
    if (made != 0)
        return made;
    if (size) {
        int sought = File.Seek(0, VIFile::SEEK_BEGIN);
        if (sought != 0)
            return sought;
        int read = File.Read(raw.data, size);
        if (read != 0)
            return read;
    }
    return 0;
}

inline unsigned short VISwap16(unsigned short value)
{
    return value << 8 | value >> 8;
}

#ifdef NONMATCHING
// 148/150: retail tests the size once more before the last way, ours jumps over that.
int VIStringTable::ProcessRawFile(const VIArray<char> &raw)
{
    static const unsigned char utf8header[3] = { 0xEF, 0xBB, 0xBF };
    static const unsigned short ucs2header = 0xFEFF;
    static const unsigned short ucs2header_reverse_endian = VISwap16(ucs2header);
    int length;
    if (raw.size >= sizeof(utf8header) && memcmp(utf8header, raw.data, sizeof(utf8header)) == 0) {
        const char *from = raw.data + sizeof(utf8header);
        length = UTF8_strlen(from, raw.size - sizeof(utf8header));
        text = new unsigned short[length + 1];
        if (!text)
            return -1;
        int wrong = length != UTF8_convertToUTF16(from, text, length);
        if (wrong)
            return wrong;
    } else if (raw.size >= sizeof(ucs2header) && memcmp(&ucs2header, raw.data, sizeof(ucs2header)) == 0) {
        const unsigned short *from = (const unsigned short *)raw.data + 1;
        length = raw.size / 2 - 1;
        text = new unsigned short[length + 1];
        if (!text)
            return -1;
        memcpy(text, from, length * sizeof(unsigned short));
        text[length] = 0;
    } else if (raw.size >= sizeof(ucs2header_reverse_endian) && memcmp(&ucs2header_reverse_endian, raw.data, sizeof(ucs2header_reverse_endian)) == 0) {
        const unsigned short *from = (const unsigned short *)raw.data + 1;
        length = raw.size / 2 - 1;
        text = new unsigned short[length + 1];
        if (!text)
            return -1;
        for (int i = 0; i < length; i++)
            text[i] = VISwap16(from[i]);
        text[length] = 0;
    } else {
        const char *from = raw.data;
        int size = (raw.size + 1) * sizeof(unsigned short);
        text = (unsigned short *)new char[size];
        if (!text)
            return -1;
        VIString::str8to16(text, size, from);
    }
    return 0;
}
#endif

// A tab ends a cell, the end of the line ends a row.
int VIStringTable::FixupTextBuffer()
{
    int count = VIString::strlen16(text) + 1;
    rows = 1;
    columns = 1;
    int row;
    int column = 1;
    int i;
    for (i = 0; i < count; i++) {
        if (text[i] == '\t') {
            column++;
        } else if (text[i] == '\n') {
            columns = VIMAX(column, columns);
            column = 1;
            rows++;
        }
    }
    int result = -1;
    index = new unsigned short *[rows * columns];
    if (index) {
        memset(index, 0, rows * columns * sizeof(unsigned short *));
        row = 0;
        column = 0;
        index[0] = text;
        for (i = 0; i < count; i++) {
            if (text[i] == '\t') {
                column++;
                text[i] = 0;
                index[row * columns + column] = &text[i + 1];
            } else if (text[i] == '\r') {
                text[i] = 0;
            } else if (text[i] == '\n') {
                row++;
                text[i] = 0;
                column = 0;
                index[row * columns + column] = &text[i + 1];
            }
        }
        result = 0;
    }
    if (result)
        Unload();
    return result;
}
