// VIWndMessage::PromptText.

class VIString {
public:
    static void str8to16(unsigned short *dst, unsigned int size, const char *src);
    static void strcat16(unsigned short *dst, unsigned int size, const unsigned short *src);
    static void strcat16(unsigned short *dst, unsigned int size, const char *src);
};

class VIWndMessage {
public:
    unsigned short *PromptText(const unsigned short *text, int quit);

    char pad0[0x3F0];
    unsigned short mText[0x80];
};

unsigned short *VIWndMessage::PromptText(const unsigned short *text, int quit)
{
    if (quit) {
        VIString::str8to16(mText, 0x80, "|q");
    } else {
        mText[0] = 0;
    }
    VIString::strcat16(mText, 0x80, text);
    if (quit) {
        VIString::strcat16(mText, 0x80, "|w");
    }
    return mText;
}
