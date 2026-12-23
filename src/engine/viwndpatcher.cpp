// Small accessors of srs/VIWndPatcher. The classes are partial: only the members these functions touch.

class VIWndPatcher {
public:
    void OnKeyUp(int a0);
    void SetProgress(float a0);

    char pad0[0x480 - 0x0];
    float f480;
};

void VIWndPatcher::OnKeyUp(int a0)
{
}

void VIWndPatcher::SetProgress(float a0)
{
    f480 = a0;
}
