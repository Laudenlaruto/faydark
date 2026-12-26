// srs/VIString: duplicating a 16-bit string.

extern "C" void *malloc(unsigned int size);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class VIString {
public:
    static unsigned short *strdup16(const unsigned short *s);
};

unsigned short *VIString::strdup16(const unsigned short *s)
{
    int n = 0;
    while (s[n])
        n++;
    int size = n * 2 + 2;
    unsigned short *copy = (unsigned short *)malloc(size);
    if (copy)
        memcpy(copy, s, size);
    return copy;
}
