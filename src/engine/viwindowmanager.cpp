// Small accessors of srs/VIWindowManager. The classes are partial: only the members these functions touch.

class VIWindowManager {
public:
    void Free();
    int Root() const;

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
