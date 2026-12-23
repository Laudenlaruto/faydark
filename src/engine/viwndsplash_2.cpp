// Small accessors of srs/VIWndSplash_2. The classes are partial: only the members these functions touch.

class VIWndSplash {
public:
    int Selection() const;
    int Done();
    int DefaultNetConfig() const;

    char pad0[0x198 - 0x0];
    int f198;
    char pad19C[0x1718 - 0x19C];
    int f1718;
    char pad171C[0x25C0 - 0x171C];
    int f25C0;
};

int VIWndSplash::Selection() const
{
    return f198;
}

int VIWndSplash::Done()
{
    return f25C0;
}

int VIWndSplash::DefaultNetConfig() const
{
    return f1718;
}
