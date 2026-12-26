// srs/VIWndMcErr.

extern "C" int scePrintf(const char *format, ...);

class VIWndMcErr {
public:
    void OnKeyDown(int key);
    void OnKeyUp(int key);
    void ProcessScreen(int event, int key, int data);
};

void VIWndMcErr::OnKeyDown(int key)
{
    scePrintf("VIWndMcErr::OnKeyDown(KeyCode = %d)\n", key);
    ProcessScreen(3, key, 0);
}

void VIWndMcErr::OnKeyUp(int key)
{
    scePrintf("VIWndMcErr::OnKeyUp(KeyCode = %d)\n", key);
    ProcessScreen(4, key, 0);
}
