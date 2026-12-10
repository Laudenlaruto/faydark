// srs/VIString: heap-backed string class.
#include "vistring.h"

extern "C" {
unsigned int strlen(const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, unsigned int);
void *__wrap_malloc(unsigned int);
void *memcpy(void *, const void *, unsigned int);
char *strlwr(char *);
char *strupr(char *);
int strcasecmp(const char *, const char *);
int strncasecmp(const char *, const char *, int);
int strcmp(const char *, const char *);
char *strcat(char *, const char *);
}

template <class T> void VI_vsnprintf(T *dst, int n, const T *fmt, void *args);

VIString::VIString()
{
    len = 0;
    cap = 0;
    buf = 0;
}

VIString::VIString(const VIString &s)
{
    len = 0;
    cap = 0;
    buf = 0;
    Init(s);
}

VIString::VIString(const char *s)
{
    len = 0;
    cap = 0;
    buf = 0;
    Init(s);
}

VIString::~VIString()
{
    Deallocate();
}

int VIString::Init(int n)
{
    len = 0;
    cap = n + 1;
    return Allocate() < 0 ? -1 : 0;
}

int VIString::Init(const char *s)
{
    if (s) {
        len = strlen(s);
        cap = len + 1;
        if (Allocate() < 0)
            return -1;
        strcpy(buf, s);
    }
    return 0;
}

int VIString::Init(const char *s, int n)
{
    if (s) {
        len = n;
        cap = n + 1;
        if (Allocate() < 0)
            return -1;
        strncpy(buf, s, n);
        buf[n] = 0;
    }
    return 0;
}

int VIString::Init(const VIString &s)
{
    len = 0;
    cap = s.cap;
    if (Allocate() < 0)
        return -1;
    if (s.buf) {
        strcpy(buf, s.buf);
        len = s.len;
    }
    return 0;
}

int VIString::Init(const VIString &s, int first, int last)
{
    if (last < first)
        return -1;
    if (s.len - 1 < last)
        return -1;
    len = 0;
    cap = last - first + 2;
    if (Allocate() < 0)
        return -1;
    if (s.buf) {
        len = cap - 1;
        strncpy(buf, s.buf + first, len);
        buf[len] = 0;
    }
    return 0;
}

int VIString::Clear()
{
    return Deallocate();
}

int VIString::Allocate()
{
    if (cap) {
        char *p = new char[cap];
        if (!p)
            return -1;
        *p = 0;
        if (buf) {
            strncpy(p, buf, len);
            p[len] = 0;
            if (buf)
                delete[] buf;
        }
        buf = p;
    }
    return 0;
}

int VIString::Deallocate()
{
    if (buf) {
        delete[] buf;
        len = 0;
        cap = 0;
        buf = 0;
    }
    return 0;
}

int VIString::operator<(const VIString &s) const
{
    if (!buf)
        return 1;
    if (!s.buf)
        return 0;
    if (strcmp(buf, s.buf) < 0)
        return 1;
    return 0;
}

int VIString::Concat(const VIString &s)
{
    int n = len + s.len + 1;
    if (cap < n) {
        cap = n;
        if (Allocate() < 0)
            return -1;
    }
    if (s.buf) {
        strcat(buf + len, s.buf);
        len += s.len;
    }
    return 0;
}

int VIString::Concat(const char *s)
{
    int n = strlen(s);
    int total = len + n + 1;
    if (cap < total) {
        cap = total;
        if (Allocate() < 0)
            return -1;
    }
    if (s) {
        strcpy(buf + len, s);
        len += n;
    }
    return 0;
}

int VIString::Concat(char c)
{
    int n = len + 2;
    if (cap < n) {
        cap = n;
        if (Allocate() < 0)
            return -1;
    }
    buf[len] = c;
    buf[++len] = 0;
    return 0;
}

int VIString::Replace(char from, char to)
{
    for (int i = 0; i < len;) {
        char *p = buf + i++;
        if (*p == from) {
            *p = to;
        }
    }
    return 0;
}

#ifdef NONMATCHING
// Retail spills the va_list to a stack slot (sw v0,0(sp)) and uses a 0x70 frame; ours is 0x60. Same
// unsolved va_list problem as fontstringsize.cpp.
void VIString::snprintf(char *dst, int n, const char *fmt, ...)
{
    void *ap = __builtin_next_arg(fmt);
    VI_vsnprintf(dst, n, fmt, ap);
}

