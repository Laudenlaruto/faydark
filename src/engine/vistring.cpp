// srs/VIString: heap-backed string class.
#include "vistring.h"

extern "C" {
unsigned int strlen(const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, unsigned int);
}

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
