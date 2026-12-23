// Small accessors of srs/VIWndGenericRenderer. The classes are partial: only the members these functions touch.

class VIWndGenericRenderer {
public:
    int Init();
    char *WndEdit();
    int IsInEdit();

    char pad0[0x58C - 0x0];
    int f58C;
    char f590;
};

int VIWndGenericRenderer::Init()
{
    return 0;
}

char *VIWndGenericRenderer::WndEdit()
{
    return &f590;
}

int VIWndGenericRenderer::IsInEdit()
{
    return f58C != 0;
}