void VIString::snprintf16(unsigned short *dst, int n, const char *fmt, ...)
{
    void *ap = __builtin_next_arg(fmt);
    vsnprintf16(dst, n, fmt, ap);
}

void VIString::snprintf16(unsigned short *dst, int n, const unsigned short *fmt, ...)
{
    void *ap = __builtin_next_arg(fmt);
    VI_vsnprintf(dst, n, fmt, ap);
}

#endif

void VIString::vsnprintf(char *dst, int n, const char *fmt, void *args)
{
    VI_vsnprintf(dst, n, fmt, args);
}

void VIString::vsnprintf16(unsigned short *dst, int n, const unsigned short *fmt, void *args)
{
    VI_vsnprintf(dst, n, fmt, args);
}

#ifdef NONMATCHING
// Only the alloca stack-pointer save differs: retail saves sp twice (s4 and s8), ours once (s8).
void VIString::vsnprintf16(unsigned short *dst, int n, const char *fmt, void *args)
{
    unsigned int size = strlen(fmt) * 2 + 2;
    unsigned short *wfmt = (unsigned short *)__builtin_alloca(size * 2);
    str8to16(wfmt, size, fmt);
    vsnprintf16(dst, n, wfmt, args);
}
#endif

void VIString::strlwr(char *s)
{
    ::strlwr(s);
}

void VIString::strupr(char *s)
{
    ::strupr(s);
}

void VIString::strlwr16(unsigned short *s)
{
    for (; *s; s++) {
        if ((unsigned short)(*s - 'A') < 26)
            *s += 0x20;
    }
}

void VIString::strupr16(unsigned short *s)
{
    for (; *s; s++) {
        if ((unsigned short)(*s - 'a') < 26)
            *s -= 0x20;
    }
}

int VIString::strcasecmp(const char *a, const char *b)
{
    return ::strcasecmp(a, b);
}

int VIString::strcasecmp16(const unsigned short *a, const unsigned short *b)
{
    int r = 0;
    while (*a || *b) {
        unsigned short c1 = *a++;
        unsigned short c2 = *b++;
        if ((unsigned short)(c1 - 'A') < 26)
            c1 += 0x20;
        if ((unsigned short)(c2 - 'A') < 26)
            c2 += 0x20;
        if (c2 < c1) {
            r = 1;
            break;
        }
        if (c1 < c2) {
            r = -1;
            break;
        }
    }
    return r;
}

int VIString::strncasecmp(const char *a, const char *b, int n)
{
    return ::strncasecmp(a, b, n);
}

