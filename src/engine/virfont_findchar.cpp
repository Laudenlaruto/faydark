// VIRFont::FindChar.

struct VIRFontChar {
    char pad0[6];
    unsigned short mCode;
    char pad8[4];
};

class VIRFont {
public:
    int FindChar(unsigned short code);

    char pad0[0x24];
    int mCount;
    char pad28[0x40 - 0x28];
    VIRFontChar *mChars;
};

// The index of a character of the font (they are in order), or -1.
int VIRFont::FindChar(unsigned short code)
{
    int low = 0;
    int high = mCount - 1;
    int mid;

    while (low <= high) {
        mid = (low + high) >> 1;
        unsigned short c = mChars[mid].mCode;
        if (c == code)
            break;
        if (code < mChars[mid].mCode)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return low <= high ? mid : -1;
}
