// Small accessors of srs/VIWndConnect. The classes are partial: only the members these functions touch.

class VINetConfig;

class VIWndConnect {
public:
    void OnKeyUp(int a0);
    void SetNetConfig(VINetConfig *a0, int a1, int a2);

    char pad0[0x77C - 0x0];
    int f77C;
    char pad780[0x7B0 - 0x780];
    int f7B0;
    int f7B4;
};

void VIWndConnect::OnKeyUp(int a0)
{
}

void VIWndConnect::SetNetConfig(VINetConfig *a0, int a1, int a2)
{
    f7B4 = (int)a0;
    f7B0 = a1;
    f77C = a2;
}
