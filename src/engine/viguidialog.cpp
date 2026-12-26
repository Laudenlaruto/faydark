// Small accessors of srs/VIGUIDialog. The classes are partial: only the members these functions touch.
class VIWnd;

class VIGUIDialog {
public:
    void UnLock();
    void OnKeyUp(int a0);
    void OnMessage(VIWnd * a0, int a1, int a2, int a3);
    void Lock();

    char pad0[0xDF0 - 0x0];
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
