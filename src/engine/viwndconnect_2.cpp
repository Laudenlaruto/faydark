// Small accessors of srs/VIWndConnect_2. The classes are partial: only the members these functions touch.

class VIWndConnect {
public:
    int Selection() const;
    int RestartRequired() const;
    void SetRestartRequired(int a0);

    char pad0[0x77C - 0x0];
    int f77C;
    char pad780[0x7A8 - 0x780];
    int f7A8;
};

int VIWndConnect::Selection() const
{
    return f77C;
}

int VIWndConnect::RestartRequired() const
{
    return f7A8;
}

void VIWndConnect::SetRestartRequired(int a0)
{
    f7A8 = a0;
}
