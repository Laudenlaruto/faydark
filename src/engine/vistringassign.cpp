// VIString::operator= (srs/VIString), on its own: the shared header does not declare it.
extern "C" char *strcpy(char *, const char *);

class VIString {
public:
    int len;
    int cap;
    char *buf;
    int Allocate();
    VIString() {}
    VIString(const VIString &s)
    {
        len = 0;
        cap = 0;
        buf = 0;
        cap = s.cap;
        if (Allocate() >= 0) {
            if (s.buf) {
                strcpy(buf, s.buf);
                len = s.len;
            }
        }
    }
    VIString operator=(const VIString &s);
};

VIString VIString::operator=(const VIString &s)
{
    len = 0;
    cap = s.cap;
    if (Allocate() >= 0) {
        if (s.buf) {
            strcpy(buf, s.buf);
            len = s.len;
        }
    }
    return VIString(*this);
}
