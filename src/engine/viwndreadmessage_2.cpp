// srs/VIWndReadMessage.

class VIString {
public:
    static unsigned short *strcpy16(unsigned short *out, unsigned int size, const unsigned short *in);
};

class VIWndReadMessage {
public:
    void SetMessage(const unsigned short *text);
    char unknown0[0x19C];
    unsigned short message[(0x41A4 - 0x19C) / 2];
    int changed;
};

void VIWndReadMessage::SetMessage(const unsigned short *text)
{
    VIString::strcpy16(message, 0x4000, text);
    changed = 1;
}
