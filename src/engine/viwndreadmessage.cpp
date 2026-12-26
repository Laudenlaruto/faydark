// Small accessors of srs/VIWndReadMessage. The classes are partial: only the members these functions touch.

class VIWndReadMessage {
public:
    char *Message() const;
    void Clear();

    char pad0[0x19C - 0x0];
    short f19C;
};

void VIWndReadMessage::Clear()
{
    f19C = 0;
}

char *VIWndReadMessage::Message() const
{
    return (char *)this + 0x19C;
}
