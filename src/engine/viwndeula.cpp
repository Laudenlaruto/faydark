// Small accessors of srs/VIWndEula. The classes are partial: only the members these functions touch.

class VIWndEula {
public:
    void OnKeyUp(int a0);

    char pad0[0x261C - 0x0];
    int f261C;
};

void VIWndEula::OnKeyUp(int a0)
{
    f261C = 0;
}
