// Small accessors of srs/VIWndMessage_2. The classes are partial: only the members these functions touch.

class VIWndMessage {
public:
    int Selection() const;

    char pad0[0x3D8 - 0x0];
    int f3D8;
};

int VIWndMessage::Selection() const
{
    return f3D8;
}
