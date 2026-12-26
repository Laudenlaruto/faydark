// Small accessors of srs/VIWindowManager. The classes are partial: only the members these functions touch.

class VIWnd;

class VIPad;
class VIKeyboard;
extern "C" void *memset(void *, int, unsigned int);

class VIWindowManager {
public:
    void Free();
    int Root() const;
    void SetRoot(VIWnd *a0);
    int Init(VIPad *a0, VIKeyboard *a1);

    char pad0[0x24 - 0x0];
    int f24;
    VIPad *f28;
    VIKeyboard *f2C;
    char f30;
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

int VIWindowManager::Init(VIPad *a0, VIKeyboard *a1)
{
    f28 = a0;
    f2C = a1;
    memset(&f30, 0, 0x54);
    return 0;
}
