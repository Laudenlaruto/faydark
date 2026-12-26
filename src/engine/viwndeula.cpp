// Small accessors of srs/VIWndEula. The classes are partial: only the members these functions touch.

class VIWndEula {
public:
    void OnKeyUp(int a0);
    void Free();

    char pad0[0x610];
    char *text;
    char pad614[0x261C - 0x614];
    int f261C;
};

void VIWndEula::OnKeyUp(int a0)
{
    f261C = 0;
}

void VIWndEula::Free()
{
    if (text) {
        delete[] text;
        text = 0;
    }
}
