// srs/VIWndGenericRenderer.

class VIWndGenericRenderer {
public:
    int InitDone();
    void PostInit();
    char unknown0[0x57C];
    int initialized;
};

int VIWndGenericRenderer::InitDone()
{
    if (!initialized)
        PostInit();
    return initialized;
}
