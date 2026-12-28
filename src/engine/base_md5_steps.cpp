// Base::MD5: the steps of the four rounds. The class is partial.

namespace Base {

class MD5 {
public:
    int FF(int a, int b, int c, int d, int x, int s, int ac);
    int GG(int a, int b, int c, int d, int x, int s, int ac);
    int HH(int a, int b, int c, int d, int x, int s, int ac);
    int II(int a, int b, int c, int d, int x, int s, int ac);
    int rotate_left(int x, int n);
    int uadd(int a, int b);
    int uadd(int a, int b, int c);
    int uadd(int a, int b, int c, int d);
};

int MD5::FF(int a, int b, int c, int d, int x, int s, int ac)
{
    return uadd(rotate_left(uadd(a, (b & c) | (~b & d), x, ac), s), b);
}

int MD5::GG(int a, int b, int c, int d, int x, int s, int ac)
{
    return uadd(rotate_left(uadd(a, (b & d) | (c & ~d), x, ac), s), b);
}

int MD5::HH(int a, int b, int c, int d, int x, int s, int ac)
{
    return uadd(rotate_left(uadd(a, b ^ c ^ d, x, ac), s), b);
}

int MD5::II(int a, int b, int c, int d, int x, int s, int ac)
{
    return uadd(rotate_left(uadd(a, c ^ (b | ~d), x, ac), s), b);
}

int MD5::rotate_left(int x, int n)
{
    return (x << n) | ((unsigned int)x >> (32 - n));
}

// Additions modulo 2^32.
int MD5::uadd(int a, int b)
{
    long x = a & 0xffffffffL;
    long y = b & 0xffffffffL;
    return (int)((x + y) & 0xffffffffL);
}

int MD5::uadd(int a, int b, int c)
{
    return uadd(uadd(a, b), c);
}

int MD5::uadd(int a, int b, int c, int d)
{
    return uadd(uadd(a, b, c), d);
}

}