int VIString::strlen16(const unsigned short *s)
{
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

#ifdef NONMATCHING
// 34/35 identical; the length loop branch is bnezl here, bnez in retail.
unsigned short *VIString::strdup16(const unsigned short *s)
{
    int n = 0;
    if (s[0]) {
        do
            n++;
        while (s[n]);
    }
    unsigned int size = n * 2 + 2;
    unsigned short *p = (unsigned short *)__wrap_malloc(size);
    if (p)
        memcpy(p, s, size);
    return p;
}
#endif

unsigned short VIString::char8to16(char c)
{
    unsigned char b = c;
    if ((unsigned char)(b + 0x80) < 0x20)
        return ConversionTable1252[b - 0x80];
    return b;
}

#ifdef NONMATCHING
// unverified: left by an interrupted run
char VIString::char16to8(unsigned short c)
{
    static int ConversionTableSize = 32;
    if (c < 0x100)
        return c;
    for (int i = 0; i < ConversionTableSize; i++) {
        if (c == ConversionTable1252[i])
            return i + 0x80;
    }
    return '?';
}
#endif

#ifdef NONMATCHING
// 24/35 aligned: retail hoists *needle into t0 and tests the andi'd char.
const unsigned short *VIString::strstr16(const unsigned short *hay, const unsigned short *needle)
{
    if (!hay || !needle)
        return 0;
    unsigned short first = *needle;
    unsigned short c = *hay;
    while (c) {
        int i = 0;
        if (c == first) {
            if (c) {
                i = 1;
                do {
                    if (!needle[i])
                        return hay;
                    if (hay[i] != needle[i])
                        break;
                    if (!hay[i])
                        break;
                    i++;
                } while (1);
            }
            hay++;
        } else {
            hay++;
        }
        c = *hay;
    }
    return 0;
}
#endif

unsigned short *VIString::strcat16(unsigned short *dst, unsigned int n, const unsigned short *src)
{
    unsigned short *ret = dst;
    int i = 0;
    if (*dst) {
        do
            i++;
        while (dst[i]);
    }
    dst += i;
    while (*src && (unsigned int)(dst - ret + 1) * 2 < n)
        *dst++ = *src++;
    *dst = 0;
    return ret;
}

unsigned short *VIString::strcat16(unsigned short *dst, unsigned int n, const char *src)
{
    unsigned short *ret = dst;
    int i = 0;
    if (*dst) {
        do
            i++;
        while (dst[i]);
    }
    dst += i;
    while (*src && (unsigned int)(dst - ret + 1) * 2 < n)
        *dst++ = *src++;
    *dst = 0;
    return ret;
}

int VIString::strcmp16(const unsigned short *a, const unsigned short *b)
{
    int r = 0;
    if (*a) {
        do {
            r = *a++ - *b++;
            if (r)
                break;
        } while (*a);
    }
    return r;
}

#ifdef NONMATCHING
// 13/36 aligned: retail keeps the loaded char in one register across the loop and precomputes the
// `(dst - ret + 1) * 2 < n` test before the next lbu; ours reloads and recomputes.
unsigned short *VIString::str8to16(unsigned short *dst, unsigned int n, const char *src)
{
    unsigned short *ret = dst;
    unsigned int c = *(unsigned char *)src;
    if (c && (unsigned int)(dst - ret + 1) * 2 < n) {
        do {
            unsigned short w = c;
            src++;
            if ((unsigned char)(c + 0x80) < 0x20)
                w = ConversionTable1252[c - 0x80];
            *dst++ = w;
            c = *(unsigned char *)src;
            if (!c)
                break;
        } while ((unsigned int)(dst - ret + 1) * 2 < n);
    }
    *dst = 0;
    return ret;
}
#endif

#ifdef NONMATCHING
// 17/53 aligned, 0xe0 vs 0xcc: char16to8 is inlined in retail and its static ConversionTableSize.180 (shared with char16to8) is
// addressed with lui/addiu rather than gp-relative; the static local here lands in sdata.
char *VIString::str16to8(char *dst, unsigned int n, const unsigned short *src)
{
    char *ret = dst;
    while (*src && (unsigned int)(dst - ret + 1) < n) {
        static int ConversionTableSize = 32;
        unsigned short c = *src++;
        char o = '?';
        if (c < 0x100) {
            o = c;
        } else {
            for (int i = 0; i < ConversionTableSize; i++) {
                if (c == ConversionTable1252[i]) {
                    o = i + 0x80;
                    break;
                }
            }
        }
        *dst++ = o;
    }
    *dst = 0;
    return ret;
}
#endif

char *VIString::strcpy8(char *dst, unsigned int n, const char *src)
{
    char *ret = dst;
    while (*src && (unsigned int)(dst - ret + 1) < n)
        *dst++ = *src++;
    *dst = 0;
    return ret;
}

unsigned short *VIString::strcpy16(unsigned short *dst, unsigned int n, const unsigned short *src)
{
    unsigned short *ret = dst;
    while (*src && (unsigned int)(dst - ret + 1) * 2 < n)
        *dst++ = *src++;
    *dst = 0;
    return ret;
}

unsigned short *VIString::strncpy16(unsigned short *dst, unsigned int n, const unsigned short *src, int count)
{
    unsigned short *ret = dst;
    while (*src && (unsigned int)(dst - ret + 1) * 2 < n && count > 0) {
        *dst++ = *src++;
        count--;
    }
    *dst = 0;
    return ret;
}

template <class T> char charTto8(T c)
{
    return (char)c;
}

template <> char charTto8(unsigned short c)
{
    return VIString::char16to8(c);
}

template char charTto8(char);

int StringIncludes(const char *s, char c)
{
    int found = 0;
    while (*s) {
        if (*s++ == c) {
            found = 1;
            break;
        }
    }
    return found;
}
