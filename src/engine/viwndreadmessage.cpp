// Small accessors of srs/VIWndReadMessage. The classes are partial: only the members these functions touch.

class VIString {
public:
    static unsigned short *strcat16(unsigned short *out, unsigned int size, const unsigned short *in);
};

class VIWndReadMessage {
public:
    int Init();
    void AppendMessage(const unsigned short *text);
    char *Message() const;
    void Clear();

    char pad0[0x19C - 0x0];
    unsigned short f19C;
};

char *VIWndReadMessage::Message() const
{
    return (char *)this + 0x19C;
}

int VIWndReadMessage::Init()
{
    Clear();
    return 0;
}

void VIWndReadMessage::Clear()
{
    f19C = 0;
}

void VIWndReadMessage::AppendMessage(const unsigned short *text)
{
    VIString::strcat16(&f19C, 0x4000, text);
}
