// srs/VIWndGenericRenderer.

class VIStation {
public:
    void End();
};

class VIWnd {
public:
    VIStation *GetAppPtr();
};

class VIWndGenericRenderer : public VIWnd {
public:
    void Finish();
    char unknown0[0x578 - 1];
    int finished;
};

void VIWndGenericRenderer::Finish()
{
    VIStation *station = GetAppPtr();
    if (station) {
        station->End();
        finished = 1;
    }
}
