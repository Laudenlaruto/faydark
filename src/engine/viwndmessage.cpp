// Small accessors of srs/VIWndMessage. The classes are partial: only the members these functions touch.

class VIWndMessage {
public:
    int Init();
    void Free();
    void OnKeyUp(int a0);

    char pad0[0x3D8];
    int f3D8;
};

void VIWndMessage::Free()
{
}

void VIWndMessage::OnKeyUp(int a0)
{
}

int VIWndMessage::Init()
{
    f3D8 = 0;
    return 0;
}
