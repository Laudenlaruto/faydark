// Small accessors of srs/VIEESurfCache. The classes are partial: only the members these functions touch.

class VIEESurfCache {
public:
    int EnableDownloads(int a0);
    int DebugVerify();

    char pad0[0x10];
    int f10;
};

int VIEESurfCache::DebugVerify()
{
    return 0;
}

int VIEESurfCache::EnableDownloads(int a0)
{
    f10 = !a0;
    return 0;
}
