// Small accessors of srs/VIWindowManager. The classes are partial: only the members these functions touch.

class VIWnd;

class VIWindowManager {
public:
    void Free();
    int Root() const;
    void SetRoot(VIWnd *a0);

    char pad0[0x24 - 0x0];
    int f24;
};

void VIWindowManager::Free()
{
}

int VIWindowManager::Root() const
{
    return f24;
}

void VIWindowManager::SetRoot(VIWnd *a0)
{
    f24 = (int)a0;
}
