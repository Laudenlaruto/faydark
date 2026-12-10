// VIString::operator+ (srs/VIString), on its own: the shared header does not declare them.
extern "C" {
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
unsigned int strlen(const char *);
}

class VIString {
public:
    int len;
    int cap;
    char *buf;
    int Allocate();
    int Deallocate();
    VIString() {}
    VIString(const VIString &s)
    {
        buf = 0;
        cap = 0;
        len = 0;
        cap = s.cap;
        if (Allocate() >= 0) {
            if (s.buf) {
                strcpy(buf, s.buf);
                len = s.len;
            }
        }
    }
    ~VIString() { Deallocate(); }
    int Concat(const VIString &s)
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
    int Concat(const char *s)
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
    int Concat(char c)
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
    VIString operator+(const VIString &s);
    VIString operator+(const char *s);
    VIString operator+(char c);
};

VIString VIString::operator+(const char *s)
{
    VIString r(*this);
    r.Concat(s);
    return r;
}

VIString VIString::operator+(char c)
{
    VIString r(*this);
    r.Concat(c);
    return r;
}

VIString VIString::operator+(const VIString &s)
{
    VIString r(*this);
    r.Concat(s);
    return r;
}
