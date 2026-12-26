// srs/VIWndGenericRenderer.

class VIGUIDialog {
public:
    void Hide();
};

class VITimer {
public:
    static long GetTime();
};

class VIWndGenericRenderer {
public:
    void PopDialog();
    void ResetTick();
    char unknown0[0x38];
    VIGUIDialog *dialog;
    char unknown3C[0x750 - 0x3C];
    long tick;
};

void VIWndGenericRenderer::PopDialog()
{
    if (dialog)
        dialog->Hide();
}

void VIWndGenericRenderer::ResetTick()
{
    tick = VITimer::GetTime();
}
