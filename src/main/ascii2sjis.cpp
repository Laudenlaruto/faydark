// Unit main/Ascii2Sjis.
#include "ascii2sjis.h"

extern "C" unsigned int strlen(const char *s);

#ifdef NONMATCHING
// 50/66 aligned, 4 bytes short of retail (0x104 vs 0x108): retail keeps the digit range's own `b done` branch with
// its (redundant) assignment and addresses the punctuation table as `lui at / addu at / lhu`; ours folds both.
// Converts an ASCII character to its double-byte (full-width) Shift-JIS code: punctuation through a lookup table,
// digits and letters by offset from the first code of their range.
unsigned int Ascii2Sjis(unsigned char c)
{
    int first = 0;
    int range = 0;
    if ((unsigned char)(c + 0xE0) < 0x10)
        first = 1;
    else if ((unsigned char)(c + 0xD0) < 0xA)
        range = 0;
    else if ((unsigned char)(c + 0xC6) < 7)
        first = 0xB;
    else if ((unsigned char)(c + 0xBF) < 0x1A)
        range = 1;
    else if ((unsigned char)(c + 0xA5) < 6)
        first = 0x25;
    else if ((unsigned char)(c + 0x9F) < 0x1A)
        range = 2;
    else {
        first = 0x3F;
        if ((unsigned char)(c + 0x85) >= 4)
            return 0;
    }
    if (first)
        return asciiPunctuation[c - first][0];
    return (unsigned short)(asciiRanges[range].sjis + c - asciiRanges[range].ascii);
}
#endif

// Converts an ASCII string to Shift-JIS, storing each code with its two bytes swapped, and ends dst with 0.
void AsciiString2Sjis(unsigned char *src, unsigned short *dst)
{
    int i = 0;
    int n = strlen((char *)src);
    if (n > 0) {
        unsigned short *out = dst;
        do {
            unsigned int v = Ascii2Sjis(src[i]);
            unsigned int hi = v >> 8;
            v &= 0xFF;
            hi &= 0xFF;
            v <<= 8;
            i++;
            *out = hi | v;
            out++;
        } while (i < n);
    }
    dst[i] = 0;
}
