// Small accessors of srs/VIGUIDialog. The classes are partial: only the members these functions touch.
class VIWnd;

class VIUIWindow {
public:
    void Close(bool a0);
};

class VIGUIDialog {
public:
    void UnLock();
    void OnKeyUp(int a0);
    void OnMessage(VIWnd * a0, int a1, int a2, int a3);
    void Lock();
    void Hide();

    char pad0[0x80 - 0x0];
    char f80;
    char pad81[0xDF0 - 0x81];
    int fDF0;
};

void VIGUIDialog::UnLock()
{
    fDF0 = 0;
}

void VIGUIDialog::OnKeyUp(int a0)
{
}

void VIGUIDialog::OnMessage(VIWnd * a0, int a1, int a2, int a3)
{
}

void VIGUIDialog::Lock()
{
    fDF0 = 1;
}

void VIGUIDialog::Hide()
{
    ((VIUIWindow *)&f80)->Close(false);
}
